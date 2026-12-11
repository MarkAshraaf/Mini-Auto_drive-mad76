/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2018-19, Frank Traenkle, http://www.modbas.de
  *
  * Serial node communication for Nordic RC
  */

#ifndef MB_MAD_SERIAL_PORT_HPP_
#define MB_MAD_SERIAL_PORT_HPP_

#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>
#include <cstdint>
#include <array>
#include <vector>
#include <functional>
#include <chrono>
#include <thread>
#include <iomanip>
#include "mb_crc8.h"

using namespace boost;

namespace mbmad {

typedef enum { MB_SERIAL_SUCCESS, MB_SERIAL_ERROR_FRAMELEN, MB_SERIAL_ERROR_CRC, MB_BLE_ERROR_WRITE_INVALID_CONN_HANDLE, MB_BLE_ERROR_WRITE_INVALID_STATE, MB_BLE_ERROR_WRITE_RESOURCES, MB_BLE_ERROR_WRITE_ADDR_PARAM_SIZE_BUSY, MB_BLE_ERROR_WRITE_UNKNOWN} MB_SERIAL_ERROR;
typedef enum { MB_SERIAL_NOFRAME, MB_SERIAL_FRAME, MB_SERIAL_DLE } MB_SERIAL_STATE;


/**
 * @brief The RcNode class
 */
class SerialPort
{
public:
  using Message = std::vector<uint8_t>;
  using MsgHandler = std::function<MB_SERIAL_ERROR(const Message& msg, MB_SERIAL_ERROR err) >;

  SerialPort() noexcept
  {
    mb_crc8_init(CRC8_GENERATOR);
  }

  bool open(const std::string& deviceName, const uint32_t baudRate, MsgHandler rxMsgHandler)
  {
    int baud = 0;
    if (baudRate == 460800U) {
      baud = B460800;
    } else if (baudRate == 1000000U) {
      baud = B1000000;
    } else {
      BOOST_LOG_TRIVIAL(error) << "RC: invalid baudrate " << baudRate;
      return false;
    }

    _rx_msg_handler = rxMsgHandler;
    fd = ::open(deviceName.c_str(), O_RDWR | O_NOCTTY); // O_NONBLOCK
    if (fd < 0) {
      BOOST_LOG_TRIVIAL(error) << "RC serialPort opening " << deviceName << " failed: " << strerror(errno);
      return false;
    }

    tcgetattr(fd,&oldtio); /* save current port settings */
    memset(&newtio, 0, sizeof(newtio));
    cfsetispeed(&newtio, baud);
    cfsetospeed(&newtio, baud);
    newtio.c_cflag = baud | CS8 | CLOCAL | CREAD | CRTSCTS; // | CRTSCTS
    newtio.c_iflag = IGNPAR;
    newtio.c_oflag = 0;
    newtio.c_lflag = 0;
    newtio.c_cc[VTIME] = 1;   /* inter-character timer unused */
    newtio.c_cc[VMIN] = 1;   /* blocking read until 5 chars received */
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &newtio);

    doReadThread = new std::thread(&SerialPort::doRead, this);

    return true;
  }

  MB_SERIAL_ERROR writeMsg(const Message& msg)
  {
    Message frame;
    uint8_t crc = mb_crc8_calc(msg.data(), msg.size());
    frame.push_back(FRAME_STX);
    for (uint8_t c : msg) {
      writeMsgByte(frame, c);
    }
    writeMsgByte(frame, crc);
    frame.push_back(FRAME_ETX);
    std::size_t len = write(fd, frame.data(), frame.size());
    if (len < frame.size()) {
      std::ostringstream stream;
      debugMsg(stream, msg);
      BOOST_LOG_TRIVIAL(error) << "serialPort TX: only " << len << " of " << frame.size() << " bytes written: %s" << stream.str();
      return MB_SERIAL_ERROR_FRAMELEN;
    }

    return MB_SERIAL_SUCCESS;
  }

  bool exit()
  {
    doReadThread->join();
    delete doReadThread;
    if (fd >= 0) {
      tcsetattr(fd, TCSANOW, &oldtio);
      close(fd);
    }
    fd = -1;
    return true;
  }

 bool isOpened()
 {
   return fd >= 0;
 }

 static void debugMsg(std::ostream& stream, const Message& msg)
 {
   static auto tic = std::chrono::high_resolution_clock::now();
   auto tac = std::chrono::high_resolution_clock::now();
   std::chrono::duration<double, std::milli> tictacDur = tac - tic;
   tic = tac;
   stream << "time[ms]=" << std::fixed << std::right << std::setw(11) << tictacDur.count() << " msg=";
   for (const uint8_t byt : msg) {
     stream << std::setw(2) << std::setfill('0') << std::hex << static_cast<uint16_t>(byt) << " ";
   }
}

private:
  static constexpr std::size_t payloadMaxLen { 6U };
  static constexpr std::size_t frameMinLen { 3U }; // STX, CRC, ETX
  static constexpr std::size_t frameMaxLen { 2U * (payloadMaxLen + frameMinLen) };
  static constexpr std::size_t receiveBufferLen { 100U * frameMaxLen };
  const uint8_t FRAME_STX { 0x02 };
  const uint8_t FRAME_ETX { 0x03 };
  const uint8_t FRAME_DLE { 0x10 };
  const uint8_t CRC8_GENERATOR { 0x2F };

  MsgHandler _rx_msg_handler;

  uint8_t receiveBuffer[receiveBufferLen];

  using RxFrame = std::array<uint8_t, frameMaxLen>;
  RxFrame _rx_frame;
  std::size_t _rx_frame_len { 0U };

  int fd { -1 };
  struct termios newtio;
  struct termios oldtio;

  std::thread* doReadThread { nullptr };

  MB_SERIAL_STATE _rx_frame_state { MB_SERIAL_STATE::MB_SERIAL_NOFRAME };

  /**
    * @brief checks CRC and invokes message handler
    */
  MB_SERIAL_ERROR parseFrame()
  {
    MB_SERIAL_ERROR rc = MB_SERIAL_SUCCESS;
    if (_rx_frame_len < frameMinLen || _rx_frame_len > frameMaxLen) {
      rc = MB_SERIAL_ERROR_FRAMELEN;
    } else {
      // check CRC
      uint8_t crc = mb_crc8_calc(&((_rx_frame.data())[1]), _rx_frame_len - frameMinLen);
      if (_rx_frame.at(_rx_frame_len - 2) != crc) {
        rc = MB_SERIAL_ERROR_CRC;
      }
    }
    if (_rx_msg_handler != NULL) {
      Message vec;
      for (std::size_t idx = 1U; idx < _rx_frame_len - 2U; ++idx) { // without CRC und ETX
        vec.push_back(_rx_frame.at(idx));
      }
      rc = _rx_msg_handler(vec, rc);
    }
    return rc;
  }

  /**
    * @brief UART read
    */
  MB_SERIAL_ERROR readFrames(const std::size_t len)
  {
    MB_SERIAL_ERROR rc = MB_SERIAL_SUCCESS;
    for (std::size_t idx = 0U; idx < len; ++idx) {
      uint8_t c = receiveBuffer[idx];
      // FSM
      if (_rx_frame_state == MB_SERIAL_NOFRAME) {
        // State MB_SERIAL_NOFRAME
        if (c == FRAME_STX) {
          _rx_frame.at(0) = c;
          _rx_frame_len = 1U;
          _rx_frame_state = MB_SERIAL_FRAME;
        }
      } else if (_rx_frame_state == MB_SERIAL_DLE) {
        // State MB_SERIAL_DLE
        _rx_frame.at(_rx_frame_len) = c;
        ++_rx_frame_len;
        _rx_frame_state = MB_SERIAL_FRAME;
      } else {
        // State MB_SERIAL_FRAME
        if (c == FRAME_DLE) {
          // skip byte
          _rx_frame_state = MB_SERIAL_DLE;
        } else {
          _rx_frame.at(_rx_frame_len) = c;
          ++_rx_frame_len;
          if (c == FRAME_ETX) {
            rc = parseFrame();
            _rx_frame_len = 0U;
            _rx_frame_state = MB_SERIAL_NOFRAME;
          }
        }
      } // State MB_SERIAL_FRAME
    } // while
    if (_rx_frame_len >= frameMaxLen) {
      rc = MB_SERIAL_ERROR_FRAMELEN;
      _rx_frame_len = 0U;
      _rx_frame_state = MB_SERIAL_NOFRAME;
    }
    return rc;
  }

  /**
   * @brief byte stuffing
   * @param frame
   * @param c
   */
  void writeMsgByte(Message& frame, uint8_t byt)
  {
    if (byt == FRAME_STX || byt == FRAME_ETX || byt == FRAME_DLE) {
      frame.push_back(FRAME_DLE);
    }
    frame.push_back(byt);
  }

  /**
    * @brief UART read thread function
    */
  void doRead()
  {
    while (rclcpp::ok()) {
      std::size_t len = read(fd, receiveBuffer, receiveBufferLen);
      readFrames(len);
    }
  }

};

}

#endif

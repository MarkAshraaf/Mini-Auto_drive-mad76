/**
 * Copyright (c) 2018, Frank Traenkle, www.modbas.de
 *
 * @brief CRC8 computation
 *
 */
 
#ifndef MB_CRC8_H_
#define MB_CRC8_H_

#include <stdint.h>

void mb_crc8_init(const uint8_t generator);
uint8_t mb_crc8_calc(const uint8_t* const bytes, const uint32_t len);

#endif

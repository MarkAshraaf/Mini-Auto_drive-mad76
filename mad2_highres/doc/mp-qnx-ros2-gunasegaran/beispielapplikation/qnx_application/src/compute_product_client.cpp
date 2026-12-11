#include "rclcpp/rclcpp.hpp"
#include "qnx_application/srv/compute_scalar_product.hpp"
#include "qnx_application/srv/compute_quaternion_product.hpp"
#include "time_csv_logger.hpp"

#include <memory>

using ComputeScalarProduct = qnx_application::srv::ComputeScalarProduct;
using ComputeQuaternionProduct = qnx_application::srv::ComputeQuaternionProduct;
using Vector3 = geometry_msgs::msg::Vector3;

// Substition to make it better readable
using ComputeScalarProduct = qnx_application::srv::ComputeScalarProduct;
using ComputeQuaternionProduct = qnx_application::srv::ComputeQuaternionProduct;
using Vector3 = geometry_msgs::msg::Vector3;

// #################################################################################################
// #################################################################################################
//                                SCALAR PRODUCT METHODS
// #################################################################################################
// #################################################################################################

/**
 * @brief Builds a ScalarProduct request
 */
std::shared_ptr<ComputeScalarProduct::Request> build_scalar_product_request()
{
  // Build the request
  auto request = std::make_shared<ComputeScalarProduct::Request>();
  // fill in the time at which the message was created
  // VALUES FOR VECTORS CAN BE CHANGED HERE
  //   vector 1
  request->vector_1.x = 1.0;
  request->vector_1.y = 2.0;
  request->vector_1.z = 3.0;
  //   vector 2
  request->vector_2.x = 4.0;
  request->vector_2.y = 5.0;
  request->vector_2.z = 6.0;

  return request;
}

/**
 * @brief Send a scalar product request
 * @param node the ros node
 * @param client the client to be used to send the request
 */
ComputeScalarProduct::Response::SharedPtr send_scalar_product_request(rclcpp::Node::SharedPtr &node,
                                                                      rclcpp::Client<
                                                                          ComputeScalarProduct>::SharedPtr &client,
                                                                      ComputeScalarProduct::Request::SharedPtr &request)
{

  // Send the request
  auto result = client->async_send_request(request);

  // Now spin to process all publications/subscription callbacks/services ...
  // this part will spin the node until all pub/sub/service are processed.
  // Only async_send_request needs to be processed, sono other processes will be falsely blocked
  if (rclcpp::spin_until_future_complete(node, result) == rclcpp::FutureReturnCode::SUCCESS) {
    return result.get();
  } else {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),
                 "Failed to call service compute_scalar_product");
    return nullptr;

  }
}

// #################################################################################################
// #################################################################################################
//                                HAMILTON PRODUCT METHODS
// #################################################################################################
// #################################################################################################

/**
 * @brief Builds and returns a QuaternionProduct request
 */
ComputeQuaternionProduct::Request::SharedPtr build_quaternion_product_request()
{
  // Build the request
  auto request = std::make_shared<ComputeQuaternionProduct::Request>();
  // FILL IN THE VALUE OF THE TWO QUATERNIONS HERE
  //   quaternion 1
  request->quaternion_1.x = 0.0;
  request->quaternion_1.y = 0.0;
  request->quaternion_1.z = 0.0;
  request->quaternion_1.w = 1.0;
  //   quaternion 2
  request->quaternion_2.x = 0.0;
  request->quaternion_2.y = 0.0;
  request->quaternion_2.z = 0.5;
  request->quaternion_2.w = 0.5;

  return request;

}

ComputeQuaternionProduct::Response::SharedPtr send_quaternion_product_request(rclcpp::Node::SharedPtr &node,
                                                                              rclcpp::Client<
                                                                                  ComputeQuaternionProduct>::SharedPtr &client,
                                                                              ComputeQuaternionProduct::Request::SharedPtr &request)
{

  auto result = client->async_send_request(request);

  // Now spin to process all publications/subscription callbacks/services ...
  // this part will spin the node until all pub/sub/service are processed.
  // Only async_send_request needs to be processed, sono other processes will be falsely blocked
  if (rclcpp::spin_until_future_complete(node, result) == rclcpp::FutureReturnCode::SUCCESS) {
    return result.get();
  } else {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),
                 "Failed to call service compute_hamilton_product");
    return nullptr;
  }
}

// #################################################################################################
// #################################################################################################
//                                            MAIN
// #################################################################################################
// #################################################################################################

int main(int argc, char ** argv)
{
  // Init ros2 connection
  rclcpp::init(argc, argv);

  // Creating node, first param is the name of the node on the ros2 network
  std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("compute_product_client");


  //  ==============================================================================================
  //  Create csv logger objects
  //  ==============================================================================================

  TimeCsvLogger scalar_products_csv_logger("scalar_products_times.csv");
  TimeCsvLogger quaternion_products_csv_logger("quaternion_products_times.csv");

  //  ==============================================================================================
  //  Create the service clients and wait until ready
  //  ==============================================================================================

  // ------ HAMILTON PRODUCT -----------------------------------------------------------------------

  // Creating client, the first param is the name of the SERVER on the ros2 network to connect to
  rclcpp::Client<ComputeQuaternionProduct>::SharedPtr
      quaternion_client = node->create_client<ComputeQuaternionProduct>("compute_hamilton_product");

  // The client shall wait till server is ready.
  // If the server was running before the client is created, this will return immediately
  // Otherwise this will hang on until the server is started
  quaternion_client->wait_for_service();

  // ------ SCALAR PRODUCT -------------------------------------------------------------------------

  // Creating client, the first param is the name of the SERVER on the ros2 network to connect to
  rclcpp::Client<ComputeScalarProduct>::SharedPtr
      scalar_client = node->create_client<ComputeScalarProduct>("compute_scalar_product");

  // The client shall wait till server is ready.
  // If the server was running before the client is created, this will return immediately
  // Otherwise this will hang on until the server is started
  scalar_client->wait_for_service();

  //  ==============================================================================================
  //  Send request
  //  ==============================================================================================

  {
    using namespace std::chrono;
    using namespace std::chrono_literals;

    // Creating the requests
    auto scalar_request = build_scalar_product_request();
    auto quaternion_request = build_quaternion_product_request();

    // loop
    while (rclcpp::ok()) {


    // before sending scalar request, timestamp should be updated
      scalar_request->request_sent_timestamp =
          duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count();
      auto scalar_response = send_scalar_product_request(node, scalar_client, scalar_request);
      scalar_products_csv_logger.add_measurement(scalar_request->request_sent_timestamp,
                                                 scalar_response->request_received_time,
                                                 scalar_response->response_sent_time,
                                                 duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count());

    // before sending quaternion request, timestamp should be updated
      quaternion_request->request_sent_timestamp = duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count();
      auto quaternion_response =
          send_quaternion_product_request(node, quaternion_client, quaternion_request);
      quaternion_products_csv_logger.add_measurement(quaternion_request->request_sent_timestamp,
                                                     quaternion_response->request_received_time,
                                                     quaternion_response->response_sent_time,
                                                     duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count());

      // sleep 500 ms
      std::this_thread::sleep_for(500ms);
    }

  }

  // shutdown the node
  rclcpp::shutdown();
  return 0;
}


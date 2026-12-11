#include "rclcpp/rclcpp.hpp"
#include "qnx_application/srv/compute_scalar_product.hpp"
#include "qnx_application/srv/compute_quaternion_product.hpp"
#include "geometry_msgs/msg/vector3.hpp"
#include "geometry_msgs/msg/quaternion.hpp"
#include "tf2_geometry_msgs/tf2_geometry_msgs.h"

#include <memory>

// Substition to make it better readable
using ComputeScalarProduct = qnx_application::srv::ComputeScalarProduct;
using ComputeQuaternionProduct = qnx_application::srv::ComputeQuaternionProduct;
using Vector3 = geometry_msgs::msg::Vector3;
using Quaternion = geometry_msgs::msg::Quaternion;

/**
 * @brief Compute the hamilton product of two quaternions using the tf2 Quaternion object to avoid errors
 * @param q1 First quaternion
 * @param q2 Second quaternion
 * @return hamilton product as a Quaternion
 */
Quaternion _compute_hamilton_product(const Quaternion &q1, const Quaternion &q2)
{
  // convert msg to tf, 
  // because msg doesnt support multiplication:  
  // geometry_msgs::Quaternion to tf2::Quaternion
  tf2::Quaternion q1_;
  tf2::convert(q1, q1_);

  //  -- for q2
  tf2::Quaternion q2_;
  tf2::convert(q2, q2_);

  // Compute the product using tf2::Quaternion
  tf2::Quaternion tf_result = q1_ * q2_;

  // Convert the result to geometry_msgs::Quaternion
  Quaternion result;
  tf2::convert(tf_result, result);
  
  return result;
}

/**
 * @brief Callback for the compute_hamilton_product server
 * @param request that contains the two quaternion
 * @param response the quaternion hamilton product
 */
void compute_hamilton_product(const std::shared_ptr<ComputeQuaternionProduct::Request> request,
                              std::shared_ptr<ComputeQuaternionProduct::Response> response)
{
  // save the receiving-time 
  response->request_received_time = std::chrono::system_clock::now().time_since_epoch().count();
  RCLCPP_INFO(rclcpp::get_logger("rclcpp"),
              "Received a request to compute the product of two quaternions");
  // do the calculation
  response->hamilton_product =
      _compute_hamilton_product(request->quaternion_1, request->quaternion_2);
  // save responsing-time
  response->response_sent_time = std::chrono::system_clock::now().time_since_epoch().count();
}

/**
 * @brief This is the actual implementation of the scalar product of vectors
 * @param v1 first vector to multiply
 * @param v2 second vector to multiply
 * @return v1 dot v2
 */
double _compute_scalar_product(const Vector3 &v1, const Vector3 &v2)
{
  // compute the dot product of v1.v2
  return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

/**
 * @brief This is the signature that is going to be called when the request is called
 * @param request This contains the request information (vector1 and vector2 as defined in the srv)
 * @param response This is the response that will be sent back to the client
 */
void compute_scalar_product(const std::shared_ptr<ComputeScalarProduct::Request> request,
                            std::shared_ptr<ComputeScalarProduct::Response> response)
{
  // save receiving-time
  response->request_received_time = std::chrono::system_clock::now().time_since_epoch().count();
  // Simple Log when this function gets called
  RCLCPP_INFO(rclcpp::get_logger("rclcpp"),
              "Received a request to compute the dot product of two vectors: {%f, %f, %f} * {%f, %f, %f}",
              request->vector_1.x,
              request->vector_1.y,
              request->vector_1.z,
              request->vector_2.x,
              request->vector_2.y,
              request->vector_2.z);
  // Calculation
  response->scalar_product = _compute_scalar_product(request->vector_1, request->vector_2);
  // save responsin-time
  response->response_sent_time = std::chrono::system_clock::now().time_since_epoch().count();
}

/**
 * @brief Main code for the server part of the code
 */
int main(int argc, char ** argv)
{
  // Initialize ros2 connections
  rclcpp::init(argc, argv);

  // creating ros2 node, the parameter is the node name in the ros2 network
  std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("compute_product_server");

  // Create the ros2 service for the scalar product
  //   the first parameter is the name of the service in the ros2 network
  //   the second parameter is a reference to the method to be called when the service will receive a request
  rclcpp::Service<ComputeScalarProduct>::SharedPtr scalar_service =
      node->create_service<ComputeScalarProduct>("compute_scalar_product", &compute_scalar_product);

  // Create the ros2 service for the quaternion product
  //   the first parameter is the name of the service in the ros2 network
  //   the second parameter is a reference to the method to be called when the service will receive a request
  rclcpp::Service<ComputeQuaternionProduct>::SharedPtr hamilton_service =
      node->create_service<ComputeQuaternionProduct>("compute_hamilton_product",
                                                     &compute_hamilton_product);

  // Log that the node is ready
  RCLCPP_INFO(node->get_logger(), "Ready to compute scalar & hamilton products");

  // start spinning the node
  rclcpp::spin(node);

  // once node is stopped with Ctrl-C, shutdown the node
  rclcpp::shutdown();

  return 0;
}
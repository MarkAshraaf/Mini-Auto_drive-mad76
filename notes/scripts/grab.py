import sys, rclpy, cv2
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
topic, out = sys.argv[1], sys.argv[2]
rclpy.init(); n = Node('grab'); b = CvBridge(); done = []
def cb(m):
    if done: return
    img = b.imgmsg_to_cv2(m, 'bgr8'); cv2.imwrite(out, img)
    print(out, img.shape, m.encoding); done.append(1)
n.create_subscription(Image, topic, cb, qos_profile_sensor_data)
while not done: rclpy.spin_once(n, timeout_sec=1.0)

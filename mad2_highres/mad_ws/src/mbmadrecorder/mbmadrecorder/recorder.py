import datetime
import pathlib
import threading
import queue
from collections import namedtuple
import json

import rclpy
from rclpy.node import Node

# messages
from std_msgs.msg import String
from mbmadmsgs.msg import DriveManeuver
from mbmadmsgs.msg import CarOutputsExtList

# QoS
from rclpy.qos import qos_profile_default, QoSReliabilityPolicy


"""
ros2 topic pub --once /mad/car0/greeting std_msgs/msg/String "{data: \"Hello\"}"
"""

Record = namedtuple('Record', ['t', 'message', 'data'])


def writer(q: queue.Queue, fn: pathlib.Path):
    print("Writer is up and running!")
    with fn.open(mode="w") as f:
        while True:
            m = q.get()

            # leave the wile loop and close the file if empty
            if m is None:
                break
            f.write(json.dumps({'t': m.t.isoformat(),
                                'message': m.message,
                                'data': m.data}) + '\n')
            f.flush()


def array_to_list(arr: list) -> list:
    return [float(a) for a in arr]

class Recorder(Node):

    def __init__(self, fn: str):
        super().__init__('recorder', namespace="/mad/car0")

        qos_profile = qos_profile_default
        qos_profile.reliability = QoSReliabilityPolicy.BEST_EFFORT

        self._filepath = pathlib.Path(fn)

        self.get_logger().info("Record file: %s" % self._filepath.absolute())
        
        self.data_queue = queue.Queue()
 
        threading.Thread(target=writer, daemon=True, args=(self.data_queue, self._filepath)).start()


        # caroutputsext
        self.sub_caroutputs = self.create_subscription(
            CarOutputsExtList,
            '/mad/locate/caroutputsext',
            self.caroutputs_callback,
            qos_profile)
        self.sub_caroutputs  # prevent unused variable warning

        # maneuver
        self.sub_drivemaneuver = self.create_subscription(
            DriveManeuver,
            'maneuver',
            self.maneuver_callback,
            qos_profile)
        self.sub_drivemaneuver  # prevent unused variable warning

        # greeting
        self.sub_drivemaneuver = self.create_subscription(
            String,
            'greeting',
            self.greeting_callback,
            10)
        self.sub_drivemaneuver  # prevent unused variable warning

        self.get_logger().info("Hey! Recorder node is up and running!")

    def caroutputs_callback(self, msg):
        caroutputs = msg.list[0]
        position = caroutputs.s
        s1, s2 = float(position[0]), float(position[1])
        v = float(caroutputs.v)
        psi = float(caroutputs.psi)
        self.data_queue.put(Record(datetime.datetime.now(), 'caroutputsext', {"s1": s1,
                                                                              "s2": s2,
                                                                              "v": v,
                                                                              "psi": psi}))

    def maneuver_callback(self, msg: DriveManeuver):
        self.data_queue.put(Record(datetime.datetime.now(), 'maneuver', {"s1": array_to_list(msg.s1),
                                                                         "s2": array_to_list(msg.s2)}))

    def greeting_callback(self, msg: String):
        self.data_queue.put(Record(datetime.datetime.now(), 'hello', {'greeting': msg.data}))

    def __del__(self):
        # wait till queue is written away
        self.data_queue.put(None)
        self.data_queue.join()


def main(args=None):
    rclpy.init(args=args)

    fn = datetime.datetime.now().strftime("%Y-%m-%d_%H-%M-%S.jsonl")

    recorder_node = Recorder(fn)

    rclpy.spin(recorder_node)

    # Destroy the node explicitly
    # (optional - otherwise it will be done automatically
    # when the garbage collector destroys the node object)
    recorder_node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()

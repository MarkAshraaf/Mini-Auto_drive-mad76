
#!/usr/bin/env python3

# Die Erstellung und das Debuggen dieses Python-Skripts erfolgte unter Zuhilfenahme des Microsoft Copilot.
# An dieser Stelle sei auf die Masterarbeit von Roman Ulrich verwiesen, in der die Dokumentation umfassend behandelt wird
# modbas/mad2/doc/ma-ulrich-yolo-lokalisierung


##  Import von ROS2-Bibliotheken sowie die beiden MAD-ROS2-Nachrichten
import rclpy
from mbmadmsgs.msg import CarOutputsExt, CarOutputsExtList
from std_msgs.msg import String
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
from rclpy.node import Node

## Import von OpenCV, Numpy
import cv2
from datetime import datetime
import numpy as np


# -------------------------------------------



class MAD_Subscriber(Node):

    def __init__(self):
        super().__init__('MAD_Subscriber')
        self.export_path = "/home/labor/src/05_development/00_data/22022024_ROS2_Records_imgSize_1024_neue_Ausrichtung/runs_blue_only_4_wout_infra/"

        self.subscriber_CarOutExt = self.create_subscription(       
                                                               CarOutputsExtList,
                                                               '/mad/locate/caroutputsext',
                                                                self.callback_CarOutputsExtList,
                                                                10
                                                            )
        
        # Erstellung eines ROS2-Bildtopics
        self.subscriber_Img = self.create_subscription      (
                                                                Image,
                                                                '/mad/rpicam/image',  
                                                                self.image_callback,
                                                                10  
                                                            )

        
        self.subscriber_Img  # Vermeiden Sie, dass die Variable vom Garbage Collector aufgeräumt wird
        self.subscriber_CarOutExt
        self.bridge = CvBridge()
        self.count = 0


    def callback_CarOutputsExtList(self,msg):
        """
        
        """
        sizeFahrbahn = [2.7, 1.8]
        synTime = msg.cpseq.cpseq[6].time
        listCars = []

        # Auslesen der Signal carid, s_array, psi und v
        for x in range(0,len(msg.list)):
            tempCar = msg.list[x]
            listCars.append((tempCar.carid , tempCar.psi, tempCar.v, tempCar.s[0]/sizeFahrbahn[0],tempCar.s[1]/sizeFahrbahn[1]))

        # Aufbereiten für String-Format
        try:
            strOut = str(listCars[0]).replace("(","").replace(")","")+"\n"+str(listCars[1]).replace("(","").replace(")","")
        except:
            try:
                strOut = str(listCars[0]).replace("(","").replace(")","")
            except:
                strOut = ""
        
        # Bei fehlenden Nachkommastellen in den Nanosekunden ist eine Anpassung des Dateinamens erforderlich.
        if len(str(synTime.nanosec)) == 6:
            pathOUT = str(self.export_path)+"/out/labels/"+str(synTime.sec)+"_000"+str(synTime.nanosec)+".txt"
        elif len(str(synTime.nanosec)) == 7:
            pathOUT = str(self.export_path)+"/out/labels/"+str(synTime.sec)+"_00"+str(synTime.nanosec)+".txt"
        elif len(str(synTime.nanosec)) == 8:
            pathOUT = str(self.export_path)+"/out/labels/"+str(synTime.sec)+"_0"+str(synTime.nanosec)+".txt"
        else:
            pathOUT = str(self.export_path)+"/out/labels/"+str(synTime.sec)+"_"+str(synTime.nanosec)+".txt"
        
        # Textdatei wird erzeugt
        write_data_to_file(strOut,pathOUT)




    def image_callback(self, msg):
        
        # Auslesen der Nachrichten Zeit und Bild
        header = msg.header.stamp
        cv_image = self.bridge.imgmsg_to_cv2(msg, desired_encoding="bgr8")
        height, width , _ = cv_image.shape

        # Sollte der Bedarf bestehen, kann das verzeichnete Bild dargestellt werden. 

        #cv2.imshow("ROS2 Image_with_LENCE", cv2.resize(cv_image ,(int(width*0.9),int(height*0.9))))

        # Entfernung der Verzeichnung im Bild
        cv_image = remove_lens_distortion(cv_image)

        # MAD-Systems-Koordinaten des Ursprungs können durch das Setzen der Werte in origin ermittelt werden
        #    origin = (15, height-72)

        # Länge der Achsen festlegen 
        #   axis_length = min(width, height) // 1

        # Linien für die x- und y-Achsen zeichnen
        #    cv2.line(cv_image, origin, (origin[0] + axis_length, origin[1]), (0, 0, 255), 2)  # x-Achse in Rot
        #    cv2.line(cv_image, origin, (origin[0], origin[1] - axis_length), (0, 255, 0), 2)  # y-Achse in Grün
    

        cv2.imshow("ROS2 Image", cv2.resize(cv_image ,(int(width*0.9),int(height*0.9))))
        self.count +=1

        # Bei fehlenden Nachkommastellen in den Nanosekunden ist eine Anpassung des Dateinamens erforderlich.
        if len(str(header.nanosec)) == 6:
            pathOUT = str(self.export_path)+"/out/images/"+str(header.sec)+"_000"+str(header.nanosec)+".jpg"
        elif len(str(header.nanosec)) == 7:
            pathOUT = str(self.export_path)+"/out/images/"+str(header.sec)+"_00"+str(header.nanosec)+".jpg"
        elif len(str(header.nanosec)) == 8:
            pathOUT = str(self.export_path)+"/out/images/"+str(header.sec)+"_0"+str(header.nanosec)+".jpg"
        else:
            pathOUT = str(self.export_path)+"/out/images/"+str(header.sec)+"_"+str(header.nanosec)+".jpg"

        cv2.imwrite(pathOUT,cv_image)

        cv2.waitKey(1)


def remove_lens_distortion(img):

    # Erhalte die Bildgröße
    height, width = img.shape[:2]

    # Kameramatrix und Verzerrungskoeffizienten bestimmt mit Github-Bibliothek von Pankaj Mali
    # siehe Masterarbeit von Roman Ulrich
    # modbas/mad2/doc/ma-ulrich-yolo-lokalisierung

    camera_matrix = np.array([[1.02820699e+03, 0.00000000e+00, 5.03808965e+02],
                              [0.00000000e+00, 1.02654662e+03, 3.89171456e+02],
                              [0.00000000e+00, 0.00000000e+00, 1.00000000e+00]], dtype=np.float32)
    
    distortion_coeffs = np.array([-3.57499925e-01,  8.75765213e-01, -1.28613884e-03, -1.28784198e-03, -1.89462302e+00])

    # Entferne Verzerrungen
    undistorted_img = cv2.undistort(img, camera_matrix, distortion_coeffs)

    # Sofern eine Drehung vorhanden ist, kann diese entsprechend angepasst werden. 
    # Drehpunkt und Winkel definieren
    
    #    center = (width // 2, height // 2)
    #    angle = 0  # Grad im Uhrzeigersinn

    # Rotationsmatrix erstellen
    #    rotation_matrix = cv2.getRotationMatrix2D(center, angle, 1.0)

    # Rotiren
    #    undistorted_img = cv2.warpAffine(undistorted_img,rotation_matrix,(width,height))

    return undistorted_img


def list_topics():

    #  Funktion listet alle aktiven Topics
    rclpy.init()
    node = rclpy.create_node('list_topics_node')

    topic_names = node.get_topic_names_and_types()

    print("List of ROS 2 topics:")
    for name, topic_type in topic_names:
        print("\t",name," -- ",topic_type)

    node.destroy_node()
    rclpy.shutdown()


def write_data_to_file(data, file_path):
    """
    Schreibt die übergebenen Daten in eine Textdatei.

    :param data: Die Daten, die in die Datei geschrieben werden sollen.
    :param file_path: Der Pfad und Name der Zieltxt-Datei.
    """
    with open(file_path, "w") as file:
        file.write(data)



def main():

    list_topics()
    rclpy.init()
    node = MAD_Subscriber()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass

    node.destroy_node()
    rclpy.shutdown()

if __name__ == "__main__":
    main()
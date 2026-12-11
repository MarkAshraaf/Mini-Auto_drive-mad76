#!/usr/bin/env python3

# Im Rahmen der nachfolgenden Ausführung eines Python-Scripts wurde Microsoft Copilot 
# verwendet, um die Überprüfung der Funktionalitäten zu beschleunigen.   


#author: Roman Ulrich
#Version: 1
#Date of Version: 10.06.24

#%% Importieren von Bibliotheken 

# ROS2-Bibliotheken (Robot Operating System 2) und benutzerdefinierten MAD2-Nachrichten
import rclpy
from mbmadmsgs.msg import CarOutputsExt, CarOutputsExtList
from std_msgs.msg import String
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
from rclpy.node import Node

# Detektor- und Tracker-Bibliothek
from ultralytics import YOLO

from trackers.sort.sort import *
from trackers.DeepSort.tracker import Track
from trackers.boxmot import BYTETracker, OCSORT,DeepOCSORT
from trackers.DeepSort.tracker import Tracker
from strongsort import StrongSORT


# Standardbibliotheken zwecks Visualisierung...
from pathlib import Path
import cv2
from datetime import datetime
import numpy as np
from torch import from_numpy
import pandas as pd

#%% Funktionen / Klassen

class MAD_Yolo_Framework_Subscriber(Node):

    def DetectorSelector(self, name_detector = "", name_trackor=""):

        # Initialisierung des YOLO-Modells mit gespeicherten Gewichten und Tracker
        
        name_detector = name_detector.upper()
        name_trackor = name_trackor.upper()

        if name_detector == "CUSTOM":
            
            self.model = YOLO("02_train/yolov8_Custom_obb/weights/best.engine",
                              task="obb")
            if name_trackor == "BYTETRACKER":
                self.conf = 0.76
            else:
                self.conf = 0.8

        elif name_detector == "M":
            self.model = YOLO("02_train/yolov8m_obb/weights/best.engine",
                              task="obb")
            if name_trackor == "BYTETRACKER":
                self.conf = 0.8
            else:
                self.conf = 0.85

        elif name_detector == "N":
            self.model = YOLO("02_train/yolov8n_obb/weights/best.pt",
                              task="obb")
            self.conf = 0.86

        elif name_detector == "S":
            self.model = YOLO("02_train/yolov8s_obb/weights/best.pt",
                              task="obb")
            self.conf = 0.84

        self.model("/home/labor/src/05_development/mad2_obb_oneClass/valid/images/1708529839_081313934.jpg",
                   imgsz=(768,1024),
                   stream=True)
        
        return True
     
    def TrackerSelector(self, name = ""):
        # Funktion bündelt verschiedene Tracker und initialisiert diese 
        # übergebene Parameter „name” dient der Auswahl des jeweiligen Trackers
        
        name = name.upper()

        if name == "SORT":
            self.tracker = Sort(max_age=20, min_hits=1, iou_threshold=0.2)
            return True

        elif name == "STRONGSORT":
            # model_weight trained extra for mad classe ho to see LINK
            self.tracker = StrongSORT( model_weights=Path('resnet50_own.pt'),
                                       device="cuda",
                                       fp16=True,
                                       nn_budget=35,
                                       max_age=70,
                                       max_dist=0.2,
                                       max_iou_distance=0.66,
                                       n_init=4, mc_lambda=0.995, ema_alpha=0.9)
            return True

        elif name == "OCSORT":

            self.tracker = OCSORT(  asso_func = "iou",
                                    asso_threshold=0.56,
                                    det_thresh= 0.8, 
                                    min_hits= 3)
            return True

        elif name == "BYTETRACKER":

            self.tracker = BYTETracker( frame_rate= 70,
                                        track_buffer= 4,#70,#26,
                                        track_thresh=0.89,
                                        match_thresh=0.56,
                                        per_class=False)
            return True
        
        elif name == "DEEPSORT":

            self.tracker = Tracker()
            return True

        else:
            print( "übergebener Tracker nicht Bestandteil der Funktion" )
            return False

    def TrackerUpdate (self,img,detections, tracker_name= "" ):
            # TrackerUpdate-Funktion ermöglicht die Bündelung der unterschiedlichen Aufrufe der Update-Funktion, 
            # sodass verschiedene Tracker eine gemeinsame Funktion nutzen 
            tracker_name = tracker_name.upper()

            if tracker_name == "SORT":
                tracks = self.tracker.update(detections)

            elif tracker_name == "STRONGSORT":
                tracks = self.tracker.update(from_numpy(detections), img)

            elif tracker_name == "OCSORT" or tracker_name == "BYTETRACKER":
                tracks = self.tracker.update(detections, img)

            else:
                tracks = []
            
            return tracks

    def __init__(self):

        super().__init__('MAD_Yolo_Framework_Subscriber')
        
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

        # Vermeiden Sie, dass die Variable vom Garbage-Collector aufgeräumt wird
        self.subscriber_Img 
        self.subscriber_CarOutExt
        self.bridge = CvBridge()

        # Auswahl Yolo-Architetur und Tracker
        self.TrackerName = "BYTETRACKER"
        self.DetectorName = "Custom"

        if self.DetectorSelector(self.DetectorName,self.TrackerName):
            print("\n --- \t Detector loaded \t" + str(self.DetectorName)) 

        if self.TrackerSelector(name=self.TrackerName):
            print("\n --- \t Tracker loaded \t" + str(self.TrackerName))                      


        # benoetigte Parameter
        self.Visualisation = "On"
        self.sizeFahrbahn   = [2.7, 1.8] 
        self.colors = { "GREEN" : (0,255,0), "PINK" : (255,105,180),  "WHITE" : (255,255,255), "YELLOW":(255,255,0), "RED":(0,0,255) } # Definition von Farben in RGB dient der Visualisierung
        self.positions      = [[],[]]
        self.positionsViz =  [[],[]]   # Liste wird verwendet zweck 
        self.tempOld = np.empty((0,6))

        self.FPS_array = [] # Array zur Ergebnissausgabe in csv

        self.error_rate = 0
        self.all_dets = 0
        self.listCars = []  # Array zur Ablage der Infrarotkamera - Lokalisierung 

        
        print(self.get_clock().now().nanoseconds)
        print(self.get_clock().now().seconds_nanoseconds())

        print("\n --- \t Initialization successful \t ---")


    def remove_lens_distortion(self, img):

        # Erhalte die Bildgröße
        height, width = img.shape[:2]

        # Kameramatrix und Verzerrungskoeffizient bestimmt mit Github-Bibliothek von Pankaj Mali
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

        # Rotieren
        #    undistorted_img = cv2.warpAffine(undistorted_img,rotation_matrix,(width,height))

        return undistorted_img
    

    def callback_CarOutputsExtList(self,msg):

        #   Auslesen des CarOutputsExtList-Topics mit dem Ziel des Vergleichs mit dem entwickelten yolo-mad-framework


        synTime = msg.cpseq.cpseq[6].time

        for x in range(0,len(msg.list)):
            tempCar = msg.list[x]
            self.listCars.append(
                                    ( tempCar.carid,
                                        tempCar.psi,
                                        tempCar.v,
                                        tempCar.s[0]/self.sizeFahrbahn[0],
                                        tempCar.s[1]/self.sizeFahrbahn[1] )
                                )
        
        

    def image_callback(self, msg):

        def merge_detection_tracker_results(trackers,detectorResults):
            # Funktion dient der Bündelung der Information zwischen Detection und Tracker 
            # siehe Masterarbeit 

            ListOffReturn = []
            
            for tPoins in trackers:
                cOld = 9999
                tx, ty, tx2, ty2 = tPoins.xyxy
                for dPoins in detectorResults:
                    dx, dy, dw, dh ,dAngle= dPoins.xywhr[0].cpu()
                    dx, dy, dw, dh ,dAngle=float(dx), float(dy), float(dw), float(dh) ,float(dAngle)
                    dConf = dPoins.conf.cpu()
                    dClass = dPoins.cls.cpu()
                    cMin = np.sqrt((tx-dx)**2 + (ty-dy)**2)
                    if cMin <= cOld:
                        cOld = cMin
                        exportList = [tx, ty, tx2, ty2, dAngle, float(dConf), float(dClass), cOld]
                ListOffReturn.append(exportList)
            return ListOffReturn
        

        # Bestimmung der aktuellen Zeit zum Zweck der Laufzeitmessung
        start = self.get_clock().now().nanoseconds

        msg_sec, msg_nanosec = msg.header.stamp.sec, msg.header.stamp.nanosec

        detections = np.empty((0,6))
        
        # ROS2 Bildsignal to OpenCV
        cv_image = self.bridge.imgmsg_to_cv2(msg, desired_encoding="bgr8")
        cv_image = self.remove_lens_distortion(cv_image)

        height, width , _ = cv_image.shape

        # Ausführung der YOLOv8_OBB Vorhersage (Bestimmung der Objekte im aktuellen Frame)
        results = self.model(   cv_image, 
                                imgsz=(768,1024) , 
                                stream_buffer=False,
                                int8=True,
                                half=True,
                                conf=self.conf)[0].obb


        # 
        for data, xyxy in zip(results.data, results.xyxyxyxy):
            angel_rad = float(data[4])
            conf = data[5].cpu()
            cls = int(data[6])

            xcenter, ycanter, w, h = int(data[0]), int(data[1]), int(data[2]), int(data[3])
            
            xhinterachse, yhinterachse = int(xcenter-w*0.3*np.cos(angel_rad-3.14)),\
                                         int(ycanter-h*0.3*np.sin(angel_rad-3.14))
            if cls == 0:
                x_car0 = xcenter
                y_car0 = ycanter


            # Aufbereitung der Detektor-Ergebnisse für den nachfolgenden Tracking-Algorithmus
            detections = (np.vstack((detections,
                                                np.array(
                                                            [
                                                                int(min([x[0] for x in xyxy.tolist()])),
                                                                int(min([x[1] for x in xyxy.tolist()])),
                                                                int(max([x[0] for x in xyxy.tolist()])),
                                                                int(max([x[1] for x in xyxy.tolist()])) 
                                                            ]+ [conf]+ [cls] 
                                                        )
                                    ))
                          )
            if self.Visualisation == "On":
                # Visualisierung der Objekt Detektion Boundig-Box
                currentArray = np.array([item for sublist in xyxy.tolist() for item in sublist]+[conf]+[cls])

                car0_spd, car1_spd, car0_id, car1_id = 0, 0, 0 , 0

                cv2.polylines (  cv_image, 
                                [
                                    np.array((  (int(currentArray[0]), int(currentArray[1])),
                                                (int(currentArray[6]), int(currentArray[7])), 
                                                (int(currentArray[4]), int(currentArray[5])),
                                                (int(currentArray[2]), int(currentArray[3]))
                                                ))
                                ],
                                isClosed=True,
                                color=self.colors["WHITE"],
                                thickness=2
                              )
                
                cv2.putText (  cv_image,
                            "YOLO_v8_OBB",
                            (int(min([x[0] for x in xyxy.tolist()])) - 5, int(max([x[1] for x in xyxy.tolist()])) + 27),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.5, 
                            self.colors["WHITE"], 
                            2
                            )
                
                cv2.putText (  cv_image,
                            str(cls)+" -- "+str(round(np.pi-angel_rad,4)),
                            (int(min([x[0] for x in xyxy.tolist()])) - 5, int(max([x[1] for x in xyxy.tolist()])) + 48),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.75,
                            self.colors["WHITE"],
                            2
                            )
                
                try:
                    car0 , car1 = self.listCars[-2:]
                    if car0[0] == 0:
                        car0_spd = car0[1]
                        car0_id = car0[0]
                    elif car1[0] == 0:
                        car0_spd = car1[1]
                        car0_id = car1[0]

                    if car1[0] == 1:
                        car1_spd = car1[1]
                        car1_id = car1[0]
                    elif car0[0] == 1:
                        car1_spd = car0[1]
                        car1_id = car0[0]
                except:
                    car0_spd, car1_spd, car0_id, car1_id = 0, 0, 0 , 0


                if cls == 0:
                    cv2.putText (  cv_image,
                            str(car0_id)+" -- "+str(round(car0_spd,4)),
                            (int(min([x[0] for x in xyxy.tolist()])) - 5, int(max([x[1] for x in xyxy.tolist()])) + 98),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.75,
                            self.colors["RED"],
                            2
                            )
                elif cls == 1:
                    cv2.putText (  cv_image,
                            str(car1_id)+" -- "+str(round(car1_spd,4)),
                            (int(min([x[0] for x in xyxy.tolist()])) - 5, int(max([x[1] for x in xyxy.tolist()])) + 98),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.75,
                            self.colors["RED"],
                            2
                            )
                cv2.putText (  cv_image,
                            "Ground Truth",
                            (int(min([x[0] for x in xyxy.tolist()])) - 5, int(max([x[1] for x in xyxy.tolist()])) + 75),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.5,
                            self.colors["RED"],
                            2
                            )

        # Ausführung des Tracking-Algorithmus       
        tracks = self.TrackerUpdate(
                                    img=cv_image,
                                    detections=detections,
                                    tracker_name=self.TrackerName
                                    )
        
        # Auslesung der aktiven Trajektorien
        if self.TrackerName == "SORT":
            activTraks = self.tracker.trackers
        else:
            activTraks = self.tracker.active_tracks

        # Zählen der Falsch Detektion zur Bestimmung der Error_Rate
        print(" ************************* ",str(len(tracks)))
        if len(tracks) != 2:
            self.error_rate = self.error_rate + 1
        self.all_dets = self.all_dets +1

        # Zusammenfassung der Tracking- und Detektion-Ergebnisse
        mergedList = merge_detection_tracker_results(activTraks,results)

        # Fallunterscheidung zwecks Handhabung der Randdiskontinuität
        for i in range(0,len(mergedList)):
            idClass = int(mergedList[i][-2])
            tempAngle , returnAngle = float(mergedList[i][4]), float(mergedList[i][4])

            ltrb = mergedList[i][0:4]
            xmin, ymin, xmax, ymax = int(ltrb[0]), int(ltrb[1]), int(ltrb[2]), int(ltrb[3])
            deltaTime = - 2

            if len(self.positions[0]) > abs(deltaTime) and len(self.positions[1]) > abs(deltaTime):
                # bewegung von links nach rechs
                center_current_x, center_history_x = ((ltrb[2]+ltrb[0]) / 2) ,(self.positions[idClass][deltaTime][0]+self.positions[idClass][deltaTime][2])/2
                center_current_y, center_history_y =((ltrb[3]+ltrb[1]) / 2), ((self.positions[idClass][deltaTime][1]+self.positions[idClass][deltaTime][3])/2)

                
                FromRtoL = (center_current_x - center_history_x)
                FromUtoD = ( center_current_y -  center_history_y)

                cMin = np.sqrt(FromRtoL**2 + FromUtoD**2)

                center_current_x_spd, center_history_x_spd = ((ltrb[2]+ltrb[0]) / 2) ,(self.positions[idClass][-1][0]+self.positions[idClass][-1][2])/2
                center_current_y_spd, center_history_y_spd =((ltrb[3]+ltrb[1]) / 2), ((self.positions[idClass][-1][1]+self.positions[idClass][-1][3])/2)
                FromRtoL_spd = ((center_current_x_spd - center_history_x_spd) / ( width - 56 - 40 ))*2.7
                FromUtoD_spd = (( center_current_y_spd -  center_history_y_spd) / ( height - 78 ))*1.8

                cMin_spd = np.sqrt(FromRtoL_spd**2 + FromUtoD_spd**2)
                if cMin <= 2:                                                       # // Case Not driving
                    if center_current_y > (height*0.7):
                        if tempAngle > 2.9:
                            returnAngle = 0
                    elif center_current_y < (height*0.3):
                        returnAngle = np.pi
                else:            

                    if FromRtoL > -0.55 and FromRtoL < 0.55:                        # // Case Up or Down driving
                        if FromUtoD > -0.55 and FromUtoD < 0.55:
                            returnAngle = tempAngle
                        elif FromUtoD <= -0.55:
                            print("Case0_0_Sub_2")
                            returnAngle = np.pi - tempAngle
                        elif FromUtoD > 0.55:
                            print("Case0_0_Sub_3")
                            returnAngle = -tempAngle
                                                     
                    if FromRtoL > 0.55:                                             # // Case Right to Left driving 
                        print("Case1_0")
                        if tempAngle > 3:
                            print("Case1_0_Sub_1")
                            returnAngle = abs(tempAngle - np.pi)
                        elif tempAngle < 2.9:
                            if FromUtoD > 0.55:
                                print("Case1_0_Sub_2")
                                returnAngle = -(tempAngle)
                            elif FromUtoD < 0:
                                print("Case1_0_Sub_3")
                                returnAngle = np.pi - (tempAngle)
                            else:
                                returnAngle = (tempAngle)
                        else:
                            print("Case1_0_Sub_3")
                            returnAngle = np.pi - tempAngle

                    elif FromRtoL < -0.55:                                          # // Case Left to Right driving
                        print("Case2_0")
                        if FromUtoD < -0.55:
                            returnAngle = abs(np.pi - tempAngle)
                        else:
                            if tempAngle < 0.2:
                                returnAngle = -abs(np.pi - tempAngle)
                            elif tempAngle > 3:
                                returnAngle = -abs(tempAngle)
                            else:
                                if (int((ltrb[2]+ltrb[0]) / 2) - (int(self.positions[idClass][0][0]+self.positions[idClass][0][2])/2)) < -0.51:
                                    returnAngle = -abs(tempAngle)

                # Print Fallüberwachung
                print(idClass,"--------->",FromRtoL,FromUtoD, returnAngle)
                
                # Zuordnung des angepassten Gierwinkel 
                mergedList[i][4] = float(returnAngle)
                mergedList[i][7] = cMin_spd

                # Aufbereitung des Speichervektors mit historischen Positionen 
                self.positions[idClass].append([xmin, ymin, xmax, ymax ,idClass,tempAngle])
                self.positions[idClass] = self.positions[idClass][-20:]
            else:
                self.positions[idClass].append([xmin, ymin, xmax, ymax ,idClass,tempAngle])
                

        if self.Visualisation == "On":
            for track in mergedList:

                track_id = track[6]
                track_angle = track[4]
                ltrb = track[0:4]

                xmin, ymin, xmax, ymax = int(ltrb[0]), int(ltrb[1]), int(ltrb[2]), int(ltrb[3])

                # draw the bounding box and the track id
                if self.Visualisation == "On":
                    cv2.rectangle(  cv_image,
                                    (xmin, ymin),
                                    (xmax, ymax), 
                                    self.colors["GREEN"],
                                    2
                                )
                    
                    cv2.putText(    cv_image, 
                                    f"id: {track_id:.1f} "+ f"psi: {track_angle:.2f}" ,(xmin + 5, ymin - 30 ),
                                    cv2.FONT_HERSHEY_SIMPLEX,
                                    0.75, 
                                    self.colors["GREEN"],
                                    2
                                )

        
            for x in range(0,len(mergedList)):
                back_width = 20
                
                idClass = int(mergedList[x][-2])
                
                try:
                    bbox = mergedList[idClass][0:]  # Get the bounding box coordinates
                    half_lenght = (bbox[2]-bbox[0]) / 2
                    print(((bbox[1]+bbox[3])/2))
                    #if 
                    self.positionsViz[idClass].append(  [
                                                            (bbox[0]+bbox[2])/2, 
                                                            (bbox[1]+bbox[3])/2,
                                                            bbox[4]
                                                         ]
                                                         )
                    self.positionsViz[idClass] = self.positionsViz[idClass][-20:]
                except:
                    pass
                
                
                for i in range(1, len(self.positionsViz[idClass])):
                    cv2.line(cv_image,
                             (int(self.positionsViz[idClass][i-1][0]),
                             int(self.positionsViz[idClass][i-1][1])),
                             (int(self.positionsViz[idClass][i][0]),
                             int(self.positionsViz[idClass][i][1])),
                             self.colors["PINK"], 2)
        

        end = self.get_clock().now().nanoseconds
        

        # show the time it took to process 1 frame
        print(" --->-->- ",(end - start), "    -------     ", (end - start)/1e6)
        print(f"Time to process 1 frame: {(end - start)/1e6:.0f} milliseconds")

        # calculate the frame per second and draw it on the frame
        fps = f"FPS: {1 / (end - start)/1e9:.2f}"

        # Aufbereitung der erzeugten Information zwecks Export der Ergebnise in eine CSV
        try:
            car0_grd , car1_grd = self.listCars[-2:]
            if car0_grd[0] == 0:
                car0_angle_grd = car0_grd[1]
                car0_id_grd = car0_grd[0]
                car0_v_grd = car0_grd[2]
            elif car1_grd[0] == 0:
                car0_angle_grd  = car1_grd[1]
                car0_id_grd  = car1_grd[0]
                car0_v_grd = car1_grd[2]

            if car1_grd[0] == 1:
                car1_angle_grd = car1_grd[1]
                car1_id_grd  = car1_grd[0]
                car1_v_grd = car1_grd[2]
            elif car0_grd[0] == 1:
                car1_angle_grd = car0_grd[1]
                car1_id_grd  = car0_grd[0]
                car1_v_grd = car0_grd[2]
        except:
            car0_angle_grd, car1_angle_grd, car0_id_grd, car1_id_grd,car0_v_grd, car1_v_grd= 99, 99, 99 , 99, 99, 99

        if mergedList != []:
            try:
                if mergedList[0][6] == 0:
                    car0_id_yolo = mergedList[0][6]
                    car0_angle_yolo = mergedList[0][4]
                    car0_cMin = mergedList[0][7]
                elif mergedList[1][6] == 0:
                    car0_id_yolo = mergedList[1][6]
                    car0_angle_yolo = mergedList[1][4]
                    car0_cMin = mergedList[1][7]
            except:
                car0_id_yolo, car0_angle_yolo, car0_cMin = 99, 99, 99

            try:
                if mergedList[0][6] == 1:
                    car1_id_yolo = mergedList[0][6]
                    car1_angle_yolo = mergedList[0][4]
                    car1_cMin = mergedList[0][7]
                elif mergedList[1][6] == 1:
                    car1_id_yolo = mergedList[1][6]
                    car1_angle_yolo = mergedList[1][4]
                    car1_cMin = mergedList[1][7]
            except:
                car1_id_yolo, car1_angle_yolo, car1_cMin = 99, 99, 99
        else:
            car1_id_yolo, car1_angle_yolo, car1_cMin = 99, 99, 99
            car0_id_yolo, car0_angle_yolo, car0_cMin = 99, 99, 99
        
        try:
            self.FPS_array.append([ msg_sec, msg_nanosec,((msg_sec*10**9)+msg_nanosec),
                                    self.all_dets, 
                                    self.error_rate,
                                    (end - start)/1e6,
                                    "groundTruth ->",
                                    car0_id_grd,
                                    round(float(car0_angle_grd),2),
                                    car0_v_grd,
                                    car1_id_grd,
                                    round(float(car1_angle_grd),2),
                                    car1_v_grd,
                                    "yolo_rls ->",
                                    car0_id_yolo,
                                    car0_angle_yolo,
                                    car1_id_yolo,
                                    car1_angle_yolo,
                                    x_car0,
                                    y_car0,
                                    car0_cMin,
                                    car1_cMin])
            
            print(self.FPS_array[-1])
        except:
            print(1111111)

        if self.Visualisation == "On":
            # Visualisierung des aktuellen Frames
            cv2.imshow("ROS2 Image", cv2.resize(cv_image ,(int(width*0.8),int(height*0.8))))
            cv2.waitKey(1)



def list_topics(): 
    rclpy.init()

    node = rclpy.create_node('list_topics_node')

    topic_names = node.get_topic_names_and_types()

    print("List of ROS 2 topics:")
    for name, topic_type in topic_names:
        print("\t",name," -- ",topic_type)

    node.destroy_node()
    rclpy.shutdown()



def main():

    # Ausgabe der aktiven ROS2-Topics.
    list_topics()

    rclpy.init()
    node = MAD_Yolo_Framework_Subscriber()
    

    try:
         rclpy.spin(node)
    except KeyboardInterrupt:
        node.video.release()
        
        # Ergebnisse werden in eine CSV-Datei für den Bericht abgespeichert
        df = pd.DataFrame(node.FPS_array)
        df.to_csv("runs/obb/train54/01_ohneViz/speed_w_car_spd_engine_BIG_stream_without_wiz_ros_bag_10_11.csv")
        pass

    node.destroy_node()
    rclpy.shutdown()

   

if __name__ == "__main__":
    main()

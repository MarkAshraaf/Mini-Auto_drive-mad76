#!/usr/bin/env python3

# Im Rahmen der nachfolgenden Ausführung eines Python-Scripts wurde Microsoft Copilot 
# verwendet, um die Überprüfung der Funktionalitäten zu beschleunigen.   


#author: Roman Ulrich
#Version: 1
#Date of Version: 10.06.24

#%% Importieren von Bibliotheken 
import cv2
from os import path, walk, makedirs, getcwd
import json
import numpy as np
import math

#%%% privat function
from function import finder,Brightened, GaussianBlur,Adjusted, salt_and_pepper ,AugmentationPlot


def create_oriented_bounding_box_corners(center_point, angle_rad, width,length):
    # Punkt in der Form (x, y)
    x, y = center_point

    # Berechne den Winkel in Radiant umwandeln
    

    # Berechne die Eckpunkte der Bounding Box
    back_width ,front_width = width * 0.2 , width * 0.95
    half_length = length / 2

    # Berechne die Koordinaten aller vier Ecken
    x1 = int(x - back_width * np.cos(angle_rad) - half_length * np.sin(angle_rad))
    y1 = int(y - back_width * np.sin(angle_rad) + half_length * np.cos(angle_rad))

    x2 = int(x + front_width * np.cos(angle_rad) - half_length * np.sin(angle_rad))
    y2 = int(y + front_width * np.sin(angle_rad) + half_length * np.cos(angle_rad))

    x3 = int(x + front_width * np.cos(angle_rad) + half_length * np.sin(angle_rad))
    y3 = int(y + front_width * np.sin(angle_rad) - half_length * np.cos(angle_rad))

    x4 = int(x - back_width * np.cos(angle_rad) + half_length * np.sin(angle_rad))
    y4 = int(y - back_width * np.sin(angle_rad) - half_length * np.cos(angle_rad))

    return ((x1, y1), (x2, y2), (x3, y3), (x4, y4))


def KoordinatenTranformation(image_trans, Punkt, modus="PlotGrenzen" ):

    def linear_decrease(x, q):

        if q == 0 :
            # Definiere die zwei Punkte (x1, y1) und (x2, y2)
            x1, y1 = 64, 1
            x2, y2 = 450, 0
        elif q == 1 :
            # Definiere die zwei Punkte (x1, y1) und (x2, y2)
            x1, y1 = 73, 1
            x2, y2 = 300, 0
        else:
            return 0
        
        # Berechne die Steigung der Linie
        m = (y2 - y1) / (x2 - x1)

        # Berechne den y-Achsenabschnitt der Linie
        b = y1 - m * x1

        # Berechne den y-Wert für das gegebene x
        y = m * x + b

        # Gebe den y-Wert zurück
        return y



    height, width, _ = image_trans.shape
    deltaRPIFrameToMAD = [0, int(height-78), int(width-56) , 40] # justirung Koordinatensystem

    if modus == "PlotGrenzen":

        # Überprüfung der Justage Grenzen 
        # X >>>> Anfang
        cv2.line(image_trans, (deltaRPIFrameToMAD[0], 0), (deltaRPIFrameToMAD[0], image_trans.shape[0]), (255, 255, 255), 1)
        # X >>>> Ende
        cv2.line(image_trans, (deltaRPIFrameToMAD[2], 0), (deltaRPIFrameToMAD[2], image_trans.shape[0]), (255, 255, 255), 1)
        # Y >>>> Anfang
        cv2.line(image_trans, (0, deltaRPIFrameToMAD[1]), (image_trans.shape[1], deltaRPIFrameToMAD[1]), (255, 255, 255), 1)
        # Y >>>> Ende
        cv2.line(image_trans, (0, deltaRPIFrameToMAD[3]), (image_trans.shape[1], deltaRPIFrameToMAD[3]), (255, 255, 255), 1)
        #cv2.imshow("Image KoordinatenTranformation", image_trans)

    elif modus == "MADtoYOLO":

        #Überführung von MAD zu YOLO
        x_YOLO = deltaRPIFrameToMAD[0] + int((deltaRPIFrameToMAD[2]-deltaRPIFrameToMAD[0])*Punkt[3])
        y_YOLO = deltaRPIFrameToMAD[1] - int((deltaRPIFrameToMAD[1]-deltaRPIFrameToMAD[3])*Punkt[4])


        if y_YOLO > 500:
            y_YOLO = y_YOLO + 10
        elif y_YOLO < 300:
            y_YOLO = int(y_YOLO - 17 * linear_decrease(y_YOLO, 1))
        else:
            pass
        
        print(x_YOLO)
        if x_YOLO > 590:
            x_YOLO = int(x_YOLO + 10 * min(( x_YOLO / 900),1))
        elif x_YOLO < 450:
            x_YOLO = int(x_YOLO - 22 * linear_decrease(x_YOLO, 0))
        else:
            pass
        
        lenght = 70
        a = int(np.cos(Punkt[0])*lenght)
        b = int(np.sin(Punkt[0])*lenght)

        print(" ----- >>>> ", [x_YOLO,y_YOLO,x_YOLO+a,y_YOLO-b])
        return [x_YOLO,y_YOLO,x_YOLO+a,y_YOLO-b]

    else:
        pass


def degrees_to_radians(degrees):
    radians = degrees * (math.pi / 180)
    return radians


def create_json_str (Car0_points,Car1_points,ImageName):

    if Car0_points[5] < 0:
        Car0_rad = Car0_points[5] + degrees_to_radians(180)
    else:
        Car0_rad = Car0_points[5]

    if Car1_points[5] < 0:
        Car1_rad = Car1_points[5] + degrees_to_radians(180)
    else:
        Car1_rad = Car1_points[5]

    jsonReplaceStrng = """{
  "version": "2.3.0",
  "flags": {},
  "shapes": [
    {
      "label": "0",
      "points": [
        [
          Car0_point_0_x,
          Car0_point_0_y
        ],
        [
          Car0_point_1_x,
          Car0_point_1_y
        ],
        [
          Car0_point_2_x,
          Car0_point_2_y
        ],
        [
          Car0_point_3_x,
          Car0_point_3_y
        ]
      ],
      "group_id": null,
      "description": "",
      "difficult": false,
      "shape_type": "rotation",
      "flags": {},
      "attributes": {},
      "direction": Car0_degree
    },
    {
      "label": "1",
      "points": [
        [
          Car1_point_0_x,
          Car1_point_0_y
        ],
        [
          Car1_point_1_x,
          Car1_point_1_y
        ],
        [
          Car1_point_2_x,
          Car1_point_2_y
        ],
        [
          Car1_point_3_x,
          Car1_point_3_y
        ]
      ],
      "group_id": null,
      "description": "",
      "difficult": false,
      "shape_type": "rotation",
      "flags": {},
      "attributes": {},
      "direction": Car1_degree
    }
  ],
  "imagePath": "ImageNAME.jpg",
  "imageData": null,
  "imageHeight": 768,
  "imageWidth": 1024
}""".replace("Car0_point_0_x",str(Car0_points[0][0])).replace("Car0_point_0_y",str(Car0_points[0][1]))\
    .replace("Car0_point_1_x",str(Car0_points[1][0])).replace("Car0_point_1_y",str(Car0_points[1][1]))\
    .replace("Car0_point_2_x",str(Car0_points[2][0])).replace("Car0_point_2_y",str(Car0_points[2][1]))\
    .replace("Car0_point_3_x",str(Car0_points[3][0])).replace("Car0_point_3_y",str(Car0_points[3][1]))\
    .replace("Car1_point_0_x",str(Car1_points[0][0])).replace("Car1_point_0_y",str(Car1_points[0][1]))\
    .replace("Car1_point_1_x",str(Car1_points[1][0])).replace("Car1_point_1_y",str(Car1_points[1][1]))\
    .replace("Car1_point_2_x",str(Car1_points[2][0])).replace("Car1_point_2_y",str(Car1_points[2][1]))\
    .replace("Car1_point_3_x",str(Car1_points[3][0])).replace("Car1_point_3_y",str(Car1_points[3][1]))\
    .replace("Car0_degree",str( Car0_rad)).replace("Car1_degree",str(Car1_rad))\
    .replace('ImageNAME',ImageName)
    
    return jsonReplaceStrng



def draw_points_with_origin(image_path, point1_factors, point2_factors,export_directory):
    """
    Öffnet ein Bild, ############## zeichnet zwei Punkte darauf und bezieht sie auf einen Koordinatenursprung.

    :param image_path: Der Pfad zum Bild.
    :point1_factors: Koordinaten des ersten Fahrzeugs.
    :point2_factors: Koordinaten des zweiten Fahrzeugs.
    :param origin: Koordinaten des Koordinatenursprungs (xo, yo).
    """
    

    # Bild laden
    image = cv2.imread(image_path)
    image_to_export = image.copy()
    KoordinatenTranformation(image,point1_factors,modus="PlotGrenzen")
    Car0_x, Car0_y, _, _ = KoordinatenTranformation(image,point1_factors,modus="MADtoYOLO")
    Car1_x, Car1_y, _, _ = KoordinatenTranformation(image,point2_factors,modus="MADtoYOLO")
 
    # Punkte zeichnen
    cv2.circle(image, (Car0_x, Car0_y), 5, (0, 0, 255), -1)  # Roter Kreis für den ersten Punkt
    cv2.circle(image, ((Car1_x, Car1_y)), 5, (0, 255, 0), -1)  # Grüner Kreis für den zweiten Punkt
    
    Car0_bounding_box_points = create_oriented_bounding_box_corners( (Car0_x,Car0_y), (-1)*(point1_factors[1]),61, 36)
    cv2.polylines(image, [np.array(Car0_bounding_box_points)], isClosed=True, color=(0, 0, 255), thickness=2)
    cv2.circle(image, Car0_bounding_box_points[0], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    cv2.circle(image, Car0_bounding_box_points[1], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    cv2.circle(image, Car0_bounding_box_points[2], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    cv2.circle(image, Car0_bounding_box_points[3], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    #print(Car0_bounding_box_points)

    Car1_bounding_box_points = create_oriented_bounding_box_corners( (Car1_x,Car1_y), (-1)*(point2_factors[1]),61, 36)
    cv2.polylines(image, [np.array(Car1_bounding_box_points)], isClosed=True, color=(0, 0, 255), thickness=2)
    cv2.circle(image, Car1_bounding_box_points[0], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    cv2.circle(image, Car1_bounding_box_points[1], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    cv2.circle(image, Car1_bounding_box_points[2], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 
    cv2.circle(image, Car1_bounding_box_points[3], 3, (255, 0, 0), -1)  # Eckpunkt der Bounding Box 

    # Bild anzeigen
    cv2.imshow("Image with Points and Origin --- Auswahl ueber Taste 'Q'", image)
    AugmentationList = [
                            [GaussianBlur(image_to_export,2),"Auswahl ueber Taste 'W'"],
                            [Brightened(image_to_export,0.9),"Auswahl ueber Taste 'E'"],
                            [Adjusted(image_to_export,40),"Auswahl ueber Taste 'R'"],
                            [salt_and_pepper(image_to_export,0.3),"Auswahl ueber Taste 'T'"]
                        ]
    AugmentationPlot(AugmentationList)


    image_name = image_path.split("\\")[-1]
    export_directory+"\\images"
    while True:
        key = cv2.waitKey(0)

        if key == ord('q'):  # Aktion für Speichere Original Bild im ExportVerzeichnis

            jsonReplaceStrng = create_json_str(list(Car0_bounding_box_points)+point1_factors,
                                               list(Car1_bounding_box_points)+point2_factors,
                                               image_name.split(".")[0])

            daten_objekt = json.loads(jsonReplaceStrng)

            cv2.imwrite(str(export_directory+"\\images\\"+image_name),image_to_export)

            with open(str(export_directory+"\\images\\"+image_name).replace("jpg","json"), 'w') as datei:
                json.dump(daten_objekt, datei, indent=2)
                    
            return True
            
        elif key == ord('a'):  # Aktion für die Taste 'a'
            print("Taste 'a' wurde gedrückt. Führe Aktion A aus.")
            return False

        elif key == ord('w'):  
            print("Taste 'w' wurde gedrückt. Führe Aktion W aus.")

            jsonReplaceStrng = create_json_str(list(Car0_bounding_box_points)+point1_factors,
                                               list(Car1_bounding_box_points)+point2_factors,
                                               image_name.split(".")[0])

            daten_objekt = json.loads(jsonReplaceStrng)

            cv2.imwrite(str(export_directory+"\\images\\"+image_name),AugmentationList[0][0])

            with open(str(export_directory+"\\images\\"+image_name).replace("jpg","json"), 'w') as datei:
                json.dump(daten_objekt, datei, indent=2)

            return True
        
        elif key == ord('e'):  # Aktion für die Taste 'b'
            print("Taste 'e' wurde gedrückt. Führe Aktion E aus.")

            jsonReplaceStrng = create_json_str(list(Car0_bounding_box_points)+point1_factors,
                                               list(Car1_bounding_box_points)+point2_factors,
                                               image_name.split(".")[0])

            daten_objekt = json.loads(jsonReplaceStrng)

            cv2.imwrite(str(export_directory+"\\images\\"+image_name),AugmentationList[1][0])

            with open(str(export_directory+"\\images\\"+image_name).replace("jpg","json"), 'w') as datei:
                json.dump(daten_objekt, datei, indent=2)

            return True
        
        elif key == ord('r'):  # Aktion für die Taste 'b'
            print("Taste 'r' wurde gedrückt. Führe Aktion R aus.")

            jsonReplaceStrng = create_json_str(list(Car0_bounding_box_points)+point1_factors,
                                               list(Car1_bounding_box_points)+point2_factors,
                                               image_name.split(".")[0])

            daten_objekt = json.loads(jsonReplaceStrng)

            cv2.imwrite(str(export_directory+"\\images\\"+image_name),AugmentationList[2][0])

            with open(str(export_directory+"\\images\\"+image_name).replace("jpg","json"), 'w') as datei:
                json.dump(daten_objekt, datei, indent=2)

            return True
        elif key == ord('t'):  # Aktion für die Taste 'b'
            print("Taste 't' wurde gedrückt. Führe Aktion T aus.")

            jsonReplaceStrng = create_json_str(list(Car0_bounding_box_points)+point1_factors,
                                               list(Car1_bounding_box_points)+point2_factors,
                                               image_name.split(".")[0])

            daten_objekt = json.loads(jsonReplaceStrng)

            cv2.imwrite(str(export_directory+"\\images\\"+image_name),AugmentationList[3][0])

            with open(str(export_directory+"\\images\\"+image_name).replace("jpg","json"), 'w') as datei:
                json.dump(daten_objekt, datei, indent=2)

            return True
        elif key == ord('s'):  # Aktion für die Taste 'b'
            return True
        else:
            print(f"Gedrückte Taste: {chr(key)}")

    cv2.destroyAllWindows()




def main():
    # Durchsuche Verheichnis und Liste alle Bilder und Textdatei (Koordinaten aus mad2_CarOutputsExtList ) aufbauend auf der Funktion  subscrieber_ROS2_sauber_v27012024
    #
    import_directory = r
    export_directory = str(getcwd())+"\\mad2_obb"

    if not path.exists(export_directory):
        makedirs(export_directory+"\\images")
        makedirs(export_directory+"\\labels")

    countImg = 0
    ListImg = finder(import_directory+"\\images",".jpg")
    ListImg.sort()
    for x in ListImg:
        if "1708528212_606190420.jpg" == x.split("\\")[-1]:
            print(countImg)
            break
        countImg+=1

    countTxT = 0
    ListTxT = finder(import_directory+"\\labels",".txt")
    ListTxT.sort()
    for x in ListTxT:
        if "1708528212_402923860.txt" == x.split("\\")[-1]:
            print(countTxT)
            break
        countTxT+=1

    for i in range(0,8000):
        print(ListTxT[countTxT+i])
        print(ListImg[countImg+i])
        with open(ListTxT[countTxT+i], 'r') as file:
            content = file.read()

        # Daten in Zeilen aufteilen
        lines = content.split('\n')

        # Werte aus der ersten Zeile extrahieren
        values_line1 = [float(val) for val in lines[0].split(', ')[:]]

        # Werte aus der zweiten Zeile extrahieren
        values_line2 = [float(val) for val in lines[1].split(', ')[:]]

        if draw_points_with_origin(ListImg[countImg+i], values_line1, values_line2,export_directory) == True:
            pass
        else:
            countImg-=1

if __name__ == "__main__":
    main()

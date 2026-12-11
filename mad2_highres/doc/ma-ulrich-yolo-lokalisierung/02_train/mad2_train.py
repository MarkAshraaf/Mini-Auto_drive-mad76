#!/usr/bin/env python3

# importieren der benötigten Bibliotheken

from ultralytics import YOLO

# Laden von vortrainierten gewichten
model = YOLO('yolov8m-obb.pt')

# Starte Training mit Trainingsparameter --> siehe Masterarbeit Tabelle Trainingsparameter und Modellarchetekturparameter des YOLOv8 OBB 
model.train( 
            data="mad2_obb_new/data.yaml",
            epochs = 400,
            batch =  7, 
            imgsz= (768,1024)
            )

print (" **** Training abgeschlossen **** ")

# Starte Kompilierung der Training-Modellarchitektur in das TensorRT-Format --> siehe Masterarbeit Tabelle verwendete Argumente für die Exportfunktion

model.export(
             format="engine", 
             imgsz=(768,1024),
             int8=True,
             half=True, 
             simplify=True,
             workspace=32
             )

print (" **** Export abgeschlossen **** ")
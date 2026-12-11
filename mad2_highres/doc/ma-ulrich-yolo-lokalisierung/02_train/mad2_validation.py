#!/usr/bin/env python3

# importieren der benötigten Bibliotheken

from ultralytics import YOLO

# Laden von trainierten MAD-Yolo-Model z.B.

model = YOLO('../02_train/yolov8m_obb/weights/best.pt')


# Validierung der trainierten Modelle  --> entsprechenden Evaluations-Tabelle in der Masterarbeit 

print("\n --- data_images_bright.yaml ----- \n")
results = model.val(data="01_mad_dataset/data_images_bright.yaml",imgsz=(768,1024))

print("\n --- data_images_dark.yaml ----- \n")
results = model.val(data="01_mad_dataset/data_images_dark.yaml",imgsz=(768,1024))

print("\n --- data_images_dark_0_60.yaml ----- \n")
results = model.val(data="01_mad_dataset/data_images_dark_0_60.yaml",imgsz=(768,1024))

print("\n --- data_image_S_and_P.yaml ----- \n")
results = model.val(data="01_mad_dataset/data_image_S_and_P.yaml",imgsz=(768,1024))

print("\n --- data_image_Gaus.yaml ----- \n")
results = model.val(data="01_mad_dataset/data_image_Gaus.yaml",imgsz=(768,1024))

    
print("Done")
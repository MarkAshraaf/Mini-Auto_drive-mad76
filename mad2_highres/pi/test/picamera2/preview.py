from picamera2 import Picamera2, Preview
import cv2
import time

if __name__ == '__main__':
    
    picam2 = Picamera2()
    #picam2.start_preview(Preview.QT)

    picam2.configure(picam2.create_preview_configuration(main={"format": 'XRGB8888', "size": (1456, 1088)}))
    picam2.set_controls({"ExposureTime": 5000, "AnalogueGain": 10.0, "FrameDurationLimits": (20000, 20000)});
    picam2.start()

    try:
        prev = time.monotonic_ns()            
        while True:
            now = time.monotonic_ns()
            diff = now - prev
            print(diff/1e9)
            prev = now
            array = picam2.capture_array("main")
            rgb = cv2.cvtColor(array, cv2.COLOR_RGBA2RGB)
            # cv2.imshow("Preview", rgb)
            # cv2.waitKey(1)
    
    except KeyboardInterrupt:
        pass
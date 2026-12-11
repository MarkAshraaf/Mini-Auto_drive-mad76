# UDP mpegts h264
rpicam-vid -t 0 --framerate=50 --shutter=5000 --width 1456 --height 1088 --nopreview --inline --libav-format mpegts -o udp://192.168.0.6:7777
ffplay udp://192.168.0.6:7777 -vf "setpts=N/30" -flags low_delay -framedrop
vlc udp://@192.168.0.6:7777 # not on Windows

# TCP mpegts h264
rpicam-vid -t 0 --nopreview --inline --listen --libav-format mpegts -o tcp://0.0.0.0:7777?listen=1
ffplay tcp://madp01:7777 -vf "setpts=N/30" -flags low_delay -framedrop
vlc tcp://madp01:7777 # also on Windows

# UDP YUV420 corrupted picture
rpicam-vid -t 0 --no-raw 0 --framerate 30 --shutter=5000 --width 1456 --height 1088 --nopreview --inline --codec yuv420 -o udp://192.168.0.6:7777
vlc --demux rawvideo --rawvid-fps 50 --rawvid-width 1456 --rawvid-height 1088 --rawvid-chroma I420 udp://@192.168.0.6:7777

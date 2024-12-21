import serial
import struct
import cv2
import numpy as np
import serial
import time
from collections import Counter
import threading
from Cameracontrol import Cameracontrol
from Servocontrol import Servocontrol
from Uart import Uart
#爪子中心：(0.492,0.42)
taskid = None
state = None
order = None
color_id =None
#实例化
stm_serial = Uart('/dev/ttyAMA2',115200)
servocontrol = Servocontrol()
color_cam = Cameracontrol(0)
servocontrol.extend_arm()
stm_serial.start_update(4,1,color_cam)
time.sleep(200)
stm_serial.stop_update()
color_cam.close_windows()

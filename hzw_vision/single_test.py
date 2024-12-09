import serial
import struct
import cv2
import numpy as np
import serial
import time
from pyzbar.pyzbar import decode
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
# stm_serial = Uart('/dev/ttyAMA2',115200)
screen_serial = Uart('com4',9600)
# servocontrol = Servocontrol()
color_cam = Cameracontrol(0)
# Qr_cam = Cameracontrol(0)
# while(True):

#     x,y=color_cam.update_color_center(2)
#     print({x,y})
#     time.sleep(0.5)
# screen_serial.start_update(4,2,color_cam)
# time.sleep(10)
# screen_serial.stop_update()
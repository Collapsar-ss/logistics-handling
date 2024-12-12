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
# screen_serial = Uart('/dev/ttyUSB0',9600)
# servocontrol = Servocontrol()
color_cam = Cameracontrol(0)
# while(True):
    # z=color_cam.get_angle()

    # print(z)
# order = color_cam.get_Qr()
# print(order)
# Qr_cam = Cameracontrol(1)
# for target_color_id in color_id[0]:
# target_color_id =None
stm_serial.start_update(4,1,color_cam)
time.sleep(2000)
stm_serial.stop_update()
color_cam.release_resources()
# order = Qr_cam.get_Qr()   #没识别到二维码会一直阻塞
            
# digits = [int(char) for char in order if char.isdigit()]
# color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)] #得到一个颜色序号的二维数组


# screen_serial.send_order2screen(order)
# for target_color_id in color_id[0]:
#     while(True):
#         current_color_id, _, _, still_flag= color_cam.get_closest_center((0.49,0.42))    
#         if(target_color_id ==current_color_id):
#             servocontrol.grab_1(target_color_id)
#             break


# while(True):

#     x,y=color_cam.update_color_center(2)
#     print({x,y})
#     time.sleep(0.5)
# screen_serial.start_update(4,2,color_cam)
# time.sleep(10)
# screen_serial.stop_update()
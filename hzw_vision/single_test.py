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
flag=1
send_flag=0

#实例化
stm_serial = Uart('/dev/ttyAMA2',115200)
# screen_serial = Uart('/dev/ttyUSB0',9600)
# servocontrol = Servocontrol()
# Qr_cam = Cameracontrol(1)
color_cam = Cameracontrol(0)
# servocontrol.extend_arm()
# while(True):
#     color_cam.get_center()
# while(True):
    # z=color_cam.get_angle()

    # print(z)
# order = color_cam.get_Qr()
# print(order)
# for target_color_id in color_id[0]:
# target_color_id =None
# stm_serial.send_cmd(0,0,0,99,0)
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==0 and state==1):
#             print("begin!!!")
#             break
# stm_serial.start_update(2,1,color_cam)
# time.sleep(2000)
# stm_serial.stop_update()
# color_cam.release_resources()
# stm_serial.start_update(4,1,color_cam)
# time.sleep(5)
# stm_serial.stop_update()
while(True):
    current_color_id, coord, _, still_flag= color_cam.get_closest_center((0.49,0.42)) 
    if(still_flag):
        # if(coord[0]<0.3):
            # color_cam.close_windows()
        #     color_cam.close_cam()

            # time.sleep(10)
            print("over")
            break
color_cam.close_windows()

stm_serial.start_update(4,1,color_cam)
time.sleep(5)   
stm_serial.stop_update()

# # color_cam =Cameracontrol(0)
# color_cam.close_windows()
# stm_serial.start_update(4,1,color_cam)
# time.sleep(5)
# stm_serial.stop_update()
# color_cam.close_windows()
# while(True):
#     current_color_id, coord, _, still_flag= color_cam.get_closest_center((0.49,0.42)) 
#     if(still_flag):
#         # if(coord[0]<0.3):
#             # color_cam.close_windows()
#         #     color_cam.close_cam()

#             # time.sleep(10)
#             print("over")
#             break
# color_cam.close_windows()
    
# stm_serial.start_update(4,1,color_cam)
# time.sleep(5)
# stm_serial.stop_update()
# stm_serial.start_update(4,1,color_cam)
# time.sleep(10)
# stm_serial.stop_update()






# stm_serial.send_cmd(0,0,0,99,0)
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==0 and state==1):
#             print("begin!!!")
#             break
# order = Qr_cam.get_Qr()   #没识别到二维码会一直阻塞      
# digits = [int(char) for char in order if char.isdigit()]
# color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)] #得到一个颜色序号的二维数组
# screen_serial.send_order2screen(order)
# stm_serial.send_order(order)
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==1 and state==1):
#             print("reached")
#             break
# servocontrol.extend_arm()
# for target_color_id in color_id[0]:
#     while(True):
#         current_color_id, coord, _, still_flag= color_cam.get_closest_center((0.49,0.42))  
#         if(still_flag==1 ):
#             if(send_flag==0):
#                 stm_serial.send_cmd(coord[0],coord[1],0,2,0)
#                 send_flag =1

#             while(flag):
#                 if(stm_serial.uart.in_waiting >=2):
#                     get_from_stm = stm_serial.uart.read(2)
#                     taskid = get_from_stm[0]
#                     state = get_from_stm[1]
#                     print(f"taskid的值为: {taskid}")
#                     print(f"state的值为: {state}")
#                     if(taskid==2 and state==1):
#                         print("reached_2")
#                         flag=0
#                         break
#             if(target_color_id ==current_color_id):
#                 servocontrol.grab_1(target_color_id)
#                 break
# color_cam.close_windows()
# color_cam.close_cam()
# stm_serial.send_cmd(0,0,0,3,1) 
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==3 and state==1):
#             print("reached_ring_1")
#             break
# servocontrol.extend_arm()
# color_cam =Cameracontrol(0)
# stm_serial.start_update(4,color_id[0][0],color_cam)
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==4 and state==0):
#             print("reached_2_ring_1")
#             stm_serial.stop_update()
#             break
# servocontrol.put_1(color_id[0][0])
# stm_serial.send_cmd(0,0,0,4,1)
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==3 and state==1):
#             print("reached_ring_2")
#             break
# stm_serial.start_update(4,color_id[0][1],color_cam)

# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==4 and state==0):
#             print("reached_2_ring_1")
#             stm_serial.stop_update()
#             break
# servocontrol.put_1(color_id[0][1])
# stm_serial.send_cmd(0,0,0,4,1)
# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==3 and state==1):
#             print("reached_ring_3")
#             break
# stm_serial.start_update(4,color_id[0][2],color_cam)

# while(True):
#     if(stm_serial.uart.in_waiting >=2):
#         get_from_stm = stm_serial.uart.read(2)
#         taskid = get_from_stm[0]
#         state = get_from_stm[1]
#         print(f"taskid的值为: {taskid}")
#         print(f"state的值为: {state}")
#         if(taskid==4 and state==0):
#             print("reached_2_ring_1")
#             stm_serial.stop_update()
#             break
# servocontrol.put_1(color_id[0][2])
# stm_serial.send_cmd(0,0,0,4,1)




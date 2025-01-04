import serial
import struct
import cv2
import numpy as np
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
color_id =[[2,1,3],[3,2,1]]
#实例化
stm_serial = Uart('/dev/ttyAMA2',115200)
servocontrol = Servocontrol()
color_cam = Cameracontrol(0)
# servocontrol.extend_arm()
# servocontrol.detect_ring()
# #开启精调线程
# stm_serial.start_update(4,color_id[0][0],color_cam)
# #精到粗加工区第一个圆环
# stm_serial.wait_for_signal(4, 0,timeout=999, success_message="reached_2_ring_1")
# stm_serial.stop_update()
# color_cam.close_windows()
# #放下第一个物块
# servocontrol.put_1(color_id[0][0])
# stm_serial.send_cmd(0,0,0,4,1)

# #粗到粗加工区第二个圆环
# stm_serial.wait_for_signal(3, 1, success_message="reached_ring_2")
# #开启精调线程
# stm_serial.start_update(4,color_id[0][1],color_cam)
# #精到粗加工区第二个圆环
# stm_serial.wait_for_signal(4, 0,timeout=999, success_message="reached_2_ring_2")
# stm_serial.stop_update()
# color_cam.close_windows()
# #放下第二个物块
# servocontrol.put_1(color_id[0][1])
# stm_serial.send_cmd(0,0,0,4,1)

# #粗到第三个圆环
# stm_serial.wait_for_signal(3, 1, success_message="reached_ring_3")
# #开启精调线程
# stm_serial.start_update(4,color_id[0][2],color_cam)
# #精到第三个圆环
# stm_serial.wait_for_signal(4, 0,timeout=999, success_message="reached_2_ring_3")
# stm_serial.stop_update()
# color_cam.close_windows()
# #放下第三个物块
# servocontrol.put_1(color_id[0][2])
# stm_serial.send_cmd(0,0,0,4,1)

# #回到第一个圆环
# stm_serial.wait_for_signal(3, 1, success_message="reached_3_ring_1")
# #抓回第一个物块
# servocontrol.grab_2(color_id[0][0])
# stm_serial.send_cmd(0,0,0,4,2)

# #回到第二个圆环
# stm_serial.wait_for_signal(3, 1, success_message="reached_3_ring_2")
# #抓回第二个物块
# servocontrol.grab_2(color_id[0][1])
# stm_serial.send_cmd(0,0,0,4,3)

# #回到第三个圆环
# stm_serial.wait_for_signal(3, 1, success_message="reached_3_ring_3")
# #抓回第三个物块
# servocontrol.grab_2(color_id[0][2])
# stm_serial.send_cmd(0,0,0,4,4)
# print("第一次粗加工完成")

# ---------------------------------第一次精加工---------------------------------
#粗到精加工第一个圆环
# stm_serial.wait_for_signal(5, 1, success_message="reached_fine_ring_1")
# #伸出机械臂
servocontrol.detect_ring()
servocontrol.grab_2(1)
# servocontrol.fold_arm()
servocontrol.turn_storage(1)
# servocontrol.put_2(1)
# #开启精调线程
# stm_serial.start_update(6,color_id[0][0],color_cam)
# #精到第一个圆环
# stm_serial.wait_for_signal(6, 0, success_message="reached_2_fine_ring_1")
# stm_serial.stop_update()
# color_cam.close_windows()
# #放下第一个物块
# servocontrol.put_1(color_id[0][0])
# stm_serial.send_cmd(0,0,0,6,1)

# #粗到精加工第二个圆环
# stm_serial.wait_for_signal(5, 1, success_message="reached_fine_ring_2")
# #开启精调线程
# stm_serial.start_update(6,color_id[0][1],color_cam)
# #精到第二个圆环
# stm_serial.wait_for_signal(6, 0, success_message="reached_2_fine_ring_2")
# stm_serial.stop_update()
# color_cam.close_windows()
# #放下第二个物块
# servocontrol.put_1(color_id[0][1])
# stm_serial.send_cmd(0,0,0,6,1)

# #粗到精加工第三个圆环
# stm_serial.wait_for_signal(5, 1, success_message="reached_fine_ring_3")
# #开启精调线程
# stm_serial.start_update(6,color_id[0][2],color_cam)
# #精到第三个圆环
# stm_serial.wait_for_signal(6, 0, success_message="reached_2_fine_ring_3")
# stm_serial.stop_update()
# color_cam.close_windows()
# #放下第三个物块
# servocontrol.put_1(color_id[0][2])
# stm_serial.send_cmd(0,0,0,6,1)
# print("第一轮任务完成")

# servocontrol.extend_arm()
# #--------------------------------第二轮任务---------------------------------
# #--------------------------------转盘抓取---------------------------------
# stm_serial.wait_for_signal(7, 1, success_message="reached_turn_plate_2")
# #依次抓取物块
# send_flag = 0  # 重置标志位
# for target_color_id in color_id[1]:  # 使用第二组颜色顺序
#     while(True):
#         current_color_id, coord, _, still_flag= color_cam.get_closest_center((0.49,0.42))  
#         if(still_flag==1 ):
#             if(send_flag==0):
#                 stm_serial.send_cmd(coord[0],coord[1],0,8,0)  # 精调改为8,0
#                 send_flag =1
#                 stm_serial.wait_for_signal(8, 1, success_message="reached_2")
#             if(target_color_id ==current_color_id):
#                 servocontrol.grab_1(target_color_id)
#                 break
# color_cam.close_windows()
# stm_serial.send_cmd(0,0,0,9,1) #抓取结束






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

taskid = None
state = None
order = None
color_id =None

#实例化
stm_serial = Uart('/dev/ttyAMA2',115200)
screen_serial = Uart('/dev/ttyUSB0',9600)
servocontrol = Servocontrol()
color_cam = Cameracontrol(2)
Qr_cam = Cameracontrol(0)

print("等待stm32启动")
while(True):
    stm_serial.send_cmd(0,0,0,99,0)
    if(stm_serial.uart.in_waiting >0):
        print("stm32启动")
        stm_serial.send_cmd(0,0,0,1,0)
        break
    time.sleep(1)
while(True):
    if(stm_serial.uart.in_waiting >=2):
        get_from_stm = stm_serial.uart.read(2)
        taskid = get_from_stm[0]
        state = get_from_stm[1]
        print(f"taskid的值为: {taskid}")
        print(f"state的值为: {state}")
        if(taskid == 1):
            if(order ==None):   
                order = Qr_cam.get_Qr()   #没识别到二维码会一直阻塞
            
                digits = [int(char) for char in order if char.isdigit()]
                color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)] #得到一个颜色序号的二维数组


                screen_serial.send_order2screen(order)
                stm_serial.send_order(order)
                stm_serial.send_cmd(0,0,0,1,1)#扫了码之后告诉stm32扫码完成了
            else:                           
                if(state ==1):
                    servocontrol.initialize_arm()      #一直等待底盘到转盘，到了state就为1
                    while(True):        #进入循环一直找静止的物块
                        cloest_color, closet_coord,found_flag, still_flag= color_cam.get_closest_center()
                        if(still_flag):     #找到了就把坐标发给stm32，进入taskid2校准底盘
                            stm_serial.send_cmd(closet_coord[0],closet_coord[1],0,2,0)
                            time.sleep(0.1)
                            break
        elif(taskid == 2):
            if(state ==0):
                print("等待底盘校准")
                time.sleep(3)
            else:
                #开始按顺序抓
                for target_color_id in color_id[0]:
                    while(True):
                        current_color_id, _, _, still_flag= color_cam.get_closest_center((0.49,0.42))  
                        if(still_flag):  
                            if(target_color_id ==current_color_id):
                                servocontrol.grab_1(target_color_id)
                                break
                print("抓取结束")
                servocontrol.usual_arm()#收起机械臂
                stm_serial.send_cmd(0,0,0,3,1)
                time.sleep(0.1)

        elif(taskid ==3):
            if(state ==0):
                print("等待前往粗加工区")
                time.sleep(20)
            else:
                print("已到达粗加工区")
                #发送色环中心坐标开始精调
                #------------------
                #开启高频发送中心的线程
                #--------------------    (x,z,z,4,0)        
        elif(taskid ==4):
            if(state ==color_id[0][0]):   
                #stop上一个线程
                servocontrol.put_1(color_id[0][0])
                stm_serial.send_cmd(0,0,0,4,color_id[0][0])
            elif(state ==color_id[0][1]):
                print("1")
                #------------------
                #开启高频发送中心的线程
                #--------------------    (x,z,z,4,0)                



            # else:
            #     print("已到达粗加工区")
            #     time.sleep(2)
            #     stm_serial.send_cmd(0,0,0,5,0)
    else:
        time.sleep(0.1)
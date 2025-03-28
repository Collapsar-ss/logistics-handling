from Uart import Uart
from Cameracontrol import Cameracontrol
from Servocontrol import Servocontrol
from TaskReceiver import TaskReceiver
import time



#获取二维码
def get_order():
    global color_id
    servocontrol.initialize_arm()
    order = Qr_cam.get_Qr()#字符串
    # order="123+321"
    # print(f"当前任务: {order}")
    #发送二维码到屏幕
    screen_serial.send_order2screen(order)
    #发送二维码到stm32
    stm_serial.send_order(order)
    #获取颜色id
    digits = [int(char) for char in order if char.isdigit()]
    color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)]

#wifi接收任务
def wifi_receive():
    global color_id
    wifi_receiver.start()
    servocontrol.initialize_arm()
    
    try:
        while True:
            order = wifi_receiver.get_latest_task()
            if order:
                digits = [int(char) for char in order if char.isdigit()]
                color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)]
                print(f"当前任务: {order}")
                wifi_receiver.stop()
                break
            time.sleep(1)
    except KeyboardInterrupt:
        print("程序被用户中断")
    finally:
        wifi_receiver.stop()

def map_run_test():
    global color_id
    get_order()
    # time.sleep(3)
    servocontrol.detect_plate()
    #一次转盘blog
    while(True):
            current_color_id, coord, _, still_flag= color_cam.get_closer_to_car_center(0.1,2,11500,24000)  
            if(still_flag==1):
                if(stm_serial.taskid==1 and stm_serial.state==0):
                    stm_serial.send_cmd(coord[0],coord[1],0,1,1)
                    break
    servocontrol.initialize_arm()
    time.sleep(5)
    #粗加工blog
    servocontrol.detect_ring_HIGH_from_store()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[0][0],3000,35000,40,70)
        if(found_flag):
            if(stm_serial.taskid==2 and stm_serial.state==0):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,2,1)
                break
    servocontrol.initialize_arm()
    time.sleep(3)

    #精加工blog
    servocontrol.detect_ring_HIGH_from_store()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[0][0],3000,35000,40,70)
        if(found_flag):
            if(stm_serial.taskid==3 and stm_serial.state==0):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,3,1)
                break
    servocontrol.initialize_arm()
    time.sleep(3)

    #二次转盘blog
    servocontrol.detect_plate()
    while(True):
        current_color_id, coord, _, still_flag= color_cam.get_closer_to_car_center(0.1,2,11500,24000)  
        if(still_flag==1):
            if(stm_serial.taskid==1 and stm_serial.state==0):
                stm_serial.send_cmd(coord[0],coord[1],0,1,1)
                break

#精调测试，给底盘测试机械中心
def precise_test():
    global color_id
    servocontrol.detect_ring_LOW_from_store()
    # servocontrol.detect_ring_LOW_from_ground()
    # servocontrol.PWMServo(16,86)
    # servocontrol.detect_plate_ring_LOW()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(1,7500,60000,72,110)
        if(found_flag):
            stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,1,1)#0.
        # #     print(1)
        # if stm_serial.taskid == 1 and stm_serial.state == 1:
        #     servocontrol.put_from_LOW_to_ground()

#粗调测试，给底盘调整blog函数
def rough_test():
    global color_id
    servocontrol.detect_ring_HIGH_from_store()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(3,3000,35000,40,70)
        if(found_flag):
            stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,1,1)#0.

def plate_ring_test():
    global color_id
    # servocontrol.detect_plate_ring_LOW()
    while(True):
        ring_coord,found_flag,still_flag=color_cam.get_plate_color_ring_center(3,0.15,3,7500,60000,72,110)
        if(still_flag and ring_coord is not None):
            stm_serial.send_cmd(ring_coord[0]/640,ring_coord[1]/480,0,1,1)
#***********************初始化***********************
#初始化通信与机械臂
order = None
#初始化stm32串口
stm_serial = Uart('/dev/ttyAMA0',115200)
#初始化屏幕串口
screen_serial = Uart('/dev/ttyAMA2',9600)
#初始化机械臂
servocontrol = Servocontrol()
#初始化二维码摄像头
Qr_cam = Cameracontrol(1)
#初始化色块摄像头
color_cam = Cameracontrol(0)
#开启stm32接收线程
stm_serial.start_receive_stm32()
global color_id
#初始化wifi接收
# wifi_receiver = TaskReceiver()



#************************test**********

#跑图
# map_run_test()
#精调测试
# precise_test()
#粗调测试
# rough_test()
plate_ring_test()
from Uart import Uart
from Cameracontrol import Cameracontrol
from Servocontrol import Servocontrol
import time


#初始化通信与机械臂
order = None
# color_id = None
stm_serial = Uart('/dev/ttyAMA0',115200)
screen_serial = Uart('/dev/ttyAMA2',9600)
servocontrol = Servocontrol()
Qr_cam = Cameracontrol(1)
color_cam = Cameracontrol(0)
#开启接收线程
stm_serial.start_receive_stm32()
global color_id
#获取二维码
def get_order():
    global color_id
    servocontrol.initialize_arm()
    order = Qr_cam.get_Qr()
    # order="123+321"
    #发送二维码到屏幕
    screen_serial.send_order2screen(order)
    #发送二维码到stm32
    stm_serial.send_order(order)
    #获取颜色id
    digits = [int(char) for char in order if char.isdigit()]
    color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)]

#移动到转盘    
def move_to_turn_plate(round):
    global color_id
    time.sleep(0.5)
    if(round==2):
        time.sleep(3)
    #展开机械臂
    servocontrol.detect_plate()
    servocontrol.turn_storage(color_id[round-1][0])
    send_flag=0
    first_flag=0
    for target_color_id in color_id[round-1]:
        first_flag+=1
        while(True):
            current_color_id, coord, _, still_flag= color_cam.get_closer_to_car_center(0.1,2,11500,24000)  
            if(still_flag==1):
                if(stm_serial.taskid==1 and stm_serial.state==0):
                    if(send_flag==0):
                        stm_serial.send_cmd(coord[0],coord[1],0,1,1)
                        send_flag=1

                elif(stm_serial.taskid==1 and stm_serial.state==2):#此时底盘已blog
                    if(target_color_id==current_color_id):
                        if(first_flag!=1):
                            servocontrol.turn_storage(target_color_id)
                        time.sleep(0.01)
                        servocontrol.grab_from_plate()
                        color_cam.close_windows()
                        break
    
    #抓完三个
    stm_serial.send_cmd(0,0,0,1,3)
    #提前转到第一个
    servocontrol.turn_storage(color_id[round-1][0])
    color_cam.close_windows()


#移动到粗加工
def move_to_rough(round):
    global color_id
    time.sleep(7)
    servocontrol.detect_ring_HIGH_from_store()
#第一次粗定位
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][0],3000,35000,40,70)
        if(found_flag):
            if(stm_serial.taskid==2 and stm_serial.state==0):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,2,1)
                break
#精调第一个环  
    time.sleep(0.4) 
    servocontrol.detect_ring_LOW_from_HIGH()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][0],15500,60000,72,110)
        if(found_flag):
            if(stm_serial.taskid==2 and stm_serial.state==2):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,2,3)
            
            elif(stm_serial.taskid==2 and stm_serial.state==4):
                servocontrol.detect_LOW_to_ground()
                servocontrol.turn_storage(color_id[round-1][1])
                time.sleep(0.5)
                stm_serial.send_cmd(0,0,0,2,5)
                break
        
#精调第二个环
    servocontrol.detect_ring_LOW_from_ground()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][1],15500,60000,72,110)
        if(found_flag):
            if(stm_serial.taskid==2 and stm_serial.state==6):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,2,7)

            elif(stm_serial.taskid==2 and stm_serial.state==8):
                servocontrol.detect_LOW_to_ground()
                servocontrol.turn_storage(color_id[round-1][2])
                time.sleep(0.5)
                stm_serial.send_cmd(0,0,0,2,9)
                break
#精调第三个环
    servocontrol.detect_ring_LOW_from_ground()
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][2],15500,60000,72,110)
        if(found_flag):
            if(stm_serial.taskid==2 and stm_serial.state==10):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,2,11)

            elif(stm_serial.taskid==2 and stm_serial.state==12):
                servocontrol.detect_LOW_to_ground()
                servocontrol.turn_storage(color_id[round-1][0])
                time.sleep(0.5)
                stm_serial.send_cmd(0,0,0,2,13)
                break
#抓回第一个物料
    stm_serial.wait_for_signal(2, 14)
    servocontrol.grab_from_ground_to_store()
    stm_serial.send_cmd(0,0,0,2,15)
    servocontrol.turn_storage(color_id[round-1][1])
    servocontrol.from_store_to_ground()
#抓回第二个物料
    stm_serial.wait_for_signal(2, 16)
    servocontrol.grab_from_ground_to_store()
    stm_serial.send_cmd(0,0,0,2,17)
    servocontrol.turn_storage(color_id[round-1][2])
    servocontrol.from_store_to_ground()
#抓回第三个物料
    stm_serial.wait_for_signal(2, 18)
    servocontrol.grab_from_ground_to_store()
    stm_serial.send_cmd(0,0,0,2,19)
    servocontrol.turn_storage(color_id[round-1][0])

def move_to_fine(round):
    global color_id
    time.sleep(6)
    servocontrol.detect_ring_HIGH_from_store()
#第一次粗定位
    while(True):
        ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][0],5000,35000,45,70)
        if(found_flag):
            if(stm_serial.taskid==3 and stm_serial.state==0):
                stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,3,1)
                break

    if(round==1):#放底层
    #精调第一个环   
        servocontrol.detect_ring_LOW_from_HIGH()
        while(True):
            ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][0],15500,60000,72,110)
            if(found_flag):
                if(stm_serial.taskid==3 and stm_serial.state==2):
                    stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,3,3)
                
                elif(stm_serial.taskid==3 and stm_serial.state==4):
                    servocontrol.detect_LOW_to_ground()
                    servocontrol.turn_storage(color_id[round-1][1])
                    time.sleep(0.5)
                    stm_serial.send_cmd(0,0,0,3,5)
                    break
            
    #精调第二个环
        servocontrol.detect_ring_LOW_from_ground()
        while(True):
            ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][1],15500,60000,72,110)
            if(found_flag):
                if(stm_serial.taskid==3 and stm_serial.state==6):
                    stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,3,7)

                elif(stm_serial.taskid==3 and stm_serial.state==8):
                    servocontrol.detect_LOW_to_ground()
                    servocontrol.turn_storage(color_id[round-1][2])
                    time.sleep(0.5)
                    stm_serial.send_cmd(0,0,0,3,9)
                    break
    #精调第三个环
        servocontrol.detect_ring_LOW_from_ground()
        while(True):
            ring_coord,found_flag = color_cam.get_precise_color_ring_center(color_id[round-1][2],15500,60000,72,110)
            if(found_flag):
                if(stm_serial.taskid==3 and stm_serial.state==10):
                    stm_serial.send_cmd(ring_coord[0],ring_coord[1],0,3,11)

                elif(stm_serial.taskid==3 and stm_serial.state==12):
                    servocontrol.detect_LOW_to_ground()
                    time.sleep(0.5)
                    stm_serial.send_cmd(0,0,0,3,13)
                    servocontrol.initialize_arm()
                    break
        
    elif(round==2):#码垛
        #第一次码垛
        servocontrol.hold_maduo_from_detect_HIGH()
        stm_serial.wait_for_signal(3,2)
        servocontrol.maduo_down()
        stm_serial.send_cmd(0,0,0,3,3)
        servocontrol.turn_storage(color_id[round-1][1])
        time.sleep(0.7)

        #第二次码垛
        servocontrol.hold_maduo_from_detect_HIGH()
        stm_serial.wait_for_signal(3,4)
        servocontrol.maduo_down()
        stm_serial.send_cmd(0,0,0,3,5)
        servocontrol.turn_storage(color_id[round-1][2])
        time.sleep(0.7)


        #第三次码垛
        servocontrol.hold_maduo_from_detect_HIGH()
        stm_serial.wait_for_signal(3,6)
        servocontrol.maduo_down()
        stm_serial.send_cmd(0,0,0,3,7)

def task_over():
    global color_id
    servocontrol.task_over()


get_order()
move_to_turn_plate(1)
move_to_rough(1)
move_to_fine(1)
move_to_turn_plate(2)
move_to_rough(2)
move_to_fine(2)
task_over()

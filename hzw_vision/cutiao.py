from Uart import Uart
from Cameracontrol import Cameracontrol
from Servocontrol import Servocontrol
from Uart import Uart
import time
# screen_serial = Uart('/dev/ttyUSB0',9600)
# order = "213+121"
# screen_serial.send_order2screen(order)
servo = Servocontrol()
stm_serial = Uart("/dev/ttyAMA0",115200)
cam = Cameracontrol(0)
stm_serial.start_receive_stm32()
# servo.detect_ring_HIGH_from_store()
# servo.detect_plate()
servo.detect_ring_HIGH_from_store()
# servo.detect_plate_ring_LOW()
# servo.
while(True):
        # if stm_serial.taskid is not None and stm_serial.state is not None:
        #       if stm_serial.taskid == 1 and stm_serial.state == 1:
        #             servo.FilterServo(2,2300,3400,0)       
        #             time.sleep(0.2)
        #             servo.PWMServo(16, 56)
        #             break
                  
    # coord, found_flag, still_flag= cam.get_color_center(2,0.05,1,1100,23000)
    # if(found_flag):
    #     stm_serial.send_cmd(coord[0],coord[1],0,1,1)#0.318
    # coord,found_flag = cam.get_color_ring_center(3,0.02,17500,32500,70,110)#5000-35000 45-70
    # if(found_flag):
    #     stm_serial.send_cmd(coord[0]/640,coord[1]/480,0,1,1)#0.318
#地面圆环精调
        coord,found_flag = cam.get_precise_color_ring_center(1,3000,60000,45,90)
        if(found_flag):
                stm_serial.send_cmd(coord[0],coord[1],0,1,1)#0.
                print(1)
        if stm_serial.taskid == 1 and stm_serial.state == 1:
                servo.from_plate_ring_LOW_to_plate()
                

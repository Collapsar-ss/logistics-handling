from Uart import Uart
from Cameracontrol import Cameracontrol
from Servocontrol import Servocontrol


stm_serial = Uart("/dev/ttyAMA0",115200)
cam = Cameracontrol(0)
while(True):
    # coord, found_flag, still_flag= cam.get_color_center(3,0.05,1,1100,23000)
    # if(found_flag):
    # #     stm_serial.send_cmd(coord[0],coord[1],0,1,1)#0.318
    # coord,found_flag = cam.get_color_ring_center(3,0.02,17500,32500,70,110)#5000-35000 45-70
    # if(found_flag):
    #     stm_serial.send_cmd(coord[0]/640,coord[1]/480,0,1,1)#0.318
    coord,found_flag = cam.get_precise_color_ring_center(3,0.02,17500,32500,70,110)
    if(found_flag):
        stm_serial.send_cmd(coord[0]/640,coord[1]/480,0,1,1)#0.
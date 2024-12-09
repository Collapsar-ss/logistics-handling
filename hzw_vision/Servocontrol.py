    #底盘：中心127，放置45.5，编号1
    #升降：0-180，编号2         物料转盘抓取高度：105     抓取物料后抬升高度：35 （先缓慢到32，再到35）      物料盘放置抬起高度：51   地面放置高度：180   码垛高度：115
    #夹爪：最大70，闭合42.5，半闭合53 编号3
    #物料盘：第一个42,第二个112，第三个180


import serial
import time
class Servocontrol:
    def __init__(self):
        # 配置串口
        self.ser = serial.Serial("/dev/ttyAMA0", 9600)
        # 用于记录每个舵机上一次设置的角度，初始化为None
        self.last_angle_dict = {}
        self.step_size_dict = {
            1: 1,
            2: 0.75,
            3: 5,
            9: 0.5
        }
        # 进行机械臂初始化操作
        self.initialize_arm()
    def UARTServo(self, servonum, target_angle):
        if servonum < 1 or servonum > 16:
            raise ValueError("servonum_error")
        if target_angle < 0 or target_angle > 180:
            raise ValueError("target_angle_error")
        servonum = 64 + servonum
        step_size = self.step_size_dict.get(servonum, 1)
        # 如果是第一次设置该舵机角度，初始化为目标角度，否则用上一次角度
        current_angle = self.last_angle_dict.get(servonum, target_angle)
        self.last_angle_dict[servonum] = target_angle
        # 判断转动方向，确定步进步数
        step_count = int(abs(target_angle - current_angle) / step_size)
        step_direction = 1 if target_angle > current_angle else -1
        for _ in range(step_count):
            current_angle += step_size * step_direction
            date1 = int(current_angle / 100 + 48)
            date2 = int((current_angle % 100) / 10 + 48)
            date3 = int(current_angle % 10 + 48)
            cmd = bytearray([36, servonum, date1, date2, date3, 35])
            self.ser.write(cmd)
            time.sleep(0.008)  # 适当缩短每次步进的间隔时间，可调整
        # 最后再设置一次目标角度，确保最终能准确到达
        date1 = int(target_angle / 100 + 48)
        date2 = int((target_angle % 100) / 10 + 48)
        date3 = int(target_angle % 10 + 48)
        cmd = bytearray([36, servonum, date1, date2, date3, 35])
        self.ser.write(cmd)
        time.sleep(0.05)
    def initialize_arm(self):     
      #  完成机械臂的初始化操作，设置各个舵机到初始角度    
        self.UARTServo(1, 127)
        self.UARTServo(3, 70)
        self.UARTServo(2, 102)
        time.sleep(0.1)
        self.UARTServo(2, 105)
    def usual_arm(self):
        self.UARTServo(2,21)
        time.sleep(0.5)
        self.UARTServo(2,24)
        self.UARTServo(3,60)
        self.UARTServo(1, 47)
    def grab_1(self, color_id):
        if color_id == 1:          #对应红号色储物盘
            self.UARTServo(9, 36)
            # time.sleep(0.5)
        elif color_id == 2:        #对应绿号色储物盘
            self.UARTServo(9, 106)
            # time.sleep(0.5)
        elif color_id == 3:         #对应蓝色储物盘
            self.UARTServo(9, 178)
            # time.sleep(0.5)
        # 从转盘抓取物料到车上          
        self.UARTServo(3, 42.5)    
        self.UARTServo(2, 26)
        time.sleep(0.2)
        self.UARTServo(2, 30)
        self.UARTServo(1, 45)
        time.sleep(0.5)
        self.UARTServo(3, 53)
        self.UARTServo(2, 17)
        self.UARTServo(2, 20)
        self.UARTServo(1, 127)
        time.sleep(0.8)
        self.UARTServo(3, 70)
        self.UARTServo(2, 105)
        print("grab color",color_id ,"over")
    def put_1(self,color_id):
        if color_id == 1:          #对应红号色储物盘
            self.UARTServo(9, 36)
            time.sleep(0.5)
        elif color_id == 2:        #对应绿号色储物盘
            self.UARTServo(9, 106)
            time.sleep(0.5)
        elif color_id == 3:         #对应蓝色储物盘
            self.UARTServo(9, 180)
            time.sleep(0.5)
        self.usual_arm()
        self.UARTServo(2,48)
        self.UARTServo(3,42.5)
        self.UARTServo(2,27)
        time.sleep(0.5)
        self.UARTServo(2,30)
        self.UARTServo(1,127)
        self.UARTServo(2,174)
        self.initialize_arm()                                                                






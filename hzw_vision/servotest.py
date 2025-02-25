import serial
import time
from Servocontrol import Servocontrol
from Uart import Uart
# screen_serial = Uart('/dev/ttyUSB0',9600)
# order = "123+123"
# screen_serial.send_order2screen(order)
servo = Servocontrol()


servo.FilterServo(2,2100,3400,240)
time.sleep(0.4)
servo.PWMServo(16, 31)

time.sleep(0.1)
servo.FilterServo(2,5480,3400,200)
time.sleep(0.7)
servo.FilterServo(1,3635,1600,125)
time.sleep(2)
servo.FilterServo(2,5180,3400,150)
servo.turn_storage(1)
servo.PWMServo(16, 60)


# servo.PWMServo(16, 31)
# time.sleep(0.3)
# servo.FilterServo(2,5480,3400,240)
# time.sleep(0.2)
# servo.FilterServo(1,2048,1600,125)
# time.sleep(0.8)
# servo.FilterServo(2,3550,3400,240)
# time.sleep(1)
# servo.PWMServo(16, 60)
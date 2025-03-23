import serial
import time
from Servocontrol import Servocontrol
from Uart import Uart
# screen_serial = Uart('/dev/ttyUSB0',9600)
# order = "213+121"
# screen_serial.send_order2screen(order)
servo = Servocontrol()
servo.calibrate_center_position(2)
# servo.PWMServo(16, 50)
# servo.FilterServo(2,2100,3400,0)
# time.sleep(0.4)
# servo.PWMServo(16, 28)
# servo.FilterServo(2,2048,3400,200) 

# time.sleep(0.1)
# servo.turn_storage(2)
# servo.FilterServo(2,5260,3400,0)
# time.sleep(1)
# servo.FilterServo(1,3630,2400,200)
# time.sleep(1)

# servo.FilterServo(2,5880,3400,0)
# servo.PWMServo(16, 60)

# servo.PWMServo(16, 56)
# servo.initialize_arm()
# servo.detect_ring_HIGH_from_store()
# servo.detect_ring_LOW_from_store()
# servo.detect_LOW_to_ground()
# servo.detect_ring_LOW_from_ground()
# servo.detect_plate()
# servo.grab_from_plate()
# servo.grab_from_ground()
# servo.put_ground()
# # servo.put_plate()
# servo.hold_maduo_from_detect_HIGH()
# servo.detect_ring_HIGH_from_store()
# servo.maduo_down()
# servo.task_over()
# servo.PWMServo(16, 30)
# time.sleep(0.3)
# servo.FilterServo(2,6000,3400,0)
# time.sleep(0.2)
# servo.PWMServo(16, 56)

# servo.PWMServo(16, 30)
# servo.FilterServo(2,2440,3400,0)
# time.sleep(3)
# servo.PWMServo(16, 60)
# servo.FilterServo(2,5280,3400,0)
# servo.FilterServo(2,5680,3400,0)
# time.sleep(0.8)
# servo.FilterServo(1,3620,2800,200)
# servo.FilterServo(1,2048,2800,200)
# time.sleep(0.35)

# servo.FilterServo(2,2440,3400,200) 


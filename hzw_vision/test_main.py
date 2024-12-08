import cv2
import numpy as np
import serial
import time
import struct
from pyzbar.pyzbar import decode
from collections import Counter
import threading
from Servocontrol import Servocontrol
from Cameracontrol import Cameracontrol

def main():
    # color_cap = Cameracontrol(2, '/dev/ttyAMA2', 115200)#和stm32绑定串口
    code_cap = Cameracontrol(0, '/dev/ttyUSB0', 9600)#和串口屏绑定串口
    servocontrol = Servocontrol()

    color_id = []
    # update_thread = threading.Thread(target=color_cap.update)
    # update_thread.start()

    qr_data = code_cap.get_Qr()
    if qr_data:
        # 假设返回值格式固定类似"123+321"，提取数字部分作为颜色序号
        color_str = ""
        for char in qr_data:
            if char.isdigit():
                color_str += char
        # 按照每一位数字提取颜色序号并添加到color_id数组
        for digit in color_str:
            color_id.append(int(digit))
        print("提取到的颜色序号数组:", color_id)
        str_length = len(color_str)
        # 计算分割点，这里假设按中间位置分割（如果有更明确的分隔规则可调整）
        split_index = str_length // 2
        # 提取前半部分并转换为整数
        num1 = int(color_str[:split_index])
        # 提取后半部分并转换为整数
        num2 = int(color_str[split_index:])
        # color_cap.send_order(num1,num2)



    time.sleep(1)
    

    # color_cap.stop_update()
    # update_thread.join()
    # color_cap.release_resources()
    code_cap.release_resources()


if __name__ == "__main__":
    main()



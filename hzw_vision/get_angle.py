import cv2
import numpy as np
import serial  # 导入串口通信库
import time
import struct
last_theta =0
# 定义你提供的find_line函数
def find_line(color_cap1):
    ret, frame = color_cap1.read()
    ret, frame = color_cap1.read()  # 读取两次确保获取到最新的一帧
    cnt_line = 0
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    edges = cv2.Canny(gray, 50, 150, apertureSize=3)
    lines = cv2.HoughLines(edges, 1, np.pi / 180, threshold=150)  # 获取图中的直线
    cnt = 0
    sumTheta = 0
    averageTheta = 0
    global last_theta 
    if lines is not None:
        for line in lines:  # 遍历每一条线
            rho, theta = line[0]
            if ((np.abs(theta) >= 1.1) & (np.abs(theta) <= 2.2)):  # 选择一定角度范围的线（弧度）
                cnt = cnt + 1
                sumTheta = sumTheta + theta / 5.0
                a = np.cos(theta)
                b = np.sin(theta)
                x0 = a * rho
                y0 = b * rho
                x1 = int(x0 + 1000 * (-b))
                y1 = int(y0 + 1000 * (a))
                x2 = int(x0 - 1000 * (-b))
                y2 = int(y0 - 1000 * (a))
                cv2.line(gray, (x1, y1), (x2, y2), (0, 0, 255), 2)  # 绘制线条
    if not (cnt == 0):
        averageTheta = 5.0 * sumTheta / cnt  # 计算角度的平均值
        last_theta = averageTheta
    else:
        averageTheta = last_theta

    cv2.imshow("line", gray)  # 显示处理后的图像
    cv2.waitKey(1)
    return (averageTheta / np.pi) * 180 - 90  # 返回角度，转换为度并调整偏移量


# 创建视频捕获对象（从摄像头获取视频流）
color_cap1 = cv2.VideoCapture(0)  # 0表示默认的摄像头

if not color_cap1.isOpened():
    print("无法打开摄像头")
    exit()

# 配置串口通信参数
ser = serial.Serial(
    port='/dev/ttyAMA0',  # 根据实际情况修改串口设备名，树莓派上一般是 /dev/ttyAMA0
    baudrate=115200,  # 和STM32那边设置相同的波特率
    parity=serial.PARITY_NONE,
    stopbits=serial.STOPBITS_ONE,
    bytesize=serial.EIGHTBITS
)

if not ser.isOpen():
    print("无法打开串口")
    exit()

while True:
    # 调用find_line函数处理每一帧图像
    angle = find_line(color_cap1)
    print(angle)
    angle = int(angle*1000)
    
    angle_sent = angle + 26946
    x_sent =0
    y_sent =0
    taskId = 0
    state =0
    
    packed_angle =struct.pack('<h',angle_sent)
    packed_x =struct.pack('<h',x_sent)
    packed_y =struct.pack('<h',y_sent)
    packed_taskId =struct.pack('<h',taskId)
    packed_state =struct.pack('<h',state)
    identifier = bytes([0x01])
    end_indentifier = bytes([0xFF])
    date_to_send = identifier+packed_x+packed_y+packed_angle+packed_taskId+packed_state+end_indentifier
    ser.write(date_to_send)
    # 按 'q' 键退出循环
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break
    time.sleep(0.03)

color_cap1.release()
cv2.destroyAllWindows()
ser.close()  # 关闭串口
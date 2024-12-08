import serial
import time
import cv2
from pyzbar.pyzbar import decode

# 初始化全局变量，用于保存上次解码的数据内容（以列表形式存储条码数据）
last_data = []

# 串口配置
ser = serial.Serial('com3',9600  )

# 启动摄像头
result=ser.write("page page0".encode("utf-8"))
ser.write(bytes.fromhex('ff ff ff'))
# def print_state()
#def print_task(task):

#----------------------开启扫码摄像头，返回任务顺序order，并关闭摄像头--------------------
def get_Qr():
    cap = cv2.VideoCapture(0) #需根据实际修改设备序号
    if not cap.isOpened():
        print("无法打开摄像头")
        return None
    while True:
        ret = frame = 0
        while 1:
            ret, frame = cap.read()
            if ret:
                break
            print("无法读取摄像头图像")
            time.sleep(0.01)
            
        
        # 使用pyzbar库解码图像中的条码信息
        decoded_objects = decode(frame)
        # 遍历解码得到的条码对象
        for obj in decoded_objects:
            data = obj.data.decode('utf-8')
            data_to_send = "page0.t0.txt="+"\""+obj.data.decode('utf-8')+"\""
            
            ser.write(data_to_send.encode('utf-8'))  # 将字符串编码为字节类型后再写入串口
            ser.write(bytes.fromhex('ff ff ff'))
            # 如果成功解码到条码,则返回识别到的字符串数据
            return data
        if cv2.waitKey(10) & 0xFF == ord('q'):
            break
        # 查看扫码时的实时画面
        cv2.imshow('Camera Feed', frame)

    # 释放资源，关闭窗口并关闭摄像头
    cv2.destroyAllWindows()
    cap.release()



 
    

# def process_frame():
#     global last_data
#     ret, frame = cap.read()
#     if not ret:
#         print("无法读取摄像头图像")
#         return
#     cv2.imshow('code', frame)
#     current_data = decode(frame)
#     current_data_list = [obj.data.decode('utf-8') for obj in current_data]
#     if current_data_list!= last_data:
#         last_data = current_data_list
#         for obj in current_data:
#             print('条码数据:', obj.data.decode('utf-8'))
#             data_to_send = "page0.t0.txt="+"\""+obj.data.decode('utf-8')+"\""
#             print('data:',data_to_send)
#             ser.write(data_to_send.encode('utf-8'))  # 将字符串编码为字节类型后再写入串口
#             ser.write(bytes.fromhex('ff ff ff'))




data = get_Qr()
print(data)

ser.close()


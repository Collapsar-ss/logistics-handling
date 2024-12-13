import time
import serial
import struct
from Cameracontrol import Cameracontrol
import threading

class Uart:
    def __init__(self, serial_port, baudrate):
        """
        初始化Uart类的实例。

        参数:
            serial_port (str): 串口设备名，例如'/dev/ttyAMA0'
            baudrate (int): 串口通信的波特率，需和与之通信的设备（如STM32）设置相同，默认为115200。
       """    
        self.page = None    
        self.update_thread = None  # 用于记录当前开启的线程对象
        self.stop_event = None  # 用于控制线程停止的事件对象
        self.uart = serial.Serial(serial_port, baudrate, timeout=0.01)
        self.uart.reset_input_buffer()
        self.uart.reset_output_buffer()
        if not self.uart.isOpen():
            print("无法打开串口")
            raise ValueError("串口打开失败")

    def close(self):
        self.uart.close()

    def stm32_ready(self, wait=True):
        self.uart_send_command(task_id=99, param1=0, param2=0, wait=wait, timeout=99999)
        print(f"stm32 is ready")
    def send_order(self,order):
        """
        参数
        order(str)
        """
        num1 = int(order[0:3])
        num2 = int(order[4:7])
        identifier = bytes([0x01])
        end_indentifier = bytes([0xFF])     
        packed_num1 = struct.pack('>H', num1)
        packed_num2 = struct.pack('>H', num2)
        order_to_send = identifier+ packed_num1+ packed_num2+ end_indentifier  #比如123+321对应017b004101ff
        print("order_to_send:",order_to_send.hex())      #打印要发送的任务顺序
        self.uart.write(order_to_send)

    def send_cmd(self, x, y, z, taskid, state, wait=True, timeout=10):
        x_rounded = round(x, 3)
        y_rounded = round(y, 3)
        z_rounded = round(z, 3)
        print("x: ",x_rounded," y: ",y_rounded," z: ",z_rounded)

        # 再乘以1000
        x = int(x_rounded * 1000)
        y = int(y_rounded * 1000) 
        z = int(z_rounded * 1000)
        z =z+26946       
        if(z<=0):
            z = 0
        if(z>=65535):
            z=65535
        identifier = bytes([0x02])
        end_indentifier = bytes([0xFF])
        packed_x = struct.pack('>H', x)
        packed_y = struct.pack('>H', y)
        packed_z = struct.pack('>H', z)        
        packed_taskid = struct.pack('>B', taskid)
        packed_state = struct.pack('>B', state)
        cmd_to_send = identifier+ packed_x+ packed_y+ packed_z+ packed_taskid+ packed_state+ end_indentifier       
        print("cmd_to_send:",cmd_to_send.hex())   #打印要发送的指令
        self.uart.write(cmd_to_send)    
        # time.sleep(0.05)  # 避免单片机清零不及时
        # if wait is True:
        #     self.wait_for_32_ack(timeout, task_id)
    def update_color_center2stm(self, task_id, color_id, cam:Cameracontrol):
        while True:
            if self.stop_event and self.stop_event.is_set():  # 检查停止事件是否被设置
                break
            try:
                x, y= cam.update_color_center(color_id)
                z = cam.get_angle()

                if((x!=None)&(z!=None)):
                    self.send_cmd(x, y, z, task_id, 0)

                # self.send_cmd2screen(x,y,0,task_id,0)
                # time.sleep(0.5)
            except Exception as e:
                print(f"更新坐标线程发生错误: {e}")
                continue

    def start_update(self, task_id, color_id, cam:Cameracontrol):
        """
        开启一个线程不断获取指定颜色的坐标并发给stm32(根据taskid不同发送的taskid也不同)
        参数：
            当下任务，目标颜色
        """
        if self.update_thread and self.update_thread.is_alive():
            self.stop_update()  # 如果已有线程在运行且未结束，先停止它

        self.stop_event = threading.Event()  # 创建停止事件对象
        update_thread = threading.Thread(target=self.update_color_center2stm, args=(task_id, color_id, cam))
        update_thread.start()
        self.update_thread = update_thread  # 记录当前开启的线程
    def stop_update(self,cam:Cameracontrol):
        """
        停止当前开启的线程
        """
        cam.close_windows()
        if self.stop_event:
            self.stop_event.set()  # 设置停止事件，让线程内循环结束
        if self.update_thread and self.update_thread.is_alive():
            self.update_thread.join()  # 等待线程结束
            self.update_thread = None  # 重置线程记录
            self.stop_event = None  # 重置停止事件对象

    def send_order2screen(self,order):
        """
        发送任务顺序到串口屏
        参数：
            字符串任务顺序如“123+321"
        """
        if(self.page!="page 0"):
            self.page ="page 0"
            self.uart.write(self.page.encode('utf-8'))
            self.uart.write(bytes.fromhex('ff ff ff'))

        order_to_send = "page0.t0.txt=" + "\"" + order + "\""
        self.uart.write(order_to_send.encode('utf-8'))
        self.uart.write(bytes.fromhex('ff ff ff'))    

    def send_cmd2screen(self, x, y, z, taskid, state):
        """
        发送任务状态到串口屏
        xyz均为三位小数
        """
        x = round(x, 3)
        y = round(y, 3)
        if(self.page!="page 1"):
            self.page ="page 1"
            self.uart.write(self.page.encode('utf-8'))
            self.uart.write(bytes.fromhex('ff ff ff'))

        x_to_send = "page1.t1.txt="+ "\"" +str(x)+ "\""
        self.uart.write(x_to_send.encode('utf-8'))
        self.uart.write(bytes.fromhex('ff ff ff'))

        y_to_send = "page1.t3.txt="+ "\"" +str(y)+ "\""
        self.uart.write(y_to_send.encode('utf-8'))
        self.uart.write(bytes.fromhex('ff ff ff'))

        z_to_send = "page1.t5.txt="+ "\"" +str(z)+ "\""
        self.uart.write(z_to_send.encode('utf-8'))
        self.uart.write(bytes.fromhex('ff ff ff'))

        taskid_to_send = "page1.t7.txt="+ "\"" +str(taskid)+ "\""
        self.uart.write(taskid_to_send.encode('utf-8'))
        self.uart.write(bytes.fromhex('ff ff ff'))

        state_to_send = "page1.t9.txt="+ "\"" +str(state)+ "\""
        self.uart.write(state_to_send.encode('utf-8'))
        self.uart.write(bytes.fromhex('ff ff ff'))

    
    def wait_for_32_ack(self, timeout=10, *args, **kwargs):
        """
        等待stm32回复。

        参数:
            。
        """
        time_begin = time.time()
        time_end = time_begin + timeout
        task = list(args)
        while task:
            if time.time() >= time_end:
                print("time out")
                break
            if self.uart.in_waiting() >= 2:
                rx_buf = self.uart.read(2).decode("utf-8")
                ack = int(rx_buf)
                if ack in task:
                    print(f"get  {ack}")
                    task.remove(ack)

            else:
                time.sleep(0.02)
        print(f"get ack {args}")

    # def car_move_xy_cm(self, x, y, wait=True):
    #     print(f"car X{x} Y{y}")
    #     self.uart_send_command(task_id=1, param1=x, param2=y, wait=wait)

    # def car_move_xy_mm(self, x, y, wait=True):
    #     print(f"car X{x} Y{y}")
    #     self.uart_send_command(task_id=9, param1=x, param2=y, wait=wait)

    # def car_move_calibration(self, wait=True):
    #     print(f"car_move_calibration")
    #     self.uart_send_command(task_id=7, param1=0, param2=0, wait=wait)

    # def car_move_interval(self, length, wait=True):
    #     print(f"car length{length}")
    #     self.car_move_xy_mm(0, 150 * length, wait=wait)

    # def car_move_angle(self, angle, wait=True):
    #     print(f"car angle{angle}")
    #     self.uart_send_command(task_id=2, param1=angle, param2=0, wait=wait)

    # #  高位0 低位1
    # #  内位0 外位1

    # def arm_move_height(self, height, wait=True):
    #     print(f"arm height{height}")
    #     height = 0 if height == "high" else 1
    #     self.uart_send_command(task_id=3, param1=height, param2=0, wait=wait)

    # def arm_move_angle(self, angle, wait=True):
    #     print(f"car angle{angle}")
    #     angle = 1 if angle == "out" else 0
    #     self.uart_send_command(task_id=4, param1=angle, param2=0, wait=wait)

    # def arm_upload(self, disc_id, height, wait=True):
    #     print(f"arm upload{disc_id}")
    #     height = 1 if height == "high" else 0
    #     self.uart_send_command(task_id=5, param1=disc_id, param2=height, wait=wait)

    # def arm_download(self, disc_id, height, wait=True):
    #     print(f"arm download{height}")
    #     height = 1 if height == "high" else 0

    #     self.uart_send_command(task_id=6, param1=disc_id, param2=height, wait=wait)

    # def send_lcd_tasks(self, task_list0, task_list1, wait=True):

    #     task0 = task_list0[0] * 100 + task_list0[1] * 10 + task_list0[2]
    #     task1 = task_list1[0] * 100 + task_list1[1] * 10 + task_list1[2]
    #     print(f"arm send_lcd_tasks{task0}+{task1}")
    #     self.uart_send_command(task_id=8, param1=task0, param2=task1, wait=wait)

#




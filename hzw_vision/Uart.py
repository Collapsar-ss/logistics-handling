import time
import serial
import struct


class Uart:
    def __init__(self, serial_port, baudrate):
        """
        初始化Uart类的实例。

        参数:
            serial_port (str): 串口设备名，例如'/dev/ttyAMA0'
            baudrate (int): 串口通信的波特率，需和与之通信的设备（如STM32）设置相同，默认为115200。
       """        
    
        self.uart = serial.Serial(serial_port, baudrate, timeout=0.01)
        if not self.uart.isOpen():
            print("无法打开串口")
            raise ValueError("串口打开失败")

    def close(self):
        self.uart.close()

    def stm32_ready(self, wait=True):
        self.uart_send_command(task_id=99, param1=0, param2=0, wait=wait, timeout=99999)
        print(f"stm32 is ready")
    def send_order(self,order):
        num1 = int(order[0:3])
        num2 = int(order[4:7])
        identifier = bytes([0x01])
        end_indentifier = bytes([0xFF])     
        packed_num1 = struct.pack('<H', num1)
        packed_num2 = struct.pack('<H', num2)
        order_to_send = (identifier+ packed_num1+ packed_num2+ end_indentifier).hex()  #比如123+321对应017b004101ff
        print("order_to_send:",order_to_send)      #打印要发送的任务顺序
        self.uart.write(order_to_send)

    def send_cmd(self, x, y, z, taskid, state, wait=True, timeout=10):
        x_rounded = round(x, 3)
        y_rounded = round(y, 3)
        # 再乘以1000
        x = int(x_rounded * 1000)
        y = int(y_rounded * 1000)        
        identifier = bytes([0x01])
        end_indentifier = bytes([0xFF])
        packed_x = struct.pack('<H', x)
        packed_y = struct.pack('<H', y)
        packed_z = struct.pack('<H', z)        
        packed_taskid = struct.pack('<H', taskid)
        packed_state = struct.pack('<H', state)
        cmd_to_send = (identifier+ packed_x+ packed_y+ packed_z+ packed_taskid+ packed_state+ end_indentifier).hex()       
        print("cmd_to_send:",cmd_to_send)   #打印要发送的指令
        self.uart.write(cmd_to_send)    
        time.sleep(0.1)  # 避免单片机清零不及时
        # if wait is True:
        #     self.wait_for_32_ack(timeout, task_id)
    def send_order2screen(self,order):
        """
        发送任务顺序到串口屏
        参数：
            字符串任务顺序如“123+321"
        """
        page0 = "page 0"
        self.uart.write(page0.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))
        order_to_send = "page0.t0.txt=" + "\"" + order + "\""
        self.uart.write(order_to_send.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))    


    def send_cmd2screen(self, x, y, z, taskid, state):
        """
        发送任务状态到串口屏
        xyz均为三位小数
        """
        page1 ="page 1"
        self.uart.write(page1.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))

        x_to_send = "page1.t1.txt="+ "\"" +str(x)+ "\""
        self.ser.write(x_to_send.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))

        y_to_send = "page1.t3.txt="+ "\"" +str(y)+ "\""
        self.ser.write(y_to_send.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))

        z_to_send = "page1.t5.txt="+ "\"" +str(z)+ "\""
        self.ser.write(z_to_send.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))

        taskid_to_send = "page1.t7.txt="+ "\"" +str(taskid)+ "\""
        self.ser.write(taskid_to_send.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))

        state_to_send = "page1.t9.txt="+ "\"" +str(state)+ "\""
        self.ser.write(state_to_send.encode('utf-8'))
        self.ser.write(bytes.fromhex('ff ff ff'))

    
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

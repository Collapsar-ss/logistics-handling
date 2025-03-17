import cv2
import numpy as np
import serial
import time
import struct
from pyzbar.pyzbar import decode
from collections import Counter
import threading


class Cameracontrol:
    def __init__(self,cam_mode):
        """
        初始化Cameracontrol类的实例。

        参数:
            cam_mode (int): 摄像头类型，0为颜色摄像头，1为扫码摄像头。

       """
        self.frame=None
        if cam_mode == 0:
            try:
                self.cap = cv2.VideoCapture(0,cv2.CAP_DSHOW) 
                if not self.cap.isOpened():
                    raise ValueError("camera not open")
                self.cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc('M', 'J', 'P', 'G')) 
                # self.cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
                # self.cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)  
                for _ in range(5):
                    ret, _ = self.cap.read()
                    time.sleep(0.1)
            except Exception as e:
                print(f"camera init error: {e}")
                raise

            # for camera_index in range(1,10):
            #     self.cap = cv2.VideoCapture(camera_index,cv2.CAP_V4L2)
            #     self.cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc('M', 'J', 'P', 'G'))

            #     if self.cap.isOpened():
            #         print(f"成功打开color摄像头,序号为: {camera_index}")
            #         break
            #     else:
            #         self.cap.release()
            # else:
            #     raise ValueError("没有找到可以打开的摄像头设备")
            
        elif(cam_mode ==1):
            from picamera2 import Picamera2
        #打开二维码摄像头
            self.Csi_cam = Picamera2(0)
            
            camera_config = self.Csi_cam.create_preview_configuration(
               main={"size": (1640,1232)},
               buffer_count=4)
            self.Csi_cam.configure(camera_config)

            
        self.last_theta = 0
        # self.current_x = None
        # self.current_y = None
        # self.still_flag = None
        # self.current_color_id = None
    def close_cam(self):
        self.cap.release()
    def close_windows(self):
        """
        释放摄像头资源，并关闭相关的图像显示窗口。
        """
        cv2.destroyAllWindows()
    def update_color_center(self,color):
        """
        更新目标颜色中心的坐标。
        参数：
            color(int)
        返回值：(x,y)
        """
        color_coords, found_flag, _ = self.get_color_center(color,duration=0.05,still_threshold=1,MIN_AREA=13000,MAX_AREA=40000)#30000
        if(found_flag):
            #更新颜色坐标
            return color_coords
        else:
            return None,None
    def non_max_suppression(slef,boxes, scores, threshold):
        """
        非极大值抑制函数

        参数:
        boxes (numpy.ndarray): 边界框数组，形状为 (N, 4)，其中N是边界框的数量，每个边界框的格式为 [x1, y1, x2, y2]
        scores (numpy.ndarray): 对应边界框的得分数组，形状为 (N,)
        threshold (float): 抑制的阈值，当重叠度大于该阈值时，抑制得分较低的框

        返回:
        keep (list): 保留的边界框索引列表
        """
        if len(boxes) == 0:
            return []

        x1 = boxes[:, 0]
        y1 = boxes[:, 1]
        x2 = boxes[:, 2]
        y2 = boxes[:, 3]

        areas = (x2 - x1 + 1) * (y2 - y1 + 1)
        order = scores.argsort()[::-1]

        keep = []
        while len(order) > 0:
            i = order[0]
            keep.append(i)

            xx1 = np.maximum(x1[i], x1[order[1:]])
            yy1 = np.maximum(y1[i], y1[order[1:]])
            xx2 = np.minimum(x2[i], x2[order[1:]])
            yy2 = np.minimum(y2[i], y2[order[1:]])

            w = np.maximum(0, xx2 - xx1 + 1)
            h = np.maximum(0, yy2 - yy1 + 1)

            overlap = (w * h) / areas[order[1:]]

            inds = np.where(overlap <= threshold)[0]
            order = order[inds + 1]

        return keep    
    def get_angle(self):
        """
        从摄像头获取图像帧，检测图像中的直线并返回角度信息。

        返回:
            float: 经过处理后的直线角度信息（单位：度）。
        """
        ret, frame = self.cap.read()
        ret, frame = self.cap.read()  # 读取两次确保获取到最新的一帧

        cnt_line = 0
        gray = cv2.cvtColor( frame, cv2.COLOR_BGR2GRAY)
        edges = cv2.Canny(gray, 50, 150, apertureSize=3)
        lines = cv2.HoughLines(edges, 1, np.pi / 180, threshold=150)  # 获取图中的直线
        cnt = 0
        sumTheta = 0
        averageTheta = 0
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
            self.last_theta = averageTheta
        else:
            averageTheta = self.last_theta

        # cv2.imshow("line", gray)  # 显示处理后的图像
        # cv2.waitKey(1)
        return (averageTheta / np.pi) * 180 - 90  # 返回角度，转换为度并调整偏移量
    def get_Qr(self):
        """
        使用类中初始化的摄像头开启扫码，返回识别到的二维码字符串数据。

        返回:
            str: 识别到的二维码字符串数据，如果未识别到则返回None。
        """   
        self.Csi_cam.start()
        print("识别二维码----")
        while True:
            image_array = self.Csi_cam.capture_array()
            image_array = self.Csi_cam.capture_array()
            image_array = self.Csi_cam.capture_array()

            if len(image_array.shape) != 3:
                print("CSI摄像头开启失败")
                time.sleep(0.01)
                continue    
            frame = cv2.cvtColor(image_array, cv2.COLOR_RGB2BGR)
            alpha = 1.2  # 调整对比度
            beta = 10    # 调整亮度
            frame = cv2.convertScaleAbs(frame, alpha=alpha, beta=beta)
            # 使用pyzbar库解码图像中的条码信息    
            # ret, frame = self.cap.read()
            # if not ret or frame is None:
            #     print("Failed to grab frame")
            #     return None, None, None, 0 
            gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
            blurred = cv2.GaussianBlur(gray, (5, 5), 0)
            thresh = cv2.adaptiveThreshold(blurred, 255, 
            cv2.ADAPTIVE_THRESH_GAUSSIAN_C, 
            cv2.THRESH_BINARY, 11, 2)     
            decoded_objects = decode(frame)
            if not decoded_objects:
                decoded_objects = decode(gray)
            if not decoded_objects:
                decoded_objects = decode(thresh)
            # 遍历解码得到的条码对象            
            for obj in decoded_objects:
                data = obj.data.decode('utf-8')
                self.Csi_cam.stop()
                self.close_windows()
                # 如果成功解码到条码，则返回识别到的字符串数据
                return data
            # 查看扫码时的实时画面
            cv2.imshow('Camera Feed', frame)
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break

        return None
    def get_center(self, duration=0.5, still_threshold=2, MIN_AREA=16000, MAX_AREA=38000):
        """
        得到颜色块的坐标和静止状态
        返回：
            颜色坐标字典，画了框的图像，found_flag, still_flag
        """
        # 颜色阈值定义
        dim_red_min = [0, 60, 60]
        dim_red_max = [13, 255, 255]
        dim_red_min1 = [160, 50, 50]
        dim_red_max1 = [180, 255, 255]
        dim_green_min = [39, 40, 55]
        dim_green_max = [95, 255, 250]
        dim_blue_min = [100, 60, 60]
        dim_blue_max = [124, 255, 255]

        start_time = time.time()
        color_coords_dict = {
            "red": [],
            "green": [],
            "blue": []
        }
        ret, frame = self.cap.read()

        if not ret or frame is None:
            print("Failed to grab frame_1")
            return None, None, None, 0     
        while time.time() - start_time < duration:
            ret, frame = self.cap.read()

            if not ret or frame is None:
                print("Failed to grab frame_2")
                return None, None, None, 0

            frame = cv2.resize(frame, (640, 480))  # 设置分辨率
            hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

            # 创建颜色掩膜并处理红色物块
            red_mask1 = cv2.inRange(hsv, np.array(dim_red_min), np.array(dim_red_max))
            red_mask2 = cv2.inRange(hsv, np.array(dim_red_min1), np.array(dim_red_max1))
            red_mask = cv2.bitwise_or(red_mask1, red_mask2)

            # 应用高斯滤波
            red_blurred = cv2.GaussianBlur(red_mask, (5, 5), 0)

            # 应用形态学操作增强
            red_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3))
            red_opened = cv2.morphologyEx(red_blurred, cv2.MORPH_OPEN, red_kernel)
            red_closed = cv2.morphologyEx(red_opened, cv2.MORPH_CLOSE, red_kernel)
            # 查找红色物块轮廓
            red_contours, _ = cv2.findContours(red_closed, method=cv2.RETR_TREE, mode=cv2.CHAIN_APPROX_NONE)
            red_boxes = []
            red_scores = []
            for cnt in red_contours:
                area = cv2.contourArea(cnt)
                # print("red_area:",area)
                # 计算轮廓的周长
                if (MIN_AREA < area < MAX_AREA) :  # 过滤小和大的轮廓，并确保轮廓接近圆形
                    x, y, w, h = cv2.boundingRect(cnt)
                    x_center = (x + w / 2) / 640
                    y_center = (y + h / 2) / 480
                    color_coords_dict["red"].append((x_center, y_center))

                    # 绘制轮廓而不是矩形框
                    cv2.drawContours(frame, [cnt], 0, (0, 0, 255), 2)
                    
                    # # 在轮廓中心绘制小十字
                    # cross_length = 5
                    # cv2.line(frame, (int(x_center * 640 - cross_length), int(y_center * 480)),
                    #          (int(x_center * 640 + cross_length), int(y_center * 480)), (0, 0, 255), 1)
                    # cv2.line(frame, (int(x_center * 640), int(y_center * 480 - cross_length)),
                    #          (int(x_center * 640), int(y_center * 480 + cross_length)), (0, 0, 255), 1)

            # 创建颜色掩膜并处理绿色物块
            green_mask = cv2.inRange(hsv, np.array(dim_green_min), np.array(dim_green_max))
            # 应用高斯滤波
            # green_blurred = cv2.GaussianBlur(green_mask, (5, 5), 0)
            #双边滤波
            bilateral_filtered_img = cv2.bilateralFilter(green_mask, 5, 20, 75)
            kernel = np.array([[-1, -1, -1], [-1, 9, -1], [-1, -1, -1]])
            sharpened_image = cv2.filter2D(bilateral_filtered_img, -1, kernel)
            # 应用形态学操作增强
            green_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (2, 2))
            # green_kernel_2 = cv2.getStructuringElement(cv2.MORPH_RECT, (4, 4))

            # green_opened = cv2.morphologyEx(sharpened_image, cv2.MORPH_OPEN, green_kernel)
            green_closed = (cv2.morphologyEx(sharpened_image, cv2.MORPH_CLOSE, green_kernel))
            # green_closed = (cv2.morphologyEx(green_closed, cv2.MORPH_CLOSE, green_kernel_2))
            # 查找绿色物块轮廓
            green_contours, _ = cv2.findContours(green_closed, method=cv2.RETR_TREE, mode=cv2.CHAIN_APPROX_NONE)

            green_boxes = []
            green_scores = []
            for cnt in green_contours:
                area = cv2.contourArea(cnt)
                # print("green_area:",area)
                if MIN_AREA < area < MAX_AREA:  # 过滤小和大的轮廓
                    x, y, w, h = cv2.boundingRect(cnt)
                    x_center = (x + w / 2) / 640
                    y_center = (y + h / 2) / 480
                    color_coords_dict["green"].append((x_center, y_center))
                    cv2.drawContours(frame, [cnt], 0, (0, 0, 255), 2)
                    
                    # 在轮廓中心绘制小十字
                    # cross_length = 5
                    # cv2.line(frame, (int(x_center * 640 - cross_length), int(y_center * 480)),
                    #          (int(x_center * 640 + cross_length), int(y_center * 480)), (0, 0, 255), 1)
                    # cv2.line(frame, (int(x_center * 640), int(y_center * 480 - cross_length)),
                    #          (int(x_center * 640), int(y_center * 480 + cross_length)), (0, 0, 255), 1)
                    green_boxes.append([x, y, x + w, y + h])
                    green_scores.append(area)

            green_keep = self.non_max_suppression(np.array(green_boxes), np.array(green_scores), 0.5)
            for i in green_keep:
                x, y, xw, yh = green_boxes[i]
                # cv2.rectangle(frame, (x, y), (xw, yh), (0, 128, 0), 2)

                # 在绿色物块中心绘制小十字
                x_center = (x + xw) / 2
                y_center = (y + yh) / 2
                cross_length = 5
                # cv2.line(frame, (int(x_center - cross_length), int(y_center)),
                #          (int(x_center + cross_length), int(y_center)), (0, 0, 255), 1)
                # cv2.line(frame, (int(x_center), int(y_center - cross_length)),
                #          (int(x_center), int(y_center + cross_length)), (0, 0, 255), 1)

            # 创建颜色掩膜并处理蓝色物块
            blue_mask = cv2.inRange(hsv, np.array(dim_blue_min), np.array(dim_blue_max))

            # 应用高斯滤波
            blue_blurred = cv2.GaussianBlur(blue_mask, (5, 5), 0)

            # 应用形态学操作增强
            blue_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3))
            blue_opened = (cv2.morphologyEx(blue_blurred, cv2.MORPH_OPEN, blue_kernel))
            blue_closed = (cv2.morphologyEx(blue_opened, cv2.MORPH_CLOSE, blue_kernel))
            # cv2.imshow("blue", blue_closed)
            # cv2.imshow("red", red_closed)
            # cv2.imshow("green", green_closed)
            # 查找蓝色物块轮廓
            blue_contours, _ = cv2.findContours(blue_closed, method=cv2.RETR_TREE, mode=cv2.CHAIN_APPROX_SIMPLE)
            blue_boxes = []
            blue_scores = []
            for cnt in blue_contours:
                area = cv2.contourArea(cnt)
                # print("blue_area:",area)

                if MIN_AREA < area < MAX_AREA:  # 过滤小和大的轮廓
                    x, y, w, h = cv2.boundingRect(cnt)
                    x_center = (x + w / 2) / 640
                    y_center = (y + h / 2) / 480
                    color_coords_dict["blue"].append((x_center, y_center))
                    cv2.drawContours(frame, [cnt], 0, (0, 0, 255), 2)
                    
                    # # 在轮廓中心绘制小十字
                    # cross_length = 5
                    # cv2.line(frame, (int(x_center * 640 - cross_length), int(y_center * 480)),
                    #          (int(x_center * 640 + cross_length), int(y_center * 480)), (0, 0, 255), 1)
                    # cv2.line(frame, (int(x_center * 640), int(y_center * 480 - cross_length)),
                    #          (int(x_center * 640), int(y_center * 480 + cross_length)), (0, 0, 255), 1)
                    blue_boxes.append([x, y, x + w, y + h])
                    blue_scores.append(area)

            blue_keep = self.non_max_suppression(np.array(blue_boxes), np.array(blue_scores), 0.5)
            for i in blue_keep:
                x, y, xw, yh = blue_boxes[i]
                # cv2.rectangle(frame, (x, y), (xw, yh), (255, 0, 0), 2)

                # 在蓝色物块中心绘制小十字
                x_center = (x + xw) / 2
                y_center = (y + yh) / 2
                cross_length = 5
                # cv2.line(frame, (int(x_center - cross_length), int(y_center)),
                #          (int(x_center + cross_length), int(y_center)), (0, 0, 255), )
                # cv2.line(frame, (int(x_center), int(y_center - cross_length)),
                #          (int(x_center), int(y_center + cross_length)), (0, 0, 255), 1)

            # cv2.imshow("Processed Frame", frame)
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break

        # 用于存储每种颜色坐标平均值的字典
        average_coords_dict = {}
        for color, coords in color_coords_dict.items():
            if coords:
                # 分别提取x坐标和y坐标的列表
                x_coords = [coord[0] for coord in coords]
                y_coords = [coord[1] for coord in coords]
                # 计算x坐标和y坐标的平均值
                avg_x = sum(x_coords) / len(x_coords)
                avg_y = sum(y_coords) / len(y_coords)
                average_coords_dict[color] = (avg_x, avg_y)
                cv2.line(frame, (int(avg_x * 640 - cross_length), int(avg_y * 480)),
                (int(avg_x * 640 + cross_length), int(avg_y * 480)), (0, 0, 255), 1)
                cv2.line(frame, (int(avg_x * 640), int(avg_y * 480 - cross_length)),
                (int(avg_x * 640), int(avg_y * 480 + cross_length)), (0, 0, 255), 1)     

        # 判断有没有识别到
        found_flag = 0
        for color, coords in color_coords_dict.items():
            if coords:
                found_flag = 1
                break

        # 统计每种颜色物块坐标的出现次数
        for color, coords in color_coords_dict.items():
            if coords:
                coord_counter = Counter(coords)
                color_coords_dict[color] = coord_counter.most_common()

        # 判断物块是否静止
        still_flag = 0
        for color, coord_count_list in color_coords_dict.items():
            if coord_count_list:
                most_common_coord, count = coord_count_list[0]
                if count >= still_threshold:
                    still_flag = 1

        return average_coords_dict, frame, found_flag, still_flag

    def get_closest_center(self, target_coord, duration=0.15,still_threshold=2, MIN_AREA=15000, MAX_AREA=39000):
        """
        得到离目标位置最近的色块颜色和坐标
        返回：
            颜色(int),坐标(x,y),found_flag,still_flag
        """
        color_mapping = {
            "red":1,
            "green": 2,
            "blue": 3
        }
        color_coords_dict, frame, found_flag, still_flag = self.get_center(duration, still_threshold, MIN_AREA, MAX_AREA)
        closest_color = None
        cv2.imshow("cloest",frame)
        cv2.waitKey(1)
        closest_distance = float('inf')
        if found_flag:
            for color, coord in color_coords_dict.items():
                distance = np.sqrt((coord[0] - target_coord[0]) ** 2 + (coord[1] - target_coord[1]) ** 2)
                if distance < closest_distance:
                    closest_distance = distance
                    closest_color = color
            if closest_color:
                # self.close_windows()
                return color_mapping.get(closest_color), color_coords_dict[closest_color], found_flag, still_flag
                
        else:
            return None, None, found_flag, still_flag

    def get_color_center(self, color_id, duration=0.5, still_threshold=2, MIN_AREA=16000, MAX_AREA=38000):
        """
        获取指定颜色的中心坐标及相关标志

        参数:
        color_id (int): 指定的颜色标识，取值为1（表示红色）、2（表示绿色）、3（表示蓝色）
        duration (float): 采集图像帧的持续时间，默认值为0.5秒
        still_threshold (int): 判断物块静止的阈值，默认值为2

        返回:
        包含指定颜色的坐标列表（如果检测到指定颜色）、found_flag（是否检测到指定颜色）、still_flag（是否有静止物块）
        """
        color_coords_dict, frame, found_flag, still_flag = self.get_center(duration, still_threshold, MIN_AREA, MAX_AREA)
        if(frame is not None):
            cv2.imshow("colorcenter",frame)
            cv2.waitKey(1)
        color_mapping = {
            1: "red",
            2: "green",
            3: "blue"
        }
        target_color = color_mapping.get(color_id)
        target_coords = []
        if found_flag:
            # 检查映射后的指定颜色是否在字典中且有对应的坐标数据
            if target_color in color_coords_dict and color_coords_dict[target_color]:
                target_coords = color_coords_dict[target_color]
                found_flag = 1
            else:
                found_flag = 0
        return target_coords, found_flag, still_flag
    
# color_cam =Cameracontrol(0)
# while(True):

#     color_cam.get_center(MIN_AREA=10000,MAX_AREA=30000)



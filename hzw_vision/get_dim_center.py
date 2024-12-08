import cv2
import numpy as np
import time
from collections import Counter


# 颜色阈值定义
dim_red_min = [0, 60, 60]
dim_red_max = [13, 255, 255]
dim_red_min1 = [160, 50, 50]
dim_red_max1 = [180, 255, 255]
dim_green_min = [45, 60, 60]
dim_green_max = [95, 255, 250]
dim_blue_min = [100, 60,  60]
dim_blue_max = [124, 255, 255]
MIN_AREA = 16000
MAX_AREA = 36000


def non_max_suppression(boxes, scores, threshold):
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


def get_center(color_cap, duration=0.5, still_threshold=2, MIN_AREA= 16000, MAX_AREA= 36000):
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
    dim_green_min = [45, 60, 60]
    dim_green_max = [95, 255, 250]
    dim_blue_min = [100, 60,  60]
    dim_blue_max = [124, 255, 255]
    MIN_AREA = 16000
    MAX_AREA = 36000
    start_time = time.time()
    color_coords_dict = {
        "red": [],
        "green": [],
        "blue": []
    }

    while time.time() - start_time < duration:
        ret, frame = color_cap.read()

        if not ret or frame is None:
            print("Failed to grab frame")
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
        red_contours, _ = cv2.findContours(red_closed, method=cv2.RETR_TREE, mode=cv2.CHAIN_APPROX_SIMPLE)
        red_boxes = []
        red_scores = []
        for cnt in red_contours:
            area = cv2.contourArea(cnt)
            if MIN_AREA < area < MAX_AREA:  # 过滤小和大的轮廓
                x, y, w, h = cv2.boundingRect(cnt)
                x_center = (x + w / 2)/640
                y_center = (y + h / 2)/480
                color_coords_dict["red"].append((x_center, y_center))

                red_boxes.append([x, y, x + w, y + h])
                red_scores.append(area)

        red_keep = non_max_suppression(np.array(red_boxes), np.array(red_scores), 0.5)
        for i in red_keep:
            x, y, xw, yh = red_boxes[i]
            cv2.rectangle(frame, (x, y), (xw, yh), (0, 0, 255), 2)

            # 在红色物块中心绘制小十字
            x_center = (x + xw) / 2
            y_center = (y + yh) / 2
            cross_length = 5
            cv2.line(frame, (int(x_center - cross_length), int(y_center)),
                     (int(x_center + cross_length), int(y_center)), (0, 0, 255), 1)
            cv2.line(frame, (int(x_center), int(y_center - cross_length)),
                     (int(x_center), int(y_center + cross_length)), (0, 0, 255), 1)

        # 创建颜色掩膜并处理绿色物块
        green_mask = cv2.inRange(hsv, np.array(dim_green_min), np.array(dim_green_max))

        # 应用高斯滤波
        green_blurred = cv2.GaussianBlur(green_mask, (5, 5), 0)

        # 应用形态学操作增强
        green_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (3,3))
        green_opened = cv2.morphologyEx(green_blurred, cv2.MORPH_OPEN, green_kernel)
        green_closed = (cv2.morphologyEx(green_opened, cv2.MORPH_CLOSE, green_kernel))
        # 查找绿色物块轮廓
        green_contours, _ = cv2.findContours(green_closed, method=cv2.RETR_TREE, mode=cv2.CHAIN_APPROX_SIMPLE)

        green_boxes = []
        green_scores = []
        for cnt in green_contours:
            area = cv2.contourArea(cnt)
            if MIN_AREA < area < MAX_AREA:  # 过滤小和大的轮廓
                x, y, w, h = cv2.boundingRect(cnt)
                x_center = (x + w / 2)/640
                y_center = (y + h / 2)/480
                color_coords_dict["green"].append((x_center, y_center))

                green_boxes.append([x, y, x + w, y + h])
                green_scores.append(area)

        green_keep = non_max_suppression(np.array(green_boxes), np.array(green_scores), 0.5)
        for i in green_keep:
            x, y, xw, yh = green_boxes[i]
            cv2.rectangle(frame, (x, y), (xw, yh), (0, 128, 0), 2)

            # 在绿色物块中心绘制小十字
            x_center = (x + xw) / 2
            y_center = (y + yh) / 2
            cross_length = 5
            cv2.line(frame, (int(x_center - cross_length), int(y_center)),
                     (int(x_center + cross_length), int(y_center)), (0, 0, 255), 1)
            cv2.line(frame, (int(x_center), int(y_center - cross_length)),
                     (int(x_center), int(y_center + cross_length)), (0, 0, 255), 1)

        # 创建颜色掩膜并处理蓝色物块
        blue_mask = cv2.inRange(hsv, np.array(dim_blue_min), np.array(dim_blue_max))

        # 应用高斯滤波
        blue_blurred = cv2.GaussianBlur(blue_mask, (5, 5), 0)

        # 应用形态学操作增强
        blue_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3))
        blue_opened = (cv2.morphologyEx(blue_blurred, cv2.MORPH_OPEN, blue_kernel))
        blue_closed = (cv2.morphologyEx(blue_opened, cv2.MORPH_CLOSE, blue_kernel))
        # cv2.imshow("blue",blue_closed)
        # cv2.imshow("red",red_closed)        
        # cv2.imshow("green",green_closed)
        # 查找蓝色物块轮廓
        blue_contours, _ = cv2.findContours(blue_closed, method=cv2.RETR_TREE, mode=cv2.CHAIN_APPROX_SIMPLE)
        blue_boxes = []
        blue_scores = []
        for cnt in blue_contours:
            area = cv2.contourArea(cnt)
            if MIN_AREA < area < MAX_AREA:  # 过滤小和大的轮廓
                x, y, w, h = cv2.boundingRect(cnt)
                x_center = (x + w / 2)/640
                y_center = (y + h / 2)/480
                color_coords_dict["blue"].append((x_center, y_center))

                blue_boxes.append([x, y, x + w, y + h])
                blue_scores.append(area)

        blue_keep = non_max_suppression(np.array(blue_boxes), np.array(blue_scores), 0.5)
        for i in blue_keep:
            x, y, xw, yh = blue_boxes[i]
            cv2.rectangle(frame, (x, y), (xw, yh), (255, 0, 0), 2)

            # 在蓝色物块中心绘制小十字
            x_center = (x + xw) / 2
            y_center = (y + yh) / 2
            cross_length = 5
            cv2.line(frame, (int(x_center - cross_length), int(y_center)),
                     (int(x_center + cross_length), int(y_center)), (0, 0, 255), )
            cv2.line(frame, (int(x_center), int(y_center - cross_length)),
                     (int(x_center), int(y_center + cross_length)), (0, 0, 255), 1)

        cv2.imshow("Processed Frame", frame)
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
    #判断有没有识别到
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
                still_flag =1

    return average_coords_dict, frame, found_flag, still_flag

def get_closest_center(color_cap, target_coord, duration=0.5, still_threshold=2, MIN_AREA= 16000, MAX_AREA= 36000):
    """
    得到离目标位置最近的色块颜色和坐标
    返回：
        颜色(str),坐标(x,y),found_flag,still_flag
    """
    color_coords_dict, frame, found_flag, still_flag = get_center(color_cap, duration, still_threshold)
    closest_color = None
    closest_distance = float('inf')
    if found_flag:
        for color, coord in color_coords_dict.items():
            distance = np.sqrt((coord[0] - target_coord[0]) ** 2 + (coord[1] - target_coord[1]) ** 2)
            if distance < closest_distance:
                closest_distance = distance
                closest_color = color
        if closest_color:
            return closest_color, color_coords_dict[closest_color], found_flag, still_flag
    else:
        return None, None, found_flag ,None  
def get_color_center(color_cap, color_id, duration=0.5, still_threshold=2, MIN_AREA= 16000, MAX_AREA= 36000):
    """
    获取指定颜色的中心坐标及相关标志

    参数:
    color_cap (cv2.VideoCapture): 视频捕获对象，用于读取图像帧
    color_id (int): 指定的颜色标识，取值为1（表示红色）、2（表示绿色）、3（表示蓝色）
    duration (float): 采集图像帧的持续时间，默认值为0.5秒
    still_threshold (int): 判断物块静止的阈值，默认值为2

    返回:
    包含指定颜色的坐标列表（如果检测到指定颜色）found_flag（是否检测到指定颜色）、still_flag（是否有静止物块）
    """
    color_coords_dict, _, found_flag, still_flag = get_center(color_cap, duration, still_threshold)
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

if __name__ == "__main__":
    color_cap = cv2.VideoCapture(0, cv2.CAP_DSHOW)  # Windows DirectShow

    while True:


        closest_color, closest_coord = get_closest_center(color_cap,(0.6,0.5))
        if closest_color and closest_coord:
            print(f"离(0.5, 0.5)最近的坐标是 {closest_coord}，对应的颜色是 {closest_color}")
        else:
            print("未检测到有效坐标")
        # color_coords_dict, processed_frame, found_flag, still_falg = get_center(color_cap, duration=0.5)
        # # print(flag)
        # if processed_frame is not None:
        #     if found_flag == 1:
        #         for color, coord in color_coords_dict.items():
        #             print(f"{color} center: ({coord[0]:.2f}, {coord[1]:.2f})")
        #             print(still_falg)
        #     else:
        #         print("Not Found")
        # 按 'q' 键退出
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

        time.sleep(0.03)  # 添加适当的延迟

    color_cap.release()
    cv2.destroyAllWindows()
import cv2
import numpy as np
import time


def draw_circle_on_frame(frame, area, center_x, center_y):
    # 计算圆的半径
    radius = int(np.sqrt(area / np.pi))

    # 在图像上绘制圆
    cv2.circle(frame, (center_x, center_y), radius, (0, 255, 0), 2)

def main():
    # 记录初始化开始时间
    start_time = time.time()

    # 创建摄像头对象
    try:
        cap = cv2.VideoCapture(0) 
        if not cap.isOpened():
            raise ValueError("camera not open")
        cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc('M', 'J', 'P', 'G')) 
        # cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
        # cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480) 

        # 记录初始化结束时间
        end_time = time.time()

        # 计算并打印初始化时间
        init_time = end_time - start_time
        print(f"Camera init success, time taken: {init_time:.4f} seconds")
        for _ in range(5):
            ret, _ = cap.read()
            time.sleep(0.1)
    except Exception as e:
        print(f"camera init error: {e}")
        raise

    # 指定圆的面积
    circle_area = 55000  # 您可以根据需要调整这个值

    # 指定圆心位置
    center_x = 318  # 根据您的需求调整
    center_y = 184  # 根据您的需求调整

    try:
        while True:
            # 获取当前帧
            ret,frame = cap.read()
            # height, width, _ = frame.shape
            # print(f"Frame resolution: {width}x{height}")
            # 在帧上绘制圆
            draw_circle_on_frame(frame, circle_area, center_x, center_y)

            # 显示帧
            cv2.imshow('Camera', frame)

            # 按下 'q' 键退出
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break
    finally:
        # 释放资源
        cap.release()
        cv2.destroyAllWindows()

if __name__ == "__main__":
    main()

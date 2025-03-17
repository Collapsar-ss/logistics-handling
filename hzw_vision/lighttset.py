import cv2
import numpy as np
import time


# 读取图像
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

    try:
        while True:
            # 获取当前帧
            ret, frame = cap.read()
            if not ret:
                print("Failed to grab frame")
                break

            # 应用高斯模糊
            blurred_image = cv2.GaussianBlur(frame, (5, 5), 0)

            # 应用中值滤波
            median_image = cv2.medianBlur(frame, 5)

            # 转换为灰度图像以进行直方图均衡化
            (b,g,r) = cv2.split(frame)
            equal_b = cv2.equalizeHist(b)
            equal_g = cv2.equalizeHist(g)
            equal_r = cv2.equalizeHist(r)
            equalized_image = cv2.merge((equal_b, equal_g, equal_r))
            # 显示原始图像
            cv2.imshow('Original Image', frame)

            # 显示高斯模糊后的图像
            cv2.imshow('Gaussian Blurred Image', blurred_image)

            # 显示中值滤波后的图像
            cv2.imshow('Median Blurred Image', median_image)

            # 显示直方图均衡化后的图像
            cv2.imshow('Histogram Equalized Image', equalized_image)

            # 按下 'q' 键退出
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break
    finally:
        # 释放资源
        cap.release()
        cv2.destroyAllWindows()


if __name__ == "__main__":
    main() 

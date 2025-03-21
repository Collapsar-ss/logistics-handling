import cv2
import numpy as np
import time

def nothing(x):
    pass

# 使用英文窗口名称避免乱码
cv2.namedWindow('Hough Circle Parameters')
cv2.createTrackbar('dp*10', 'Hough Circle Parameters', 10, 20, nothing)  # dp值×10
cv2.createTrackbar('minDist', 'Hough Circle Parameters', 30, 100, nothing)
cv2.createTrackbar('param1', 'Hough Circle Parameters', 90, 200, nothing)
cv2.createTrackbar('param2', 'Hough Circle Parameters', 80, 100, nothing)
cv2.createTrackbar('minRadius', 'Hough Circle Parameters', 90, 150, nothing)
cv2.createTrackbar('maxRadius', 'Hough Circle Parameters', 120, 200, nothing)

# 创建HSV阈值调节滑动条
cv2.namedWindow('HSV Thresholds')
# 红色阈值 (两个范围)
cv2.createTrackbar('H_min1', 'HSV Thresholds', 0, 179, nothing)
cv2.createTrackbar('H_max1', 'HSV Thresholds', 13, 179, nothing)
cv2.createTrackbar('H_min2', 'HSV Thresholds', 160, 179, nothing)
cv2.createTrackbar('H_max2', 'HSV Thresholds', 180, 179, nothing)
cv2.createTrackbar('S_min', 'HSV Thresholds', 60, 255, nothing)
cv2.createTrackbar('S_max', 'HSV Thresholds', 255, 255, nothing)
cv2.createTrackbar('V_min', 'HSV Thresholds', 60, 255, nothing)
cv2.createTrackbar('V_max', 'HSV Thresholds', 255, 255, nothing)

# 创建预处理参数滑动条
cv2.namedWindow('Preprocessing Parameters')
cv2.createTrackbar('GaussianBlur', 'Preprocessing Parameters', 5, 15, nothing)  # 高斯模糊核大小
cv2.createTrackbar('Canny Low', 'Preprocessing Parameters', 50, 255, nothing)
cv2.createTrackbar('Canny High', 'Preprocessing Parameters', 150, 255, nothing)
cv2.createTrackbar('Morphology', 'Preprocessing Parameters', 0, 1, nothing)  # 0关闭，1开启

# 初始化摄像头
cap = cv2.VideoCapture(0,cv2.CAP_V4L2)
prev_frame_time = 0

while True:
    ret, frame = cap.read()
    if not ret:
        print("Failed to capture image")
        break
    
    # 计算帧率
    curr_frame_time = time.time()
    fps = 1/(curr_frame_time - prev_frame_time) if prev_frame_time > 0 else 0
    prev_frame_time = curr_frame_time
    
    # 获取HSV阈值参数
    h_min1 = cv2.getTrackbarPos('H_min1', 'HSV Thresholds')
    h_max1 = cv2.getTrackbarPos('H_max1', 'HSV Thresholds')
    h_min2 = cv2.getTrackbarPos('H_min2', 'HSV Thresholds')
    h_max2 = cv2.getTrackbarPos('H_max2', 'HSV Thresholds')
    s_min = cv2.getTrackbarPos('S_min', 'HSV Thresholds')
    s_max = cv2.getTrackbarPos('S_max', 'HSV Thresholds')
    v_min = cv2.getTrackbarPos('V_min', 'HSV Thresholds')
    v_max = cv2.getTrackbarPos('V_max', 'HSV Thresholds')
    
    # 获取预处理参数
    blur_size = cv2.getTrackbarPos('GaussianBlur', 'Preprocessing Parameters')
    blur_size = blur_size if blur_size % 2 == 1 else blur_size + 1  # 确保是奇数
    canny_low = cv2.getTrackbarPos('Canny Low', 'Preprocessing Parameters')
    canny_high = cv2.getTrackbarPos('Canny High', 'Preprocessing Parameters')
    use_morphology = cv2.getTrackbarPos('Morphology', 'Preprocessing Parameters')
    
    # 获取霍夫圆参数
    dp = cv2.getTrackbarPos('dp*10', 'Hough Circle Parameters') / 10.0
    minDist = cv2.getTrackbarPos('minDist', 'Hough Circle Parameters')
    param1 = cv2.getTrackbarPos('param1', 'Hough Circle Parameters')
    param2 = cv2.getTrackbarPos('param2', 'Hough Circle Parameters')
    minRadius = cv2.getTrackbarPos('minRadius', 'Hough Circle Parameters')
    maxRadius = cv2.getTrackbarPos('maxRadius', 'Hough Circle Parameters')
    
    # 复制原始图像
    original = frame.copy()
    
    # HSV颜色分割
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    mask1 = cv2.inRange(hsv, np.array([h_min1, s_min, v_min]), np.array([h_max1, s_max, v_max]))
    mask2 = cv2.inRange(hsv, np.array([h_min2, s_min, v_min]), np.array([h_max2, s_max, v_max]))
    mask = cv2.add(mask1, mask2)
    color_filtered = cv2.bitwise_and(frame, frame, mask=mask)
    
    # 预处理
    gray = cv2.cvtColor(color_filtered, cv2.COLOR_BGR2GRAY)
    if blur_size > 1:
        blur = cv2.GaussianBlur(gray, (blur_size, blur_size), 0)
    else:
        blur = gray
    
    edges = cv2.Canny(blur, canny_low, canny_high)
    
    # 形态学操作
    if use_morphology:
        kernel = np.ones((3, 3), np.uint8)
        edges = cv2.morphologyEx(edges, cv2.MORPH_CLOSE, kernel)
        edges = cv2.morphologyEx(edges, cv2.MORPH_OPEN, kernel)
    
    # 霍夫圆检测
    result = original.copy()
    if dp > 0:  # 确保dp大于0
        circles = cv2.HoughCircles(edges, cv2.HOUGH_GRADIENT, dp, minDist, 
                                  param1=param1, param2=param2, 
                                  minRadius=minRadius, maxRadius=maxRadius)
        
        # 绘制检测到的圆
        if circles is not None:
            circles = np.uint16(np.around(circles))
            for i in circles[0, :]:
                # 绘制圆轮廓
                cv2.circle(result, (i[0], i[1]), i[2], (0, 255, 0), 2)
                # 绘制圆心
                cv2.circle(result, (i[0], i[1]), 2, (0, 0, 255), 3)
    
    # 显示参数
    hsv_text = f'HSV: H1:[{h_min1},{h_max1}], H2:[{h_min2},{h_max2}]'
    hsv_text2 = f'S:[{s_min},{s_max}], V:[{v_min},{v_max}]'
    preproc_text = f'Preproc: Blur:{blur_size}, Canny:[{canny_low},{canny_high}], Morph:{use_morphology}'
    hough_text = f'Hough: dp:{dp}, minDist:{minDist}, param1:{param1}, param2:{param2}, R:[{minRadius},{maxRadius}]'
    fps_text = f'FPS: {fps:.1f}'
    
    cv2.putText(result, hsv_text, (10, 20), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    cv2.putText(result, hsv_text2, (10, 40), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    cv2.putText(result, preproc_text, (10, 60), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    cv2.putText(result, hough_text, (10, 80), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    cv2.putText(result, fps_text, (frame.shape[1] - 100, 20), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    
    # 显示结果 - 使用英文窗口名称
    cv2.imshow('Original', original)
    cv2.imshow('Color Filtered', color_filtered)
    cv2.imshow('Edges', edges)
    cv2.imshow('Result', result)
    
    # 按q退出
    if cv2.waitKey(1) & 0xFF == ord('q'):
        # 打印最终参数
        print("Final HSV Parameters:")
        print(f"H1: [{h_min1}, {h_max1}], H2: [{h_min2}, {h_max2}]")
        print(f"S: [{s_min}, {s_max}], V: [{v_min}, {v_max}]")
        print("\nFinal Preprocessing Parameters:")
        print(f"Gaussian Blur Size: {blur_size}")
        print(f"Canny Thresholds: [{canny_low}, {canny_high}]")
        print(f"Morphology: {'Enabled' if use_morphology else 'Disabled'}")
        print("\nFinal Hough Circle Parameters:")
        print(f"dp: {dp}")
        print(f"minDist: {minDist}")
        print(f"param1: {param1}")
        print(f"param2: {param2}")
        print(f"Radius Range: [{minRadius}, {maxRadius}]")
        break

# 释放资源
cap.release()
cv2.destroyAllWindows()

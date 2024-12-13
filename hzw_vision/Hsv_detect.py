import cv2


# 打开默认摄像头
cap = cv2.VideoCapture(9,cv2.CAP_V4L2)#
cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc('M', 'J', 'P', 'G'))

while True:
    ret, frame = cap.read()
    if not ret:
        print("error")
        break

    # 转换颜色空间到 HSV
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)

    # 显示图像
    cv2.imshow('Frame', frame)

    # 鼠标回调函数，获取点击位置的 HSV 值
    def get_hsv(event, x, y, flags, param):
        if event == cv2.EVENT_LBUTTONDOWN:
            hsv_value = hsv[y, x]
            print(f'HSV Value at ({x}, {y}): {hsv_value}')

    cv2.setMouseCallback('Frame', get_hsv)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# 释放摄像头并关闭所有窗口
cap.release()
cv2.destroyAllWindows()
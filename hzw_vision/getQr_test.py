import cv2
import numpy as np
from Cameracontrol import Cameracontrol
import time
from pyzbar.pyzbar import decode




csi_cam = Cameracontrol(1)
#核心代码不变，显示画面以测试功能
def get_Qr(self):
    """
    使用类中初始化的摄像头开启扫码，返回识别到的二维码字符串数据。
    """
    # csi_cam.start()
    print("识别二维码----")
    last_time = time.time()

    while True:
        # image_array = csi_cam.capture_array()

        # if len(image_array.shape) != 3:
        #     print("CSI摄像头开启失败")
        #     time.sleep(0.01)
        #     continue

        # frame = cv2.cvtColor(image_array, cv2.COLOR_RGB2BGR)
        ret,frame = csi_cam.read()
        alpha = 1.2  # 对比度
        beta = 10    # 亮度
        frame = cv2.convertScaleAbs(frame, alpha=alpha, beta=beta)

        # 使用pyzbar库解码图像中的条码信息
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
            print(f"Decoded Data: {data}")

            # 在图像中框出二维码
            points = obj.polygon
            if len(points) > 4:
                hull = cv2.convexHull(np.array([point for point in points], dtype=np.float32))
                points = hull
            n = len(points)
            for j in range(0, n):
                cv2.line(frame, tuple(points[j]), tuple(points[(j + 1) % n]), (0, 255, 0), 3)

        # 计算并显示帧率
        current_time = time.time()
        fps = 1 / (current_time - last_time)
        last_time = current_time
        cv2.putText(frame, f"FPS: {fps:.2f}", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1, (255, 0, 0), 2)

        # 查看扫码时的实时画面
        cv2.imshow('Camera Feed', frame)
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    csi_cam.stop()
    cv2.destroyAllWindows()
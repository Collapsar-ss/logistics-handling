# -*- coding: utf-8 -*-
from Cameracontrol import Cameracontrol
import cv2
# from Servocontrol import Servocontrol
import time

def test_get_color_center():
    try:
        # 初始化摄像头
        camera = Cameracontrol(0)  # USB摄像头模式
        
        print("按 'q' 退出")
        
        while True:
            # 测试 get_color_center 功能
            result = camera.get_color_center(2, duration=0.06,MIN_AREA=13000,MAX_AREA=24000)#39000-65000
            
            # 打印返回结果
            print(f"结果: {result}")
            
            # 检查退出
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break
                
            # time.sleep(0.1)  # 短暂延时
            
    except Exception as e:
        print(f"错误: {e}")
        
    finally:
        camera.close_cam()
        cv2.destroyAllWindows()

if __name__ == "__main__":
    # servocontrol = Servocontrol()
    test_get_color_center()

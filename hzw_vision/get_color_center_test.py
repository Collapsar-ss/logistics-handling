from Cameracontrol import Cameracontrol
import cv2
from Servocontrol import Servocontrol
import time

def test_get_color_center():
    try:
        # ��ʼ������ͷ
        camera = Cameracontrol(0)  # USB����ͷģʽ
        
        print("�� 'q' �˳�")
        
        while True:
            # ���� get_color_center ����
            result = camera.get_color_center(2,duration=0.1)
            
            # ��ӡ���ؽ��
            print(f" {result}")
            
            # ����˳�
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break
                
            time.sleep(0.1)  # ������ʱ
            
    except Exception as e:
        print(f"����: {e}")
        
    finally:
        camera.close_cam()
        cv2.destroyAllWindows()

if __name__ == "__main__":
    servocontrol = Servocontrol()
    test_get_color_center()

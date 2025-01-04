import subprocess
import time
import signal
import os

class CSICamera:
    def __init__(self):
        self.process = None
        
    def start_preview(self):
        """����Ԥ��"""
        try:
            # ʹ�� libcamera-still ����Ԥ��
            self.process = subprocess.Popen(
                ['libcamera-still', '-t', '0', '--info-text', 'CSI Camera'],
                preexec_fn=os.setsid  # ʹ���µĽ�����
            )
            print("Camera preview started")
            
        except Exception as e:
            print(f"Error starting camera: {e}")
            
    def stop_preview(self):
        """ֹͣԤ��"""
        try:
            if self.process:
                # ��ֹ����������
                os.killpg(os.getpgid(self.process.pid), signal.SIGTERM)
                self.process = None
                print("Camera preview stopped")
        except Exception as e:
            print(f"Error stopping camera: {e}")
            
    def capture_image(self, output_file="capture.jpg"):
        """����ͼ��"""
        try:
            # ֹͣԤ��
            self.stop_preview()
            
            # ����ͼ��
            subprocess.run(['libcamera-still', '-o', output_file], check=True)
            print(f"Image captured: {output_file}")
            
            # ��������Ԥ��
            self.start_preview()
            
        except Exception as e:
            print(f"Error capturing image: {e}")

def main():
    camera = CSICamera()
    try:
        camera.start_preview()
        
        while True:
            cmd = input("Enter command (q to quit, c to capture): ")
            if cmd.lower() == 'q':
                break
            elif cmd.lower() == 'c':
                camera.capture_image()
                
    except KeyboardInterrupt:
        print("\nProgram interrupted by user")
    finally:
        camera.stop_preview()

if __name__ == "__main__":
    main()
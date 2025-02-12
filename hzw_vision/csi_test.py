# -*- coding: utf-8 -*-
import subprocess
import time
import signal
import os

class CSICamera:
    def __init__(self):
        self.process = None
        
    def start_preview(self):
        """启动预览"""
        try:
            # 使用 libcamera-still 启动预览
            self.process = subprocess.Popen(
                ['libcamera-still', '-t', '0', '--info-text', 'CSI Camera'],
                preexec_fn=os.setsid  # 使用新的进程组
            )
            print("Camera preview started")
            
        except Exception as e:
            print(f"Error starting camera: {e}")
            
    def stop_preview(self):
        """停止预览"""
        try:
            if self.process:
                # 终止进程及其子进程
                os.killpg(os.getpgid(self.process.pid), signal.SIGTERM)
                self.process = None
                print("Camera preview stopped")
        except Exception as e:
            print(f"Error stopping camera: {e}")
            
    def capture_image(self, output_file="capture.jpg"):
        """拍摄图像"""
        try:
            # 停止预览
            self.stop_preview()
            
            # 拍摄图像
            subprocess.run(['libcamera-still', '-o', output_file], check=True)
            print(f"Image captured: {output_file}")
            
            # 重新启动预览
            self.start_preview()
            
        except Exception as e:
            print(f"Error capturing image: {e}")

def main():
    camera = CSICamera()
    try:
        camera.start_preview()
        print("控制命令：")
        print("  - 按 'q' 退出程序")
        print("  - 按 'c' 拍摄图片")
        
        while True:
            cmd = input("请输入命令: ")
            if cmd.lower() == 'q':
                break
            elif cmd.lower() == 'c':
                timestamp = time.strftime("%Y%m%d_%H%M%S")
                camera.capture_image(f"capture_{timestamp}.jpg")
                
    except KeyboardInterrupt:
        print("\n程序被用户中断")
    finally:
        camera.stop_preview()

if __name__ == "__main__":
    main()
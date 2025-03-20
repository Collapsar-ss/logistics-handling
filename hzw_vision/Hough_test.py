import cv2
import numpy as np
import time  # 添加time模块用于计算帧率


def get_circle_center(color_cap,color_number):#color_number 为 1 则代表红色，为 2 则代表绿色，为 3 则代表蓝色
    #思路是先找出对应颜色阈值的色块，然后判断我找出圆的圆心在不在我的色块范围当中，如果有
    #则返回x坐标，y坐标，圆形被画出来的图像帧，flag是否找到圆 ：一共四个变量
    flag_color = 0
    cnt1 = 0
    while( (flag_color == 0) and (cnt1 <4)):#如果没找到某个颜色的圆就再找一遍，最多找4遍
        #
        cnt1 = cnt1+1
        ret,frame = color_cap.read()
        ret,frame = color_cap.read()
        ret,frame = color_cap.read()
        
        dim_red_min = [0, 60, 60]
        dim_red_max = [13, 255, 255]
        dim_red_min1 = [160, 50, 50]
        dim_red_max1 = [180, 255, 255]
        dim_green_min = [39, 40, 55]
        dim_green_max = [95, 255, 250]
        dim_blue_min = [100, 60, 60]
        dim_blue_max = [124, 255, 255]
    

        y0,x0 = frame.shape[0:2]
        frame_change = cv2.resize(frame, (int(x0), int(y0)))

        src1 = frame_change.copy()
        src4 = frame_change.copy()
        res1 = src1.copy()
        
        hsv = cv2.cvtColor(src1, cv2.COLOR_BGR2HSV)
        mask11 = cv2.inRange(hsv,   np.array(dim_red_min),   np.array(dim_red_max))
        mask12 = cv2.inRange(hsv,   np.array(dim_red_min1),   np.array(dim_red_max1))
        mask2 = cv2.inRange(hsv, np.array(dim_green_min), np.array(dim_green_max))
        mask3 = cv2.inRange(hsv, np.array(dim_blue_min), np.array(dim_blue_max))
        mask1 = cv2.add(mask12,mask11)
        if color_number == 1:
            mask0 = mask1
        elif color_number == 2:
            mask0 = mask2
        elif color_number == 3:
            mask0 = mask3
        res1 = cv2.bitwise_and(src1, src1, mask=mask0)
        h, w = res1.shape[:2]
        blured = cv2.blur(res1, (5, 5))
        ret, bright = cv2.threshold(blured, 10, 255, cv2.THRESH_BINARY)
        
        gray = cv2.cvtColor(bright, cv2.COLOR_BGR2GRAY)
        h_g, w_g = gray.shape[:2]
        kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (5, 5))
        opened = cv2.morphologyEx(gray, cv2.MORPH_CLOSE, kernel)
        closed1 = cv2.morphologyEx(opened, cv2.MORPH_CLOSE, kernel)
        closed = cv2.morphologyEx(closed1, cv2.MORPH_CLOSE, kernel)

        contours, hierarchy = cv2.findContours(closed, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)
        num = 0
        a_sum=0
        b_sum=0
        x_min = 4000
        x_max = 0
        y_min = 4000
        y_max = 0
        
        for cnt in contours:
            (x1, y1, w1, h1) = cv2.boundingRect(cnt)  # 该函数返回矩阵四个点
            if w1*h1 > 40000:
                a = x1 + w1 / 2
                b = y1 + h1 / 2
                a_sum +=a
                b_sum +=b
                num += 1
                # print("color",num,":",a/w, b/h)
                cv2.rectangle(frame, (x1, y1), (x1 + w1, y1 + h1), (0, 0, 255), 2)  # 将检测到的颜色框起来
                cv2.putText(frame, f'color:{color_number}', (x1, y1 - 5), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 0, 255), 2)
                if x1 < x_min :
                    x_min = x1
                if y1 < x_min :
                    y_min = y1
                if x1 + w1 > x_max:
                    x_max = x1 + w1
                if y1 + h1 > y_max:
                    y_max = y1 + h1
                if num ==  1:
                    x_min = x1
                    x_max = x1 + w1
                    y_max = y1 + h1
                    y_min = y1
                    
        #以上到前一个#号是识别特定颜色并获取被框出的颜色坐标范围
        #以下是识别图片的圆，然后判断我找出圆的圆心在不在我的色块范围当中
        (b,g,r) = cv2.split(src4)
        equal_b = cv2.equalizeHist(b)
        equal_g = cv2.equalizeHist(g)
        equal_r = cv2.equalizeHist(r)
        dst = cv2.merge((equal_b,equal_g,equal_r))
        dst1 = cv2.convertScaleAbs(dst, 0.4, 1)
        dst2=cv2.medianBlur(dst1,3)
        gray = cv2.cvtColor(dst2, cv2.COLOR_BGR2GRAY)
        blur = cv2.GaussianBlur(gray,(5,5),0)
        edges = cv2.Canny(blur,40,120)
        cv2.imshow("edges",edges)
        circles = cv2.HoughCircles(edges,cv2.HOUGH_GRADIENT,dp=0.5,minDist=50,param1=110,param2=80,minRadius=90,maxRadius=120)#30-80  90-120
        
        # 添加平滑处理
        x_out = 4000
        y_out = 4000
        r = 4000
        
        # 使用类变量存储历史位置
        if not hasattr(get_circle_center, 'prev_x'):
            get_circle_center.prev_x = None
            get_circle_center.prev_y = None
            get_circle_center.prev_r = None
            get_circle_center.alpha = 0.3 # 平滑系数，越大越平滑
        
        if circles is not None:
            circles = np.round(circles[0,:]).astype("int")
            for (x,y,r) in circles:
                
                
                if (((int)(x) < (int)(x_max) and (int)(x) > (int)(x_min) and (int)(y) < (int)(y_max) and (int)(y) > (int)(y_min) and (int)(y) < (int)(y_out))):#筛选出圆心在指定色块内的圆，并筛选出y最小的该颜色的圆（如果要求取出y最大的圆，则可以将最后一个小于号改为大于号
                    # 应用平滑滤波
                    if get_circle_center.prev_x is not None:
                        x = int(get_circle_center.alpha * get_circle_center.prev_x + (1 - get_circle_center.alpha) * x)
                        y = int(get_circle_center.alpha * get_circle_center.prev_y + (1 - get_circle_center.alpha) * y)
                        r = int(get_circle_center.alpha * get_circle_center.prev_r + (1 - get_circle_center.alpha) * r)
                    
                    # 更新历史位置
                    get_circle_center.prev_x = x
                    get_circle_center.prev_y = y
                    get_circle_center.prev_r = r
                    
                    x_out = x
                    y_out = y
                    flag_color = 1
                    cv2.circle(frame,(x,y),r,(0,255,0),2) 
                    cross_length = 5
                    cv2.line(frame, (int(x  - cross_length), int(y )),
                    (int(x + cross_length), int(y )), (0, 0, 255), 1)
                    cv2.line(frame, (int(x ), int(y - cross_length)),
                    (int(x ), int(y + cross_length)), (0, 0, 255), 1)  
                    print(f'r:{r}')
        x_out = x_out / x0
        y_out = y_out / y0
        
    return x_out,y_out,frame,flag_color        

if __name__ == "__main__":
    color_cap = cv2.VideoCapture(0)
    prev_frame_time = 0  # 添加用于计算帧率的时间变量
    curr_frame_time = 0  # 添加用于计算帧率的时间变量
    
    while True:
        ret,frame = color_cap.read()
        x_out,y_out,frame,flag_color = get_circle_center(color_cap,3)
        
        # 计算帧率
        curr_frame_time = time.time()
        fps = 1/(curr_frame_time - prev_frame_time) if prev_frame_time > 0 else 0
        prev_frame_time = curr_frame_time
        
        # 在右上角显示帧率
        fps_text = f"FPS: {fps:.1f}"
        cv2.putText(frame, fps_text, (frame.shape[1] - 120, 30), 
                    cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 0), 2)
                    
        # print(f'x_out:{x_out},y_out:{y_out},flag_color:{flag_color}')
        cv2.imshow("frame",frame)
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break
    color_cap.release()
    cv2.destroyAllWindows()


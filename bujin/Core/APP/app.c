#include "app.h"





void app_init(void)
{
    omega_zero();
    initializePIDController();
    initializeCar();
    //物料盘抓取高度
    ///这三个新的稳差都需要先进行测试，机械中心的位置进行了修改。
    raspi_date->vision_current_position_x[0] = 177.0f; // 前后范围0-480
    raspi_date->vision_current_position_y[0] = 315.0f; // 左右范围0-640
    //抓取物料后抬升高度的视觉中心（粗调高度）
    raspi_date->vision_current_position_x[1] = 210.0f; // 前后范围0-480
    raspi_date->vision_current_position_y[1] = 312.0f; // 左右范围0-640
    //抓取物料精调高度
    raspi_date->vision_current_position_x[2] = 195.5f; // 前后范围0-480//194.0   ///没改动精度之前是194.5
    raspi_date->vision_current_position_y[2] = 313.0f; // 左右范围0-640 314.7


    /////增加就会靠后，减少就会靠前
    }
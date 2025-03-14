#include "app.h"





void app_init(void)
{
    initializePIDController();
    initializeCar();
    omega_zero();
    raspi_date->vision_current_position_x = 240; // 前后范围0-480
    raspi_date->vision_current_position_y = 320; // 左右范围0-640
}
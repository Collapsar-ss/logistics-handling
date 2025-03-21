#include "app.h"





void app_init(void)
{
    omega_zero();
    initializePIDController();
    initializeCar();
    raspi_date->vision_current_position_x = 176; // 前后范围0-480
    raspi_date->vision_current_position_y = 312; // 左右范围0-640
}
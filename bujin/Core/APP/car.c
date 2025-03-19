#include "car.h"

//
//
//                     B      C
//
// 源代码里的轮子相对位置   A      D
//
// 我们的里面就是     1         2
//
//                     3         4
//
// 方向      正前方X
//           左Y
//           逆时针Z
//
//

// 角度校准为0
void omega_zero()
{
    uint8_t txcmd_5[16] = {0};
    txcmd_5[0] = 0xFF;
    txcmd_5[1] = 0xAA;
    txcmd_5[2] = 0x00;
    txcmd_5[3] = 0xFF;
    txcmd_5[4] = 0x00;
    HAL_UART_Transmit(&huart5, txcmd_5, 5, 100);
}

//************************************************************************************************************ */
// 以下是pid控制器的实现部分
////////////////////
///////////////
PIDController *outer_PID_f = NULL;
PIDController *outer_PID_Y_f = NULL;
PIDController *outer_PID_Z_f = NULL;
PIDController *outer_PID_omega_f = NULL;
PIDController *inner_PID_X = NULL;
PIDController *inner_PID_Y = NULL;

void initializePIDController(void)
{

    // 为outer_PID_f分配内存并初始化
    outer_PID_f = (PIDController *)malloc(sizeof(PIDController));
    if (outer_PID_f != NULL)
    {
        outer_PID_f->kp = 0.4f / 10.345f;          // 原值: 0.4f
        outer_PID_f->ki = 0.0f / 10.345f;          // 原值: 0.0f
        outer_PID_f->kd = 0.2f / 10.345f;          // 原值: 0.2f
        outer_PID_f->dt = 0.05f;                   // dt 不需要调整
        outer_PID_f->integral = 0.0f;              // 积分项初始值
        outer_PID_f->prev_error = 0.0f;            // 上一次误差初始值
        outer_PID_f->max_output = 80.0f / 10.345f; // 原值: 80.0f
    }

    // 为outer_PID_Y_f分配内存并初始化
    outer_PID_Y_f = (PIDController *)malloc(sizeof(PIDController));
    if (outer_PID_Y_f != NULL)
    {
        outer_PID_Y_f->kp = 0.4f / 10.345f;          // 原值: 0.4f
        outer_PID_Y_f->ki = 0.0f / 10.345f;          // 原值: 0.0f
        outer_PID_Y_f->kd = 0.2f / 10.345f;          // 原值: 0.2f
        outer_PID_Y_f->dt = 0.05f;                   // dt 不需要调整
        outer_PID_Y_f->integral = 0.0f;              // 积分项初始值
        outer_PID_Y_f->prev_error = 0.0f;            // 上一次误差初始值
        outer_PID_Y_f->max_output = 80.0f / 10.345f; // 原值: 80.0f
    }

    // 为outer_PID_Z_f分配内存并初始化
    outer_PID_Z_f = (PIDController *)malloc(sizeof(PIDController));
    if (outer_PID_Z_f != NULL)
    {
        outer_PID_Z_f->kp = 0.0038f / 10.345f;       // 原值: 0.0038f
        outer_PID_Z_f->ki = 0.0f / 10.345f;          // 原值: 0.0f
        outer_PID_Z_f->kd = 0.02f / 10.345f;         // 原值: 0.02f
        outer_PID_Z_f->dt = 0.05f;                   // dt 不需要调整
        outer_PID_Z_f->integral = 0.0f;              // 积分项初始值
        outer_PID_Z_f->prev_error = 0.0f;            // 上一次误差初始值
        outer_PID_Z_f->max_output = 50.0f / 10.345f; // 原值: 50.0f
    }

    // 为outer_PID_omega_f分配内存并初始化
    outer_PID_omega_f = (PIDController *)malloc(sizeof(PIDController));
    if (outer_PID_omega_f != NULL)
    {
        outer_PID_omega_f->kp = 14.4f / 10.345f;  // 原值: 3.8f//改成目前这样，还算行吧，只能说
        outer_PID_omega_f->ki = 0.033f / 10.345f; // 原值: 0.0f
        outer_PID_omega_f->kd = 24.0f / 10.345f;  // 原值: 0.2f
        outer_PID_omega_f->dt = 0.062f;           // dt 不需要调整
        outer_PID_omega_f->integral = 0.0f;       // 积分项初始值
        outer_PID_omega_f->prev_error = 0.0f;     // 上一次误差初始值
        outer_PID_omega_f->max_output = 1100.0f;  // 原值: 300.0f    再次的原来数值，90，听说这个数据就是耦合的很好的了
    }

    // 为inner_PID_X分配内存并初始化
    inner_PID_X = (PIDController *)malloc(sizeof(PIDController));
    if (inner_PID_X != NULL)
    {
        // 初始化 PID 参数
        inner_PID_X->kp = 35.0f * 0.84 / 10.345f; // 比例增益1.5
        inner_PID_X->ki = 0.18f * 0.75 / 10.345f; // 积分增益
        inner_PID_X->kd = 18.0f * 1.83 / 10.345f; // 微分增益1.5
        inner_PID_X->dt = 0.05f;                  // 采样时间
        inner_PID_X->integral = 0.0f;             // 积分项初始值
        inner_PID_X->prev_error = 0.0f;           // 上一次误差初始值
        inner_PID_X->max_output = 800.0f;         // (现在通过转化变成了mm/s)
        // 这里最后还是需要转换成
    }

    inner_PID_Y = (PIDController *)malloc(sizeof(PIDController));
    if (inner_PID_Y != NULL)
    {
        // 初始化 PID 参数
        inner_PID_Y->kp = 38.0f * 0.84 / 10.345f; // 比例增益
        inner_PID_Y->ki = 0.2f * 0.75 / 10.345f;  // 积分增益
        inner_PID_Y->kd = 12.0f * 1.83 / 10.345f; // 微分增益
        inner_PID_Y->dt = 0.05f;                  // 采样时间
        inner_PID_Y->integral = 0.0f;             // 积分项初始值
        inner_PID_Y->prev_error = 0.0f;           // 上一次误差初始值
        inner_PID_Y->max_output = 800.0f;         // 输出限幅
    }
}
void PIDController_reset(PIDController *self)
{
    if (self != NULL)
    {
        self->integral = 0.0f;
        self->prev_error = 0.0f;
    }
}

//**************************************************************************************************** */

Car_Status *car = NULL;
// 初始化小车状态
void initializeCar(void)
{
    car = (Car_Status *)malloc(sizeof(Car_Status));
    if (car != NULL)
    {
        // 反馈加上计算得出的车身实时速度，最好是需要与target保持良好的跟随性
        car->current_car_Vx = 0.0f; // 车身的x方向速度，通过反馈的电机速度计算得来
        car->current_car_Vy = 0.0f; //
        car->target_car_Vx = 0.0f;
        car->target_car_Vy = 0.0f;
        // 这个数据是电机返还的，是准确的
        car->delta_car_position_x = 0.0f;  // 上一次微分项（每一次传回来数据，运行的delta数值）
        car->delta_car_position_y = 0.0f;  // 上一次微分项
        car->target_car_position_x = 0.0f; // 上一次微分项
        car->target_car_position_y = 0.0f; // 上一次微分项

        car->target_Vel1 = 0; // 通过pid解算出目标速度之后，分解到各个轮子的目标速度
        car->target_Vel2 = 0;
        car->target_Vel3 = 0;
        car->target_Vel4 = 0;

        car->current_Vel1 = 0; // 这个是电机速度的记录函数，
        car->current_Vel2 = 0;
        car->current_Vel3 = 0;
        car->current_Vel4 = 0;

        car->current_map_Vx = 0.0f; // 这个是根据current_car_Vx计算出来的，是实际执行的X方向速度
        car->current_map_Vy = 0.0f; //
        car->target_map_Vx = 0.0f;
        car->target_map_Vy = 0.0f;

        // 这个变量的偏差是受到即时性影响最大的，因为这个map_position是通过delta积分计算出来的
        // 最后可能需要加上一个（补偿），也就是补偿时间间隔之间的“角度变换”误差？
        // 今天调试，要测试单独走的current_map_position_x和合起来走的current_map_position_x是否存在稳定的偏差
        // 测试结果：（应该会有一个比例系数）
        car->current_map_position_x = 0.0f; // 这个就是通过积分计算出来的了，
        car->current_map_position_y = 0.0f; //
        car->target_map_position_x = 0.0f;
        car->target_map_position_y = 0.0f;
        car->target_angle_speed = 0.0f; // 角速度
        car->car_mode = CAR_STOP;
        car->car_face = Forward;
    }
}
void Reset_Car_Status(void)
{
    car->current_car_Vx = 0.0f; // x方向速度
    car->current_car_Vy = 0.0f; //
    car->target_car_Vx = 0.0f;
    car->target_car_Vy = 0.0f;

    car->delta_car_position_x = 0.0f;  // 上一次微分项
    car->delta_car_position_y = 0.0f;  // 上一次微分项
    car->target_car_position_x = 0.0f; // 上一次微分项
    car->target_car_position_y = 0.0f; // 上一次微分项

    car->target_Vel1 = 0;
    car->target_Vel2 = 0;
    car->target_Vel3 = 0;
    car->target_Vel4 = 0;

    car->current_Vel1 = 0;
    car->current_Vel2 = 0;
    car->current_Vel3 = 0;
    car->current_Vel4 = 0;

    car->current_map_Vx = 0.0f; //
    car->current_map_Vy = 0.0f; //
    car->target_map_Vx = 0.0f;
    car->target_map_Vy = 0.0f;

    car->current_map_position_x = 0.0f; // x方向速度
    car->current_map_position_y = 0.0f; //
    car->target_map_position_x = 0.0f;
    car->target_map_position_y = 0.0f;

    car->target_angle_speed = 0.0f; // 重置目标角速度
    car->car_mode = CAR_STOP;
    car->car_face = Forward;
    motor1_status->first_run = true;
    motor2_status->first_run = true;
    motor3_status->first_run = true;
    motor4_status->first_run = true;

}
void From_Motor_to_Car_Status(void)
{
    float angle = omega * pi / 180; // 角度转弧度
    if (fmod(omega, 360.0f) > 315.0f || fmod(omega, 360.0f) < 45.0f)
    {
        car->car_face = Forward;
    }
    else if (fmod(omega, 360.0f) > 45.0f && fmod(omega, 360.0f) < 135.0f)
    {
        car->car_face = Left;
    }
    else if (fmod(omega, 360.0f) > 135.0f && fmod(omega, 360.0f) < 225.0f)
    {
        car->car_face = Back;
    }
    else if (fmod(omega, 360.0f) > 225.0f && fmod(omega, 360.0f) < 315.0f)
    {
        car->car_face = Right;
    }
    car->current_Vel1 = motor1_status->current_speed;
    car->current_Vel2 = motor2_status->current_speed;
    car->current_Vel3 = motor3_status->current_speed;
    car->current_Vel4 = motor4_status->current_speed;

    car->current_car_Vx = (motor1_status->current_speed + motor2_status->current_speed + motor3_status->current_speed + motor4_status->current_speed) / 4;
    car->current_car_Vy = (-motor1_status->current_speed + motor2_status->current_speed + motor3_status->current_speed - motor4_status->current_speed) / 4;
    // 这里的map那就应该是全局坐标的方向
    car->current_map_Vx = car->current_car_Vx * cosf(angle) - car->current_car_Vy * sinf(angle);
    car->current_map_Vy = car->current_car_Vx * sinf(angle) + car->current_car_Vy * cosf(angle);
    //
    car->delta_car_position_x = (+motor1_status->delta_distance_traveled + motor2_status->delta_distance_traveled + motor3_status->delta_distance_traveled + motor4_status->delta_distance_traveled) / 4;
    car->delta_car_position_y = (-motor1_status->delta_distance_traveled + motor2_status->delta_distance_traveled + motor3_status->delta_distance_traveled - motor4_status->delta_distance_traveled) / 4;

    uint32_t current_time = HAL_GetTick();
    // 如果两次接收的时间超过2s，那么就认为这个时候是没有接收到数据的
    if (current_time - last_reveive_motor_time > 1000)
    {
        car->delta_car_position_x = 0;
        car->delta_car_position_y = 0;
    }

    car->current_map_position_x += car->delta_car_position_x * cosf(angle) - car->delta_car_position_y * sinf(angle);
    car->current_map_position_y += car->delta_car_position_x * sinf(angle) + car->delta_car_position_y * cosf(angle);
}

// 发送信息给电机之后，获取到了每个电机的状态，并且计算出车的状态

void Update_Car_Status(uint32_t delay_ms)
{

    Emm_V5_GetMotor_Status(1);
    HAL_Delay(delay_ms);
    Emm_V5_GetMotor_Status(2);
    HAL_Delay(delay_ms);
    Emm_V5_GetMotor_Status(3);
    HAL_Delay(delay_ms);
    Emm_V5_GetMotor_Status(4);
    HAL_Delay(delay_ms);
    From_Motor_to_Car_Status();
}

void Publish_motor_speed(void)
{
    float angle = omega * pi / 180.0f; // 角度转弧度
    // 根据map_speed计算car_speed
    car->target_car_Vx = car->target_map_Vx * cosf(angle) + car->target_map_Vy * sinf(angle);
    car->target_car_Vy = -car->target_map_Vx * sinf(angle) + car->target_map_Vy * cosf(angle);
    // 根据car_speed计算motor_speed
    float Car_H = 1.670f; // 前后轮心距
    float Car_W = 2.380f; // 左右轮心距
    float Kx = 1;
    float Ky = 1;
    float Kz = 1.74 * 1; // 1.74将target和current单位统一

    car->target_Vel1 = Kx * car->target_car_Vx - Ky * car->target_car_Vy + Kz * (-car->target_angle_speed * (Car_H / 2 + Car_W / 2));
    car->target_Vel2 = Kx * car->target_car_Vx + Ky * car->target_car_Vy + Kz * (+car->target_angle_speed * (Car_H / 2 + Car_W / 2));
    car->target_Vel3 = Kx * car->target_car_Vx + Ky * car->target_car_Vy + Kz * (-car->target_angle_speed * (Car_H / 2 + Car_W / 2));
    car->target_Vel4 = Kx * car->target_car_Vx - Ky * car->target_car_Vy + Kz * (+car->target_angle_speed * (Car_H / 2 + Car_W / 2));

    // 线性平滑
    car->target_Vel1 = car->target_Vel1 * 0.85 + car->current_Vel1 * 0.15;
    car->target_Vel2 = car->target_Vel2 * 0.85 + car->current_Vel2 * 0.15;
    car->target_Vel3 = car->target_Vel3 * 0.85 + car->current_Vel3 * 0.15;
    car->target_Vel4 = car->target_Vel4 * 0.85 + car->current_Vel4 * 0.15;

    uint8_t acc = 150;
    bool snF = true;
    uint32_t delay_ms = 5;
    Emm_V5_Send_Four_Vel_Control(car->target_Vel1, car->target_Vel2, car->target_Vel3, car->target_Vel4, acc, snF, delay_ms);
}

// 停车
void Car_Stop(bool snF) // 如果给零，就急停，给一速度为零
{
    // Emm_V5_Stop_Now(0,false);
    if (snF == false)
    {
        Emm_V5_Stop_Now(0, false);
    }
    else if (snF == true)
    {
        Emm_V5_Vel_Control(0, 0, 0, 150, 0);
        car->car_mode = CAR_STOP;
    }
}

//************************************************************************************************************ */
// 位置模式
void Move_TransfromX(int32_t X)
{

    int32_t Target1, Target2, Target3, Target4 = 0;
    //     uint8_t dir2,dir4=0;//zhong wen bu neng yong le,CW zheng xiang.
    //     uint8_t dir1,dir3=1;//ccw,zheng xiang
    Target3 = X;
    Target1 = X;
    Target2 = X;
    Target4 = X;
    /////这里原来的速度是1000，这里修改了20
    Emm_V5_Pos_Control_Self(1, 1000, 20, Target1, 0, 1); // 多级同步标志位设置为1，
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(2, 1000, 20, Target2, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(3, 1000, 20, Target3, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(4, 1000, 20, Target4, 0, 1);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu
    HAL_Delay(10);
}

void Move_TransfromY(int32_t Y)
{
    int32_t Target1, Target2, Target3, Target4 = 0;

    Target3 = +Y; // 实验结果，不知道为啥与理论不一样，现在是规定的向左为正
    Target1 = -Y;
    Target2 = +Y;
    Target4 = -Y;

    Emm_V5_Pos_Control_Self(1, 1000, 20, Target1, 0, 1); // 多级同步标志位设置为1，
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(2, 1000, 20, Target2, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(3, 1000, 20, Target3, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(4, 1000, 20, Target4, 0, 1);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu
    HAL_Delay(10);
}

void Move_TransfromXY(int32_t XY) // 这个是向左前方向运动
{
    int32_t Target1, Target2, Target3, Target4 = 0;
    //     uint8_t dir2,dir4=0;//zhong wen bu neng yong le,CW zheng xiang.
    //     uint8_t dir1,dir3=1;//ccw,zheng xiang
    Target3 = -2 * XY;
    Target1 = 0;
    Target2 = -2 * XY;
    Target4 = 0;

    Emm_V5_Pos_Control_Self(1, 1000, 10, Target1, 0, 1); // 多级同步标志位设置为1，
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(2, 1000, 10, Target2, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(3, 1000, 10, Target3, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(4, 1000, 10, Target4, 0, 1);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu
    HAL_Delay(10);
}

void Move_TransfromZ(int32_t Z) /// 感觉写完这些也就不需要别的了，就每一个步骤向前或者特定方向
{
    //      uint8_t dir2,dir4=0;//zhong wen bu neng yong le,CW zheng xiang.
    //     uint8_t dir1,dir3=1;//ccw,zheng xiang
    int32_t Target1, Target2, Target3, Target4 = 0;
    uint32_t Car_H = 167, Car_W = 238; // 前后距离/(width)实际上这个应该是一个常数，但是为了方便，还是先写成变量的形式（问机械
    // 关于这个是角度还是弧度，还是要看具体参数，，所以只需要最后加上一个系数即可，不要纠结
    Target3 = -Z * (Car_H / 2 + Car_W / 2);
    Target1 = -Z * (Car_H / 2 + Car_W / 2);
    Target2 = +Z * (Car_H / 2 + Car_W / 2);
    Target4 = +Z * (Car_H / 2 + Car_W / 2);
    float ki = 0.017255; //(一个实际测出来的数字)(17/18.5/180)(3.37 * (17 / (18.5 * 180)))
    // 在contrl_self里面，要把单位调整成mm
    Target3 = Target3 * ki;
    Target1 = Target1 * ki;
    Target2 = Target2 * ki;
    Target4 = Target4 * ki;

    Emm_V5_Pos_Control_Self(1, 100, 10, Target1, 0, 1); // 多级同步标志位设置为1，
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(2, 100, 10, Target2, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(3, 100, 10, Target3, 0, 1);
    HAL_Delay(10);
    Emm_V5_Pos_Control_Self(4, 100, 10, Target4, 0, 1);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu
    HAL_Delay(10);
}

void Move_TransformX_Micro(void) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t Vx = 0; // 这是速度控制

    // int16_t ref_X = (int16_t)(packet->ref_x); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vx = (int16_t)PID_calc(raspi_date->ref_x, outer_PID_f); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

    // 这里的参数也要带回去改

    Vel3 = Vx;
    Vel1 = Vx;
    Vel2 = Vx;
    Vel4 = Vx;

    // HAL_Delay(10);            // 因为间隔是0.05秒，所以50间隔
    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
    HAL_Delay(10);
}

void Move_TransformY_Micro(void) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t Vy = 0; // 这是速度控制

    // int16_t ref_Y = (int16_t)(packet->ref_y); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vy = (int16_t)PID_calc(raspi_date->ref_y, outer_PID_Y_f); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

    // 这里的参数也要带回去改

    Vel3 = +Vy;
    Vel1 = -Vy;
    Vel2 = +Vy;
    Vel4 = -Vy;

    /// HAL_Delay(46);            // 因为间隔是0.05秒，所以50间隔
    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
    HAL_Delay(10);
}

void Move_TransformZ_Micro(void) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t W = 0;                        // 这是角速度
    int32_t ref_Z = -(raspi_date->ref_z); // 好了现在可以进行转换了(改一下方向)

    W = (int16_t)(PID_calc((float)ref_Z, outer_PID_Z_f)); // 也不知道为啥要这么转，反正最后数据格式对了就行。。

    int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

    // 这里的参数也要带回去改

    float Car_H = 1.67f, Car_W = 2.38f; // 这个变量随便什么格式，只要知道速度是int16_t,位置uint32_t;
    // 关于这个是角度还是弧度，还是要看具体参数，，所以只需要最后加上一个系数即可，不要纠结
    //(之后每个电机测试完再决定一个用于平衡的参数)
    Vel3 = (int16_t)(-W * (Car_H / 2 + Car_W / 2));
    Vel1 = (int16_t)(-W * (Car_H / 2 + Car_W / 2));
    Vel2 = (int16_t)(+W * (Car_H / 2 + Car_W / 2));
    Vel4 = (int16_t)(+W * (Car_H / 2 + Car_W / 2));

    // HAL_Delay(46);            // 因为间隔是0.05秒，所以50间隔
    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(10);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(10);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
    HAL_Delay(10);
}

// 这里设置一个Omega是因为要根据全局变量这样一个omega去进行校准，
uint8_t Move_TransformXYZ_Micro(uint32_t TIMEOUT, float ref_omega)
{
    int16_t K = 1;                      // 细分系数
    uint32_t startTime = HAL_GetTick(); // 记录开始时间
    uint32_t timeout = 3000;            // 4秒超时时间
    timeout = TIMEOUT;                  // 假如有外部的输入，那就用外部的
    // 还是不能这么写因为我们不能默认当前的角度就是我们想要的那个角度，所以要设置一个全局变量

    while (1)
    {
        // 超时检查
        if (HAL_GetTick() - startTime > timeout)
        {
            // 任务完成充值结构体
            PIDController_reset(outer_PID_f);
            PIDController_reset(outer_PID_Y_f);
            PIDController_reset(outer_PID_Z_f);

            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1); // 停止所有电机
            HAL_Delay(1);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // 到位检查
        if (abs((int)raspi_date->ref_x) <= 10 &&
            abs((int)raspi_date->ref_y) <= 8 &&
            abs((int)raspi_date->ref_z) <= 300)
        {

            // 任务完成充值结构体
            PIDController_reset(outer_PID_f);
            PIDController_reset(outer_PID_Y_f);
            PIDController_reset(outer_PID_Z_f);

            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            HAL_Delay(1);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // 任务状态检查
        if (raspi_date->taskstate == 1)
        {
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            HAL_Delay(1);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // Z轴角度控制
        int16_t W = 0;
        int32_t ref_Z = -(raspi_date->ref_z);
        W = (int16_t)(PID_calc((float)ref_Z, outer_PID_Z_f));

        // X轴位置控制
        int16_t Vx = 0;

        Vx = (int16_t)(PID_calc(raspi_date->ref_x, outer_PID_f));

        // Y轴位置控制
        int16_t Vy = 0;
        // int16_t ref_Y = (int16_t)(packet_2->ref_y);
        //  Vy = (int16_t)(outer_PID_Y((float)ref_Y));
        // 这里暂时修改一下，要用omega的参数来实现校准

        Vy = (int16_t)(PID_calc(raspi_date->ref_y, outer_PID_Y_f));

        // 麦轮运动学解算
        float Car_H = 1.67f;
        float Car_W = 2.38f;
        int16_t Vel1 = (int16_t)(K * (-W * (Car_H / 2 + Car_W / 2))) + K * Vx - K * Vy;
        int16_t Vel2 = (int16_t)(K * (+W * (Car_H / 2 + Car_W / 2))) + K * Vx + K * Vy;
        int16_t Vel3 = (int16_t)(K * (-W * (Car_H / 2 + Car_W / 2))) + K * Vx + K * Vy;
        int16_t Vel4 = (int16_t)(K * (+W * (Car_H / 2 + Car_W / 2))) + K * Vx - K * Vy;

        // 电机控制
        uint8_t acc = 10, snF = 1;
        Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
        HAL_Delay(10);
        Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
        HAL_Delay(10);
        Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
        HAL_Delay(10);
        Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
        HAL_Delay(10);
        Emm_V5_Synchronous_motion(0);
        HAL_Delay(10);
    }
}

//************************************************************************************************************ */
// PID控制器

float PID_calc(float error_position, PIDController *PID)
{
    static uint32_t last_call_time = 0;
    uint32_t current_time = HAL_GetTick();
    float actual_dt = (current_time - last_call_time) / 1000.0f;
    actual_dt = fmaxf(fminf(actual_dt, 0.1f), 0.005f);
    last_call_time = current_time;
    PID->dt = actual_dt;

    float error = error_position;
    float abs_error = fabsf(error);

    //===== 四阶巴特沃斯滤波（调整为8Hz截止频率） =====//
    static float deriv_buf[4] = {0};
    float raw_deriv = (error - PID->prev_error) / actual_dt;
    float filtered_deriv = 0.032f * raw_deriv + 0.198f * deriv_buf[0] + 0.468f * deriv_buf[1] + 0.198f * deriv_buf[2] + 0.032f * deriv_buf[3];
    memmove(&deriv_buf[1], deriv_buf, 3 * sizeof(float));
    deriv_buf[0] = filtered_deriv;

    //===== 增强型动态刚柔切换 =====//
    float kp_ratio, kd_ratio;
    if (abs_error > 100.0f)
    { // 刚性模式
        kp_ratio = 0.7f;
        kd_ratio = 1.5f;
    }
    else
    { // 柔性模式
        // 修改增益曲线斜率（提升末端驱动力）
        kp_ratio = 0.5f + 0.5f * (abs_error / 100.0f); // 原0.4→0.5
        kd_ratio = 1.0f - 0.5f * (abs_error / 100.0f); // 原0.8→1.0
    }

//===== 新增末端动力补偿 =====//
#define DEADZONE_COMP 3.0f
#define COMP_START 30.0f
    float comp_term = 0.0f; // 在此处声明并初始化

    if (abs_error < COMP_START)
    {
        // 动态增益重组
        kp_ratio *= 1.0f + (COMP_START - abs_error) / COMP_START;
        kd_ratio *= 1.0f - (COMP_START - abs_error) / COMP_START;

        // 计算补偿量（需在此处赋值）
        comp_term = (error > 0) ? DEADZONE_COMP : -DEADZONE_COMP;
        comp_term *= (COMP_START - abs_error) / COMP_START;
    }

    //===== 输出合成（使用已声明的comp_term） =====//
    float output = (PID->kp * kp_ratio) * error + (PID->kd * kd_ratio) * filtered_deriv + comp_term; // 此处可正常访问

    //===== 条件积分模块 =====//
    if (fabsf(error) < 7.5f)                     // 直接按照积分模块去那啥咯
    {                                            // 仅在误差<目标值的5%时激活
        PID->integral += error * PID->dt * 0.3f; // Ki=0.3

        // 积分限幅（限制在最大输出的10%）
        float max_integral = PID->max_output * 0.1f / 0.3f; // 反算限幅
        PID->integral = fmaxf(fminf(PID->integral, max_integral), -max_integral);
    }
    else
    {
        PID->integral *= 0.5f; // 快速释放历史积分
    }

    // 合成输出（新增积分项）
    output += PID->ki * PID->integral;

    //===== 增强型安全限幅 =====//
    static float last_output = 0.0f;
    output = fmaxf(fminf(output, PID->max_output), -PID->max_output);
    output = 0.6f * output + 0.4f * last_output; // 调整惯性系数
    last_output = output;

    //===== 末端微调防抖 =====//
    if (abs_error < 5.0f)
    {
        output *= 0.3f; // 极近端输出衰减
    }

    PID->prev_error = error;
    return output;
}

float PID_calc_Y(float error_position, PIDController *PID)
{
    static uint32_t last_call_time = 0;
    uint32_t current_time = HAL_GetTick();
    float actual_dt = (current_time - last_call_time) / 1000.0f;
    actual_dt = fmaxf(fminf(actual_dt, 0.1f), 0.005f);
    last_call_time = current_time;
    PID->dt = actual_dt;

    float error = error_position;
    float abs_error = fabsf(error);

    //===== 四阶巴特沃斯滤波（调整为8Hz截止频率） =====//
    static float deriv_buf[4] = {0};
    float raw_deriv = (error - PID->prev_error) / actual_dt;
    float filtered_deriv = 0.032f * raw_deriv + 0.198f * deriv_buf[0] + 0.468f * deriv_buf[1] + 0.198f * deriv_buf[2] + 0.032f * deriv_buf[3];
    memmove(&deriv_buf[1], deriv_buf, 3 * sizeof(float));
    deriv_buf[0] = filtered_deriv;

    //===== 增强型动态刚柔切换 =====//
    float kp_ratio, kd_ratio;
    if (abs_error > 100.0f)
    { // 刚性模式
        kp_ratio = 0.7f;
        kd_ratio = 1.5f;
    }
    else
    { // 柔性模式
        // 修改增益曲线斜率（提升末端驱动力）
        kp_ratio = 0.5f + 0.5f * (abs_error / 100.0f); // 原0.4→0.5
        kd_ratio = 1.0f - 0.5f * (abs_error / 100.0f); // 原0.8→1.0
    }

//===== 新增末端动力补偿 =====//
#define DEADZONE_COMP 3.0f
#define COMP_START 30.0f
    float comp_term = 0.0f; // 在此处声明并初始化

    if (abs_error < COMP_START)
    {
        // 动态增益重组
        kp_ratio *= 1.0f + (COMP_START - abs_error) / COMP_START;
        kd_ratio *= 1.0f - (COMP_START - abs_error) / COMP_START;

        // 计算补偿量（需在此处赋值）
        comp_term = (error > 0) ? DEADZONE_COMP : -DEADZONE_COMP;
        comp_term *= (COMP_START - abs_error) / COMP_START;
    }

    //===== 输出合成（使用已声明的comp_term） =====//
    float output = (PID->kp * kp_ratio) * error + (PID->kd * kd_ratio) * filtered_deriv + comp_term; // 此处可正常访问

    //===== 条件积分模块 =====//
    if (fabsf(error) < 7.5f)                     // 直接按照积分模块去那啥咯
    {                                            // 仅在误差<目标值的5%时激活
        PID->integral += error * PID->dt * 0.3f; // Ki=0.3

        // 积分限幅（限制在最大输出的10%）
        float max_integral = PID->max_output * 0.1f / 0.3f; // 反算限幅
        PID->integral = fmaxf(fminf(PID->integral, max_integral), -max_integral);
    }
    else
    {
        PID->integral *= 0.5f; // 快速释放历史积分
    }

    // 合成输出（新增积分项）
    output += PID->ki * PID->integral;

    //===== 增强型安全限幅 =====//
    static float last_output = 0.0f;
    output = fmaxf(fminf(output, PID->max_output), -PID->max_output);
    output = 0.6f * output + 0.4f * last_output; // 调整惯性系数
    last_output = output;

    //===== 末端微调防抖 =====//
    if (abs_error < 5.0f)
    {
        output *= 0.3f; // 极近端输出衰减
    }

    PID->prev_error = error;
    return output;
}
// 这里是角度环参数的保留，我先保存在这里，也不知道要干啥烦死了。

float PID_calc_z(float target_position, float init_omega, PIDController *PID)
{
    static uint32_t last_call_time = 0;
    static float deriv_buf[4] = {0};
    static float prev_filtered = 0;
    static float integral = 0;
    static float prev_position = 0;
    static float last_output = 0;

    // 初始化逻辑
    if (last_call_time == 0)
    {
        last_call_time = HAL_GetTick();
        return 0;
    }

    float current_time = HAL_GetTick();
    float dt = (current_time - last_call_time) / 1000.0f;
    last_call_time = current_time;
    float current_position = omega;
    float error = target_position - current_position;
    float output = 0;

    /******************** 图像特征优化区 ▼▼▼ ​********************/
    // ▲ V段优化：抑制初始速度衰减
    float velocity = (current_position - prev_position) / dt;
    float decay_factor = 1.0f - 0.35f * powf(fabs(velocity) / 180.0f, 0.55f);
    float filtered_deriv = 0.032f * ((error - PID->prev_error) / dt) + 0.198f * deriv_buf[0] + 0.468f * deriv_buf[1] + 0.198f * deriv_buf[2] + 0.032f * deriv_buf[3];
    filtered_deriv = 0.65f * decay_factor * (0.68f * filtered_deriv + 0.32f * prev_filtered);

    // ▲ O-F段优化：增强中期动力
    float dynamic_kp = PID->kp;
    float dynamic_kd = PID->kd;

    float active_ki = PID->ki;

    /******************** 核心优化区 ▼▼▼ ​********************/
    float error_ratio = fabs(error) / (fabs(target_position - init_omega) + 0.01f);

    /******************** 新增稳态维持模块 ▼▼▼ ​********************/
    // 当误差绝对值<3度且目标为0时激活稳态模式
    if (fabs(error) < 10.0f && fabs(target_position - init_omega) < 5.0f)
    {
        // 独立参数配置（与原有error_ratio逻辑解耦）
        float steady_kp = 14.4 / 10.345 * 3 * 0.6; // 降比例增益防振荡
        float steady_ki = steady_kp * 0.1;         // 强化积分作用
        float steady_kd = 4.175 * 0.12 * 2.0;      // 降微分防噪声

        // 速度预测前馈（抑制扰动）
        float velocity = (current_position - prev_position) / dt;
        float feedforward = -velocity * 0.8f; // 反向补偿速度扰动

        // 带死区的积分控制（误差<0.5度时生效）
        if (fabs(error) > 0.5f)
        {
            integral += steady_ki * error * dt;
        }

        // 积分限幅（max_output的15%）
        integral = fmaxf(fminf(integral, PID->max_output * 0.15f),
                         -PID->max_output * 0.15f);
        PID->integral = integral;

        // 合成输出
        output = steady_kp * error + integral + steady_kd * filtered_deriv + feedforward;
    }
    else
    {
        // 动态增益控制（根据图像特征优化）
        if (error_ratio > 0.4f)
        {                               // 超调抑制区（对应图像陡峭上升段）
            dynamic_kp = PID->kp * 0.6; // 主动降低比例增益40%
            dynamic_kd = PID->kd * 2.2; // 强化微分阻尼
            active_ki = PID->ki * 0.3;  // 抑制积分累积
        }
        else if (error_ratio > 0.15f)
        {                               // 动态平衡区
            dynamic_kp = PID->kp * 1.1; // 提升比例增益10%
            dynamic_kd = PID->kd * 1.4; // 适度阻尼
            active_ki = PID->ki * 0.9;  // 正常积分
        }
        else
        {                                // 精密控制区
            dynamic_kp = PID->kp * 0.95; // 微降比例防振荡
            dynamic_kd = PID->kd * 0.7;  // 降低微分
            active_ki = PID->ki * 1.6;   // 强化积分消除静差
        }

        // 计算输出
        output = dynamic_kp * error + integral + dynamic_kd * filtered_deriv;

        // 速度补偿（抑制中期减速）
        if (error_ratio > 0.3f && velocity < 0.5f * (target_position - init_omega))
        {
            output += 0.3f * ((target_position - init_omega) - fabs(current_position));
        }

        // 梯度约束（优化）
        output = fmaxf(fminf(output, last_output + PID->max_output * 0.1f),
                       last_output - PID->max_output * 0.1f);
    }

    // 状态更新
    memmove(&deriv_buf[1], deriv_buf, 3 * sizeof(float));
    deriv_buf[0] = filtered_deriv;
    prev_filtered = filtered_deriv;
    PID->prev_error = error;
    prev_position = current_position;
    last_output = output;

    return fmaxf(fminf(output, PID->max_output), -PID->max_output);
}

//************************************************************************************************************ */

// 转到特定角度的函数
uint8_t Move_To_Position_Z(float target_omega, uint32_t TIMEOUT)
{
    // 仅修改此处：K → K_z
    float K_z = 1.0f; // 修改点1：变量名添加_z后缀

    // float omega_basic = omega;
    // float omega_ref = omega_basic + target_omega;
    uint32_t basic_time = HAL_GetTick();
    float current_w = 0;
    static float last_omega = 0;

    while (1)
    {
        current_w = PID_calc_z(target_omega, 0, outer_PID_omega_f);

        // float txBuffer_35_x[1] = {0};
        // txBuffer_35_x[0] = omega;

        // SendMultiFloat2Vofa(txBuffer_35_x, 1);

        // 麦轮运动学解算
        float Car_H = 1.67f;
        float Car_W = 2.38f;

        // 修改点2-5：K → K_z
        int16_t Vel1 = 4 * (int16_t)(K_z * (-current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel2 = 4 * (int16_t)(K_z * (+current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel3 = 4 * (int16_t)(K_z * (-current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel4 = 4 * (int16_t)(K_z * (+current_w * (Car_H / 2 + Car_W / 2)));

        // 后续代码完全不变
        uint8_t acc = 150, snF = 1;

        Emm_V5_Send_Four_Vel_Control(Vel1, Vel2, Vel3, Vel4, acc, snF, 3);

        if (HAL_GetTick() - basic_time >= TIMEOUT)
        {
            PIDController_reset(outer_PID_omega_f);
            Emm_V5_Stop_Now(0x00, 0);
            break;
        }
        last_omega = omega;
    }
}

uint8_t Move_To_Position_X(float target_distance_x, uint32_t TIMEOUT_x)
{
    // 修改的变量（添加_x后缀）
    float error_x = 0.0f;
    float K_x = 1.0f;

    // 保留的变量（不修改）
    uint32_t start_time = HAL_GetTick();
    uint32_t current_time = start_time;
    uint8_t use_timeout = (TIMEOUT_x > 0);

    Update_Car_Status(10);

    // 修改的变量（添加_x后缀）
    float initial_distance_x = (motor1_status->distance_traveled +
                                motor2_status->distance_traveled +
                                motor3_status->distance_traveled +
                                motor4_status->distance_traveled) /
                               NUM_MOTORS;

    // 修改的变量（添加_x后缀）
    float target_displacement_x = initial_distance_x + target_distance_x;

    while (1)
    {
        Update_Car_Status(5);

        // 修改的变量（添加_x后缀）
        float current_distance_x = (motor1_status->distance_traveled +
                                    motor2_status->distance_traveled +
                                    motor3_status->distance_traveled +
                                    motor4_status->distance_traveled) /
                                   NUM_MOTORS;

        // 修改的变量（添加_x后缀）
        error_x = target_displacement_x - current_distance_x;

        // 修改的变量（添加_x后缀）
        float txBuffer_35_x[2] = {0};
        txBuffer_35_x[0] = error_x;
        txBuffer_35_x[1] = (motor1_status->current_speed + motor2_status->current_speed + motor3_status->current_speed + motor4_status->current_speed) / 4;
        txBuffer_35_x[2] = initial_distance_x;
        // txBuffer_35_x[3] = target_displacement_x
        SendMultiFloat2Vofa(txBuffer_35_x, 2);

        // 修改的变量（添加_x后缀）printf("");
        float target_speed_x = PID_calc(error_x, inner_PID_X);

        // 保留的变量（不修改）
        int16_t Vel1 = (int16_t)(K_x * target_speed_x);
        int16_t Vel2 = (int16_t)(K_x * target_speed_x);
        int16_t Vel3 = (int16_t)(K_x * target_speed_x);
        int16_t Vel4 = (int16_t)(K_x * target_speed_x);

        // 保留的变量（不修改）
        bool snF = 1;
        uint8_t acc = 150;

        Emm_V5_Send_Four_Vel_Control(Vel1, Vel2, Vel3, Vel4, acc, snF, 5);

        // 保留的变量（不修改）
        if (use_timeout)
        {
            current_time = HAL_GetTick();
            if (current_time - start_time >= TIMEOUT_x)
            {
                Emm_V5_Stop_Now(0x00, 0);
                break;
            }
        }
    }
}

uint8_t Move_To_Position_Y(float target_distance_y, uint32_t TIMEOUT_y)
{
    // 修改的变量（添加_y后缀）
    float error_y = 0.0f;
    float K_y = 1.0f;

    // 保留的变量（不修改）
    uint32_t start_time = HAL_GetTick();
    uint32_t current_time = start_time;
    uint8_t use_timeout = (TIMEOUT_y > 0);

    Update_Car_Status(5);

    // 修改的变量（添加_y后缀）（初始情况是取左边为正方向的，这个要注意好了）
    float initial_distance_y = (-motor1_status->distance_traveled +
                                motor2_status->distance_traveled +
                                motor3_status->distance_traveled -
                                motor4_status->distance_traveled) /
                               NUM_MOTORS;

    // 修改的变量（添加_y后缀）
    float target_displacement_y = initial_distance_y + target_distance_y;

    while (1)
    {
        Update_Car_Status(5);

        // 修改的变量（添加_y后缀）（这里注意进行了符号的修改，- + + - ）
        float current_distance_y = (-motor1_status->distance_traveled +
                                    motor2_status->distance_traveled +
                                    motor3_status->distance_traveled -
                                    motor4_status->distance_traveled) /
                                   NUM_MOTORS;

        // 修改的变量（添加_y后缀）
        error_y = target_displacement_y - current_distance_y;

        // 修改的变量（添加_y后缀）
        float txBuffer_35_y[1] = {error_y};
        SendMultiFloat2Vofa(txBuffer_35_y, 1);

        // 修改的变量（添加_y后缀）& 假设存在独立的Y轴PID控制器
        float actual_speed_y = PID_calc(error_y, inner_PID_Y);

        // 保留的变量（不修改）
        int16_t Vel1 = (int16_t)(-K_y * actual_speed_y);
        int16_t Vel2 = (int16_t)(+K_y * actual_speed_y);
        int16_t Vel3 = (int16_t)(+K_y * actual_speed_y);
        int16_t Vel4 = (int16_t)(-K_y * actual_speed_y);

        // 保留的变量（不修改）
        bool snF = 1;
        uint8_t acc = 20;

        Emm_V5_Send_Four_Vel_Control(Vel1, Vel2, Vel3, Vel4, acc, snF, 5);

        // 保留的变量（不修改）
        if (use_timeout)
        {
            current_time = HAL_GetTick();
            if (current_time - start_time >= TIMEOUT_y)
            {
                Emm_V5_Stop_Now(0x00, 0);
                break;
            }
        }
    }
}

void Move_To_Position_XZ(float target_position_x, float target_position_y, float target_omega, uint32_t TIMEOUT)
{
    Reset_Car_Status();
    Update_Car_Status(5);
    PIDController_reset(inner_PID_X);
    PIDController_reset(outer_PID_omega_f);
    PIDController_reset(inner_PID_Y);
    // 本次相对运动开始时候的角度
    float init_omega = omega;
    static uint8_t stability_counter = 0;
    uint8_t stability_counter_threshold = 5;

    // 公共参数
    uint32_t start_time = HAL_GetTick();

    while (1)
    { ///////////////////////////////这里进行了修改，

        if ((fabs(car->current_map_position_x - target_position_x) < 5.0f) && (fabs(car->current_map_position_y - target_position_y) < 5.0f) && (fabs(omega - target_omega) < 1.8f))
        {
            // 使用静态计数器记录连续满足条件的次数
            stability_counter++;

            // 当连续满足精度要求的次数达到阈值后，才认为真正到达目标位置
            if (stability_counter >=   stability_counter_threshold ) // 假设连续10次检测都满足条件
            {
                
                HAL_Delay(50);
                Car_Stop(1);
                 break;
            }
        }

        if (HAL_GetTick() - start_time >= TIMEOUT )
        {
           
            HAL_Delay(50);
            Car_Stop(1);
            break;
        }
        Update_Car_Status(4);

        // vofa监测
        float txBuffer_35_x[26] = {0};
        // 计算出来的位移差值
        txBuffer_35_x[0] = target_position_x - car->current_map_position_x;
        // 角度差值
        txBuffer_35_x[1] = target_omega - omega;

        txBuffer_35_x[2] = current_angle_speed;
        txBuffer_35_x[3] = car->target_angle_speed;

        txBuffer_35_x[4] = car->current_map_position_x;
        txBuffer_35_x[5] = car->current_map_Vx;
        txBuffer_35_x[6] = car->target_map_Vx;
        txBuffer_35_x[7] = car->current_car_Vx;

        txBuffer_35_x[8] = target_position_y - car->current_map_position_y;
        txBuffer_35_x[9] = car->current_map_Vy;
        txBuffer_35_x[10] = car->target_map_Vy;
        txBuffer_35_x[11] = car->current_car_Vy;

        txBuffer_35_x[12] = car->delta_car_position_x;
        txBuffer_35_x[13] = car->delta_car_position_y;

        txBuffer_35_x[14] = car->current_Vel1;
        txBuffer_35_x[15] = car->current_Vel2;
        txBuffer_35_x[16] = car->current_Vel3;
        txBuffer_35_x[17] = car->current_Vel4;

        txBuffer_35_x[18] = motor1_status->distance_traveled;
        txBuffer_35_x[19] = motor2_status->distance_traveled;
        txBuffer_35_x[20] = motor3_status->distance_traveled;
        txBuffer_35_x[21] = motor4_status->distance_traveled;
        txBuffer_35_x[22] = motor1_status->real_angle;

        txBuffer_35_x[23] = inner_PID_X->dt;
        txBuffer_35_x[24] = car->target_car_Vx;
        txBuffer_35_x[25] = car->target_car_Vy;

        //SendMultiFloat2Vofa(txBuffer_35_x, 26);

        // 水平target_map_speed计算
        if (car->car_face == Forward || car->car_face == Back)
        {
            car->target_map_Vx = PID_calc(target_position_x - car->current_map_position_x, inner_PID_X);

            car->target_map_Vy = PID_calc_Y(target_position_y - car->current_map_position_y, inner_PID_Y);
        }
        else
        {
            car->target_map_Vx = PID_calc(target_position_x - car->current_map_position_x, inner_PID_Y);

            car->target_map_Vy = PID_calc_Y(target_position_y - car->current_map_position_y, inner_PID_X);
        }
        // target_angle_speed计算

        car->target_angle_speed = PID_calc_z(target_omega, init_omega, outer_PID_omega_f);

        // car->target_map_Vx = 500;
        // car->target_map_Vy =0;
        Publish_motor_speed();
    }
    stability_counter = 0;

    PIDController_reset(outer_PID_omega_f);
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
}

// 定义指数非线性控制所需常量
#define PI 3.14159265358979323846f
#define POS_PRECISION_X 9.0f // 位置精度阈值X，单位mm
#define POS_PRECISION_Y 9.0f // 位置精度阈值Y，单位mm
/// 角度的误差进行了修改
#define ANG_PRECISION 2.5f // 角度精度阈值，单位deg

/**
 * @brief 小车位姿闭环控制函数
 * @param x 目标世界坐标x，单位mm
 * @param y 目标世界坐标y，单位mm
 * @param angle 目标方向角，单位度(deg)
 */
void CarMoveTo(float x, float y, float angle)
{
    // 不再需要单位转换，因为直接使用mm为单位
    float targetX = x;
    float targetY = y;
    float targetA = angle; // 单位是度

    // 这个是最基准的用于计算的pv
    float PVX1_Base = 0.0f;
    float PVX2_Base = 0.0f;
    float PVY1_Base = 0.0f;
    float PVY2_Base = 0.0f;
    /// PVX1_Base = 0.0f;
    if (abs(targetX) < 310.0f)
    {
        PVX1_Base = 10.0f;
    }
    else if (abs(targetX) > 310.0f && abs(targetX) < 495.0f)
    {
        PVX1_Base = 10.0f - 0.005f * (abs(targetX) - 300.0f);
    }
    else
    {
        PVX1_Base = 9.0f;
    }
    ////PVX2_Base = 0.0f;
    if (abs(targetX) < 310.0f)
    {
        PVX2_Base = 0.15f;
    }
    else if (abs(targetX) > 310.0f && abs(targetX) < 495.0f)
    {
        PVX2_Base = 0.15f - 0.00025f * (abs(targetX) - 300.0f);
    }
    else if (abs(targetX) > 495.0f && abs(targetX) < 795.0f)
    {
        PVX2_Base = 0.10f - 0.0001f * (abs(targetX) - 500.0f);
    }
    else if (abs(targetX) > 795.0f && abs(targetX) < 1695.0f)
    {
        PVX2_Base = 0.07f - 0.0000222f * (abs(targetX) - 800.0f);
    }
    else
    {
        PVX2_Base = 0.05f;
    }

    ////PVY1_Base = 0.0f;
    if (abs(targetY) < 310.0f)
    {
        PVY1_Base = 5.0f;
    }
    else if (abs(targetY) > 310.0f && abs(targetY) < 495.0f)
    {
        PVY1_Base = 5.0f - 0.0025f * (abs(targetY) - 300.0f);
    }
    else
    {
        PVY1_Base = 4.5f;
    }
    /// PVY2_Base = 0.0f;
    if (abs(targetY) < 310.0f)
    {
        PVY2_Base = 0.15f;
    }
    else if (abs(targetY) >= 310.0f && abs(targetY) < 495.0f)
    {
        PVY2_Base = 0.15f - 0.00025f * (abs(targetY) - 300.0f);
    }
    else if (abs(targetY) >= 495.0f && abs(targetY) < 795.0f)
    {
        PVY2_Base = 0.10f - 0.0001f * (abs(targetY) - 500.0f);
    }
    else if (abs(targetY) >= 795.0f && abs(targetY) < 1695.0f)
    {
        PVY2_Base = 0.07f - 0.0000222f * (abs(targetY) - 800.0f);
    }
    else
    {
        PVY2_Base = 0.04f; // 输入不在范围内
    }

    float PVX1 = 0.0f;
    float PVX2 = 0.0f;
    float PVY1 = 0.0f;
    float PVY2 = 0.0f;

    // 然后每次根据car_status.car_face来判断
    if (car->car_face == Forward || car->car_face == Back)
    {
        PVX1 = PVX1_Base;
        PVX2 = PVX2_Base;
        PVY1 = PVY1_Base;
        PVY2 = PVY2_Base;
    }
    else
    {
        PVX1 = PVY1_Base;
        PVX2 = PVY2_Base;
        PVY1 = PVX1_Base;
        PVY2 = PVX2_Base;
    }

    // 定义精度阈值
    float eX = POS_PRECISION_X * 1.0f; // mm，保持原来的阈值大小
    float eY = POS_PRECISION_Y * 1.0f; // mm，保持原来的阈值大小
    float eA = ANG_PRECISION;          // 转换为度的阈值
    // 连续满足条件的计数器
    uint16_t stability_counter = 0;
    uint16_t stability_threshold = 3;
    // 重置PID控制器
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
    PIDController_reset(outer_PID_omega_f);
    Reset_Car_Status();
    uint32_t startTime = HAL_GetTick();
    ////////////////先给较大的超时，看看调节的怎么样
    uint32_t timeout = 10000; // 10秒超时
    float stop = 0.0f;
    float init_omega = omega;

    while (1)
    {
        // 获取当前位置数据
        ///
        Update_Car_Status(5);

        // 计算误差
        float lossX = targetX - car->current_map_position_x;
        float lossY = targetY - car->current_map_position_y;
        float lossA = targetA - omega; // 直接使用度作为单位

        // 调试信息
        float txBuffer[6] = {
            lossX, lossY, lossA, car->target_map_Vx, car->target_map_Vy, omega};
            //car->current_map_position_x, car->current_map_position_y, omega};
        //SendMultiFloat2Vofa(txBuffer, 6);

        // 检查是否达到目标精度
        if ((fabs(lossX) < eX )&& (fabs(lossY) < eY )&&(fabs(lossA) < eA))
        {
            // 使用静态计数器记录连续满足条件的次数
            stability_counter++;

            // 当连续满足精度要求的次数达到阈值后，才认为真正到达目标位置
            if (stability_counter >= stability_threshold) // 假设连续10次检测都满足条件
            {

                //SendMultiFloat2Vofa(txBuffer, 6);
                HAL_Delay(50);
                // 停止小车
                Car_Stop(1);

                break ;

                // uint8_t acc =150 ;
                // bool snF = true ;
                // uint32_t delay_ms = 5 ;
                // Emm_V5_Vel_Control_Self(0,0.0,acc,snF);

                // car->target_map_Vx = 0;
                // car->target_map_Vy = 0;
                // Publish_motor_speed();
                // while (1)
                // {
                //     //Update_Car_Status(10);

                //     SendMultiFloat2Vofa(txBuffer, 6);
                //     HAL_Delay(10);
                //     // if (HAL_GetTick() - startTime > timeout)
                //     // {

                //          break;
                //     // }
                // }

                // 重置计数器供下次使用
                
                break;
            }
        }
        else
        {
            // 一旦不满足条件，立即重置计数器
            stability_counter = 0;
        }

        // 检查是否超时
        if (HAL_GetTick() - startTime > timeout)
        {
            HAL_Delay(50);
            Car_Stop(1);
            break;
        }

        // 计算X方向控制速度
        float vx = 0;
        if (fabs(lossX) > eX)
        {
            if (targetX != 0)
            {
                float sign = (lossX > 0) ? 1.0f : -1.0f;
                float dynamic_factor = 1.0f - 0.6f * (fabs(lossX) / fabs(targetX)); // 动态因子
                vx = sign * PVX1 * fabs(targetX) * powf(PVX2 / PVX1, (targetX - sign * fabs(lossX)) / targetX) * dynamic_factor;
            }
            else
            {
                vx = PVX1 * lossX;
            }
        }

        // 计算Y方向控制速度
        float vy = 0;
        if (fabs(lossY) > eY)
        {
            if (targetY != 0)
            {
                float sign = (lossY > 0) ? 1.0f : -1.0f;
                float dynamic_factor = 1.0f - 0.6f * (fabs(lossY) / fabs(targetY)); // 动态因子
                vy = sign * PVY1 * fabs(targetY) * powf(PVY2 / PVY1, (targetY - sign * fabs(lossY)) / targetY);
            }
            else
            {
                vy = PVY1 * lossY;
            }
        }

        // 计算角速度控制
        float vSpin = 0;
        if (fabs(lossA) > eA)
        {
            // // 角度计算时不需要转换单位
            // if (targetA != 0)
            // {
            //     float sign = (targetA*lossA > 0) ? 1.0f : -1.0f;
            //     vSpin = sign * PVA1 * fabs(targetA) *
            //            powf(PVA2/PVA1, (fabs(targetA)-fabs(lossA))/fabs(targetA));
            // }
            // else
            // {
            //     vSpin = PVA1 * lossA;
            // }
            vSpin = PID_calc_z(targetA, init_omega, outer_PID_omega_f);
        }

        // 转换到车体坐标系
        float angle_rad = omega * PI / 180.0f; // 转换为弧度用于三角函数计算
        car->target_map_Vx = vx;
        car->target_map_Vy = vy;
        car->target_angle_speed = vSpin; // 已经是度/秒，不需要转换
        ////500mm限制幅度太小了，还是不太好
        // 限幅
        car->target_map_Vx = fmaxf(-1500.0f, fminf(1500.0f, car->target_map_Vx));
        car->target_map_Vy = fmaxf(-1500.0f, fminf(1500.0f, car->target_map_Vy));
        car->target_angle_speed = fmaxf(-70.0f, fminf(70.0f, car->target_angle_speed));

        // 调试信息
        float txBuffer_1[3] = {
            car->target_map_Vx, car->target_map_Vy, omega};
        SendMultiFloat2Vofa(txBuffer_1, 3);

        // 发布控制命令
        Publish_motor_speed();

        // 控制周期
        // HAL_Delay(10);
    }
    //用于检测到位的计数需要清零
    stability_counter = 0;

    // 重置PID控制器
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
    PIDController_reset(outer_PID_omega_f);
}

/**
 * @brief 实现小车在指定方向上的平移运动
 * @param dirc：平移方向，机器人坐标系，0=X方向，1=Y方向
 * @param v：平移速度，单位mm/s
 * @param distance：平移距离，单位mm
 * @param eA：角度控制精度，单位度
 * @param pA：角度控制比例系数
 */
void CarTrans(int dirc, float v, float distance, float eA, float pA)
{
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
    PIDController_reset(outer_PID_omega_f);
    Reset_Car_Status();
    // 获取当前位置数据
    Update_Car_Status(5);
    // 记录初始角度和初始位置
    float initial_angle = omega;
    float initial_position_x = car->current_map_position_x;
    float initial_position_y = car->current_map_position_y;

    // 计算初始位置和目标位置差
    float travel_distance = 0.0f;

    // 初始化稳定计数器
    uint16_t stability_counter = 0;
    uint16_t stability_threshold = 3;

    while (1)
    {
        // 更新车辆状态
        Update_Car_Status(5);

        // 计算已行驶距离
        if (dirc == 0)
        { // X方向
            travel_distance = fabs(car->current_map_position_x - initial_position_x);
        }
        else
        { // Y方向
            travel_distance = fabs(car->current_map_position_y - initial_position_y);
        }

        // 检查是否到达目标距离
        if (travel_distance >= distance)
        {
            stability_counter++;
            if (stability_counter >= stability_threshold)
            {
                // 停车
                HAL_Delay(50);
                Car_Stop(1);
                break;
            }
        }
        else
        {
            stability_counter = 0;
        }

        // 计算角度误差
        float angle_error = initial_angle - omega;

        // 角度误差修正（处理角度跨越±180度的情况）
        if (angle_error > 180.0f)
            angle_error -= 360.0f;
        if (angle_error < -180.0f)
            angle_error += 360.0f;

        // 调试信息
        float txBuffer[4] = {
            travel_distance, distance, angle_error, omega};
        SendMultiFloat2Vofa(txBuffer, 4);

        // 计算速度分量
        float vx = 0.0f, vy = 0.0f;
        if (dirc == 0)
        { // X方向
            vx = v;
            vy = 0;
        }
        else
        { // Y方向
            vx = 0;
            vy = v;
        }

        // 如果角度偏差大于阈值，启用角度控制
        float target_angle_speed = 0.0f;
        if (fabs(angle_error) > eA)
        {
            target_angle_speed = pA * angle_error;
        }

        // 转换到车体坐标系
        float angle_rad = omega * PI / 180.0f;
        car->target_map_Vx = vx * cosf(angle_rad) + vy * sinf(angle_rad);
        car->target_map_Vy = -vx * sinf(angle_rad) + vy * cosf(angle_rad);
        car->target_angle_speed = target_angle_speed;

        // 限幅
        car->target_map_Vx = fmaxf(-500.0f, fminf(500.0f, car->target_map_Vx));
        car->target_map_Vy = fmaxf(-500.0f, fminf(500.0f, car->target_map_Vy));
        car->target_angle_speed = fmaxf(-70.0f, fminf(70.0f, car->target_angle_speed));

        // 发布控制命令
        Publish_motor_speed();

        // 适当延时
        HAL_Delay(5);
    }

    // 重置PID控制器
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
    PIDController_reset(outer_PID_omega_f);
}

/**
 * @brief 实现小车的侧向漂移运动
 * @param r：漂移半径，单位mm
 * @param angle：漂移角度，单位度
 * @param v：漂移速度，左为正，单位mm/s
 */
void CarDrift(float r, float angle, float v)
{
    // 重置PID控制器和车辆状态
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
    PIDController_reset(outer_PID_omega_f);
    Reset_Car_Status();
    HAL_Delay(60);
    // 记录初始角度
    float initial_angle = omega;

    // 计算角速度
    float angular_velocity = v / r / pi * 180.0f;

    // 设置车辆速度
    car->target_car_Vx = 0; // 漂移时向后移动
    car->target_car_Vy = v; // 无侧向初始速度
    car->target_angle_speed = angular_velocity;
    // 限幅
    car->target_car_Vx = fmaxf(-500.0f, fminf(500.0f, car->target_car_Vx));
    car->target_car_Vy = fmaxf(-500.0f, fminf(500.0f, car->target_car_Vy));
    car->target_angle_speed = fmaxf(-70.0f, fminf(70.0f, car->target_angle_speed));
    // 根据car_speed计算motor_speed
    float Car_H = 1.670f; // 前后轮心距
    float Car_W = 2.380f; // 左右轮心距
    float Kx = 1;
    float Ky = 1;
    float Kz = 1.74 * 1; // 1.74将target和current单位统一

    car->target_Vel1 = Kx * car->target_car_Vx - Ky * car->target_car_Vy + Kz * (-car->target_angle_speed * (Car_H / 2 + Car_W / 2));
    car->target_Vel2 = Kx * car->target_car_Vx + Ky * car->target_car_Vy + Kz * (+car->target_angle_speed * (Car_H / 2 + Car_W / 2));
    car->target_Vel3 = Kx * car->target_car_Vx + Ky * car->target_car_Vy + Kz * (-car->target_angle_speed * (Car_H / 2 + Car_W / 2));
    car->target_Vel4 = Kx * car->target_car_Vx - Ky * car->target_car_Vy + Kz * (+car->target_angle_speed * (Car_H / 2 + Car_W / 2));

    uint8_t acc = 150;
    bool snF = true;
    uint32_t delay_ms = 10;
    Emm_V5_Send_Four_Vel_Control(car->target_Vel1, car->target_Vel2, car->target_Vel3, car->target_Vel4, acc, snF, delay_ms);

    // 主循环控制漂移过程
    while (1)
    {

        // 判断是否达到目标漂移角度
        if ((v * angle > 0 && (omega - initial_angle) > fabs(angle)) ||
            (v * angle < 0 && (omega - initial_angle) < -fabs(angle)))
        {
            // 达到目标角度，停止漂移
            // HAL_Delay(30);
            Car_Stop(0);
            break;
            // while(1)
            // {
            //     float txBuffer[1] = {
            //          omega
            //     };
            //     SendMultiFloat2Vofa(txBuffer, 1);
            //     HAL_Delay(1);
            // }
        }
        //     float txBuffer[1] = {
        //         omega
        //    };
        //    SendMultiFloat2Vofa(txBuffer, 1);
        // // 在漂移过程中持续更新控制
        // car->target_car_Vx = 0;
        // car->target_car_Vy = v;
        // car->target_angle_speed = angular_velocity/pi*180.0f;

        // // 限幅
        // car->target_car_Vx = fmaxf(-500.0f, fminf(500.0f, car->target_car_Vx));
        // car->target_car_Vy = fmaxf(-500.0f, fminf(500.0f, car->target_car_Vy));
        // car->target_angle_speed = fmaxf(-70.0f, fminf(70.0f, car->target_angle_speed));

        // //根据car_speed计算motor_speed
        // float Car_H = 1.670f;//前后轮心距
        // float Car_W = 2.380f;//左右轮心距
        // float Kx = 1;
        // float Ky = 1;
        // float Kz = 1.74*1;//1.74将target和current单位统一

        // car->target_Vel1 = Kx * car->target_car_Vx  - Ky * car->target_car_Vy+ Kz* (-car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;
        // car->target_Vel2 = Kx * car->target_car_Vx  + Ky * car->target_car_Vy+ Kz* (+car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;
        // car->target_Vel3 = Kx * car->target_car_Vx  + Ky * car->target_car_Vy+ Kz* (-car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;
        // car->target_Vel4 = Kx * car->target_car_Vx  - Ky * car->target_car_Vy+ Kz* (+car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;

        // //线性平滑
        // car->target_Vel1 = car->target_Vel1 *0.85 + car->current_Vel1 * 0.15;
        // car->target_Vel2 = car->target_Vel2 *0.85 + car->current_Vel2 * 0.15;
        // car->target_Vel3 = car->target_Vel3 *0.85 + car->current_Vel3 * 0.15;
        // car->target_Vel4 = car->target_Vel4 *0.85 + car->current_Vel4 * 0.15;

        // uint8_t acc =150 ;
        // bool snF = true ;
        // uint32_t delay_ms = 5 ;
        // Emm_V5_Send_Four_Vel_Control(car->target_Vel1 ,car->target_Vel2 ,car->target_Vel3 ,car->target_Vel4 , acc, snF, delay_ms  );

        // 适当延时
        HAL_Delay(5);
    }

    // 重置PID控制器
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);
    PIDController_reset(outer_PID_omega_f);
    HAL_Delay(200);
}
// 辅助函数：符号函数
float sign(float val)
{
    if (val > 0)
        return 1.0f;
    if (val < 0)
        return -1.0f;
    return 0.0f;
}
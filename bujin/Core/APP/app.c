#include "app.h"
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

// 整车移动量转换为单轮速度  x:前+后-  y:左+右-  z:逆+顺-//感觉可以直接把这些东西分开写，前进，向左平移，角度
// 大概要注意的是，每一次都是给的位置模式？？
// void Move_Transfrom(double Vx,double Vy,double Vz)
// {
// 	Target3=Vx+Vy-Vz*(Car_H/2+Car_W/2);
// 	Target1=Vx-Vy-Vz*(Car_H/2+Car_W/2);
// 	Target2=Vx+Vy+Vz*(Car_H/2+Car_W/2);
// 	Target4=Vx-Vy+Vz*(Car_H/2+Car_W/2);
// }
///////这里突然想到一些问题，USART程序占用的时间是否会导致不同轮胎开始的时间不同？？？
// 好像
// 注意，这里之后需要改成先每个设置多机同步为1，然后再统一发送同步信号指令。
// Emm_V5_Synchronous_motion(00);//直接广播，然后即可发动
// 现在不就好了，注意轮子ｄｉｒ给００是顺时针，所以右侧２／４给００是正方向，１／３给０１是正方向。

// 这里决定写一个自己的电机驱动函数，因为要确定正方向还有//这些都是没有清楚标志位的，所以最后都要来一个多级同步指令

void Move_TransfromX(int32_t X)
{

    int32_t Target1, Target2, Target3, Target4 = 0;
    //     uint8_t dir2,dir4=0;//zhong wen bu neng yong le,CW zheng xiang.
    //     uint8_t dir1,dir3=1;//ccw,zheng xiang
    Target3 = X;
    Target1 = X;
    Target2 = X;
    Target4 = X;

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

void Move_TransfromY_Slow(int32_t Y)
{
    int32_t Target1, Target2, Target3, Target4 = 0;

    Target3 = +Y; // 实验结果，不知道为啥与理论不一样，现在是规定的向左为正
    Target1 = -Y;
    Target2 = +Y;
    Target4 = -Y;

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

void Move_TransfromXY(int32_t XY)
{
    int32_t Target1, Target2, Target3, Target4 = 0;
    //     uint8_t dir2,dir4=0;//zhong wen bu neng yong le,CW zheng xiang.
    //     uint8_t dir1,dir3=1;//ccw,zheng xiang
    Target3 = 0;
    Target1 = -2 * XY;
    Target2 = 0;
    Target4 = -2 * XY;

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

void Move_TransfromXY_After(int32_t XY)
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

// a pid to change angle

// 现在好像就没啥问题，中文输入也是正常的，要写一个角度控制的函数，电机可以反馈实时位置和速度，转动肯定是均匀地
// 相当于就是要把角度调整到零呗，那给的就是一个当前的角度，逆时针是角度的正向，对了，还要加上多级同步
//
//
// 外环pid，用于求出期望的角速度
// 串口一和底盘通信，串口二和摄像头，串口三和别的啥
// 这里不好直接去写recieve
//
//
//
// 这里的要读取反馈的话，还是直接在全局里面定义串口返回的数组，然后通过函数传入算了
float outer_PID(float target_position) // 这个还是给x,y调试使用,z单独用一个
{                                      // 这里的current angle就是要输入的角度，从摄像头那边得来
    float kp_outer = 0.4, ki_outer = 0, kd_outer = 0.2;
    float dt = 0.05;
    // 这里的接受不能使用那个recieveit，因为这样会打断整个程序，而在那个时候写入内存没有意义，算了通过参数和返回值传递信息
    // 有什么接受不了的，主程序里面有实时的角度输入有啥问题吗，
    static float current_position = 0; // 每次进入，如果没有被赋予新的变量的话，就取开始的数值

    // 我可以在速度微调模式下关闭反馈"或者时时刻刻打开反馈"

    static float integral_outer = 0.0f;
    static float prev_error_outer = 0.0f;

    float error_outer = target_position - current_position;
    integral_outer += error_outer * dt;
    float derivative_outer = (error_outer - prev_error_outer) / dt;
    prev_error_outer = error_outer;

    float desired_angular_velocity = kp_outer * error_outer + ki_outer * integral_outer + kd_outer * derivative_outer;

    // 限幅输出，确保期望的角速度在合理范围内
    float max_desired_velocity = 80.0f; // 根据底盘特性设置
    if (desired_angular_velocity > max_desired_velocity)
        desired_angular_velocity = max_desired_velocity;
    if (desired_angular_velocity < -max_desired_velocity)
        desired_angular_velocity = -max_desired_velocity;

    return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
}

float outer_PID_Y(float target_position) // 这个还是给x,y调试使用,z单独用一个
{                                        // 这里的current angle就是要输入的角度，从摄像头那边得来
    float kp_outer = 0.4, ki_outer = 0, kd_outer = 0.2;
    float dt = 0.05;
    // 这里的接受不能使用那个recieveit，因为这样会打断整个程序，而在那个时候写入内存没有意义，算了通过参数和返回值传递信息
    // 有什么接受不了的，主程序里面有实时的角度输入有啥问题吗，
    static float current_position = 0; // 每次进入，如果没有被赋予新的变量的话，就取开始的数值

    // 我可以在速度微调模式下关闭反馈"或者时时刻刻打开反馈"

    static float integral_outer = 0.0f;
    static float prev_error_outer = 0.0f;

    float error_outer = target_position - current_position;
    integral_outer += error_outer * dt;
    float derivative_outer = (error_outer - prev_error_outer) / dt;
    prev_error_outer = error_outer;

    float desired_angular_velocity = kp_outer * error_outer + ki_outer * integral_outer + kd_outer * derivative_outer;

    // 限幅输出，确保期望的角速度在合理范围内
    float max_desired_velocity = 80.0f; // 根据底盘特性设置
    if (desired_angular_velocity > max_desired_velocity)
        desired_angular_velocity = max_desired_velocity;
    if (desired_angular_velocity < -max_desired_velocity)
        desired_angular_velocity = -max_desired_velocity;

    return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
}

float outer_PID_Z(float target_position) // 这个还是给x,y调试使用,z单独用一个
{                                        // 这里的current angle就是要输入的角度，从摄像头那边得来
    float kp_outer = 0.0038, ki_outer = 0, kd_outer = 0.002;
    float dt = 0.05;
    // 这里的接受不能使用那个recieveit，因为这样会打断整个程序，而在那个时候写入内存没有意义，算了通过参数和返回值传递信息
    // 有什么接受不了的，主程序里面有实时的角度输入有啥问题吗，
    static float current_position = 0; // 每次进入，如果没有被赋予新的变量的话，就取开始的数值

    // 我可以在速度微调模式下关闭反馈"或者时时刻刻打开反馈"

    static float integral_outer = 0.0f;
    static float prev_error_outer = 0.0f;

    float error_outer = target_position - current_position;
    integral_outer += error_outer * dt;
    float derivative_outer = (error_outer - prev_error_outer) / dt;
    prev_error_outer = error_outer;

    float desired_angular_velocity = kp_outer * error_outer + ki_outer * integral_outer + kd_outer * derivative_outer;

    // 限幅输出，确保期望的角速度在合理范围内
    float max_desired_velocity = 50.0; // 根据底盘特性设置
    if (desired_angular_velocity > max_desired_velocity)
        desired_angular_velocity = max_desired_velocity;
    if (desired_angular_velocity < -max_desired_velocity)
        desired_angular_velocity = -max_desired_velocity;

    return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
}

void Move_TransformX_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t Vx = 0; // 这是速度控制

    int16_t ref_X = (int16_t)(packet->ref_x); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vx = (int16_t)(outer_PID((float)ref_X)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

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

void Move_TransformY_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t Vy = 0; // 这是速度控制

    int16_t ref_Y = (int16_t)(packet->ref_y); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vy = (int16_t)(outer_PID((float)ref_Y)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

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

void Move_TransformZ_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t W = 0;                    // 这是角速度
    int32_t ref_Z = -(packet->ref_z); // 好了现在可以进行转换了(改一下方向)

    W = (int16_t)(outer_PID_Z((float)ref_Z)); // 也不知道为啥要这么转，反正最后数据格式对了就行。。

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
uint8_t Move_TransformXYZ_Micro(Packet2 *packet_2, uint32_t TIMEOUT, float ref_omega)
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
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1); // 停止所有电机
            HAL_Delay(10);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // 到位检查
        if (abs((int)packet_2->ref_x) <= 10 &&
            abs((int)packet_2->ref_y) <= 8 &&
            abs((int)packet_2->ref_z) <= 300)
        {
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            HAL_Delay(10);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // 任务状态检查
        if (packet_2->taskstate == 1)
        {
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            HAL_Delay(10);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // Z轴角度控制
        int16_t W = 0;
        int32_t ref_Z = -(packet_2->ref_z);
        W = (int16_t)(outer_PID_Z((float)ref_Z));

        // X轴位置控制
        int16_t Vx = 0;
        int16_t ref_X = (int16_t)(packet_2->ref_x);
        Vx = (int16_t)(outer_PID((float)ref_X));

        // Y轴位置控制
        int16_t Vy = 0;
        // int16_t ref_Y = (int16_t)(packet_2->ref_y);
        //  Vy = (int16_t)(outer_PID_Y((float)ref_Y));
        // 这里暂时修改一下，要用omega的参数来实现校准
        int16_t ref_Y = (int16_t)((ref_omega - omega) * 1000); // 这个1000是原来的输入比和现在的输入比
        Vy = (int16_t)(outer_PID_Y((float)ref_Y));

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

// 可能最后xyz调整所需要的PID不相同，到时候插入参数即可，即pid作为参数传入
// 这是一个临时实验的函数，没啥意义

int32_t Coulor_feedback(enum Color color) // 测试没有问题，只要每次进行一个新的任务之前，把颜色重置回绿色就行
{
    static enum Color color_last = GREEN; // 直接默认位置在绿色前面，然后通过计算，算出需要的位移,
    enum Color color_now = color;
    int32_t ref_position = 0;

    ref_position = (color - color_last) * 150;

    color_last = color_now; // 记录上次所在的位置，之后可以每个六次更新这个color_last，就是每次归位成绿色再进行计算
    return ref_position;
}

// 其实还需要写一个发送的函数，用于发送数据啥的，在每一个任务完成之后，发送指令

// 下面写每个流程的任务函数。
void task_1(void)
{
    Move_TransfromXY(130);
    HAL_Delay(1000);

    Move_TransfromY(400);
    HAL_Delay(2000);

    Move_TransfromY(920);
    HAL_Delay(1500);

    txcmd_2[0] = 0x01;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}

void task_2_real(Packet2 *packet_2)
{
    if (packet_2->taskID == 0x02 && packet_2->taskstate == 0x00)
    {
        float K_ref = 0.1228f; // 用于换算返回的数值真实的数值
        Move_TransfromX((int32_t)((packet_2->ref_x) * K_ref));
        HAL_Delay(500);

        Move_TransfromY((int32_t)((packet_2->ref_y) * K_ref * 1.33));
        HAL_Delay(500);

        txcmd_2[0] = 0x02;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

void task_3(Packet2 *packet_2)
{

    if (packet_2->taskID == 0x03 && packet_2->taskstate == 0x01)
    {
        Move_TransfromX(-50);
        HAL_Delay(500);

        Move_TransfromY(-395);
        HAL_Delay(2000);

        Move_TransfromZ(90);
        HAL_Delay(2000);

        Move_TransfromY(1755);
        HAL_Delay(4000);

        Move_TransfromZ(90);
        HAL_Delay(2000);

        Coulor_feedback(GREEN);
        Move_TransfromY(Coulor_feedback(packet_2->order1[0]));
        HAL_Delay(2000);

        txcmd_2[0] = 0x03;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

void task_4(Packet2 *packet_2)
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (packet_2->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(packet_2, 3000, 180);

                txcmd_2[0] = 0x04;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(packet_2, 3000, 180);

                txcmd_2[0] = 0x04;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(packet_2, 3000, 180);

                txcmd_2[0] = 0x04;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
            into_count++;
            flag = 1;
        }
        else if (packet_2->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(packet_2->order1[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x03;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(packet_2->order1[2]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x03;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 3:
                Move_TransfromY(Coulor_feedback(packet_2->order1[0]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x03;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
        }
        else if (packet_2->taskstate == 2 && flag == 0)
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[1]));
            HAL_Delay(2000);
            flag = 1;
            txcmd_2[0] = 0x03;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
        }
        else if (packet_2->taskstate == 3 && flag == 1)
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[2]));
            HAL_Delay(2000);
            flag = 0;
            txcmd_2[0] = 0x03;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
            break;
        }
    }
}

void task_5(Packet2 *packet_2)
{
    Move_TransfromX(-100);
    HAL_Delay(500);

    Move_TransfromY(-815 + Coulor_feedback(GREEN));
    HAL_Delay(2500);

    Move_TransfromZ(-90);
    HAL_Delay(2000);

    Move_TransfromY(-825 + Coulor_feedback(packet_2->order1[0]));
    HAL_Delay(2500);

    Move_TransfromX(70);
    HAL_Delay(700);

    txcmd_2[0] = 0x05;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}

void task_6(Packet2 *packet_2)
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (packet_2->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(packet_2, 3000, 90);

                txcmd_2[0] = 0x06;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(packet_2, 3000, 90);

                txcmd_2[0] = 0x06;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(packet_2, 3000, 90);

                txcmd_2[0] = 0x06;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
            into_count++;
            flag = 1;
        }
        else if (packet_2->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(packet_2->order1[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x05;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(packet_2->order1[2]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x05;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
        }
        else if (into_count == 3 && flag == 1)
        {
            break;
        }
    }
}

void task_7(void) // 这个是任务8，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-50);
    HAL_Delay(500);
    // 还是以绿色为开始
    Move_TransfromY(-930 + Coulor_feedback(GREEN));
    HAL_Delay(2500);

    Move_TransfromZ(-90);
    HAL_Delay(2000);

    Move_TransfromY(-455);
    HAL_Delay(1500);

    txcmd_2[0] = 0x07;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}

void task_8(Packet2 *packet_2) // 这个是任务9，就是把所有东西都写进去，然后直接返回
{
    if (packet_2->taskID == 8 && packet_2->taskstate == 0x00)
    {
        float K_ref = 0.1228f; // 用于换算返回的数值真实的数值
        Move_TransfromX((int32_t)((packet_2->ref_x) * K_ref));
        HAL_Delay(500);

        Move_TransfromY((int32_t)((packet_2->ref_y) * K_ref * 1.33));
        HAL_Delay(500);

        txcmd_2[0] = 0x08;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

// 这里第十个函数的话，那就要看packet2.order2的内容了，所以要修改，不能套用之前的

void task_9(Packet2 *packet_2) // 移动到粗加工去第一个颜色前面
{
    if (packet_2->taskID == 0x09 && packet_2->taskstate == 0x01)
    {
        Move_TransfromX(-50);
        HAL_Delay(500);

        Move_TransfromY(-395);
        HAL_Delay(2000);

        Move_TransfromZ(90);
        HAL_Delay(2000);

        Move_TransfromY(1755);
        HAL_Delay(4000);

        Move_TransfromZ(90);
        HAL_Delay(2000);

        Coulor_feedback(GREEN);
        Move_TransfromY(Coulor_feedback(packet_2->order2[0]));
        HAL_Delay(2000);

        txcmd_2[0] = 0x09;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

void task_10(Packet2 *packet_2) // 这个是任务10，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (packet_2->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(packet_2, 3000, 180);

                txcmd_2[0] = 10;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(packet_2, 3000, 180);

                txcmd_2[0] = 10;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(packet_2, 3000, 180);

                txcmd_2[0] = 10;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
            into_count++;
            flag = 1;
        }
        else if (packet_2->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(packet_2->order2[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x09;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(packet_2->order2[2]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x09;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 3:
                Move_TransfromY(Coulor_feedback(packet_2->order2[0]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x09;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
        }
        else if (packet_2->taskstate == 2 && flag == 0)
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[1]));
            HAL_Delay(2000);
            flag = 1;
            txcmd_2[0] = 0x09;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
        }
        else if (packet_2->taskstate == 3 && flag == 1)
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[2]));
            HAL_Delay(2000);
            flag = 0;
            txcmd_2[0] = 0x09;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
            break;
        }
    }
}

void task_11(Packet2 *packet_2) // 移动到精确加工区
{
    Move_TransfromX(-100);
    HAL_Delay(500);

    Move_TransfromY(-815 + Coulor_feedback(GREEN));
    HAL_Delay(2500);

    Move_TransfromZ(-90);
    HAL_Delay(2000);

    Move_TransfromY(-825 + Coulor_feedback(packet_2->order2[0]));
    HAL_Delay(2500);

    Move_TransfromX(70);
    HAL_Delay(700);

    txcmd_2[0] = 11;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}

void task_12(Packet2 *packet_2) // 这个是任务13，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (packet_2->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(packet_2, 1000, 90);

                txcmd_2[0] = 12;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(packet_2, 1000, 90);

                txcmd_2[0] = 12;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(packet_2, 1000, 90);

                txcmd_2[0] = 12;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
            into_count++;
            flag = 1;
        }
        else if (packet_2->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(packet_2->order2[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 11;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(packet_2->order2[2]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 11;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            default:
                break;
            }
        }
        else if (into_count == 3 && flag == 1)
        {
            break;
        }
    }
}

void task_13(Packet2 *packet_2)
{
    Move_TransfromX(-50);
    HAL_Delay(500);

    Move_TransfromY(-905 + Coulor_feedback(GREEN));
    HAL_Delay(2500);

    Move_TransfromX(-1785);
    HAL_Delay(4000);

    Move_TransfromXY_After(130);

    txcmd_2[0] = 13;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}
// 可以那些任务四的任务返回，就自己进行，别的就按照程序去返回。
void txcmd2_transmit(uint8_t *txcmd_2, Packet2 *packet_2)
{

    txcmd_2[0] = packet_2->taskID; // id
    // txcmd_2[2] = 0x00;//这个就看函数自己返回什么吧
    txcmd_2[1] = 0x01;                              // 完成了
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFFFF); // 10ms
}

void task_sum(Packet2 *packet_2)
{
    static TaskState current_state = TASK_IDLE;
    static TaskState last_executed_state = TASK_IDLE;

    // 状态转换
    if (current_state != packet_2->taskID)
    {
        current_state = packet_2->taskID;
    }

    // 如果当前任务已经执行过，直接返回
    if (current_state == last_executed_state && current_state != TASK_IDLE)
    {
        return 1;
    }

    // 状态执行
    switch (current_state)
    {
    case TASK_1:
        task_1();
        break;

    case TASK_2:
        task_2_real(packet_2);
        break;

    case TASK_3:
        task_3(packet_2);
        break;

    case TASK_4:
        task_4(packet_2);
        break;

    case TASK_5:
        task_5(packet_2);
        break;

    case TASK_6:
        task_6(packet_2);
        break;

    case TASK_7:
        task_7();
        break;

    case TASK_8:
        task_8(packet_2);
        break;

    case TASK_9:
        task_9(packet_2);
        break;

    case TASK_10:
        task_10(packet_2);
        break;

    case TASK_11:
        task_11(packet_2);
        break;

    case TASK_12:
        task_12(packet_2);
        break;

    case TASK_13:
        task_13(packet_2);
        break;

    default:
        return 0;
    }

    // 记录当前执行的任务状态
    last_executed_state = current_state;

    HAL_Delay(100); // 不知道这个HAL_Delay
    return 1;
}

void omega_calc()
{
    static int wrap_count = 0;   // 静态本地变量，记录圈数
    static float prev_omega = 0; // 静态本地变量，记录上一次的角度
    //float omega_1 = 0;
    uint8_t txcmd_33[1] = {0};

//     uint8_t txcmd_3[1] = {0};

//     txcmd_3[0]  =(uint8_t)(omega_1);

//    HAL_UART_Transmit(&huart3,txcmd_3, 1 , 0xFFFF);
    
    txcmd_33[0] = (uint8_t)(omega_1);

          //HAL_UART_Transmit(&huart3, txcmd_33, 1, 0xFFFF);
    //HAL_UART_Transmit(&huart3, txcmd_33 , 1, 0xFFFF);


    if (data_ready)//new_data_available
    {                               // 检查新数据是否可用
        

        // for (int i = 0; i < 44 - 7; i++)
        // {
        //     if (rxcmd5_app[i] == 0x55 && rxcmd5_app[i + 1] == 0x53)

        //     {
                // 计算当前角度（-180 到 180 度）

                //omega_1 = ((float)((int16_t)(rxcmd5_app[i + 7] << 8) | rxcmd5_app[i + 6])) / 32768 * 180;
                //omega_1 = ((float)((int16_t)(rx_buffer[5] << 8) | rx_buffer[6])) / 32768 * 180;


                //new_data_available = false; // 清除标志

                // txcmd_33[0] = (uint8_t)(omega_1);

                // HAL_UART_Transmit(&huart3, txcmd_33, 1, 0xFFFF);
                // HAL_UART_Transmit(&huart3, rxcmd5_app, 22, 0xFFFF);

                // 检测跳变并更新圈数
                if (prev_omega < 180 && prev_omega > 90 && omega_1 < -90 && omega_1 > -180)
                {
                    wrap_count++; // 正向跳变（经过 180 度）
                }
                else if (prev_omega < -90 && prev_omega > -180 && omega_1 > 90 && omega_1 < 180)
                {
                    wrap_count--; // 负向跳变（经过 -180 度）
                }
                else
                {
                    wrap_count = wrap_count;
                }

                if (omega_1 != 180 && omega_1 != -180)
                {
                    // 计算实际角度
                    omega = omega_1 + wrap_count * 360.0f;

                    // uint8_t txcmd_33[1] = {0};

                    //txcmd_33[0] = (uint8_t)(omega);

                    //HAL_UART_Transmit(&huart3, txcmd_33, 1, 0xFF);

                    // 更新上一次的角度
                    prev_omega = omega_1;

                    // return omega;
        //         }
                }
    }
    
        // return 0;  // 如果条件不满足，返回 0
}


// 在写一个z轴校零的函数
void omega_zero() // 角度校准变成零
{
    uint8_t txcmd_5[16] = {0};
    txcmd_5[0] = 0xFF;
    txcmd_5[1] = 0xAA;
    txcmd_5[2] = 0x00;
    txcmd_5[3] = 0xFF;
    txcmd_5[4] = 0x00;
    HAL_UART_Transmit(&huart5, txcmd_5, 5, 100);
}

float outer_PID_omega(float target_position) // 这个还是给x,y调试使用,z单独用一个
{                                            // 这里的current angle就是要输入的角度，从摄像头那边得来
    float kp_outer = 3.8, ki_outer = 0, kd_outer = 0.2;
    float dt = 0.05;
    // 这里的接受不能使用那个recieveit，因为这样会打断整个程序，而在那个时候写入内存没有意义，算了通过参数和返回值传递信息
    // 有什么接受不了的，主程序里面有实时的角度输入有啥问题吗，
    static float current_position = 0; // 每次进入，如果没有被赋予新的变量的话，就取开始的数值

    // 我可以在速度微调模式下关闭反馈"或者时时刻刻打开反馈"

    static float integral_outer = 0.0f;
    static float prev_error_outer = 0.0f;

    float error_outer = target_position - current_position;
    integral_outer += error_outer * dt;
    float derivative_outer = (error_outer - prev_error_outer) / dt;
    prev_error_outer = error_outer;

    float desired_angular_velocity = kp_outer * error_outer + ki_outer * integral_outer + kd_outer * derivative_outer;

    // 限幅输出，确保期望的角速度在合理范围内
    float max_desired_velocity = 300.0; // 根据底盘特性设置
    if (desired_angular_velocity > max_desired_velocity)
        desired_angular_velocity = max_desired_velocity;
    if (desired_angular_velocity < -max_desired_velocity)
        desired_angular_velocity = -max_desired_velocity;

    return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
}

// 梯形加减速控制函数
/// 这边默认的最大速度是1000，然后默认的加速度是20//这个加速度可以给大一点，

// 这里只需要继续加上一个角度纠正偏转就好了，假如已经到达位置了，就继续角度纠偏
uint8_t Move_To_Position(float target_x, float target_y, float target_omega, float acceleration_deceleration, float max_speed, float dt ,uint32_t TIMEOUT)
{                                          // 这里需要把握好延时的，要在那个电机控制的函数里考虑好全部的延时，计算信号传输的过程，然后别的地方的延时就不准卡着
    float current_speed_x = 0;             // 当前 x 方向速度
    float current_speed_y = 0;             // 当前 y 方向速度
    float distance_remaining_x = target_x; // 剩余 x 方向距离
    float distance_remaining_y = target_y; // 剩余 y 方向距离
    TrapezoidalState run_state = ACCEL;    // 运行状态
    float K = 1.0f;                        // 这就是一个参数，到时候就可以先修改这个来把实际的位移和之前的那个函数统一起来
    float direction_x;
    float direction_y;
    float distance_remaining;
    float total_distance = 0.0f;
    // 在运算的过程中规定一个基准的Omega，然后角度纠正偏转在这个基础上计算
    float omega_basic = omega;
    float omega_ref = omega_basic + target_omega;
    uint32_t basic_time = HAL_GetTick();
    // 计算总距离 //这个变量倒是不影响，不过也没啥用就是了

    // 运行循环
    while (1)
    {
        total_distance = sqrt(distance_remaining_x * distance_remaining_x + distance_remaining_y * distance_remaining_y);

        if (total_distance < 1.0f) // 这个给的距离的阈值不太好确定
        {
            direction_x = 0;
            direction_y = 0;
        }
        else
        {
            direction_x = distance_remaining_x / total_distance;
            direction_y = distance_remaining_y / total_distance;
        }
        // 这个是梯形减速的部分，计算x/y方向的主要速度
        //  更新速度控制
        if (run_state == ACCEL)
        { // 加速状态
            current_speed_x += acceleration_deceleration * direction_x * dt;
            current_speed_y += acceleration_deceleration * direction_y * dt;
            float current_speed = sqrt(current_speed_x * current_speed_x + current_speed_y * current_speed_y);
            if (current_speed >= max_speed)
            {
                current_speed_x = max_speed * direction_x;
                current_speed_y = max_speed * direction_y;
                run_state = RUN; // 进入匀速状态
            }
        }
        else if (run_state == RUN)
        { // 匀速状态
            distance_remaining = sqrt(distance_remaining_x * distance_remaining_x + distance_remaining_y * distance_remaining_y);
            if (distance_remaining <= (max_speed * max_speed) / (2 * acceleration_deceleration))
            {
                run_state = DECEL; // 进入减速状态
            }
        }
        else if (run_state == DECEL)
        { // 减速状态
            current_speed_x -= acceleration_deceleration * direction_x * dt;
            current_speed_y -= acceleration_deceleration * direction_y * dt;
            if (current_speed_x <= 0 && current_speed_y <= 0)
            {
                current_speed_x = 0;
                current_speed_y = 0;
                run_state = STOP; // 停止
            }
        }
        // 通过角度pid计算出角速度纠偏。
        /// 注意了，这个角度的纠正函数是内置的0.05秒的间隔，所以要那啥
        float current_w = outer_PID_omega(omega_ref - omega);

        // 然后还要有一个修正速度

        float offset_x = -current_w * dt * distance_remaining_y; // 横向偏移（x 方向）
        float offset_y = current_w * dt * distance_remaining_x;  // 横向偏移（y 方向）

        // 更新剩余距离，考虑角度纠偏的偏移
        distance_remaining_x -= current_speed_x * dt + offset_x;
        distance_remaining_y -= current_speed_y * dt + offset_y;

        // 调用电机驱动函数
        // 在这里调用电机驱动函数
        // 因为这个循环就在这个内部，所以只需要考虑信号传输的延迟就行
        // 这里加上一个把整体速度换算到每个轮子速度的函数
        // 麦轮运动学解算
        float Car_H = 1.67f;
        float Car_W = 2.38f;
        // 然后速度的矫正要在这个基础上进行，通过omega这一个参数，对速度进行修改，然后还要修改distance_remaining

        int16_t Vel1 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)) + K * current_speed_x - K * current_speed_y);
        int16_t Vel2 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)) + K * current_speed_x + K * current_speed_y);
        int16_t Vel3 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)) + K * current_speed_x + K * current_speed_y);
        int16_t Vel4 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)) + K * current_speed_x - K * current_speed_y);

        // 电机控制
        uint8_t acc = (uint8_t)(acceleration_deceleration), snF = 1;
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

        // 输出当前状态（可选）

        // 检查是否完成
        if (run_state == STOP && abs(target_omega - omega) < 3.0f)
        {
            // printf("Movement Complete!\n");
            // 这个是每个轮子的速度设置为零，然后就相当于急停
            Emm_V5_Vel_Control_Self(0, 0, 1, 1);

            break;
        }
        if (HAL_GetTick() - basic_time >= TIMEOUT)
        {
            Emm_V5_Vel_Control_Self(0, 0, 1, 1);

            break;
        }
    }
}

/// 这里先替换那个大范围的角度变换，采用omega作为参数

float Angle_PID_Control(float target_angle, float dt)
{
    // PID 控制参数
    float kp = 1.0; // 比例系数
    float ki = 0.0; // 积分系数
    float kd = 0.1; // 微分系数

    // 静态本地变量：用于保存 PID 控制器的状态
    static float angle_integral = 0.0;       // 积分项
    static float angle_previous_error = 0.0; // 上一次的误差

    // 计算角度差
    float angle_error = target_angle - omega;

    // 更新积分项（带限幅）
    angle_integral += angle_error * dt;
    float max_integral = 100.0; // 积分项限幅
    if (angle_integral > max_integral)
        angle_integral = max_integral;
    if (angle_integral < -max_integral)
        angle_integral = -max_integral;

    // 计算微分项
    float derivative = (angle_error - angle_previous_error) / dt;
    angle_previous_error = angle_error;

    // 计算 PID 输出
    float output = kp * angle_error + ki * angle_integral + kd * derivative;

    // 限幅输出
    float max_output = 50.0; // 输出限幅
    if (output > max_output)
        output = max_output;
    if (output < -max_output)
        output = -max_output;

    return output;
}

// 重置 PID 控制器的状态
void Reset_PID_State()
{
    // 静态本地变量的地址可以通过一个辅助函数重置
    // 这里使用一个标志位来重置状态
    extern float angle_integral;       // 声明外部静态变量
    extern float angle_previous_error; // 声明外部静态变量

    angle_integral = 0.0;
    angle_previous_error = 0.0;

    // printf("PID State Reset!\n");
}

// 转到特定角度的函数
void Rotate_To_Angle(float target_angle, float dt)
{
    // 设置角度容差（单位：度）
    float angle_tolerance = 1.0;

    // 设置超时时间（单位：秒）
    float timeout = 5.0; // 例如：5 秒超时
    float elapsed_time = 0.0;

    // 循环直到到达目标角度或超时
    while (fabs(target_angle - omega) > angle_tolerance)
    {
        // 检查是否超时
        if (elapsed_time >= timeout)
        {
            // printf("Timeout! Emergency Stop Triggered.\n");
            Emergency_Stop();  // 调用急停函数
            Reset_PID_State(); // 重置 PID 状态
            return;
        }

        // 调用角度 PID 控制器
        float output = Angle_PID_Control(target_angle, dt);

        // 输出当前状态（可选）
        // printf("Current Angle: %.2f, PID Output: %.2f, Elapsed Time: %.2f\n", omega, output, elapsed_time);

        // 这里可以添加电机控制逻辑，将 output 传递给电机
        // 例如：Drive_Motor(output);

        // 更新已用时间
        elapsed_time += dt;

        // 假设 omega 由外部传感器更新，这里不需要手动更新 omega
    }

    // printf("Target Angle Reached!\n");
    Reset_PID_State(); // 任务完成后重置 PID 状态
}

uint8_t Move_To_Position_Z(float target_omega, float acceleration_deceleration, float max_speed, float dt ,uint32_t TIMEOUT)
{ // 这里需要把握好延时的，要在那个电机控制的函数里考虑好全部的延时，计算信号传输的过程，然后别的地方的延时就不准卡着

    float K = 1.0f; // 这就是一个参数，到时候就可以先修改这个来把实际的位移和之前的那个函数统一起来

    float omega_basic = omega;
    float omega_ref = omega_basic + target_omega;
    uint32_t basic_time = HAL_GetTick();
    float current_w = 0;
    // 计算总距离 //这个变量倒是不影响，不过也没啥用就是了
    static last_omega = 0 ;

    // 运行循环
    while (1)
    {
        

        current_w = outer_PID_omega(omega_ref - omega);

        // 然后还要有一个修正速度

        // 调用电机驱动函数
        // 在这里调用电机驱动函数
        // 因为这个循环就在这个内部，所以只需要考虑信号传输的延迟就行
        // 这里加上一个把整体速度换算到每个轮子速度的函数
        // 麦轮运动学解算
        float Car_H = 1.67f;
        float Car_W = 2.38f;
        // 然后速度的矫正要在这个基础上进行，通过omega这一个参数，对速度进行修改，然后还要修改distance_remaining

        int16_t Vel1 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel2 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel3 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel4 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)));

        // 电机控制
        uint8_t acc = (uint8_t)(acceleration_deceleration), snF = 1;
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

        // 输出当前状态（可选）

        // 检查是否完成
        if (abs(target_omega - omega) < 1e-3 ) //&& abs(omega - last_omega ) < 1e-2)
        {
            // printf("Movement Complete!\n");
            // 这个是每个轮子的速度设置为零，然后就相当于急停
            //Emm_V5_Vel_Control_Self(0, 0, 1, 1);
            Emm_V5_Stop_Now(0x00, 0); // �õ������ֹͣ�˶�

            

            break;
        }
        if (HAL_GetTick() - basic_time >= TIMEOUT)
        {
            Emm_V5_Vel_Control_Self(0, 0, 1, 1);

            break;
        }

        last_omega = omega ;
        

    }
}
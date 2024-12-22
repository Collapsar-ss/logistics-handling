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

void Move_TransfromY(int32_t Y)
{
    int32_t Target1, Target2, Target3, Target4 = 0;

    Target3 = +Y; // 实验结果，不知道为啥与理论不一样，现在是规定的向左为正
    Target1 = -Y;
    Target2 = +Y;
    Target4 = -Y;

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

    // 我可以在速度微调模式下关闭反馈“或者时时刻刻打开反馈”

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

    // 我可以在速度微调模式下关闭反馈“或者时时刻刻打开反馈”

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

    // 我可以在速度微调模式下关闭反馈“或者时时刻刻打开反馈”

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

    //HAL_Delay(10);            // 因为间隔是0.05秒，所以50间隔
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

    ///HAL_Delay(46);            // 因为间隔是0.05秒，所以50间隔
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

    //HAL_Delay(46);            // 因为间隔是0.05秒，所以50间隔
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

// void Move_TransformXYZ_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
// {
//     int16_t W = 0;                            // 这是角速度
//     int32_t ref_Z = (int32_t)(packet->ref_z); // 好了现在可以进行转换了

//     W = (int16_t)(outer_PID_Z((float)ref_Z)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

//     int16_t Vx = 0; // 这是速度控制

//     int16_t ref_X = (int16_t)(packet->ref_x); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

//     Vx = (int16_t)(outer_PID((float)ref_X)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

//     int16_t Vy = 0; // 这是速度控制

//     int16_t ref_Y = (int16_t)(packet->ref_y); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

//     Vy = (int16_t)(outer_PID((float)ref_Y)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

//     int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

//     // 这里的参数也要带回去改
//     uint16_t Car_H = 167, Car_W = 238; // 这个变量随便什么格式，只要知道速度是int16_t,位置uint32_t;
//     // 关于这个是角度还是弧度，还是要看具体参数，，所以只需要最后加上一个系数即可，不要纠结
//     //(之后每个电机测试完再决定一个用于平衡的参数)
//     Vel3 = -W * (Car_H / 2 + Car_W / 2) + Vx + Vy;
//     Vel1 = -W * (Car_H / 2 + Car_W / 2) + Vx - Vy;
//     Vel2 = +W * (Car_H / 2 + Car_W / 2) + Vx + Vy;
//     Vel4 = +W * (Car_H / 2 + Car_W / 2) + Vx - Vy;

//     HAL_Delay(46); // 因为间隔是0.05秒，所以50间隔

//     uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
//     Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
//     HAL_Delay(1);
//     Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
//     HAL_Delay(1);
//     Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
//     HAL_Delay(1);
//     Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
//     HAL_Delay(1);
//     Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
// }

// 要有返回值自己判断的底盘
uint8_t Move_TransformXYZ_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{

    int16_t K = 1; // 这是按照那个细分来的，假如细分从16变成64，这里再同时扩大四倍，就会那啥

    int16_t W = 0;                    // 这是角速度
    int32_t ref_Z = -(packet->ref_z); // 好了现在可以进行转换了(改一下方向)

    W = (int16_t)(outer_PID_Z((float)ref_Z)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vx = 0; // 这是速度控制

    int16_t ref_X = (int16_t)(packet->ref_x); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)


    ///这里说是前后调整的很好，于是采用这个试一下
    Vx = (int16_t)(outer_PID((float)ref_X)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vy = 0; // 这是速度控制

    int16_t ref_Y = (int16_t)(packet->ref_y); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vy = (int16_t)(outer_PID_Y((float)ref_Y)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

    // 直接在中间加上函数就行，判断是否到位，大致位置就是差30mm，也就是3cm都行
    // int32_t ref_Z_check = (int32_t)labs((long)ref_Z); // 使用 labs 计算 long 类型的绝对值

    // 检查 ref_X, ref_Y 是否在 -30 到 30 之间
    // 检查 ref_Z 是否在 -30 到 30 之间（注意转换为 int32_t 后处理）

    ///

    if ((abs((int)ref_X) <= 10 && abs((int)ref_Y) <= 8 && abs((int)ref_Z) <= 300))
    {
        Emm_V5_Vel_Control_Self( 0x00,  0 ,  1 , 1);
        HAL_Delay(10);
        return 1; // 在这里return之后，就会退出函数，不再执行。
    }//
    //照理来说进来这个程序，信号就应该一直是
    if (packet->taskstate == 1)
    {
        Emm_V5_Vel_Control_Self( 0x00,  0 ,  1 , 1);
        HAL_Delay(10);
        return 1; // 在这里return之后，就会退出函数，不再执行。
        
    }
    

    // 这里的参数也要带回去改
    float Car_H = 1.67f;
    float Car_W = 2.38f;
    // 这个变量随便什么格式，只要知道速度是int16_t,位置uint32_t;
    // 关于这个是角度还是弧度，还是要看具体参数，，所以只需要最后加上一个系数即可，不要纠结
    //(之后每个电机测试完再决定一个用于平衡的参数)
    Vel3 = (int16_t)(K * (-W * (Car_H / 2 + Car_W / 2))) + K * Vx + K * Vy;
    Vel1 = (int16_t)(K * (-W * (Car_H / 2 + Car_W / 2))) + K * Vx - K * Vy;
    Vel2 = (int16_t)(K * (+W * (Car_H / 2 + Car_W / 2))) + K * Vx + K * Vy;
    Vel4 = (int16_t)(K * (+W * (Car_H / 2 + Car_W / 2))) + K * Vx - K * Vy;

    //HAL_Delay(46); // 因为间隔是0.05秒，所以50间隔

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
    return 0;
}

// 可能最后xyz调整所需要的PID不相同，到时候插入参数即可，即pid作为参数传入
// 这是一个临时实验的函数，没啥意义

void Move_TransformZ_Micro_Self(void) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t W = 0;                  // 这是角速度
    int32_t ref_Z = (int32_t)(900); // 好了现在可以进行转换了

    W = (int16_t)(outer_PID_Z((float)ref_Z)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

    // 这里的参数也要带回去改
    uint16_t Car_H = 167, Car_W = 238; // 这个变量随便什么格式，只要知道速度是int16_t,位置uint32_t;
    // 关于这个是角度还是弧度，还是要看具体参数，，所以只需要最后加上一个系数即可，不要纠结
    //(之后每个电机测试完再决定一个用于平衡的参数)
    Vel3 = -W * (Car_H / 2 + Car_W / 2);
    Vel1 = -W * (Car_H / 2 + Car_W / 2);
    Vel2 = +W * (Car_H / 2 + Car_W / 2);
    Vel4 = +W * (Car_H / 2 + Car_W / 2);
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

// 内环，输入期望的角速度，得到输出的控制量
// 这个pid我觉得是不需要的，电机自己内置了pid调节
// 所以速度的反馈也是不需要的。
float inner_PID(float kp_inner, float ki_inner, float kd_inner, float desired_angular_velocity, float current_angular_velocity, float dt)
{ // 这里当前的角速度，要从电机的反馈得来，通过解算出当前的角速度
    static float integral_inner = 0.0f;
    static float prev_error_inner = 0.0f;

    float error_inner = desired_angular_velocity - current_angular_velocity;
    integral_inner += error_inner * dt;
    float derivative_inner = (error_inner - prev_error_inner) / dt;
    prev_error_inner = error_inner;

    float control_output = kp_inner * error_inner + ki_inner * integral_inner + kd_inner * derivative_inner;

    // 限幅输出，确保控制量在底盘的执行器能接受的范围内
    float max_control_output = 10000.0f; // 根据底盘的执行器特性设置
    if (control_output > max_control_output)
        control_output = max_control_output;
    if (control_output < -max_control_output)
        control_output = -max_control_output;

    return control_output;
}

int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, 1000);
    return ch;
}

// 写一个检测到位的命令函数
// 我觉得就检测单个电机的到位情况，然后延迟100ms，别的应该也就到位了。
// 这里说一下，rxcmd_1是和电机的通信，用于位置模式的位置移动，(代表rxcmd1)
// 而和树莓派的通信，就是直接用Packet2 * packet_2(也就是代表全局变量中的packet2)
uint8_t Check_Position(uint8_t *rxcmd_1)
{
    static uint32_t startTime= 0 ; // 获取当前时间作为开始时间
    uint32_t elapsedTime = 0;
    // 已过去的时间
    elapsedTime = HAL_GetTick() - startTime; // 计算已过去的时间
                                             // 注意明天要去修改电机的参数，要求到位就返回

    // if (rxcmd_1[0] == 0x01)
    //  只检查一号电机的到位情况
    //HAL_UART_Transmit(&huart3, rxcmd_1, sizeof(rxcmd_1), 0xFFFF);
    //这里好像发现了，不知道为什么，后面几个位置才是正确的数据
    if (rxcmd_1[1] == 0xFD && rxcmd_1[2] == 0x9F) // && rxcmd_1[3] == 0x6B)
    {
        rxcmd_1[1] = 0x00;
        rxcmd_1[2] = 0x00;
        elapsedTime = 0 ;
        startTime = 0 ;
        HAL_Delay(300); // 延迟0.3s进行下一步动作
        //HAL_UART_Transmit(&huart3, rxcmd_1, sizeof(rxcmd_1), 0xFFFF);
        return 1; // 条件满足，立即返回1
    }
    
    else if (elapsedTime >= 5000) // 目前觉得5000应该是够用了，要是之后每一个都卡在5s，那就是电机返回值有问题
    {
        elapsedTime = 0 ;
        startTime = 0 ;
        return 1; // 超时，返回1
    }
    else
    {
        return 0; // 没有超时，返回0
    }

    // HAL_Delay(10); // 等待一段时间再检查(0.01秒检查一次)

    // HAL_Delay(1);
}

int32_t Coulor_feedback(enum Color color)//测试没有问题，只要每次进行一个新的任务之前，把颜色重置回绿色就行
{
    static enum Color color_last = GREEN;//直接默认位置在绿色前面，然后通过计算，算出需要的位移,
    enum Color color_now = color;
    int32_t ref_position = 0;

    ref_position = (color - color_last) * 150;


    color_last = color_now;//记录上次所在的位置，之后可以每个六次更新这个color_last，就是每次归位成绿色再进行计算
    return ref_position;

}

// 其实还需要写一个发送的函数，用于发送数据啥的，在每一个任务完成之后，发送指令

// 下面写每个流程的任务函数。
uint8_t task_1(uint8_t *rxcmd_1) // 你搞错了把，和电机通信的是usart1
{

    Move_TransfromXY(130); // 130
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    HAL_Delay(1000);
    Move_TransfromY(400); // 1320 400
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    HAL_Delay(3000);
    Move_TransfromY(920); // 1320
    HAL_Delay(1500);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    //HAL_Delay(100);
    return 1; // 1表示任务完成
}

uint8_t task_2_real(Packet2 *packet_2, uint8_t *rxcmd_1)
{//这里用位置模式去调整的话，需要考虑一个参数，因为并没有实际对应上。同样的数值，横着的就是要比竖着的多
    float K_ref = 0.1228f;//用于换算返回的数值真实的数值
    Move_TransfromX((int32_t)((packet_2->ref_x) * K_ref)); //
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    HAL_Delay(1000);
    Move_TransfromY((int32_t)((packet_2->ref_y) * K_ref * 1.33));
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    HAL_Delay(1000);
    // 这里角度的调整先不上线，会影响前面的精度
    // Move_TransfromZ(packet_2->ref_z);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    // uint8_t txd[1] = {0x01};
    // HAL_UART_Transmit(&huart2, txd[0],1, 100);
    return 1; // 1表示任务完成
}

// 这个变量的写法表示写进来的应该要是全局变量中的packet2

/// @brief 这个是精确调整的函数
/// @param packet_2 
/// @return 
uint8_t task_2(Packet2 *packet_2) // 好像这么编程确实比较麻烦，把uart写到结构体里面确实会轻松很多
{
    // 不修改细分了，前面的数值太抽象了
    // Emm_V5_Change_Subdivision_Up();
    // HAL_Delay(100);
    while (Move_TransformXYZ_Micro(packet_2) != 1) // 就是返回数值不是一的话，就重新循环
    {
    }
    //校准完成之后，需要有一个发送信号是零的“急停”
    
    // Emm_V5_Change_Subdivision_Down();
    // HAL_Delay(100);

    // 这里真的要那个停止，不然就会以一个速度一直在偏离
    //  这里需要树莓派发一个信号直接停止电机
    //  写一个紧急停止信号，
    HAL_Delay(1);
    // Emm_V5_Stop_Now(0x00, 0); // 全部停止，多机同步为false
    // Emm_V5_Vel_Control_Self(0x00, 0, 1,0);//代替急停

    return 1;
}
// 这里需要注意了，要先向右边移动，然后返回到位命令之后，才能开始运动，然后也搞一个
// 还要搞一个超时检测，超过时间没有到位就想后面走。



uint8_t task_3(uint8_t *rxcmd_1, Packet2 *packet_2)
{
    Move_TransfromX(-50);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }

    HAL_Delay(500);
    Move_TransfromY(-395);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }

    HAL_Delay(2000);
    Move_TransfromZ(180);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }

    HAL_Delay(3000);
    Move_TransfromX(1755);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    HAL_Delay(4000);
    Coulor_feedback(GREEN);
    Move_TransfromY(Coulor_feedback(packet_2->order1[0]));
    HAL_Delay(1000);
    return task_finished; // 应该是完成啦
}
// 当收到了返回的1/2/3/5，执行对应指令
//  uint8_t task_4(uint8_t *rxcmd_1, Packet2 *packet_2) // 这里感觉有点纠结，不太好写
//  {                                                   // 这里的逻辑好像又不太好写，因为好像要写六种代码？
//      // 会多次进入这一个函数，进入三次，所以加入一个静态本地变量，后面进来的话就执行后面的
//      static uint8_t flag = 0; // 第一次进
//      flag++;                  // 每次进入后移动一位
//      // 1 2 3 红绿蓝
//      if (packet_2->order1[0] == RED && packet_2->order1[1] == GREEN && packet_2->order1[2] == BLUE)
//      {
//          if (flag == 1) // 第一次进入
//          {
//              Move_TransfromY(-150);
//              while (Check_Position(rxcmd_1) != 1)
//              {
//              }
//              while (task_2(packet_2) != 1) // 如果没有调整好，继续
//              {
//                  return 4;
//              }
//          }

//         if (flag == 2)
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 3)
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             return 5;
//         }

//     }
//     // 1  3  2 红蓝绿
//     if (packet_2->order1[0] == RED && packet_2->order1[1] == BLUE && packet_2->order1[2] == GREEN)
//     {
//         if (flag == 1) // 第一次进入
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }

//         if (flag == 2)
//         {
//             Move_TransfromY(300);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 3)
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             return 5;
//         }
//     }

//     // 2  1  3  绿红蓝
//     if (packet_2->order1[0] == GREEN && packet_2->order1[1] == RED && packet_2->order1[2] == BLUE)
//     {
//         if (flag == 1) // 第一次进入
//         {
//             Move_TransfromY(0);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }

//         if (flag == 2)
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 3)
//         {
//             Move_TransfromY(300);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
//         {
//             Move_TransfromY(0);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             return 5;
//         }
//     }
//     // 2  3  1  绿蓝红
//     if (packet_2->order1[0] == GREEN && packet_2->order1[1] == BLUE && packet_2->order1[2] == RED)
//     {
//         if (flag == 1) // 第一次进入
//         {
//             Move_TransfromY(0);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }

//         if (flag == 2)
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 3)
//         {
//             Move_TransfromY(-300);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
//         {
//             Move_TransfromY(0);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             return 5;
//         }
//     }
//     //  3  1  2  蓝红绿
//     if (packet_2->order1[0] == BLUE && packet_2->order1[1] == RED && packet_2->order1[2] == GREEN)
//     {
//         if (flag == 1) // 第一次进入
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }

//         if (flag == 2)
//         {
//             Move_TransfromY(-300);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 3)
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             return 5;
//         }
//     }
//     // 3  2  1  蓝绿红
//     if (packet_2->order1[0] == BLUE && packet_2->order1[1] == GREEN && packet_2->order1[2] == RED)
//     {
//         if (flag == 1) // 第一次进入
//         {
//             Move_TransfromY(150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }

//         if (flag == 2)
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;
//             }
//         }
//         if (flag == 3)
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             while (task_2(packet_2) != 1) // 如果没有调整好，继续
//             {
//                 return 4;//约定好的，调整到位了就返回4
//             }
//         }
//         if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
//         {
//             Move_TransfromY(-150);
//             while (Check_Position(rxcmd_1) != 1)
//             {
//             }
//             return 5;
//         }
//     }

// }

// 任务大致需求，任务三就要移动到对应的id前面，返送3.1.。然后接收到4.0，的信号，就要开始对其
// 对齐完成后，发送4.颜色id
// 三个任务都完成后，发送4.5.
// 校准完返回4.4  整个完成返回4.5

// 有一个问题，要设置程序三只能进行一次，不是和上次不一样，是真的只能进行一次，不然再后面程序四修改了任务代码
// 就会出现问题

// uint8_t task_4(uint8_t *rxcmd_1, Packet2 *packet_2, uint8_t *txcmd_2)
// {
//     // 在task4函数内部只进行不同命令的分类，并且对于这种可能多次进入的函数，在这里检测是否和上次输入相同
//     // 然后在外面只需要给task4之类的多个进入权限，然后在task4内部判断命令是否改变
//     //
//     // 而别的函数就只进行一次，因为都是
//     // 然后4.0这种不计入次数，只是不进行执行。只有有效的4.1，4.2.4.3才记录次数并且根据任务码执行不同的命令
//     // 然后根据计数的不同，执行的指令和返回数值都不同
//     // 在开始之后，已经在第一个对应颜色的前面了
//     // 受到4.0，开始调整，收到4.5，移动到对应位置，并且最后一次收到4.5然后到位之后，返回4.5
//     static uint8_t into_count = 0; // 4.0进入，则开始校准所有信号都要防止不同的二次输入，只是4.0，不计数，
//     static uint8_t last_taskID = 0xFF;
//     static uint8_t last_state = 0xFF; // 返回4.颜色就是对其了
//     // 其实上面返回的4.0 和4.1做出区分就好了。
//     if (packet_2->taskID == last_taskID && packet_2->taskstate == last_state)
//     {
//         return 0; // 和上次一样的指令就不执行 ///随便返回一个乱七八糟的数字，反正不执行就行
//     }
//     // 返回4.0，开始校准

//     if (packet_2->taskstate == 0) // 其实只要是进来了，就判断这一个零就好了
//     {                             /// 这就是对接下来的别的要调用这个函数的别的程序重新定义了//其实只需要接收这一个零就好了，
//         task_2(packet_2);         // 直接执行校准
//         txcmd_2[0] = 4;
//         txcmd_2[1] = 0;
//         HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF);
//         return 0; // 校准执行完成后，直接返回
//     }
//     // 之后的多个程序都要用到这个函数，所以当进来的taskid改变之后，就要视作一个新的函数
//     if (packet_2->taskID != last_taskID)
//     {
//         into_count = 0; // 在别的程序不同的id进来的话，就先清空那啥，(其实后面假如用世界坐标，就不)
//         // 用绝对位置，世界坐标的话，就不需要记录次数，只需要根据之前记录的绝对位置形成位移
//     }

//     into_count++; // 开始进行计数，然后//
//     /// 这里想起来了，后面的也不能直接复制，这里的order要的顺序时不同的
//     /// 注意到红色在右手边方向，    绿色在中间，     蓝色在左手边方向。
//     // 再注意向左是正方向，，向右是负方向。
//     // 需要直接移动到第二个,

//     // 1   2   3    红绿蓝
//     if (packet_2->order1[0] == RED && packet_2->order1[1] == GREEN && packet_2->order1[2] == BLUE)
//     {                        //////////////////要改order的种类
//                              // 注意当第一次进来的时候，已经在第一个颜色的位置了，所以要开始想第二个颜色移动
//         if (into_count == 1) // 从第一个颜色开始移动到第二个颜色
//         {
//             Move_TransfromY(150); ///////////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1; // 这个就是在完成后继续返回 3.。1，神奇逻辑，能用就行
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 2) // 开始移动到第三个颜色
//         {
//             Move_TransfromY(150); ///////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 3) // 开始移动到正中间
//         {
//             Move_TransfromY(-150); //////////////要改怎么移动到中间

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//     }
//     /////   1   3    2 红懒绿
//     else if (packet_2->order1[0] == RED && packet_2->order1[1] == BLUE && packet_2->order1[2] == GREEN)
//     {                        //////////////////要改order的种类
//         if (into_count == 1) // 开始移动到第二个颜色
//         {
//             Move_TransfromY(300); ///////////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 2) // 开始移动到第三个颜色
//         {
//             Move_TransfromY(-150); ///////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 3) // 开始移动到正中间
//         {
//             // Move_TransfromX(-150);//////////////要改怎么移动到中间

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }

//             txcmd_2[0] = packet_2->taskID;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//     }
//     ///  2   1    3绿红蓝
//     else if (packet_2->order1[0] == GREEN && packet_2->order1[1] == RED && packet_2->order1[2] == BLUE)
//     {                        //////////////////要改order的种类
//         if (into_count == 1) // 开始移动到第二个颜色
//         {
//             Move_TransfromY(-150); ///////////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 2) // 开始移动到第三个颜色
//         {
//             Move_TransfromY(300); ///////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 3) // 开始移动到正中间
//         {
//             Move_TransfromY(-150); //////////////要改怎么移动到中间

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//     }
//     ///  2   3   1    绿蓝红
//     else if (packet_2->order1[0] == GREEN && packet_2->order1[1] == BLUE && packet_2->order1[2] == RED)
//     {                        //////////////////要改order的种类
//         if (into_count == 1) // 开始移动到第二个颜色
//         {
//             Move_TransfromY(150); ///////////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 2) // 开始移动到第三个颜色
//         {
//             Move_TransfromY(-300); ///////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 3) // 开始移动到正中间
//         {
//             Move_TransfromY(150); //////////////要改怎么移动到中间

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//     }

//     //   3   1    2  蓝  红  绿
//     else if (packet_2->order1[0] == BLUE && packet_2->order1[1] == RED && packet_2->order1[2] == GREEN)
//     {                        //////////////////要改order的种类
//         if (into_count == 1) // 开始移动到第二个颜色
//         {
//             Move_TransfromY(-300); ///////////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 2) // 开始移动到第三个颜色
//         {
//             Move_TransfromY(150); ///////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 3) // 开始移动到正中间
//         {
//             // Move_TransfromX(150);//////////////要改怎么移动到中间

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }

//             txcmd_2[0] = packet_2->taskID;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//     }
//     ////   3    2    1   蓝 绿 红
//     else if (packet_2->order1[0] == BLUE && packet_2->order1[1] == GREEN && packet_2->order1[2] == RED)
//     {                        //////////////////要改order的种类
//         if (into_count == 1) // 开始移动到第二个颜色
//         {
//             Move_TransfromY(-150); ///////////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 2) // 开始移动到第三个颜色
//         {
//             Move_TransfromY(-150); ///////////要改移动到的位置

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);

//             txcmd_2[0] = packet_2->taskID - 1;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//         if (into_count == 3) // 开始移动到正中间
//         {
//             Move_TransfromY(150); //////////////要改怎么移动到中间

//             // while (Check_Position(rxcmd_1) != 1)
//             // {
//             // }
//             HAL_Delay(1000);
//             // 完成任务返回4.1
//             txcmd_2[0] = packet_2->taskID;
//             txcmd_2[1] = 0x01;
//             HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
//             // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
//             // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
//         }
//     }

//     // 这个序号的更新放在程序最后，每次执行。更新
//     last_taskID = packet_2->taskID;
//     last_state = packet_2->taskstate;

//     if (into_count == 3) // 这是对所有返回4.1之后的程序的自动启动，
//     {
//         packet_2->taskID = packet_2->taskID + 1; // 自动调整到下一个程序
//         packet_2->taskstate = 0;
//     }

//     return 0; /// 整体最后退出，不要通过主程序发送命令了
// }
// 这个task5可能也需要修改

uint8_t task_4(uint8_t *rxcmd_1, Packet2 *packet_2 ,  uint8_t* txcmd_2 ) // 这个是任务4，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0; // 4.0进入，则开始校准所有信号都要防止不同的二次输入，只是4.0，不计数，
    static uint8_t last_taskID = 0xFF;
    static uint8_t last_state = 0xFF; // 返回4.颜色就是对其了
    // 其实上面返回的4.0 和4.1做出区分就好了。

    if (packet_2->taskID != last_taskID)
    {
        into_count = 0; // 在别的程序不同的id进来的话，就先清空那啥，(其实后面假如用世界坐标，就不)
        // 用绝对位置，世界坐标的话，就不需要记录次数，只需要根据之前记录的绝对位置形成位移
    }
    if (packet_2->taskID == last_taskID && packet_2->taskstate == last_state)
    {
        return 0; // 和上次一样的指令就不执行 ///随便返回一个乱七八糟的数字，反正不执行就行
    }
    // 返回4.0，开始校准

    if (packet_2->taskstate == 0) // 其实只要是进来了，就判断这一个零就好了
    {                             /// 这就是对接下来的别的要调用这个函数的别的程序重新定义了//其实只需要接收这一个零就好了，
        task_2(packet_2);         // 直接执行校准
        txcmd_2[0] = packet_2->taskID;
        txcmd_2[1] = 0;
        last_taskID = packet_2->taskID;
        last_state = 0;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF);
       

        return 0; // 校准执行完成后，直接返回
    }
    // 之后的多个程序都要用到这个函数，所以当进来的taskid改变之后，就要视作一个新的函数
    

    into_count++; // 开始进行计数，然后//
    /// 这里想起来了，后面的也不能直接复制，这里的order要的顺序时不同的
    /// 注意到红色在右手边方向，    绿色在中间，     蓝色在左手边方向。
    // 再注意向左是正方向，，向右是负方向。
    // 需要直接移动到第二个,

    // 1   2   3    红绿蓝
    //这里要注意了，因为已经移动到了第一个颜色的位置，所以现在要移动到第二个去
        if (into_count == 1) // 从第一个颜色开始移动到第二个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[1])); ///////////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1; // 这个就是在完成后继续返回 3.。1，神奇逻辑，能用就行
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 2) // 开始移动到第三个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[2])); ///////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 3) // 开始重新移动到第一个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[0])); //////////////要改怎么移动到中间

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 4) // 开始重新移动到第2个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[1])); //////////////要改怎么移动到中间

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 5) // 开始重新移动到第3个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[2])); //////////////要改怎么移动到中间

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        // 这个序号的更新放在程序最后，每次执行。更新
    last_taskID = packet_2->taskID;
    last_state = packet_2->taskstate;
    //因为我不需要回中间，所以在第五次
    if (into_count == 6) // 这是对所有返回4.1之后的程序的自动启动，
    {
        packet_2->taskID = (packet_2->taskID) + 1; // 自动调整到下一个程序
        packet_2->taskstate = 0;
        flag_jump = 1;
    }
    return 0 ;
}

uint8_t task_5(uint8_t *rxcmd_1, Packet2 *packet_2) // 这个是任务5，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-100);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(500);
    //在这里相当于需要先移动到绿色所在位置，然后再那啥,同时颜色换成绿色
    Move_TransfromY(-775 + Coulor_feedback(GREEN));
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2500);
    Move_TransfromZ(-90);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2000);
    //这里是先移动到绿色，然后再移动到对应的颜色。
    Move_TransfromY(-825 + Coulor_feedback(packet_2->order1[0])); // 说实话这个数据我不太确定，有待商榷
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2500);
    Move_TransfromX(100);
    HAL_Delay(500);
    
    return task_finished; // 应该是完成啦
}

uint8_t task_6(uint8_t *rxcmd_1, Packet2 *packet_2, uint8_t *txcmd_2) // 这个是任务6，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0; // 4.0进入，则开始校准所有信号都要防止不同的二次输入，只是4.0，不计数，
    static uint8_t last_taskID = 0xFF;
    static uint8_t last_state = 0xFF; // 返回4.颜色就是对其了
    // 其实上面返回的4.0 和4.1做出区分就好了。

    if (packet_2->taskID != last_taskID)
    {
        into_count = 0; // 在别的程序不同的id进来的话，就先清空那啥，(其实后面假如用世界坐标，就不)
        // 用绝对位置，世界坐标的话，就不需要记录次数，只需要根据之前记录的绝对位置形成位移
    }
    if (packet_2->taskID == last_taskID && packet_2->taskstate == last_state)
    {
        return 0; // 和上次一样的指令就不执行 ///随便返回一个乱七八糟的数字，反正不执行就行
    }
    // 返回4.0，开始校准

    if (packet_2->taskstate == 0) // 其实只要是进来了，就判断这一个零就好了
    {                             /// 这就是对接下来的别的要调用这个函数的别的程序重新定义了//其实只需要接收这一个零就好了，
        task_2(packet_2);         // 直接执行校准
        txcmd_2[0] = packet_2->taskID;
        txcmd_2[1] = 0;
        last_taskID = packet_2->taskID;
        last_state = 0;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF);
       

        return 0; // 校准执行完成后，直接返回
    }
    into_count++; // 开始进行计数，然后//
    /// 这里想起来了，后面的也不能直接复制，这里的order要的顺序时不同的
    /// 注意到红色在右手边方向，    绿色在中间，     蓝色在左手边方向。
    // 再注意向左是正方向，，向右是负方向。
    // 需要直接移动到第二个,

    // 1   2   3    红绿蓝
    //这里要注意了，因为已经移动到了第一个颜色的位置，所以现在要移动到第二个去
        if (into_count == 1) // 从第一个颜色开始移动到第二个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[1])); ///////////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = (packet_2->taskID) - 1; // 这个就是在完成后继续返回 3.。1，神奇逻辑，能用就行
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 2) // 开始移动到第三个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order1[2])); ///////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = (packet_2->taskID) - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
    last_taskID = packet_2->taskID;
    last_state = packet_2->taskstate;
    //因为我不需要回中间，所以在第五次
    if (into_count == 3) // 这是对所有返回4.1之后的程序的自动启动，
    {
        packet_2->taskID = (packet_2->taskID) + 1; // 自动调整到下一个程序
        packet_2->taskstate = 0;
        flag_jump = 1;
    }
}

uint8_t task_7(uint8_t *rxcmd_1) // 这个是任务8，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-50);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(500);
    //还是以绿色为开始
    Move_TransfromY(-960 + Coulor_feedback(GREEN) );
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2500);
    
    Move_TransfromZ(-90);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2000);
    Move_TransfromY(-455); // 说实话这个数据我不太确定，有待商榷
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(1500);
    return task_finished; // 应该是完成啦
}

uint8_t task_8(Packet2 * packet_2 ,uint8_t *rxcmd_1) // 这个是任务9，就是把所有东西都写进去，然后直接返回
{
    task_2_real(packet_2,rxcmd_1);
    return task_finished;
}

//这里第十个函数的话，那就要看packet2.order2的内容了，所以要修改，不能套用之前的

uint8_t task_9(uint8_t *rxcmd_1 ,Packet2 *packet_2) // 移动到粗加工去第一个颜色前面
{
    Move_TransfromX(-50);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }

    HAL_Delay(500);
    Move_TransfromY(-395);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }

    HAL_Delay(1500);
    Move_TransfromZ(180);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }

    HAL_Delay(3000);
    Move_TransfromX(1755);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    HAL_Delay(4000);
    Coulor_feedback(GREEN);
    Move_TransfromY(Coulor_feedback(packet_2->order2[0]));
    return task_finished; // 应该是完成啦
}

uint8_t task_10(uint8_t *rxcmd_1, Packet2 *packet_2, uint8_t *txcmd_2) // 这个是任务10，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0; // 4.0进入，则开始校准所有信号都要防止不同的二次输入，只是4.0，不计数，
    static uint8_t last_taskID = 0xFF;
    static uint8_t last_state = 0xFF; // 返回4.颜色就是对其了
    // 其实上面返回的4.0 和4.1做出区分就好了。

    if (packet_2->taskID != last_taskID)
    {
        into_count = 0; // 在别的程序不同的id进来的话，就先清空那啥，(其实后面假如用世界坐标，就不)
        // 用绝对位置，世界坐标的话，就不需要记录次数，只需要根据之前记录的绝对位置形成位移
    }

    if (packet_2->taskID == last_taskID && packet_2->taskstate == last_state)
    {
        return 0; // 和上次一样的指令就不执行 ///随便返回一个乱七八糟的数字，反正不执行就行
    }
    // 返回4.0，开始校准

    if (packet_2->taskstate == 0) // 其实只要是进来了，就判断这一个零就好了
    {                             /// 这就是对接下来的别的要调用这个函数的别的程序重新定义了//其实只需要接收这一个零就好了，
        task_2(packet_2);         // 直接执行校准
        txcmd_2[0] = packet_2->taskID;
        txcmd_2[1] = 0;
        last_taskID = packet_2->taskID;
        last_state = 0;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF);
        
        return 0; // 校准执行完成后，直接返回
    }
    // 之后的多个程序都要用到这个函数，所以当进来的taskid改变之后，就要视作一个新的函数
    
    into_count++; // 开始进行计数，然后//
    /// 这里想起来了，后面的也不能直接复制，这里的order要的顺序时不同的
    /// 注意到红色在右手边方向，    绿色在中间，     蓝色在左手边方向。
    // 再注意向左是正方向，，向右是负方向。
    // 需要直接移动到第二个,

    // 1   2   3    红绿蓝
    //这里要注意了，因为已经移动到了第一个颜色的位置，所以现在要移动到第二个去
        if (into_count == 1) // 从第一个颜色开始移动到第二个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[1])); ///////////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1; // 这个就是在完成后继续返回 3.。1，神奇逻辑，能用就行
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 2) // 开始移动到第三个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[2])); ///////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 3) // 开始重新移动到第一个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[0])); //////////////要改怎么移动到中间

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 4) // 开始重新移动到第2个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[1])); //////////////要改怎么移动到中间

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 5) // 开始重新移动到第3个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[2])); //////////////要改怎么移动到中间

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        // 这个序号的更新放在程序最后，每次执行。更新
    last_taskID = packet_2->taskID;
    last_state = packet_2->taskstate;
    //因为我不需要回中间，所以在第五次
    if (into_count == 6) // 这是对所有返回4.1之后的程序的自动启动，
    {
        packet_2->taskID = packet_2->taskID + 1; // 自动调整到下一个程序
        packet_2->taskstate = 0;
        flag_jump = 1;
    }
}

uint8_t task_11(uint8_t *rxcmd_1 , Packet2 *packet_2) // 移动到精确加工区
{
   Move_TransfromX(-100);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(500);
    //在这里相当于需要先移动到绿色所在位置，然后再那啥,同时颜色换成绿色
    Move_TransfromY(-775 + Coulor_feedback(GREEN));
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2500);
    Move_TransfromZ(-90);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2000);
    //这里是先移动到绿色，然后再移动到对应的颜色。
    Move_TransfromY(-825 + Coulor_feedback(packet_2->order2[0])); // 说实话这个数据我不太确定，有待商榷
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // } 
    HAL_Delay(2500);
    Move_TransfromX(100);
    HAL_Delay(500);
    
    return task_finished; // 应该是完成啦
}

uint8_t task_12(uint8_t *rxcmd_1, Packet2 *packet_2, uint8_t *txcmd_2) // 这个是任务13，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0; // 4.0进入，则开始校准所有信号都要防止不同的二次输入，只是4.0，不计数，
    static uint8_t last_taskID = 0xFF;
    static uint8_t last_state = 0xFF; // 返回4.颜色就是对其了
    // 其实上面返回的4.0 和4.1做出区分就好了。

    if (packet_2->taskID != last_taskID)
    {
        into_count = 0; // 在别的程序不同的id进来的话，就先清空那啥，(其实后面假如用世界坐标，就不)
        // 用绝对位置，世界坐标的话，就不需要记录次数，只需要根据之前记录的绝对位置形成位移
    }

    if (packet_2->taskID == last_taskID && packet_2->taskstate == last_state)
    {
        return 0; // 和上次一样的指令就不执行 ///随便返回一个乱七八糟的数字，反正不执行就行
    }
    // 返回4.0，开始校准
    

    if (packet_2->taskstate == 0) // 其实只要是进来了，就判断这一个零就好了
    {                             /// 这就是对接下来的别的要调用这个函数的别的程序重新定义了//其实只需要接收这一个零就好了，
        task_2(packet_2);         // 直接执行校准
        txcmd_2[0] = packet_2->taskID;
        txcmd_2[1] = 0;
        last_taskID = packet_2->taskID;
        last_state = 0;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF);
        
        return 0; // 校准执行完成后，直接返回
    }
    // 之后的多个程序都要用到这个函数，所以当进来的taskid改变之后，就要视作一个新的函数
    

    into_count++; // 开始进行计数，然后//
    /// 这里想起来了，后面的也不能直接复制，这里的order要的顺序时不同的
    /// 注意到红色在右手边方向，    绿色在中间，     蓝色在左手边方向。
    // 再注意向左是正方向，，向右是负方向。
    // 需要直接移动到第二个,

    // 1   2   3    红绿蓝
    //这里要注意了，因为已经移动到了第一个颜色的位置，所以现在要移动到第二个去
        if (into_count == 1) // 从第一个颜色开始移动到第二个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[1])); ///////////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1; // 这个就是在完成后继续返回 3.。1，神奇逻辑，能用就行
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
        if (into_count == 2) // 开始移动到第三个颜色
        {
            Move_TransfromY(Coulor_feedback(packet_2->order2[2])); ///////////要改移动到的位置

            // while (Check_Position(rxcmd_1) != 1)
            // {
            // }
            HAL_Delay(2000);

            txcmd_2[0] = packet_2->taskID - 1;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFF); // 不想设置成无限等待
            // 其实这里的意思就是返回3.1HAL_UART_Transmit( &huart2,  , 5, 0xFFFF);
            // 注意了，在这里手动把全局变量改回3，//没有问题的，可以设置3之进入一次
        }
    last_taskID = packet_2->taskID;
    last_state = packet_2->taskstate;
    //因为我不需要回中间，所以在第五次
    if (into_count == 3) // 这是对所有返回4.1之后的程序的自动启动，
    {
        packet_2->taskID = packet_2->taskID + 1; // 自动调整到下一个程序
        packet_2->taskstate = 0;
        flag_jump = 1;
    }
    
}

uint8_t task_13(uint8_t *rxcmd_1)
{
    Move_TransfromX(-50);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(500);
    Move_TransfromY(-905 + Coulor_feedback(GREEN));
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(2500);
    //Move_TransfromZ(-90);
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    //HAL_Delay(2000);
    Move_TransfromX(-1755); // 说实话这个数据我不太确定，有待商榷
    // while (Check_Position(rxcmd_1) != 1)
    // {
    // }
    HAL_Delay(4000);
    Move_TransfromXY_After(130);
    return task_finished; // 应该是完成啦
}
// 可以那些任务四的任务返回，就自己进行，别的就按照程序去返回。
void txcmd2_transmit(uint8_t *txcmd_2, Packet2 *packet_2)
{

    txcmd_2[0] = packet_2->taskID; // id
    // txcmd_2[2] = 0x00;//这个就看函数自己返回什么吧
    txcmd_2[1] = 0x01;                           // 完成了
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100); // 10ms
}

uint8_t task_sum(uint8_t *rxcmd_1, Packet2 *packet_2, uint8_t *txcmd_2)
{

    static uint8_t last_executed_taskID = 0xFE; // 初始化为一个不可能的任务ID值

    static uint8_t last_executed_taskstate = 0xFE; // 初始化为一个不可能的任state值

    // 要给两个id多次进入的权限，比如4和后面的啥啥啥。
    //////
    /////
    /////这里要给两个id多次进入的权限，比如4和9，这个9后面要进行修改
    /////
    if (packet_2->taskID == last_executed_taskID && packet_2->taskstate == last_executed_taskstate && packet_2->taskID != 4 && packet_2->taskID != 6  && packet_2->taskID != 10 && packet_2->taskID != 12)
    {
        // 如果相同，则不执行任何操作，并返回某个表示未执行的状态码（例如0）
        return 0;
    }

    else if (packet_2->taskID == 1) //
    {
        txcmd_2[1] = task_1(rxcmd_1); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 2)
    {
        // 因为这部分进行了修改，是直接用位置模式走到位置，所以不需要通信，上面给下来二之后，移动到为然后返还
        //  txcmd_2[1] = 0x02;
        //  txcmd_2[2] = 0x00;
        //  HAL_UART_Transmit(&huart2, txcmd_2, 2, 10); // 发送2 0

        // 这里可能回出问题
        txcmd_2[1] = task_2_real(packet_2, rxcmd_1); // 这里再真正执行的时候
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 3)
    {
        // 不需要进行上面3.0的返回，只需要返回3.1，就可以了
        //  txcmd_2[0] = 0x03;
        //  txcmd_2[1] = 0x00;
        //  HAL_UART_Transmit(&huart2, txcmd_2, 2, 10); // 发送3 0
        txcmd_2[1] = task_3(rxcmd_1, packet_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 4)
    {
        task_4(rxcmd_1, packet_2, txcmd_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        // 程序内部自己会发送指令出去。，不在这里进行修改了
    }
    else if (packet_2->taskID == 5)
    {
        txcmd_2[1] = task_5(rxcmd_1, packet_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 6)
    {
        task_6(rxcmd_1, packet_2, txcmd_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        
    }
    else if (packet_2->taskID == 7)
    {
        txcmd_2[1] = task_7(rxcmd_1); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 8)
    {
        txcmd_2[1] = task_8(packet_2 , rxcmd_1); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 9)
    {
        txcmd_2[1] = task_9(rxcmd_1 ,packet_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 10)
    {
        task_10(rxcmd_1, packet_2, txcmd_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        
    }
    else if (packet_2->taskID == 11)
    {
        txcmd_2[1] = task_11(rxcmd_1 , packet_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else if (packet_2->taskID == 12)
    {
        task_12(rxcmd_1, packet_2, txcmd_2); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        
    }
    else if (packet_2->taskID == 13)
    {
        txcmd_2[1] = task_13(rxcmd_1); // 执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    else
    {
        return 0;
    }


    if(flag_jump == 1)
    {
        last_executed_taskID = packet_2->taskID - 1;//这里只是动了标志位，使他不会增加

        last_executed_taskstate = packet_2->taskstate;

        flag_jump = 0;

    }
    else
    {
        last_executed_taskID = packet_2->taskID;//这里只是动了标志位，使他不会增加

        last_executed_taskstate = packet_2->taskstate;
    }
    HAL_Delay(100);

    return 1;
}
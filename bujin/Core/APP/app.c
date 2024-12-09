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
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(2, 1000, 10, Target2, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(3, 1000, 10, Target3, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(4, 1000, 10, Target4, 0, 1);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu
}

void Move_TransfromY(int32_t Y)
{
    int32_t Target1, Target2, Target3, Target4 = 0;

    Target3 = +Y; // 实验结果，不知道为啥与理论不一样，现在是规定的向左为正
    Target1 = -Y;
    Target2 = +Y;
    Target4 = -Y;

    Emm_V5_Pos_Control_Self(1, 1000, 10, Target1, 0, 1); // 多级同步标志位设置为1，
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(2, 1000, 10, Target2, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(3, 1000, 10, Target3, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(4, 1000, 10, Target4, 0, 1);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu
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
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(2, 1000, 10, Target2, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(3, 1000, 10, Target3, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(4, 1000, 10, Target4, 0, 1);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu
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
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(2, 100, 10, Target2, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(3, 100, 10, Target3, 0, 1);
    HAL_Delay(1);
    Emm_V5_Pos_Control_Self(4, 100, 10, Target4, 0, 1);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu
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
    float kp_outer = 10, ki_outer = 0, kd_outer = 0;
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
    float max_desired_velocity = 200.0f; // 根据底盘特性设置
    if (desired_angular_velocity > max_desired_velocity)
        desired_angular_velocity = max_desired_velocity;
    if (desired_angular_velocity < -max_desired_velocity)
        desired_angular_velocity = -max_desired_velocity;

    return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
}

float outer_PID_Z(float target_angle)                 // 这个还是给x,y调试使用,z单独用一个
{                                                     // 这里的current angle就是要输入的角度，从摄像头那边得来
    float kp_outer = 0.1, ki_outer = 0, kd_outer = 0; // 这里改的原因是之后角度要乘以将近一百
    float dt = 0.05;
    // 这里的接受不能使用那个recieveit，因为这样会打断整个程序，而在那个时候写入内存没有意义，算了通过参数和返回值传递信息
    // 有什么接受不了的，主程序里面有实时的角度输入有啥问题吗，
    static float current_angle = 0; // 每次进入，如果没有被赋予新的变量的话，就取开始的数值

    // 我可以在速度微调模式下关闭反馈“或者时时刻刻打开反馈”

    static float integral_outer = 0.0f;
    static float prev_error_outer = 0.0f;

    float error_outer = target_angle - current_angle;
    integral_outer += error_outer * dt;
    float derivative_outer = (error_outer - prev_error_outer) / dt;
    prev_error_outer = error_outer;

    float desired_angular_velocity = kp_outer * error_outer + ki_outer * integral_outer + kd_outer * derivative_outer;

    // 限幅输出，确保期望的角速度在合理范围内
    float max_desired_velocity = 0.1f; // 根据底盘特性设置//因为数据特征，角度的这个幅度限制要小很多。
    if (desired_angular_velocity > max_desired_velocity)
        desired_angular_velocity = max_desired_velocity;
    if (desired_angular_velocity < -max_desired_velocity)
        desired_angular_velocity = -max_desired_velocity;

    return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
}
// 微调都是速度环

// 这些用到了传入参数的，都要好好调整数据格式，不然后面会出问题。大概预期需要uint16_t
void Move_TransformZ_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t W = 0;                            // 这是角速度
    int32_t ref_Z = (int32_t)(packet->ref_z); // 好了现在可以进行转换了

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

    HAL_Delay(46); // 因为间隔是0.05秒，所以50间隔

    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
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

    HAL_Delay(46);            // 因为间隔是0.05秒，所以50间隔
    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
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

    HAL_Delay(46);            // 因为间隔是0.05秒，所以50间隔
    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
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
    int16_t W = 0;                            // 这是角速度
    int32_t ref_Z = (int32_t)(packet->ref_z); // 好了现在可以进行转换了

    W = (int16_t)(outer_PID_Z((float)ref_Z)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vx = 0; // 这是速度控制

    int16_t ref_X = (int16_t)(packet->ref_x); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vx = (int16_t)(outer_PID((float)ref_X)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vy = 0; // 这是速度控制

    int16_t ref_Y = (int16_t)(packet->ref_y); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vy = (int16_t)(outer_PID((float)ref_Y)); // 也不知道为啥要这么转，反正最后数据格式对了就行。

    int16_t Vel1 = 0, Vel2 = 0, Vel3 = 0, Vel4 = 0;

    // 直接在中间加上函数就行，判断是否到位，大致位置就是差30mm，也就是3cm都行
    int32_t ref_Z_check = (int32_t)labs((long)ref_Z); // 使用 labs 计算 long 类型的绝对值

    // 检查 ref_X, ref_Y 是否在 -30 到 30 之间
    // 检查 ref_Z 是否在 -30 到 30 之间（注意转换为 int32_t 后处理）
    if ((abs((int)ref_X) <= 30 && abs((int)ref_Y) <= 30 && ref_Z_check <= 1000))
    {
        return 1; // 在这里return之后，就会退出函数，不再执行。
    }

    // 这里的参数也要带回去改
    uint16_t Car_H = 167, Car_W = 238; // 这个变量随便什么格式，只要知道速度是int16_t,位置uint32_t;
    // 关于这个是角度还是弧度，还是要看具体参数，，所以只需要最后加上一个系数即可，不要纠结
    //(之后每个电机测试完再决定一个用于平衡的参数)
    Vel3 = -W * (Car_H / 2 + Car_W / 2) + Vx + Vy;
    Vel1 = -W * (Car_H / 2 + Car_W / 2) + Vx - Vy;
    Vel2 = +W * (Car_H / 2 + Car_W / 2) + Vx + Vy;
    Vel4 = +W * (Car_H / 2 + Car_W / 2) + Vx - Vy;

    HAL_Delay(46); // 因为间隔是0.05秒，所以50间隔

    uint8_t acc = 2, snF = 1; //(给个慢点的加速度，因为是微调)(1是启动多机同步)
    Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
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
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
    HAL_Delay(1);
    Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
    HAL_Delay(1);
    Emm_V5_Synchronous_motion(0); // tongbu//每个最后动的都要加上这个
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

// 写一个检测到位的命令函数
// 我觉得就检测单个电机的到位情况，然后延迟100ms，别的应该也就到位了。
// 这里说一下，rxcmd_1是和电机的通信，用于位置模式的位置移动，(代表rxcmd1)
// 而和树莓派的通信，就是直接用Packet2 * packet_2(也就是代表全局变量中的packet2)
uint8_t Check_Position(uint8_t *rxcmd_1)
{
    uint32_t startTime = HAL_GetTick(); // 获取当前时间作为开始时间
    uint32_t elapsedTime = 0;           // 已过去的时间

    while (1)
    {
        // if (rxcmd_1[0] == 0x01)
        {                                                 // 只检查一号电机的到位情况
            if (rxcmd_1[1] == 0xFD && rxcmd_1[2] == 0x9F) // && rxcmd_1[3] == 0x6B)
            {
                HAL_Delay(300); // 延迟0.3s进行下一步动作
                return 1;       // 条件满足，立即返回1
            }
        }

        elapsedTime = HAL_GetTick() - startTime; // 计算已过去的时间
        // 注意明天要去修改电机的参数，要求到位就返回
        if (elapsedTime >= 5000) // 目前觉得5000应该是够用了，要是之后每一个都卡在5s，那就是电机返回值有问题
        {
            return 1; // 超时，返回1
        }

        HAL_Delay(10); // 等待一段时间再检查(0.01秒检查一次)
    }
    HAL_Delay(1);
}

// 其实还需要写一个发送的函数，用于发送数据啥的，在每一个任务完成之后，发送指令

// 下面写每个流程的任务函数。
uint8_t task_1(uint8_t *rxcmd_1) // 你搞错了把，和电机通信的是usart1
{

    Move_TransfromXY(100);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    HAL_Delay(100);
    Move_TransfromY(1350);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    return 1; // 1表示任务完成
}

// 这个变量的写法表示写进来的应该要是全局变量中的packet2
uint8_t task_2(Packet2 *packet_2) // 好像这么编程确实比较麻烦，把uart写到结构体里面确实会轻松很多
{
    while (Move_TransformXYZ_Micro(packet_2) != 1) // 就是返回数值不是一的话，就重新循环
    {
    }
    // 这里需要树莓派发一个信号直接停止电机
    // 写一个紧急停止信号，
    HAL_Delay(1);
    Emm_V5_Stop_Now(0x00, 0); // 全部停止，多机同步为false

    return 1;
}
// 这里需要注意了，要先向右边移动，然后返回到位命令之后，才能开始运动，然后也搞一个
// 还要搞一个超时检测，超过时间没有到位就想后面走。
uint8_t task_3(uint8_t *rxcmd_1)
{
    Move_TransfromX(-50);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-425);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromZ(180);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromX(1775);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    return task_finished; // 应该是完成啦
}
//当收到了返回的1/2/3/5，执行对应指令
uint8_t task_4(uint8_t *rxcmd_1, Packet2 *packet_2) // 这里感觉有点纠结，不太好写
{                                                   // 这里的逻辑好像又不太好写，因为好像要写六种代码？
    // 会多次进入这一个函数，进入三次，所以加入一个静态本地变量，后面进来的话就执行后面的
    static uint8_t flag = 0; // 第一次进
    flag++;                  // 每次进入后移动一位
    // 1 2 3 红绿蓝
    if (packet_2->order1[0] == RED && packet_2->order1[1] == GREEN && packet_2->order1[2] == BLUE)
    {
        if (flag == 1) // 第一次进入
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }

        if (flag == 2)
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 3)
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            return 5;
        }
        
    }
    // 1  3  2 红蓝绿
    if (packet_2->order1[0] == RED && packet_2->order1[1] == BLUE && packet_2->order1[2] == GREEN)
    {
        if (flag == 1) // 第一次进入
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }

        if (flag == 2)
        {
            Move_TransfromY(300);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 3)
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            return 5;
        }
    }

    // 2  1  3  绿红蓝
    if (packet_2->order1[0] == GREEN && packet_2->order1[1] == RED && packet_2->order1[2] == BLUE)
    {
        if (flag == 1) // 第一次进入
        {
            Move_TransfromY(0);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }

        if (flag == 2)
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 3)
        {
            Move_TransfromY(300);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
        {
            Move_TransfromY(0);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            return 5;
        }
    }
    // 2  3  1  绿蓝红
    if (packet_2->order1[0] == GREEN && packet_2->order1[1] == BLUE && packet_2->order1[2] == RED)
    {
        if (flag == 1) // 第一次进入
        {
            Move_TransfromY(0);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }

        if (flag == 2)
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 3)
        {
            Move_TransfromY(-300);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
        {
            Move_TransfromY(0);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            return 5;
        }
    }
    //  3  1  2  蓝红绿
    if (packet_2->order1[0] == BLUE && packet_2->order1[1] == RED && packet_2->order1[2] == GREEN)
    {
        if (flag == 1) // 第一次进入
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }

        if (flag == 2)
        {
            Move_TransfromY(-300);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 3)
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            return 5;
        }
    }
    // 3  2  1  蓝绿红
    if (packet_2->order1[0] == BLUE && packet_2->order1[1] == GREEN && packet_2->order1[2] == RED)
    {
        if (flag == 1) // 第一次进入
        {
            Move_TransfromY(150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }

        if (flag == 2)
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;
            }
        }
        if (flag == 3)
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            while (task_2(packet_2) != 1) // 如果没有调整好，继续
            {
                return 4;//约定好的，调整到位了就返回4
            }
        }
        if (flag == 4)//当返回了一个5，的时候，进入第四次，进行复位
        {
            Move_TransfromY(-150);
            while (Check_Position(rxcmd_1) != 1)
            {
            }
            return 5;
        }
    }
    
}

uint8_t task_5(uint8_t *rxcmd_1) // 这个是任务5，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-50);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-825);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromZ(-90);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-825); // 说实话这个数据我不太确定，有待商榷
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    return task_finished; // 应该是完成啦
}

uint8_t task_6(uint8_t *rxcmd_1,Packet2 *packet_2) // 这个是任务6，就是把所有东西都写进去，然后直接返回
{
    task_4( rxcmd_1 ,  packet_2 );
}

uint8_t task_8(uint8_t *rxcmd_1) // 这个是任务8，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-50);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-825);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromZ(-90);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-425); // 说实话这个数据我不太确定，有待商榷
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    return task_finished; // 应该是完成啦
}

uint8_t task_9(uint8_t *rxcmd_1) // 这个是任务9，就是把所有东西都写进去，然后直接返回
{
    task_2(rxcmd_1 );
}

uint8_t task_10(uint8_t *rxcmd_1) // 这个是任务10，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-50);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-425);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromZ(180);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromX(1775);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    return task_finished; // 应该是完成啦
}

uint8_t task_11(uint8_t *rxcmd_1 , Packet2 * packet_2) // 这个是任务11，就是把所有东西都写进去，然后直接返回
{
    task_4( rxcmd_1,  packet_2);
}

uint8_t task_12(uint8_t *rxcmd_1) // 这个是任务12，就是把所有东西都写进去，然后直接返回
{
    Move_TransfromX(-50);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-825);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromZ(-90);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-825); // 说实话这个数据我不太确定，有待商榷
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    return task_finished; // 应该是完成啦
}

uint8_t task_13(uint8_t *rxcmd_1, Packet2 *packet_2) // 这个是任务13，就是把所有东西都写进去，然后直接返回
{
    task_4( rxcmd_1,  packet_2) ;
}

uint8_t task_15(uint8_t *rxcmd_1)
{
    Move_TransfromX(-50);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-825);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromZ(-90);
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromY(-1775); // 说实话这个数据我不太确定，有待商榷
    while (Check_Position(rxcmd_1) != 1)
    {
    }
    Move_TransfromXY(-100);
    return task_finished; // 应该是完成啦
}

void txcmd2_transmit(uint8_t * txcmd_2 , Packet2 * packet_2)
{
    txcmd_2[0] = 0x01;
    txcmd_2[1] = packet_2->taskID;
    //txcmd_2[2] = 0x00;//这个就看函数自己返回什么吧
    txcmd_2[3] = 0xFF;
    HAL_UART_Transmit( &huart2, txcmd_2 ,  4  , 10);//10ms
}

uint8_t task_sum(uint8_t * rxcmd_1 ,    Packet2 *packet_2  , uint8_t * txcmd_2)
{

    static uint8_t last_executed_taskID = 0xFF; // 初始化为一个不可能的任务ID值

    if (packet_2->taskID == last_executed_taskID)
    {
        // 如果相同，则不执行任何操作，并返回某个表示未执行的状态码（例如0）
        return 0;
    }

    if (packet_2->taskID == 1)//
    {
        txcmd_2[2] = task_1(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 2)
    {
        txcmd_2[2] = task_2( packet_2) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 3)
    {
        txcmd_2[2] = task_3(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 4)
    {
        txcmd_2[2] = task_4( rxcmd_1,  packet_2) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 5)
    {
        txcmd_2[2] = task_5(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 6)
    {
        txcmd_2[2] = task_6( rxcmd_1,  packet_2) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 8)
    {
        txcmd_2[2] = task_8(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 9)
    {
        txcmd_2[2] = task_9(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 10)
    {
        txcmd_2[2] = task_10(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 11)
    {
        txcmd_2[2] = task_11( rxcmd_1,  packet_2) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 12)
    {
        txcmd_2[2] = task_12(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 13)
    {
        txcmd_2[2] = task_13( rxcmd_1,  packet_2) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }
    if (packet_2->taskID == 15)
    {
        txcmd_2[2] = task_15(rxcmd_1) ;//执行任务同时返回完成状态，但是这里没执行完成就不会返回
        txcmd2_transmit(txcmd_2, packet_2);
    }

    last_executed_taskID = packet_2->taskID;

    return 1;    
    
}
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

void Move_TransfromXY(int32_t XY) // 这个是向左前方向运动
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

void Move_TransfromXY_After(int32_t XY) // 向左后方向运动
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
void Move_TransformX_Micro(Packet2 *packet) // 传入的角度肯定是有负数的啊,数据大小待会规定好就行
{
    int16_t Vx = 0; // 这是速度控制

    // int16_t ref_X = (int16_t)(packet->ref_x); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vx = (int16_t)PID_calc(packet->ref_x, outer_PID_f); // 也不知道为啥要这么转，反正最后数据格式对了就行。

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

    // int16_t ref_Y = (int16_t)(packet->ref_y); //(神秘数，其实就是给的范围是0到1000.所以调整到中值就是500)

    Vy = (int16_t)PID_calc(packet->ref_y, outer_PID_Y_f); // 也不知道为啥要这么转，反正最后数据格式对了就行。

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
        if (abs((int)packet_2->ref_x) <= 10 &&
            abs((int)packet_2->ref_y) <= 8 &&
            abs((int)packet_2->ref_z) <= 300)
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
        if (packet_2->taskstate == 1)
        {
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            HAL_Delay(1);
            Emm_V5_Vel_Control_Self(0x00, 0, 1, 1);
            return 1;
        }

        // Z轴角度控制
        int16_t W = 0;
        int32_t ref_Z = -(packet_2->ref_z);
        W = (int16_t)(PID_calc((float)ref_Z, outer_PID_Z_f));

        // X轴位置控制
        int16_t Vx = 0;

        Vx = (int16_t)(PID_calc(packet_2->ref_x, outer_PID_f));

        // Y轴位置控制
        int16_t Vy = 0;
        // int16_t ref_Y = (int16_t)(packet_2->ref_y);
        //  Vy = (int16_t)(outer_PID_Y((float)ref_Y));
        // 这里暂时修改一下，要用omega的参数来实现校准

        Vy = (int16_t)(PID_calc(packet_2->ref_y, outer_PID_Y_f));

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
// 这里是最后一版本的控制器，之后的pid全部使用那个结构体和那啥，然后记得清除

// float outer_PID_omega(float target_position) // 这个还是给x,y调试使用,z单独用一个
// {                                            // 这里的current angle就是要输入的角度，从摄像头那边得来
//     float kp_outer = 3.8, ki_outer = 0, kd_outer = 0.2;
//     float dt = 0.05;
//     // 这里的接受不能使用那个recieveit，因为这样会打断整个程序，而在那个时候写入内存没有意义，算了通过参数和返回值传递信息
//     // 有什么接受不了的，主程序里面有实时的角度输入有啥问题吗，
//     static float current_position = 0; // 每次进入，如果没有被赋予新的变量的话，就取开始的数值

//     // 我可以在速度微调模式下关闭反馈"或者时时刻刻打开反馈"

//     static float integral_outer = 0.0f;
//     static float prev_error_outer = 0.0f;

//     float error_outer = target_position - current_position;
//     integral_outer += error_outer * dt;
//     float derivative_outer = (error_outer - prev_error_outer) / dt;
//     prev_error_outer = error_outer;

//     float desired_angular_velocity = kp_outer * error_outer + ki_outer * integral_outer + kd_outer * derivative_outer;

//     // 限幅输出，确保期望的角速度在合理范围内
//     float max_desired_velocity = 300.0; // 根据底盘特性设置
//     if (desired_angular_velocity > max_desired_velocity)
//         desired_angular_velocity = max_desired_velocity;
//     if (desired_angular_velocity < -max_desired_velocity)
//         desired_angular_velocity = -max_desired_velocity;

//     return desired_angular_velocity; // 之后强转为uint16_t,输入给角度微调
// }

/////这里是pid控制器的一个汇总，目前的逻辑是想要在app.h文件中定义pid控制器这么一个结构体
/// 然后在，app.c文件中定义一个init函数，最后在main函数中初始化的时候创造真正有意义的结构体
// 所有的结构体，都会在这个函数被调用的时候被创建
///////////////////
///////////////////
// 以下是pid控制器的实现部分
////////////////////
///////////////
PIDController *myPIDController1 = NULL;
PIDController *outer_PID_f = NULL;
PIDController *outer_PID_Y_f = NULL;
PIDController *outer_PID_Z_f = NULL;
PIDController *outer_PID_omega_f = NULL;
PIDController *inner_PID_X = NULL;
PIDController *inner_PID_Y = NULL;

void PIDController_reset(PIDController *self)
{
    if (self != NULL)
    {
        self->integral = 0.0f;
        self->prev_error = 0.0f;
    }
}

void initializePIDController(void)
{
    // 动态分配内存给PIDController结构体
    myPIDController1 = (PIDController *)malloc(sizeof(PIDController));
    if (myPIDController1 != NULL)
    {
        // 初始化PIDController结构体的成员
        myPIDController1->kp = 1.0f / 10.345f;           // 原值: 1.0f
        myPIDController1->ki = 0.1f / 10.345f;           // 原值: 0.1f
        myPIDController1->kd = 0.01f / 10.345f;          // 原值: 0.01f
        myPIDController1->dt = 0.025f;                   // dt 不需要调整
        myPIDController1->integral = 0.0f;               // 积分项初始值
        myPIDController1->prev_error = 0.0f;             // 上一次误差初始值
        myPIDController1->max_output = 100.0f / 10.345f; // 原值: 100.0f
    }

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
        outer_PID_omega_f->kp = 6.5f / 10.345f; // 原值: 3.8f//改成目前这样，还算行吧，只能说
        outer_PID_omega_f->ki = 0.0f / 10.345f; // 原值: 0.0f
        outer_PID_omega_f->kd = 3.0f / 10.345f; // 原值: 0.2f
        outer_PID_omega_f->dt = 0.032f;         // dt 不需要调整
        outer_PID_omega_f->integral = 0.0f;     // 积分项初始值
        outer_PID_omega_f->prev_error = 0.0f;   // 上一次误差初始值
        outer_PID_omega_f->max_output = 50.0f;  // 原值: 300.0f
    }

    // 为inner_PID_X分配内存并初始化
    inner_PID_X = (PIDController *)malloc(sizeof(PIDController));
    if (inner_PID_X != NULL)
    {
        // 初始化 PID 参数
        inner_PID_X->kp = 6.0f / 10.345f; // 比例增益1.5
        inner_PID_X->ki = 0.0f / 10.345f; // 积分增益
        inner_PID_X->kd = 2.0f / 10.345f; // 微分增益1.5
        inner_PID_X->dt = 0.05f;          // 采样时间
        inner_PID_X->integral = 0.0f;     // 积分项初始值
        inner_PID_X->prev_error = 0.0f;   // 上一次误差初始值
        inner_PID_X->max_output = 800.0f; // (现在通过转化变成了mm/s)
        // 这里最后还是需要转换成
    }

    inner_PID_Y = (PIDController *)malloc(sizeof(PIDController));
    if (inner_PID_Y != NULL)
    {
        // 初始化 PID 参数
        inner_PID_Y->kp = 6.0f / 10.345f;                         // 比例增益
        inner_PID_Y->ki = 0.0f / 10.345f;                         // 积分增益
        inner_PID_Y->kd = 2.0f / 10.345f;                        // 微分增益
        inner_PID_Y->dt = 0.05f;                                  // 采样时间
        inner_PID_Y->integral = 0.0f;                             // 积分项初始值
        inner_PID_Y->prev_error = 0.0f;                           // 上一次误差初始值
        inner_PID_Y->max_output = 800.0f ;// 输出限幅
    }
}

Car_Status *car = NULL;

void initializeCar(void)
{
    car = (Car_Status *)malloc(sizeof(Car_Status));
    if (car != NULL)
    {
        //反馈加上计算得出的车身实时速度，最好是需要与target保持良好的跟随性
        car->current_car_Vx = 0.0f; // 车身的x方向速度，通过反馈的电机速度计算得来
        car->current_car_Vy = 0.0f; //
        car->target_car_Vx = 0.0f;
        car->target_car_Vy = 0.0f;
        //这个数据是电机返还的，是准确的
        car->delta_car_position_x = 0.0f; // 上一次微分项（每一次传回来数据，运行的delta数值）
        car->delta_car_position_y = 0.0f; // 上一次微分项
        car->target_car_position_x = 0.0f;  // 上一次微分项
        car->target_car_position_y = 0.0f;  // 上一次微分项

        car->target_Vel1 = 0;//通过pid解算出目标速度之后，分解到各个轮子的目标速度
        car->target_Vel2 = 0;
        car->target_Vel3 = 0;
        car->target_Vel4 = 0;

        car->current_Vel1 = 0;//这个是电机速度的记录函数，
        car->current_Vel2 = 0;
        car->current_Vel3 = 0;
        car->current_Vel4 = 0;

        car->current_map_Vx = 0.0f; // 这个是根据current_car_Vx计算出来的，是实际执行的X方向速度
        car->current_map_Vy = 0.0f; //
        car->target_map_Vx = 0.0f;
        car->target_map_Vy = 0.0f;

        //这个变量的偏差是受到即时性影响最大的，因为这个map_position是通过delta积分计算出来的
        //最后可能需要加上一个（补偿），也就是补偿时间间隔之间的“角度变换”误差？
        //今天调试，要测试单独走的current_map_position_x和合起来走的current_map_position_x是否存在稳定的偏差
        //测试结果：（应该会有一个比例系数）
        car->current_map_position_x = 0.0f; // 这个就是通过积分计算出来的了，
        car->current_map_position_y = 0.0f; //
        car->target_map_position_x = 0.0f;
        car->target_map_position_y  = 0.0f;
        car->target_angle_speed = 0.0f;//角速度

    }
}



// float PID_calc(float target_position, PIDController *PID) {
//     static AdvancedCompensator comp = {0};
//     static uint32_t last_call_time = 0;
//     uint32_t current_time = HAL_GetTick();

//     // 时间间隔计算
//     if (last_call_time == 0) last_call_time = current_time;
//     float actual_dt = (current_time - last_call_time) / 1000.0f;
//     last_call_time = current_time;
//     PID->dt = actual_dt;

//     // 传感器数据获取（需替换实际获取方式）
//     float current_position = 0.0f;
//     float error = target_position - current_position;
//     float abs_error = fabs(error);

//     // 二次项比例增益调整（核心修改点）
//     const float quadratic_factor = 2.5e-5f; // 调整此值改变衰减强度
//     float nonlinear_kp = PID->kp / (1.0f + quadratic_factor * error * error);

//     // 动态参数分级（300/800为分界点）
//     float dynamic_kp, dynamic_kd;
//     if (abs_error > 800.0f) {         // 超远距离区
//         dynamic_kp = nonlinear_kp * 0.6f;
//         dynamic_kd = PID->kd * 2.2f;
//     }
//     else if (abs_error > 300.0f) {    // 中距离区
//         dynamic_kp = nonlinear_kp * 1.2f;
//         dynamic_kd = PID->kd * 1.5f;
//     }
//     else {                            // 近距离区
//         dynamic_kp = PID->kp * 1.5f;
//         dynamic_kd = PID->kd * 0.8f;
//     }

//     // 增强型微分滤波（二阶低通）
//     float raw_deriv = (error - PID->prev_error) / PID->dt;
//     float filtered_deriv = 0.3f * raw_deriv + 0.7f * comp.last_derivative;
//     comp.last_derivative = filtered_deriv;

//     // 智能积分管理
//     if (abs_error > 500.0f) {        // 大误差区清零积分
//         PID->integral = 0;
//     }
//     else if (error * PID->prev_error > 0) { // 误差方向不变时累积
//         PID->integral += error * PID->dt * 0.4f;
//     }

//     // 相位补偿（抑制超调）
//     float phase_comp = 0.6f * error + 0.4f * comp.comp_hist;
//     comp.comp_hist = error;

//     // 加速度限制（防止突变）
//     float output = dynamic_kp * error
//                  + PID->ki * PID->integral
//                  + dynamic_kd * filtered_deriv
//                  + 0.4f * phase_comp;

//     const float max_acc = 800.0f;     // 最大加速度限制800 units/s²
//     output = fmaxf(fminf(output, comp.last_output + max_acc*PID->dt),
//                   comp.last_output - max_acc*PID->dt);
//     comp.last_output = output;

//     // 动态死区补偿（误差越大死区越宽）
//     float dynamic_deadzone = 20.0f + 0.02f * abs_error;
//     if(fabs(output) < dynamic_deadzone && abs_error > 50.0f){
//         output = (error > 0) ? dynamic_deadzone : -dynamic_deadzone;
//     }

//     // 最终限幅
//     output = fmaxf(fminf(output, PID->max_output), -PID->max_output);
//     PID->prev_error = error;

//     return output;
// }

// 目前这个在原来的修改上，并没有什么别的新东西进行了修改，所有新的变量都是在函数里里面进行添加的，在调试的时候，注意调整哪些目前还不在结构体里面的

float PID_calc(float error_position, PIDController *PID)
{
    // 定义 PID 控制器（静态变量，确保状态持久化）
    static uint32_t last_call_time = 0;
    uint32_t current_time = HAL_GetTick();

    // 如果是第一次调用
    if (last_call_time == 0)
    {
        last_call_time = current_time;
        return 0;
    }

    // 计算实际dt并用于PID计算
    float actual_dt = (current_time - last_call_time) / 1000.0f;
    last_call_time = current_time;
    PID->dt = actual_dt;

    //car->current_map_position_x = 0 ;


        // 计算误差
    // float error = target_position - car->current_map_position_x;
    float error = error_position;

    


    if (fabs(error) > 300.0f)
    { // 大误差区不积分
        PID->integral += 0;
    }
    else
    {
        // 添加速度方向判断（减速阶段停止积分）
        if (error * PID->prev_error > 0)
        { // 误差方向未变
            PID->integral += error * PID->dt * 0.3f;
        }
    }
    // 添加积分限幅
    if (PID->ki != 0.0f)
    { // 避免除零错误
        float integral_limit = PID->max_output / PID->ki;
        if (PID->integral > integral_limit)
            PID->integral = integral_limit;
        else if (PID->integral < -integral_limit)
            PID->integral = -integral_limit;
    }
    // 积分增益动态调整
    float i_gain = PID->ki;
    if (fabs(error) < 50.0f && fabs(error) > 10.0f) /// 小误差范围也需要进行修改     3  0.3
    {
        // 在小误差范围内增强积分作用
        i_gain = PID->ki * 1.5f;
    }
    // 计算微分项（含滤波）
    static float last_derivative = 0;
    float derivative = (error - PID->prev_error) / PID->dt;
    derivative = 0.5f * derivative + 0.5f * last_derivative;
    last_derivative = derivative;

    // 根据误差大小动态调整参数
    float abs_error = fabs(error);
    float dynamic_kp, dynamic_kd;

    if (abs_error > 800.0f) /// 这里的“大”误差范围需要得到去欸的那个   5.0
    {
        // 大误差区域
        dynamic_kp = PID->kp * 0.8f;  // 保持原始P
        dynamic_kd = PID->kd * 1.15f; // 保持原始D
    }
    else if (abs_error > 300.0f) /// 这里的“大”误差范围需要得到去欸的那个   5.0
    {
        // 大误差区域
        dynamic_kp = PID->kp * 0.9f;  // 保持原始P
        dynamic_kd = PID->kd * 1.10f; // 保持原始D
    }
    // 修改中等误差区参数（100~300mm）
    else if (abs_error > 100.0f)
    {
        dynamic_kp = PID->kp * 0.8f; // 原1.1→0.8 （降低比例增益）
        dynamic_kd = PID->kd * 1.5f; // 原1.0→1.5 （增强微分阻尼）
    }

    // 调整减速预备区（50~100mm）
    else if (abs_error > 50.0f)
    {
        dynamic_kp = PID->kp * 0.6f; // 原1.2→0.6
        dynamic_kd = PID->kd * 2.0f; // 原0.9→2.0
    }
    else if (abs_error > 5.0f) /// 这里“中”误差范围     3.0
    {
        //     // 中等误差区域
        dynamic_kp = PID->kp * 1.2f; // 0.9
        dynamic_kd = PID->kd * 0.9f; // 1.1
    }
    else
    {
        // 小误差区域 - 增强积分作用
        dynamic_kp = PID->kp * 1.25f;
        dynamic_kd = PID->kd * 0.8f;
    }

    // 使用动态参数计算输出
    float output = dynamic_kp * error + i_gain * PID->integral + dynamic_kd * derivative;

    // 计算 PID 输出
    // float output = PID->kp * error + PID->ki * PID->integral + PID->kd * derivative;

    // 限幅输出，确保输出在合理范围内
    if (output > PID->max_output)
    {
        output = PID->max_output;
    }
    else if (output < -PID->max_output)
    {
        output = -PID->max_output;
    }
    // 添加死区补偿
    if (fabs(output) <  10.0f && fabs(error) > 3.0f)        ///死区限制，这个也要考虑
    {
        // 如果输出很小但误差存在，给一个最小输出
        output = (error > 0) ?  5.0f :  -5.0f ;
    }

    // 更新上一次的误差
    PID->prev_error = error;

    // car->target_map_Vx = output;

    return output;
}
float PID_calc_Y(float error_position, PIDController *PID)
{
    // 定义 PID 控制器（静态变量，确保状态持久化）
    static uint32_t last_call_time = 0;
    uint32_t current_time = HAL_GetTick();

    // 如果是第一次调用
    if (last_call_time == 0)
    {
        last_call_time = current_time;
        return 0;
    }

    // 计算实际dt并用于PID计算
    float actual_dt = (current_time - last_call_time) / 1000.0f;
    last_call_time = current_time;
    PID->dt = actual_dt;

    //car->current_map_position_x = 0 ;


        // 计算误差
    // float error = target_position - car->current_map_position_x;
    float error = error_position;

    


    if (fabs(error) > 300.0f)
    { // 大误差区不积分
        PID->integral += 0;
    }
    else
    {
        // 添加速度方向判断（减速阶段停止积分）
        if (error * PID->prev_error > 0)
        { // 误差方向未变
            PID->integral += error * PID->dt * 0.3f;
        }
    }
    // 添加积分限幅
    if (PID->ki != 0.0f)
    { // 避免除零错误
        float integral_limit = PID->max_output / PID->ki;
        if (PID->integral > integral_limit)
            PID->integral = integral_limit;
        else if (PID->integral < -integral_limit)
            PID->integral = -integral_limit;
    }
    // 积分增益动态调整
    float i_gain = PID->ki;
    if (fabs(error) < 50.0f && fabs(error) > 10.0f) /// 小误差范围也需要进行修改     3  0.3
    {
        // 在小误差范围内增强积分作用
        i_gain = PID->ki * 1.5f;
    }
    // 计算微分项（含滤波）
    static float last_derivative = 0;
    float derivative = (error - PID->prev_error) / PID->dt;
    derivative = 0.5f * derivative + 0.5f * last_derivative;
    last_derivative = derivative;

    // 根据误差大小动态调整参数
    float abs_error = fabs(error);
    float dynamic_kp, dynamic_kd;

    if (abs_error > 800.0f) /// 这里的“大”误差范围需要得到去欸的那个   5.0
    {
        // 大误差区域
        dynamic_kp = PID->kp * 0.8f;  // 保持原始P
        dynamic_kd = PID->kd * 1.15f; // 保持原始D
    }
    else if (abs_error > 300.0f) /// 这里的“大”误差范围需要得到去欸的那个   5.0
    {
        // 大误差区域
        dynamic_kp = PID->kp * 0.9f;  // 保持原始P
        dynamic_kd = PID->kd * 1.10f; // 保持原始D
    }
    // 修改中等误差区参数（100~300mm）
    else if (abs_error > 100.0f)
    {
        dynamic_kp = PID->kp * 0.8f; // 原1.1→0.8 （降低比例增益）
        dynamic_kd = PID->kd * 1.5f; // 原1.0→1.5 （增强微分阻尼）
    }

    // 调整减速预备区（50~100mm）
    else if (abs_error > 50.0f)
    {
        dynamic_kp = PID->kp * 0.6f; // 原1.2→0.6
        dynamic_kd = PID->kd * 2.0f; // 原0.9→2.0
    }
    else if (abs_error > 5.0f) /// 这里“中”误差范围     3.0
    {
        //     // 中等误差区域
        dynamic_kp = PID->kp * 1.2f; // 0.9
        dynamic_kd = PID->kd * 0.9f; // 1.1
    }
    else
    {
        // 小误差区域 - 增强积分作用
        dynamic_kp = PID->kp * 1.25f;
        dynamic_kd = PID->kd * 0.8f;
    }

    // 使用动态参数计算输出
    float output = dynamic_kp * error + i_gain * PID->integral + dynamic_kd * derivative;

    // 计算 PID 输出
    // float output = PID->kp * error + PID->ki * PID->integral + PID->kd * derivative;

    // 限幅输出，确保输出在合理范围内
    if (output > PID->max_output)
    {
        output = PID->max_output;
    }
    else if (output < -PID->max_output)
    {
        output = -PID->max_output;
    }
    // 添加死区补偿
    if (fabs(output) <  10.0f && fabs(error) > 3.0f)        ///死区限制，这个也要考虑
    {
        // 如果输出很小但误差存在，给一个最小输出
        output = (error > 0) ?  5.0f :  -5.0f ;
    }

    // 更新上一次的误差
    PID->prev_error = error;

    // car->target_map_Vx = output;

    return output;
}
// float PID_calc(float target_position, PIDController *PID) {
//     static AdvancedCompensator comp = {0};
//     static uint32_t last_call_time = 0;
//     uint32_t current_time = HAL_GetTick();

//     // 时间计算（保留原有逻辑）
//     if (last_call_time == 0) last_call_time = current_time;
//     float actual_dt = (current_time - last_call_time) / 1000.0f;
//     last_call_time = current_time;
//     PID->dt = actual_dt;

//     // 误差计算
//     float current_position = 0.0f;  // 需替换为实际反馈值
//     float error = target_position - current_position;
//     float abs_error = fabs(error);

//     // 动态死区补偿（根据误差变化率自动调整）
//     float error_rate = fabs((error - comp.last_error)/PID->dt);
//     float dynamic_deadzone = 15.0f + 0.3f * error_rate;  // 基础值+变化率补偿
//     comp.last_error = error;

//     // 非线性比例增益（误差越大增益越小）
//     float nonlinear_kp = PID->kp * exp(-0.0018f * abs_error);

//     // 增强型微分滤波（二阶滤波）
//     float raw_deriv = (error - PID->prev_error)/PID->dt;
//     float filtered_deriv = 0.25f * raw_deriv + 0.75f * comp.last_derivative;
//     comp.last_derivative = filtered_deriv;

//     // 相位补偿（超前-滞后补偿）
//     float phase_comp = 0.7f * error + 0.3f * comp.comp_hist;
//     comp.comp_hist = error;

//     // 动态参数分级（根据误差绝对值）
//     float dynamic_kp, dynamic_kd;
//     if (abs_error > 1500.0f) {
//         dynamic_kp = 0.3f * nonlinear_kp;
//         dynamic_kd = 0.5f * PID->kd;
//     } else if (abs_error > 800.0f) {
//         dynamic_kp = 0.6f * nonlinear_kp;
//         dynamic_kd = 0.8f * PID->kd;
//     } else if (abs_error > 300.0f) {
//         dynamic_kp = 0.9f * nonlinear_kp;
//         dynamic_kd = 1.2f * PID->kd;
//     } else if (abs_error > 100.0f) {
//         dynamic_kp = 1.2f * nonlinear_kp;
//         dynamic_kd = 1.8f * PID->kd;
//     } else {
//         dynamic_kp = 1.5f * nonlinear_kp;
//         dynamic_kd = 0.8f * PID->kd;
//     }

//     // 积分管理（误差方向判断）
//     if (abs_error > 300.0f) {
//         PID->integral = 0;
//     } else {
//         if (error * PID->prev_error > 0) {  // 误差方向未变
//             PID->integral += error * PID->dt * 0.3f;
//         }
//     }

//     // 积分限幅（防止饱和）
//     if (PID->ki != 0) {
//         float integral_limit = PID->max_output / (PID->ki + 1e-6f);
//         PID->integral = fmaxf(fminf(PID->integral, integral_limit), -integral_limit);
//     }

//     // 总输出计算（含相位补偿）
//     float output = dynamic_kp * error
//                  + PID->ki * PID->integral
//                  + dynamic_kd * filtered_deriv
//                  + 0.6f * phase_comp;  // 相位补偿增益

//     // 动态死区处理
//     if (fabs(output) < dynamic_deadzone && abs_error > 100.0f) {
//         output = (error > 0) ? dynamic_deadzone : -dynamic_deadzone;
//     }

//     // 输出限幅
//     output = fmaxf(fminf(output, PID->max_output), -PID->max_output);
//     PID->prev_error = error;

//     return output;
// }

// 这里是角度环参数的保留，我先保存在这里，也不知道要干啥烦死了。

// float PID_calc(float target_position, PIDController *PID)
// {
//     // 定义 PID 控制器（静态变量，确保状态持久化）
//     static uint32_t last_call_time = 0;
//     uint32_t current_time = HAL_GetTick();

//     // 如果是第一次调用
//     if (last_call_time == 0)
//     {
//         last_call_time = current_time;
//         return 0;
//     }

//     // 计算实际dt并用于PID计算
//     float actual_dt = (current_time - last_call_time) / 1000.0f;
//     last_call_time = current_time;
//     PID->dt = actual_dt;

//     // 当前map_position


//     // 计算误差
//     float error = target_position - car->current_map_position_x;

//     // 计算积分项
//     if (fabs(error) > 300.0f) /// 这个大误差也是参数     85
//     {
//         // 大误差时不累积积分
//         PID->integral += 0;
//     }
//     else
//     {
//         // 小误差时才累积积分
//         PID->integral += error * PID->dt;
//     }
//     // 添加积分限幅
//     if (PID->ki != 0.0f)
//     { // 避免除零错误
//         float integral_limit = PID->max_output / PID->ki;
//         if (PID->integral > integral_limit)
//             PID->integral = integral_limit;
//         else if (PID->integral < -integral_limit)
//             PID->integral = -integral_limit;
//     }
//     // 积分增益动态调整
//     float i_gain = PID->ki;
//     if (fabs(error) < 100.0f && fabs(error) > 50.0f) /// 小误差范围也需要进行修改     3  0.3
//     {
//         // 在小误差范围内增强积分作用
//         i_gain = PID->ki * 1.5f;
//     }
//     // 计算微分项（含滤波）
//     static float last_derivative = 0;
//     float derivative = (error - PID->prev_error) / PID->dt;
//     derivative = 0.8f * derivative + 0.2f * last_derivative;
//     last_derivative = derivative;

//     // 根据误差大小动态调整参数
//     float abs_error = fabs(error);
//     float dynamic_kp, dynamic_kd;

//     if (abs_error > 300.0f) /// 这里的“大”误差范围需要得到去欸的那个   5.0
//     {
//         // 大误差区域
//         dynamic_kp = PID->kp * 0.8f;  // 保持原始P
//         dynamic_kd = PID->kd * 1.15f; // 保持原始D
//     }
//     else if (abs_error > 100.0f) /// 这里“中”误差范围     3.0
//     {
//         //     // 中等误差区域
//         dynamic_kp = PID->kp * 0.9f;
//         dynamic_kd = PID->kd * 1.1f;
//     }
//     else
//     {
//         // 小误差区域 - 增强积分作用
//         dynamic_kp = PID->kp * 1.1f;
//         dynamic_kd = PID->kd * 1.0f;
//     }

//     // 使用动态参数计算输出
//     float output = dynamic_kp * error + i_gain * PID->integral + dynamic_kd * derivative;

//     // 计算 PID 输出
//     // float output = PID->kp * error + PID->ki * PID->integral + PID->kd * derivative;

//     // 限幅输出，确保输出在合理范围内
//     if (output > PID->max_output)
//     {
//         output = PID->max_output;
//     }
//     else if (output < -PID->max_output)
//     {
//         output = -PID->max_output;
//     }
//     // 添加死区补偿
//     if (fabs(output) < 20.0f && fabs(error) > 10.0f) /// 死区限制，这个也要考虑
//     {
//         // 如果输出很小但误差存在，给一个最小输出
//         output = (error > 0) ? 10.0f : -10.0f;
//     }

//     // 更新上一次的误差
//     PID->prev_error = error;
    
//     //得到车的目标map_vx
//     car->target_map_Vx = output; 
//     return output ;
// }

// 这里是角度环参数的保留，我先保存在这里，也不知道要干啥烦死了。

float PID_calc_z(float target_position, PIDController *PID)
{
    // 定义 PID 控制器（静态变量，确保状态持久化）
    static uint32_t last_call_time = 0;
    uint32_t current_time = HAL_GetTick();

    // 如果是第一次调用
    if (last_call_time == 0)
    {
        last_call_time = current_time;
        return 0;
    }

    // 计算实际dt并用于PID计算
    float actual_dt = (current_time - last_call_time) / 1000.0f;
    last_call_time = current_time;
    PID->dt = actual_dt;

    // 当前角度永远为零（根据需求）
    float current_position = omega;

    // 计算误差
    float error = target_position - current_position;

    // 计算积分项
    if (fabs(error) > 85.0f)
    {
        // 大误差时不累积积分
        PID->integral += 0;
    }
    else
    {
        // 小误差时才累积积分
        PID->integral += error * PID->dt;
    }
    // 添加积分限幅
    if (PID->ki != 0.0f)
    { // 避免除零错误
        float integral_limit = PID->max_output / PID->ki;
        if (PID->integral > integral_limit)
            PID->integral = integral_limit;
        else if (PID->integral < -integral_limit)
            PID->integral = -integral_limit;
    }
    // 积分增益动态调整
    float i_gain = PID->ki;
    if (fabs(error) < 3.0f && fabs(error) > 0.3f)
    {
        // 在小误差范围内增强积分作用
        i_gain = PID->ki * 1.5f;
    }
    // 计算微分项（含滤波）
    static float last_derivative = 0;
    float derivative = (error - PID->prev_error) / PID->dt;
    derivative = 0.8f * derivative + 0.2f * last_derivative;
    last_derivative = derivative;

    // 根据误差大小动态调整参数
    float abs_error = fabs(error);
    float dynamic_kp, dynamic_kd;

    if (abs_error > 5.0f)
    {
        // 大误差区域
        dynamic_kp = PID->kp * 0.8f;  // 保持原始P
        dynamic_kd = PID->kd * 1.15f; // 保持原始D
    }
    else if (abs_error > 3.0f)
    {
        //     // 中等误差区域
        dynamic_kp = PID->kp * 0.9f;
        dynamic_kd = PID->kd * 1.1f;
    }
    else
    {
        // 小误差区域 - 增强积分作用
        dynamic_kp = PID->kp * 1.1f;
        dynamic_kd = PID->kd * 1.0f;
    }

    // 使用动态参数计算输出
    float output = dynamic_kp * error + i_gain * PID->integral + dynamic_kd * derivative;

    // 计算 PID 输出
    // float output = PID->kp * error + PID->ki * PID->integral + PID->kd * derivative;

    // 限幅输出，确保输出在合理范围内
    if (output > PID->max_output)
    {
        output = PID->max_output;
    }
    else if (output < -PID->max_output)
    {
        output = -PID->max_output;
    }
    // 添加死区补偿
    if (fabs(output) < 0.493827f && fabs(error) > 0.15f)
    {
        // 如果输出很小但误差存在，给一个最小输出
        output = (error > 0) ? 0.493827f : -0.493827f;
    }

    // 更新上一次的误差
    PID->prev_error = error;
    //通过pid计算出车身需要达到的目标角速度
    car->target_angle_speed = output;

    return output;
}

void app_init(void)
{
    initializePIDController();
    initializeCar();
    packet2->vision_current_position_x = 240; // 前后范围0-480
    packet2->vision_current_position_y = 320; // 左右范围0-640
}

// 梯形加减速控制函数
/// 这边默认的最大速度是1000，然后默认的加速度是20//这个加速度可以给大一点，

// 这里只需要继续加上一个角度纠正偏转就好了，假如已经到达位置了，就继续角度纠偏
// 目前要实现运动的功能的思路是，
uint8_t Move_To_Position(float target_x, float target_y, float target_omega,
                         float acceleration_deceleration, float max_speed,
                         float dt, uint32_t TIMEOUT)
{
    // 状态变量
    float current_speed_x = 0;
    float current_speed_y = 0;
    float distance_remaining_x = target_x;
    float distance_remaining_y = target_y;
    TrapezoidalState run_state = ACCEL;
    float K = 1.0f;
    float direction_x;
    float direction_y;
    float distance_remaining;
    float total_distance = 0.0f;
    float omega_basic = omega;
    float omega_ref = omega_basic + target_omega;
    uint32_t basic_time = HAL_GetTick();

    // 运行循环
    while (1)
    {
        total_distance = sqrt(distance_remaining_x * distance_remaining_x + distance_remaining_y * distance_remaining_y);

        if (total_distance < 20.0f) // 距离阈值
        {
            direction_x = 0;
            direction_y = 0;
        }
        else
        {
            direction_x = distance_remaining_x / total_distance;
            direction_y = distance_remaining_y / total_distance;
        }

        // 梯形加减速逻辑
        if (run_state == ACCEL)
        {
            // 加速状态
            current_speed_x += acceleration_deceleration * direction_x * dt;
            current_speed_y += acceleration_deceleration * direction_y * dt;
            float current_speed = sqrt(current_speed_x * current_speed_x + current_speed_y * current_speed_y);

            // 检查是否需要提前减速
            float deceleration_distance_needed = (current_speed * current_speed) / (2 * acceleration_deceleration); // MODIFIED
            if (total_distance <= deceleration_distance_needed)                                                     // MODIFIED
            {
                run_state = DECEL; // 进入减速状态
            }
            else if (current_speed >= max_speed)
            {
                current_speed_x = max_speed * direction_x;
                current_speed_y = max_speed * direction_y;
                run_state = RUN; // 进入匀速状态
            }
        }
        else if (run_state == RUN)
        {
            // 匀速状态
            distance_remaining = sqrt(distance_remaining_x * distance_remaining_x + distance_remaining_y * distance_remaining_y);
            if (distance_remaining <= (max_speed * max_speed) / (2 * acceleration_deceleration))
            {
                run_state = DECEL; // 进入减速状态
            }
        }
        else if (run_state == DECEL)
        {
            // 减速状态
            current_speed_x -= acceleration_deceleration * direction_x * dt;
            current_speed_y -= acceleration_deceleration * direction_y * dt;

            // 检查速度是否接近零
            if (current_speed_x * direction_x < 0 || current_speed_y * direction_y < 0) // MODIFIED
            {
                current_speed_x = 0;
                current_speed_y = 0;
                run_state = STOP; // 停止
            }
        }
        // 通过角度pid计算出角速度纠偏。
        /// 注意了，这个角度的纠正函数是内置的0.05秒的间隔，所以要那啥

        /////这里要注意已经改动了

        //
        float current_w = 0;
        // float current_w = PID_calc(omega_ref - omega, outer_PID_omega_f);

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
        HAL_Delay(1);
        Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
        HAL_Delay(1);
        Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
        HAL_Delay(1);
        Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
        HAL_Delay(1);
        Emm_V5_Synchronous_motion(0);
        HAL_Delay(1);

        // 输出当前状态（可选）

        // 检查是否完成
        if (run_state == STOP && abs(target_omega - omega) < 3.0f)
        {
            // printf("Movement Complete!\n");
            // 完成任务重置pid控制器
            PIDController_reset(outer_PID_omega_f);
            // 这个是每个轮子的速度设置为零，然后就相当于急停
            Emm_V5_Vel_Control_Self(0, 0, 1, 1);

            break;
        }
        if (HAL_GetTick() - basic_time >= TIMEOUT)
        {

            // 完成任务重置pid控制器
            PIDController_reset(outer_PID_omega_f);

            Emm_V5_Vel_Control_Self(0, 0, 1, 1);

            break;
        }
    }
}

/// 这里先替换那个大范围的角度变换，采用omega作为参数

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
        current_w = PID_calc_z(target_omega, outer_PID_omega_f);

        float txBuffer_35_x[1] = {0};
        txBuffer_35_x[0] = omega;

        SendMultiFloat2Vofa(txBuffer_35_x, 1);

        // 麦轮运动学解算
        float Car_H = 1.67f;
        float Car_W = 2.38f;

        // 修改点2-5：K → K_z
        int16_t Vel1 = 4*(int16_t)(K_z * (-current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel2 = 4*(int16_t)(K_z * (+current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel3 = 4*(int16_t)(K_z * (-current_w * (Car_H / 2 + Car_W / 2)));
        int16_t Vel4 = 4*(int16_t)(K_z * (+current_w * (Car_H / 2 + Car_W / 2)));

        // 后续代码完全不变
        uint8_t acc = 50, snF = 1;

        Emm_V5_Send_Four_Vel_Control(Vel1, Vel2, Vel3, Vel4, acc, snF, 5);

        if (HAL_GetTick() - basic_time >= TIMEOUT)
        {
            PIDController_reset(outer_PID_omega_f);
            Emm_V5_Stop_Now(0x00, 0);
            break;
        }
        last_omega = omega;
    }
}
// void UART_SendString(uint8_t *str) {
//     HAL_UART_Transmit(&huart3, str, strlen((char *)str), 0xFFFF);
// }

// void Send_Data_As_String(float float_value) {
//     char buffer2[100];  // 确保缓冲区足够大

//     if (isnan(float_value)) {
//         snprintf(buffer2, sizeof(buffer2), "Float: NaN\r\n");
//     } else if (isinf(float_value)) {
//         snprintf(buffer2, sizeof(buffer2), "Float: Inf\r\n");
//     } else {
//         snprintf(buffer2, sizeof(buffer2), "Float: %.2f\r\n", float_value);
//     }

//     // 通过串口发送字符串
//     UART_SendString((uint8_t *)buffer2);
// }

void SendMultiFloat2Vofa(float *values, uint8_t num)
{
    uint8_t buffer[4 * num + 4];

    // 复制所有浮点数据到缓冲区
    for (uint8_t i = 0; i < num; i++)
    {
        memcpy(buffer + 4 * i, &values[i], 4);
    }

    // FireWater协议的帧尾
    buffer[4 * num] = 0x00;
    buffer[4 * num + 1] = 0x00;
    buffer[4 * num + 2] = 0x80;
    buffer[4 * num + 3] = 0x7f;

    // 通过UART3发送
    HAL_UART_Transmit(&huart3, buffer, 4 * num + 4, 0xFFFF);
}

// int _write(int fd, char *ptr, int len) {
//     HAL_UART_Transmit(&huart3, (uint8_t *)ptr, len, HAL_MAX_DELAY); // 使用 USART3
//     return len;
// }

// void Send_Floats(float *data, uint8_t size) {
//     for (uint8_t i = 0; i < size; i++) {
//         printf("%.2f", data[i]); // 发送浮点数，保留两位小数
//         if (i < size - 1) {
//             printf(","); // 发送逗号分隔符
//         }
//     }
//     printf("\n"); // 发送换行符
// }

// uint8_t Move_To_Position_Y(float target_position, uint32_t TIMEOUT)
// { // 这里需要把握好延时的，要在那个电机控制的函数里考虑好全部的延时，计算信号传输的过程，然后别的地方的延时就不准卡着

//     float K = 1.0f; // 这就是一个参数，到时候就可以先修改这个来把实际的位移和之前的那个函数统一起来

//     uint32_t basic_time = HAL_GetTick();

//     float total_distance_y = 0.0f;

//     float current_speed_y = 0;
//     float last_speed_y = 0;

//     // 运行循环
//     while (1)
//     {

//         // 计算轮子的线速度（mm/s）   输入到速度控制函数里面的数值单位是rpm
//         float linear_velocity = (pi * diameter * last_speed_y) / 60.0f;

//         // 积分计算距离
//         total_distance_y += linear_velocity * inner_PID_Y->dt;

//         current_speed_y = PID_calc(target_position - total_distance_y, inner_PID_Y);

//         // 然后还要有一个修正速度

//         // 调用电机驱动函数
//         // 在这里调用电机驱动函数
//         // 因为这个循环就在这个内部，所以只需要考虑信号传输的延迟就行
//         // 这里加上一个把整体速度换算到每个轮子速度的函数
//         // 麦轮运动学解算

//         int16_t Vel1 = (int16_t)(-K * current_speed_y);
//         int16_t Vel2 = (int16_t)(+K * current_speed_y);
//         int16_t Vel3 = (int16_t)(+K * current_speed_y);
//         int16_t Vel4 = (int16_t)(-K * current_speed_y);

//         // 电机控制
//         // uint8_t acc = (uint8_t)(acceleration_deceleration), snF = 1;
//         uint8_t acc = 2, snF = 1;
//         Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Synchronous_motion(0);
//         HAL_Delay(10);

//         last_speed_y = current_speed_y;
//     }
// }

// uint8_t Move_To_Position_XYZ(float target_omega, float target_x, float target_y, uint32_t TIMEOUT)
// { // 这里需要把握好延时的，要在那个电机控制的函数里考虑好全部的延时，计算信号传输的过程，然后别的地方的延时就不准卡着

//     float K = 1.0f; // 这就是一个参数，到时候就可以先修改这个来把实际的位移和之前的那个函数统一起来

//     float omega_basic = omega;
//     float omega_ref = omega_basic + target_omega; // 所以，这里的target_omega是想要你转过的相对角度
//     uint32_t basic_time = HAL_GetTick();
//     float current_w = 0;
//     // 计算总距离 //这个变量倒是不影响，不过也没啥用就是了
//     static last_omega = 0;

//     float total_distance_x = 0.0f;

//     float current_speed_x = 0;
//     float last_speed_x = 0;

//     float total_distance_y = 0.0f;

//     float current_speed_y = 0;
//     float last_speed_y = 0;

//     float calculated_speed_x = 0;

//     float calculated_speed_y = 0;

//     float calculated_z = 0;

//     // 运行循环
//     while (1)
//     {

//         current_w = PID_calc(omega_ref - omega, outer_PID_omega_f);

//         // 计算轮子的线速度（mm/s）  我觉得在这里就需要进行修改，直接变换成在X方向的速度
//         float linear_velocity_x = (pi * diameter * last_speed_x) / 60.0f;

//         // 积分计算距离////在这里这个东西肯定需要修改
//         total_distance_x += linear_velocity_x * inner_PID_X->dt;
//         /// 这个是实际上在X方向的速度
//         current_speed_x = PID_calc(target_x - total_distance_x, inner_PID_X);

//         // 计算轮子的线速度（mm/s）   输入到速度控制函数里面的数值单位是rpm
//         float linear_velocity_y = (pi * diameter * last_speed_y) / 60.0f;

//         // 积分计算距离
//         total_distance_y += linear_velocity_y * inner_PID_Y->dt;

//         current_speed_y = PID_calc(target_y - total_distance_y, inner_PID_Y);

//         // 在计算式子中的角度
//         calculated_z = omega - omega_basic;

//         calculated_speed_x = current_speed_x * cos(calculated_z) + current_speed_y * sin(calculated_z);

//         calculated_speed_y = -current_speed_x * sin(calculated_z) + current_speed_y * cos(calculated_z);

//         // 然后还要有一个修正速度

//         // 调用电机驱动函数
//         // 在这里调用电机驱动函数
//         // 因为这个循环就在这个内部，所以只需要考虑信号传输的延迟就行
//         // 这里加上一个把整体速度换算到每个轮子速度的函数
//         // 麦轮运动学解算
//         float Car_H = 1.67f;
//         float Car_W = 2.38f;
//         // 然后速度的矫正要在这个基础上进行，通过omega这一个参数，对速度进行修改，然后还要修改distance_remaining

//         int16_t Vel1 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x - K * calculated_speed_y);
//         int16_t Vel2 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x + K * calculated_speed_y);
//         int16_t Vel3 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x + K * calculated_speed_y);
//         int16_t Vel4 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x - K * calculated_speed_y);

//         // 电机控制
//         // uint8_t acc = (uint8_t)(acceleration_deceleration), snF = 1;
//         uint8_t acc = 2, snF = 1;
//         Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Synchronous_motion(0);
//         HAL_Delay(10);

//         // 输出当前状态（可选）
//         // 这里是进行修改完成的了

//         // // 检查是否完成
//         // if ((abs(target_omega - omega ) < 1e-3))  // && (abs(omega - last_omega )) < 1e-2)
//         // {
//         //     // printf("Movement Complete!\n");
//         //     // 这个是每个轮子的速度设置为零，然后就相当于急停
//         //     // Emm_V5_Vel_Control_Self(0, 0, 1, 1);

//         //     PIDController_reset(outer_PID_omega_f);
//         //     Emm_V5_Stop_Now(0x00, 0); // �õ������ֹͣ�˶�

//         //     break;
//         // }
//         // if (HAL_GetTick() - basic_time >= TIMEOUT)
//         // {

//         //     PIDController_reset(outer_PID_omega_f);
//         //     Emm_V5_Vel_Control_Self(0, 0, 1, 1);

//         //     break;
//         // }

//         last_omega = omega;
//         last_speed_y = current_speed_y;
//         last_speed_x = current_speed_x;
//     }

//     /// 假如完成之后，需要在这里添加重置控制器的函数，不然下次运动会出问题
// }

// uint8_t Move_To_Position_X(float target_position, uint32_t TIMEOUT) {
//     float K = 1.0f; // 参数，用于调整实际位移
//     uint32_t basic_time = HAL_GetTick();

//     float total_distance_x = 0.0f; // 总位移
//     float current_speed_x = 0;     // 目标速度（PID输出）
//     float actual_speed_x = 0;      // 实际速度（受加速度限制）
//     float a_linear = 0.0f;         // 线加速度（mm/s²）

//     // 加速度档位参数
//     uint8_t acc = 100; // 示例值
//     if (acc != 0) {
//         float delta_t_speed = (256 - acc) * 50e-6f; // 单位：秒
//         float a_rpm = 1.0f / delta_t_speed;        // RPM/s
//         a_linear = (pi * diameter / 60.0f) * a_rpm; // mm/s²
//     }

//     while (1) {
//         // 计算目标速度（PID输出）
//         current_speed_x = PID_calc(target_position - total_distance_x, inner_PID_X);

//         // 记录上一时刻实际速度
//         float actual_speed_x_prev = actual_speed_x;

//         // 根据加速度逼近目标速度
//         if (acc == 0) {
//             actual_speed_x = current_speed_x; // 直接设定速度
//         } else {
//             float speed_diff = current_speed_x - actual_speed_x;
//             float max_speed_change = (1.0f / ((256 - acc) * 50e-6f)) * inner_PID_X->dt; // 最大速度变化量（RPM）
//             if (fabs(speed_diff) > max_speed_change) {
//                 actual_speed_x += (speed_diff > 0) ? max_speed_change : -max_speed_change;
//             } else {
//                 actual_speed_x = current_speed_x;
//             }
//         }

//         // 计算位移增量（根据 acc 选择模型）
//         float delta_distance;
//         if (acc == 0) {
//             // acc=0：使用当前时刻速度计算位移（瞬时响应）
//             float linear_velocity_current = (pi * diameter * actual_speed_x) / 60.0f;
//             delta_distance = linear_velocity_current * inner_PID_X->dt;
//         } else {
//             // acc>0：使用匀加速模型
//             float linear_velocity_prev = (pi * diameter * actual_speed_x_prev) / 60.0f;
//             delta_distance = linear_velocity_prev * inner_PID_X->dt + 0.5f * a_linear * inner_PID_X->dt * inner_PID_X->dt;
//         }
//         total_distance_x += delta_distance;

//         // 麦轮运动学解算
//         int16_t Vel1 = (int16_t)(K * actual_speed_x);
//         int16_t Vel2 = (int16_t)(K * actual_speed_x);
//         int16_t Vel3 = (int16_t)(K * actual_speed_x);
//         int16_t Vel4 = (int16_t)(K * actual_speed_x);

//         // 电机控制（统一延时，减少通信开销）
//         uint8_t snF = 1;
//         Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
//         HAL_Delay(5);
//         Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
//         HAL_Delay(5);
//         Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
//         HAL_Delay(5);
//         Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
//         HAL_Delay(5);
//         Emm_V5_Synchronous_motion(0);
//         HAL_Delay(5); // 合并延时

//         // 发送数据到 VOFA+
//         float buffer_1[1] = {total_distance_x};
//         SendMultiFloat2Vofa(buffer_1, 1);

//         // 超时检测
//         if (HAL_GetTick() - basic_time > TIMEOUT) {
//             break;
//         }
//     }

//     return 0;
// }

// uint8_t Move_To_Position_X(float target_position, uint32_t TIMEOUT)
// {
//     float K = 1.0f;
//     uint32_t basic_time = HAL_GetTick();
//     float total_distance_x = 0.0f;
//     float current_speed_x = 0;
//     float last_speed_x = 0;

//     while (1) {
//         // 计算误差（目标值 - 当前值）
//         float error = target_position - total_distance_x;

//         // 计算目标速度（PID输出，Ki=0 时仅使用比例项）
//         current_speed_x = PID_calc(target_position - total_distance_x, inner_PID_X);

//         // 计算线速度（考虑速度方向）
//         float linear_velocity = (pi * diameter * last_speed_x) / 60.0f;

//         // 更新积分项（后退时为负速度）
//         total_distance_x += linear_velocity * inner_PID_X->dt;

//         // 麦轮运动学解算
//         int16_t Vel1 = (int16_t)(K * current_speed_x);
//         int16_t Vel2 = (int16_t)(K * current_speed_x);
//         int16_t Vel3 = (int16_t)(K * current_speed_x);
//         int16_t Vel4 = (int16_t)(K * current_speed_x);

//         // 电机控制（确保能正确处理负速度）
//         uint8_t acc = 100, snF = 1;
//         Emm_V5_Vel_Control_Self(1, Vel1, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(2, Vel2, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(3, Vel3, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Vel_Control_Self(4, Vel4, acc, snF);
//         HAL_Delay(10);
//         Emm_V5_Synchronous_motion(0);
//         HAL_Delay(10); // 合并延时

//         // 发送数据到 VOFA+
//         float buffer_1[1] = {total_distance_x};
//         SendMultiFloat2Vofa(buffer_1, 1);

//         // 超时检测
//         if (HAL_GetTick() - basic_time > TIMEOUT) {
//             break;
//         }

//         last_speed_x = current_speed_x;
//     }

//     return 0;
// }

uint8_t Move_To_Position_X(float target_distance_x, uint32_t TIMEOUT_x)
{
    // 修改的变量（添加_x后缀）
    float error_x = 0.0f;
    float K_x = 1.0f;

    // 保留的变量（不修改）
    uint32_t start_time = HAL_GetTick();
    uint32_t current_time = start_time;
    uint8_t use_timeout = (TIMEOUT_x > 0);

    Emm_V5_GetFOURMotor_Status(10);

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
        Emm_V5_GetFOURMotor_Status(5);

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
        //txBuffer_35_x[3] = target_displacement_x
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

void Move_To_Position_XZ(float target_position_x,float target_position_y, float target_omega, uint32_t TIMEOUT)
{
    Reset_Car_Status();
    Emm_V5_GetFOURMotor_Status(5);
    PIDController_reset(inner_PID_X);
    PIDController_reset(outer_PID_omega_f);
    PIDController_reset(inner_PID_Y);

    // 公共参数
    uint32_t start_time = HAL_GetTick();

    while (1)
    {
        Emm_V5_GetFOURMotor_Status(4);
        // /* 双轴收敛检测 */
        // const float X_TOLERANCE = 1.0f; // X轴允许误差±2mm
        // const float Z_TOLERANCE = 0.15f; // Z轴允许误差±0.5度
        // if ((fabs(target_position_x - car->current_map_position_x) < X_TOLERANCE) &&
        //     (fabs(target_omega - omega) < Z_TOLERANCE))
        // {
        //     // Emm_V5_Stop_Now(0x00, 0);
        //     break; // 双轴达标
        // }

        // /* 超时检测 */
        // if (HAL_GetTick() - start_time >= TIMEOUT)
        // {
        //     // Emm_V5_Stop_Now(0x00, 0);
        //     break; // 超时退出
        // }


        //vofa监测
        float txBuffer_35_x[26] = {0};
        //计算出来的位移差值
        txBuffer_35_x[0] = target_position_x - car->current_map_position_x;
        //角度差值
        txBuffer_35_x[1] = target_omega - omega;
        
        txBuffer_35_x[2] = current_angle_speed ;
        txBuffer_35_x[3] = car->target_angle_speed ;
        
        
        txBuffer_35_x[4] = car->current_map_position_x;
        txBuffer_35_x[5] = car->current_map_Vx;
        txBuffer_35_x[6] = car->target_map_Vx;
        txBuffer_35_x[7] = car->current_car_Vx;

        txBuffer_35_x[8] = car->current_map_position_y;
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
        SendMultiFloat2Vofa(txBuffer_35_x, 26);

        //水平target_map_speed计算
        car->target_map_Vx = PID_calc(target_position_x - car->current_map_position_x, inner_PID_X);  
        car->target_map_Vy = PID_calc_Y(target_position_y - car->current_map_position_y, inner_PID_Y);  
        // target_angle_speed计算
        PID_calc_z(target_omega, outer_PID_omega_f); 
        // car->target_map_Vx = 500;
        // car->target_map_Vy =0;

        Publish_motor_speed();
        
    }
    PIDController_reset(outer_PID_omega_f);
    PIDController_reset(inner_PID_X);
    PIDController_reset(inner_PID_Y);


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

    Emm_V5_GetFOURMotor_Status(5);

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
        Emm_V5_GetFOURMotor_Status(5);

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

uint8_t Move_To_Position_XYZ(float target_omega, float target_x, float target_y, uint32_t TIMEOUT)
{ // 这里需要把握好延时的，要在那个电机控制的函数里考虑好全部的延时，计算信号传输的过程，然后别的地方的延时就不准卡着

    float K = 1.0f; // 这就是一个参数，到时候就可以先修改这个来把实际的位移和之前的那个函数统一起来

    float omega_basic = omega;
    float omega_ref = omega_basic + target_omega; // 所以，这里的target_omega是想要你转过的相对角度
    uint32_t basic_time = HAL_GetTick();
    float current_w = 0;
    // 计算总距离 //这个变量倒是不影响，不过也没啥用就是了
    static last_omega = 0;

    float total_distance_x = 0.0f;

    float current_speed_x = 0;
    float last_speed_x = 0;

    float total_distance_y = 0.0f;

    float current_speed_y = 0;
    float last_speed_y = 0;

    float calculated_speed_x = 0;

    float calculated_speed_y = 0;

    float calculated_z = 0;

    // 运行循环
    while (1)
    {

        current_w = PID_calc(omega_ref - omega, outer_PID_omega_f);

        // 计算轮子的线速度（mm/s）  我觉得在这里就需要进行修改，直接变换成在X方向的速度
        float linear_velocity_x = (pi * diameter * last_speed_x) / 60.0f;

        // 积分计算距离////在这里这个东西肯定需要修改
        total_distance_x += linear_velocity_x * inner_PID_X->dt;
        /// 这个是实际上在X方向的速度
        current_speed_x = PID_calc(target_x - total_distance_x, inner_PID_X);

        // 计算轮子的线速度（mm/s）   输入到速度控制函数里面的数值单位是rpm
        float linear_velocity_y = (pi * diameter * last_speed_y) / 60.0f;

        // 积分计算距离
        total_distance_y += linear_velocity_y * inner_PID_Y->dt;

        current_speed_y = PID_calc(target_y - total_distance_y, inner_PID_Y);

        // 在计算式子中的角度
        calculated_z = omega - omega_basic;

        calculated_speed_x = current_speed_x * cos(calculated_z) + current_speed_y * sin(calculated_z);

        calculated_speed_y = -current_speed_x * sin(calculated_z) + current_speed_y * cos(calculated_z);

        // 然后还要有一个修正速度

        // 调用电机驱动函数
        // 在这里调用电机驱动函数
        // 因为这个循环就在这个内部，所以只需要考虑信号传输的延迟就行
        // 这里加上一个把整体速度换算到每个轮子速度的函数
        // 麦轮运动学解算
        float Car_H = 1.67f;
        float Car_W = 2.38f;
        // 然后速度的矫正要在这个基础上进行，通过omega这一个参数，对速度进行修改，然后还要修改distance_remaining

        int16_t Vel1 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x - K * calculated_speed_y);
        int16_t Vel2 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x + K * calculated_speed_y);
        int16_t Vel3 = (int16_t)(K * (-current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x + K * calculated_speed_y);
        int16_t Vel4 = (int16_t)(K * (+current_w * (Car_H / 2 + Car_W / 2)) + K * calculated_speed_x - K * calculated_speed_y);

        // 电机控制
        // uint8_t acc = (uint8_t)(acceleration_deceleration), snF = 1;
        uint8_t acc = 2, snF = 1;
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
        // 这里是进行修改完成的了

        // // 检查是否完成
        // if ((abs(target_omega - omega ) < 1e-3))  // && (abs(omega - last_omega )) < 1e-2)
        // {
        //     // printf("Movement Complete!\n");
        //     // 这个是每个轮子的速度设置为零，然后就相当于急停
        //     // Emm_V5_Vel_Control_Self(0, 0, 1, 1);

        //     PIDController_reset(outer_PID_omega_f);
        //     Emm_V5_Stop_Now(0x00, 0); // �õ������ֹͣ�˶�

        //     break;
        // }
        // if (HAL_GetTick() - basic_time >= TIMEOUT)
        // {

        //     PIDController_reset(outer_PID_omega_f);
        //     Emm_V5_Vel_Control_Self(0, 0, 1, 1);

        //     break;
        // }

        last_omega = omega;
        last_speed_y = current_speed_y;
        last_speed_x = current_speed_x;
    }

    /// 假如完成之后，需要在这里添加重置控制器的函数，不然下次运动会出问题
}

void Update_car_status(void)
{
    float angle =  omega * pi / 180 ; // 角度转弧度
    car->current_Vel1 = motor1_status->current_speed;
    car->current_Vel2 = motor2_status->current_speed;
    car->current_Vel3 = motor3_status->current_speed;
    car->current_Vel4 = motor4_status->current_speed;

    car->current_car_Vx = ( motor1_status->current_speed + motor2_status->current_speed + motor3_status->current_speed + motor4_status->current_speed ) / 4;
    car->current_car_Vy = (-motor1_status->current_speed + motor2_status->current_speed + motor3_status->current_speed - motor4_status->current_speed ) / 4;
    //这里的map那就应该是全局坐标的方向
    car->current_map_Vx = car->current_car_Vx* cosf(angle) - car->current_car_Vy * sinf(angle);
    car->current_map_Vy = car->current_car_Vx * sinf(angle) + car->current_car_Vy * cosf(angle);
    //
    car->delta_car_position_x = ( + motor1_status->delta_distance_traveled + motor2_status->delta_distance_traveled + motor3_status->delta_distance_traveled + motor4_status->delta_distance_traveled ) / 4;
    car->delta_car_position_y = ( - motor1_status->delta_distance_traveled + motor2_status->delta_distance_traveled + motor3_status->delta_distance_traveled - motor4_status->delta_distance_traveled ) / 4;
    
    uint32_t current_time = HAL_GetTick();
    //如果两次接收的时间超过2s，那么就认为这个时候是没有接收到数据的
    if(current_time - last_reveive_motor_time > 2000)
    {
        car->delta_car_position_x = 0;
        car->delta_car_position_y = 0;
    }

    car->current_map_position_x += car->delta_car_position_x * cosf(angle) - car->delta_car_position_y * sinf(angle);
    car->current_map_position_y += car->delta_car_position_x * sinf(angle) + car->delta_car_position_y * cosf(angle);

}

//发送信息给电机之后，获取到了每个电机的状态，并且计算出车的状态

void Emm_V5_GetFOURMotor_Status(uint32_t delay_ms)
{

    Emm_V5_GetMotor_Status(1);
    HAL_Delay(delay_ms);
    Emm_V5_GetMotor_Status(2);
    HAL_Delay(delay_ms);
    Emm_V5_GetMotor_Status(3);
    HAL_Delay(delay_ms);
    Emm_V5_GetMotor_Status(4);
    HAL_Delay(delay_ms);
    Update_car_status();
}

void Publish_motor_speed(void)
{   float angle =  omega * pi / 180 ; // 角度转弧度
    //根据map_speed计算car_speed
    car->target_car_Vx = car->target_map_Vx * cosf(angle) + car->target_map_Vy * sinf(angle);
    car->target_car_Vy = -car->target_map_Vx * sinf(angle) + car->target_map_Vy * cosf(angle);
    //根据car_speed计算motor_speed
    float Car_H = 1.670f;//前后轮心距
    float Car_W = 2.380f;//左右轮心距
    float Kx = 1;
    float Ky = 1;
    float Kz = 1.74;
    
    // car->target_angle_speed = 0;
    // car->target_car_Vx = 100;
    car->target_Vel1 = Kx * car->target_car_Vx  - Ky * car->target_car_Vy+ Kz* (-car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;
    car->target_Vel2 = Kx * car->target_car_Vx  + Ky * car->target_car_Vy+ Kz* (+car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;
    car->target_Vel3 = Kx * car->target_car_Vx  + Ky * car->target_car_Vy+ Kz* (-car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;
    car->target_Vel4 = Kx * car->target_car_Vx  - Ky * car->target_car_Vy+ Kz* (+car->target_angle_speed * (Car_H / 2 + Car_W / 2)) ;


    // car->target_Vel1 = car->target_Vel1 *0.85 + car->current_Vel1 * 0.15;
    // car->target_Vel2 = car->target_Vel2 *0.85 + car->current_Vel2 * 0.15;
    // car->target_Vel3 = car->target_Vel3 *0.85 + car->current_Vel3 * 0.15;
    // car->target_Vel4 = car->target_Vel4 *0.85 + car->current_Vel4 * 0.15;

    uint8_t acc =150 ; 
    bool snF = true ; 
    uint32_t delay_ms = 5 ; 
    Emm_V5_Send_Four_Vel_Control(car->target_Vel1 ,car->target_Vel2 ,car->target_Vel3 ,car->target_Vel4 , acc, snF, delay_ms  );

}

void Reset_Car_Status(void) 
{
        car->current_car_Vx = 0.0f; // x方向速度
        car->current_car_Vy = 0.0f; //
        car->target_car_Vx = 0.0f;
        car->target_car_Vy = 0.0f;

        car->delta_car_position_x = 0.0f; // 上一次微分项
        car->delta_car_position_y = 0.0f; // 上一次微分项
        car->target_car_position_x = 0.0f;  // 上一次微分项
        car->target_car_position_y = 0.0f;  // 上一次微分项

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
        car->target_map_position_y  = 0.0f;

        car->target_angle_speed = 0.0f;//重置目标角速度

}


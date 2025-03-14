#include "task.h"


int32_t Coulor_feedback(enum Color color) // 测试没有问题，只要每次进行一个新的任务之前，把颜色重置回绿色就行
{
    static enum Color color_last = GREEN; // 直接默认位置在绿色前面，然后通过计算，算出需要的位移,
    enum Color color_now = color;
    int32_t ref_position = 0;

    ref_position = (color - color_last) * 150;

    color_last = color_now; // 记录上次所在的位置，之后可以每个六次更新这个color_last，就是每次归位成绿色再进行计算
    return ref_position;
}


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

void task_2_real(void)
{
    if (raspi_date->taskID == 0x02 && raspi_date->taskstate == 0x00)
    {
        float K_ref = 0.1228f; // 用于换算返回的数值真实的数值
        Move_TransfromX((int32_t)((raspi_date->ref_x) * K_ref));
        HAL_Delay(500);

        Move_TransfromY((int32_t)((raspi_date->ref_y) * K_ref * 1.33));
        HAL_Delay(500);

        txcmd_2[0] = 0x02;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

void task_3(void)
{

    if (raspi_date->taskID == 0x03 && raspi_date->taskstate == 0x01)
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
        Move_TransfromY(Coulor_feedback(raspi_date->order1[0]));
        HAL_Delay(2000);

        txcmd_2[0] = 0x03;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

void task_4(void)
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (raspi_date->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(3000, 180);

                txcmd_2[0] = 0x04;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(3000, 180);

                txcmd_2[0] = 0x04;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(3000, 180);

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
        else if (raspi_date->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(raspi_date->order1[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x03;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(raspi_date->order1[2]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x03;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 3:
                Move_TransfromY(Coulor_feedback(raspi_date->order1[0]));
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
        else if (raspi_date->taskstate == 2 && flag == 0)
        {
            Move_TransfromY(Coulor_feedback(raspi_date->order1[1]));
            HAL_Delay(2000);
            flag = 1;
            txcmd_2[0] = 0x03;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
        }
        else if (raspi_date->taskstate == 3 && flag == 1)
        {
            Move_TransfromY(Coulor_feedback(raspi_date->order1[2]));
            HAL_Delay(2000);
            flag = 0;
            txcmd_2[0] = 0x03;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
            break;
        }
    }
}

void task_5(void)
{
    Move_TransfromX(-100);
    HAL_Delay(500);

    Move_TransfromY(-815 + Coulor_feedback(GREEN));
    HAL_Delay(2500);

    Move_TransfromZ(-90);
    HAL_Delay(2000);

    Move_TransfromY(-825 + Coulor_feedback(raspi_date->order1[0]));
    HAL_Delay(2500);

    Move_TransfromX(70);
    HAL_Delay(700);

    txcmd_2[0] = 0x05;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}

void task_6(void)
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (raspi_date->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(3000, 90);

                txcmd_2[0] = 0x06;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(3000, 90);

                txcmd_2[0] = 0x06;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(3000, 90);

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
        else if (raspi_date->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(raspi_date->order1[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x05;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(raspi_date->order1[2]));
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

void task_8(void) // 这个是任务9，就是把所有东西都写进去，然后直接返回
{
    if (raspi_date->taskID == 8 && raspi_date->taskstate == 0x00)
    {
        float K_ref = 0.1228f; // 用于换算返回的数值真实的数值
        Move_TransfromX((int32_t)((raspi_date->ref_x) * K_ref));
        HAL_Delay(500);

        Move_TransfromY((int32_t)((raspi_date->ref_y) * K_ref * 1.33));
        HAL_Delay(500);

        txcmd_2[0] = 0x08;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

// 这里第十个函数的话，那就要看raspi_date.order2的内容了，所以要修改，不能套用之前的

void task_9(void) // 移动到粗加工去第一个颜色前面
{
    if (raspi_date->taskID == 0x09 && raspi_date->taskstate == 0x01)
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
        Move_TransfromY(Coulor_feedback(raspi_date->order2[0]));
        HAL_Delay(2000);

        txcmd_2[0] = 0x09;
        txcmd_2[1] = 0x01;
        HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
    }
}

void task_10(void) // 这个是任务10，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (raspi_date->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(3000, 180);

                txcmd_2[0] = 10;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(3000, 180);

                txcmd_2[0] = 10;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(3000, 180);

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
        else if (raspi_date->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(raspi_date->order2[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x09;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(raspi_date->order2[2]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 0x09;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 3:
                Move_TransfromY(Coulor_feedback(raspi_date->order2[0]));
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
        else if (raspi_date->taskstate == 2 && flag == 0)
        {
            Move_TransfromY(Coulor_feedback(raspi_date->order2[1]));
            HAL_Delay(2000);
            flag = 1;
            txcmd_2[0] = 0x09;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
        }
        else if (raspi_date->taskstate == 3 && flag == 1)
        {
            Move_TransfromY(Coulor_feedback(raspi_date->order2[2]));
            HAL_Delay(2000);
            flag = 0;
            txcmd_2[0] = 0x09;
            txcmd_2[1] = 0x01;
            HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
            break;
        }
    }
}

void task_11(void) // 移动到精确加工区
{
    Move_TransfromX(-100);
    HAL_Delay(500);

    Move_TransfromY(-815 + Coulor_feedback(GREEN));
    HAL_Delay(2500);

    Move_TransfromZ(-90);
    HAL_Delay(2000);

    Move_TransfromY(-825 + Coulor_feedback(raspi_date->order2[0]));
    HAL_Delay(2500);

    Move_TransfromX(70);
    HAL_Delay(700);

    txcmd_2[0] = 11;
    txcmd_2[1] = 0x01;
    HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
}

void task_12(void) // 这个是任务13，就是把所有东西都写进去，然后直接返回
{
    static uint8_t into_count = 0;
    static int flag = 0;

    while (1)
    {

        if (raspi_date->taskstate == 0 && flag == 0)

        {
            switch (into_count)
            {
            case 0:
                Move_TransformXYZ_Micro(1000, 90);

                txcmd_2[0] = 12;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;

            case 1:
                Move_TransformXYZ_Micro(1000, 90);

                txcmd_2[0] = 12;
                txcmd_2[1] = 0x00;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransformXYZ_Micro(1000, 90);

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
        else if (raspi_date->taskstate == 1 && flag == 1)
        {
            switch (into_count)
            {

            case 1:
                Move_TransfromY(Coulor_feedback(raspi_date->order2[1]));
                HAL_Delay(2000);
                flag = 0;

                txcmd_2[0] = 11;
                txcmd_2[1] = 0x01;
                HAL_UART_Transmit(&huart2, txcmd_2, 2, 100);
                break;
            case 2:
                Move_TransfromY(Coulor_feedback(raspi_date->order2[2]));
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

void task_13(void)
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


void task_sum(void)
{
    static TaskState current_state = TASK_IDLE;
    static TaskState last_executed_state = TASK_IDLE;

    // 状态转换
    if (current_state != raspi_date->taskID)
    {
        current_state = raspi_date->taskID;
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
        task_2_real();
        break;

    case TASK_3:
        task_3();
        break;

    case TASK_4:
        task_4();
        break;

    case TASK_5:
        task_5();
        break;

    case TASK_6:
        task_6();
        break;

    case TASK_7:
        task_7();
        break;

    case TASK_8:
        task_8();
        break;

    case TASK_9:
        task_9();
        break;

    case TASK_10:
        task_10();
        break;

    case TASK_11:
        task_11();
        break;

    case TASK_12:
        task_12();
        break;

    case TASK_13:
        task_13();
        break;
    default:
        return 0;
    }

    // 记录当前执行的任务状态
    last_executed_state = current_state;

    HAL_Delay(100); // 不知道这个HAL_Delay
    return 1;
}

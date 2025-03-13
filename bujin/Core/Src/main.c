/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "dma.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "bsp.h"
#include "app.h"

// #include "stdio.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define PACKET_TYPE_SHORT_HEADER 0x01
#define PACKET_TYPE_LONG_HEADER 0x02

#define SHORT_PACKET_LENGTH 6
#define LONG_PACKET_LENGTH 10

#define RX_BUFFER_SIZE 6 // 数据位长度

typedef enum
{
  WAITING_FOR_HEADER,
  RECEIVING_SHORT_PACKET,
  RECEIVING_LONG_PACKET,
  PACKET_RECEIVED
} UART_ReceiveState;
UART_ReceiveState receiveState;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
// 现在的问题其实是两次进入函数，所以试着加长接受区域，就不会那啥了
// 这个rxcmd1[4]目前没有使用，不会读取电机的反馈，到时候要看返回数据的话，就直接把数据通过串口3发送出去

/// 电机控制串口
// 这里接下来需要DMA接收数字型号，

#define RXCMD1_DMA_SIZE 31
uint8_t txcmd1[16];                  // 这个是用于给点击发送信号的，所以只要求16位数         // 要可能在开机的时候需要发送指令再次校准，这个到时候写一个专门的函数进行通讯协议
uint8_t rxcmd1_dma[RXCMD1_DMA_SIZE]; //   实际上不需要使用这个，只要在。。。期间不打开DMA 就行了DMA 写入的缓冲区
uint8_t rxcmd1_app[RXCMD1_DMA_SIZE]; // 应用程序读取的缓冲区

//
// 数据通信格式(任务码，x,y,z,状态)
// 发送格式(状态，完成状态)
// 上位机通信串口
uint8_t rxcmd2[16];  // 串口2的数据 主要是不知道要接收什么数据，传输的数据就已经知道了，那就看看是不是没有使能吧（本来是uint6_t 4个，现在改一下）
uint8_t txcmd_2[16]; // 和树莓派通信的。//最后还是要统一数据格式
/// 远程调试川酷
uint8_t rxcmd3[16];       // 测试远程串口的数据发送
uint8_t txcmd3[16] = {0}; //
// 我们这个没有串口4，串口5是imu
// uint8_t rxcmd5[16];//陀螺仪的数据，主要是看角度

uint8_t rx_buffer[RX_BUFFER_SIZE]; // 数据缓冲区
uint8_t rx_index = 0;              // 缓冲区索引
uint8_t frame_header[2] = {0};     // 帧头缓冲区
uint8_t frame_detected = 0;        // 帧头检测标志
uint8_t data_ready = 0;            // 数据接收完成标志

#define RXCMD5_DMA_SIZE 33
uint8_t txcmd5[RXCMD5_DMA_SIZE];          // 要可能在开机的时候需要发送指令再次校准，这个到时候写一个专门的函数进行通讯协议
uint8_t rxcmd5_dma[RXCMD5_DMA_SIZE];      // DMA 写入的缓冲区
uint8_t rxcmd5_app[RXCMD5_DMA_SIZE];      // 应用程序读取的缓冲区
volatile bool new_data_available = false; // 标志位，表示新数据是否可用

uint8_t received_byte;
// 用于检测跳变的omega
float omega_1 = 0;

//  uint8_t taskID=0x01,taskstate=0x00;//任务码的顺序，完成状态。
//  txcmd2[0]=0x01;
//  txcmd2[1]=taskID;
//  txcmd2[2]=taskstate;
//  txcmd2[3]=0xFF;//其实这个数据格式，就是直接模仿，格式完全一样，名字差异
// uint8_t flag_reach[1] = {0};

// int i = 0;
//  int i = 0;
// uint16_t rxcmd1Size = sizeof(rxcmd1);

Packet1 packet_var1; // 这就是设置一个中间变量，最后反正只要用packet1
Packet1 *packet1 = &packet_var1;
Packet2 packet_var2; // 这就是设置一个中间变量，最后反正只要用packet1
Packet2 *packet2 = &packet_var2;
bool flag_jump = 0; // 这里记录一个用于函数自动跳转的变量，假设这个变量是1，那么在主程序中就不执行人物的更新
// 这个变量是陀螺仪返回的角度。会在线程中循环读取和解算
float omega = 0;
float current_angle_speed = 0;
uint32_t last_receive_hwt_time = 0;
uint32_t last_reveive_motor_time = 0;//上一次接收电机数据的时间

// #define RECEIVE_INTERVAL_MS  500  // 设定时间间隔阈值（毫秒）
//  int i=0;
//  uint8_t rxdata2,txdata2;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  bsp_Init();
  app_init();

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_UART5_Init();
  /* USER CODE BEGIN 2 */

  ////

  ///////
  // HAL_UART_Transmit(&huart3, txcmd3, 16, 100);

  __HAL_UART_ENABLE_IT(&huart5, UART_IT_IDLE);

  HAL_UART_Receive_IT(&huart2, rxcmd2, 1);
  /// 这个既可以是满了的中断，也可以是空闲的中断，要在两个接收中断服务函数里面都写这个
  HAL_UART_Receive_DMA(&huart5, rxcmd5_dma, RXCMD5_DMA_SIZE);

  HAL_UART_Receive_DMA(&huart1, rxcmd1_dma, RXCMD1_DMA_SIZE);

  __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);

  // HAL_UART_Receive_IT(&huart5, &received_byte, 1);  // 启动接收中断

  memset(rxcmd5_dma, 0, RXCMD5_DMA_SIZE);

  memset(rxcmd1_dma, 0, RXCMD1_DMA_SIZE);

  ////现在是我们不去接受，到时候这里会需要卡住
  /////////////while ( ! (packet2->taskID == 0x01 && packet2->taskstate == 0x00)  ) ;

  // Emm_V5_Vel_Control_Self(0, 0, 2, 1);（这个好像是没有啥用的东西）
  txcmd_2[0] = 0x00;
  txcmd_2[1] = 0x01;

  HAL_UART_Transmit(&huart2, txcmd_2, 2, 0xFFFF);

  omega_zero();

  // packet2->taskID = 0x01;
  // packet2->taskstate = 0x00;

  /////在这里之后的东西，都是和
  /* USER CODE END 2 */

  /* Init scheduler */
  // osKernelInitialize();  /* Call init function for freertos objects (in freertos.c) */
  // MX_FREERTOS_Init();

  /* Start scheduler */
  // osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  /// 在这里写一个速度的指令，看能不能正确获取电机信息
  Emm_V5_Vel_Control_Self(0x00, 0, 10, 1);
  HAL_Delay(2000);

  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    // 假如开了线程之后就不会到这来啦

    // task_sum(packet2);
    // 这些地方就写下要测试的代码
    //
    // Move_To_Position(100, 0, 0, 200, 10 , 0.05, 500);
    // Move_TransfromX(2000);
    // Emm_V5_Vel_Control_Self(0x00, 100, 20, 0);
    // Emm_V5_Pos_Control(1, 1, 20, 10, 3200, 1, 0); // λ��ģʽ����
    // Emm_V5_Pos_Control_Self(1, 100, 20,2000, 0, 0);
    // PIDController_reset(inner_PID_X);
    // Move_To_Position_Z(  90,  50000000);
    // send_four_cmd(1, 1 , 20, 10, 3200, 0, 1);
    //  Emm_V5_Pos_Control(1, 1, 20, 10, 3200, 0, 1);
    //  HAL_Delay(1);
    //  Emm_V5_Pos_Control(2, 1, 20, 10, 3200, 0, 1);
    //  HAL_Delay(1);
    //  Emm_V5_Pos_Control(3, 1, 20, 10, 3200, 0, 1);
    //  HAL_Delay(1);
    //  Emm_V5_Pos_Control(4, 1, 20, 10, 3200, 0, 1);
    // HAL_Delay(10);
    // Emm_V5_Synchronous_motion(0);

    // PIDController_reset(inner_PID_X);

    // Move_To_Position_X(-2100, 500000);

    // Emm_V5_Vel_Control_Self(0, 20, 5, 1);

    // Move_To_Position_X(100, 500000000);

    // Move_TransfromX(2000);

    // Emm_V5_GetMotor_Status(1) ;

    // 这里只向那个地址是1的地方读取了数据，有点幽默了

    // Emm_V5_GetFOURMotor_Status(10);
    // Emm_V5_Clear_All_Angel();

    // Move_To_Position_XZ(1000,0,500000);

    // Move_To_Position_X( 1000, 0);

    // Move_To_Position_Y( -2000, 0);

    // Move_To_Position_Z(180 , 5000);

    Move_To_Position_XZ(-1400 , 0, 90, 1000000);

    // Move_To_Position_Z(-180 , 5000000);

    

    HAL_Delay(10000000);
  }
  /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
   */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

// 这个是imu的dma接收
// void  HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
//{
//  if (huart == &huart5)
//  {

//   // 获取当前时间
//   lastReceiveTime = HAL_GetTick();

//   for (int i = 0; i < 22; i++) {
//       rxcmd5_app[i] = rxcmd5_dma[i];
//   }
//   memset(rxcmd5_dma,  0  , RXCMD5_DMA_SIZE);

//   // 设置新数据可用标志
//   new_data_available = true;

//   //HAL_UART_Transmit(&huart5, rxcmd5_app, 22 ,0xFF);

//   HAL_UARTEx_ReceiveToIdle_DMA(&huart5, rxcmd5_dma , RXCMD5_DMA_SIZE  );
// }

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    // 停止 DMA 接收
    // HAL_UART_DMAStop(&huart1);

    // 获取接收到的数据长度
    // uint16_t data_length = RXCMD1_DMA_SIZE - __HAL_DMA_GET_COUNTER(huart1.hdmarx);
    for (int i = 0; i < RXCMD1_DMA_SIZE; i++)
    {
      rxcmd1_app[i] = rxcmd1_dma[i];
    }

    memset(rxcmd1_dma, 0, RXCMD1_DMA_SIZE);

    if (rxcmd1_app[0] >= 0x00 && rxcmd1_app[30] == 0x6B)
    {
      //超时检测变量
      last_reveive_motor_time = HAL_GetTick();
      // 根据地址判断是哪个电机的数据
      uint8_t motor_id = rxcmd1_app[0]; // 假设第一个字节是电机 ID
      switch (motor_id)
      {
      case 1:
        ParseMotor_Status(rxcmd1_app, motor1_status);
        break;
      case 2:
        ParseMotor_Status(rxcmd1_app, motor2_status);
        break;
      case 3:
        ParseMotor_Status(rxcmd1_app, motor3_status);
        break;
      case 4:
        ParseMotor_Status(rxcmd1_app, motor4_status);
        break;
      default:

        break;
      }
    }
    else
    {
      memset(rxcmd1_app, 0, RXCMD1_DMA_SIZE);
    }

    HAL_UART_Transmit(&huart5, rxcmd1_app, 1, 0xFFFF);

    // HAL_UART_Transmit(&huart3, txBuffer_35, 4 , 0xFFFF);

    // ConvertStatusToRawData(motor1_status, txBuffer_35 , 31);

    // memcpy(txBuffer_35 ,motor1_status , sizeof(motor1_status));

    // HAL_UART_Transmit(&huart3, txBuffer_35, 1, 0xFFFF);

    memset(rxcmd1_app, 0, RXCMD1_DMA_SIZE);

    HAL_UART_Receive_DMA(&huart1, rxcmd1_dma, RXCMD1_DMA_SIZE);

  }

  if (huart == &huart5)
  {
    static int wrap_count = 0;   // 静态本地变量，记录圈数
    static float prev_omega = 0; // 静态本地变量，记录上一次的角度
    uint8_t txcmd_33[0] = {0};

    // 获取当前时间
    last_receive_hwt_time = HAL_GetTick();

    for (int i = 0; i < RXCMD5_DMA_SIZE; i++)
    {
      rxcmd5_app[i] = rxcmd5_dma[i];
    }

    //
    /// 这里想写一个无线串口的转发，但是这是每次收到之后，不是按照“包”
    ////HAL_UART_Transmit(&huart3, rxcmd5_app, RXCMD5_DMA_SIZE ,0xFFFF);
    //
    memset(rxcmd5_dma, 0, RXCMD5_DMA_SIZE);

    for (int i = 0; i < RXCMD5_DMA_SIZE; i++)
    {
      if (rxcmd5_app[i] == 0x2E)
      {
        if (rxcmd5_app[i + 1] == 0x2E && rxcmd5_app[i + 2] == 0x2E)
        {
          memset(rxcmd5_app, 0, RXCMD5_DMA_SIZE);
        }
      }
    }

    // memset(rxcmd5_dma, 0, RXCMD5_DMA_SIZE);

    // 设置新数据可用标志
    // new_data_available = true;

    // if (data_ready)//new_data_available
    // {\// 检查新数据是否可用

    for (int i = 0; i < RXCMD5_DMA_SIZE - 7; i++)
    {

      if (rxcmd5_app[i] == 0x55 && rxcmd5_app[i + 1] == 0x53)

      {
        // 计算当前角度（ - 180 到 180 度）

        omega_1 = ((float)((int16_t)(rxcmd5_app[i + 7] << 8) | rxcmd5_app[i + 6])) / 32768 * 180;
        // omega_1 = ((float)((int16_t)(rx_buffer[5] << 8) | rx_buffer[6])) / 32768 * 180;

        // new_data_available = false; // 清除标志

        // txcmd_33[0] = (uint8_t)(omega_1);

        // HAL_UART_Transmit(&huart3, txcmd_33, 1, 0xFFFF);
        // HAL_UART_Transmit(&huart3, txcmd_33 , 1, 0xFFFF);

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

          // txcmd_33[0] = (uint8_t)(omega);

          // HAL_UART_Transmit(&huart3, txcmd_33, 1, 0xFF);

          // 更新上一次的角度
          prev_omega = omega_1;

          // return omega;
          //         }
        }
      }

      if (rxcmd5_app[i] == 0x55 && rxcmd5_app[i + 1] == 0x52)
      {
        current_angle_speed = ((float)((int16_t)(rxcmd5_app[i + 7] << 8) | rxcmd5_app[i + 6])) / 32768 * 2000;
        // omega_1 = ((float)((int16_t)(rx_buffer[5] << 8) | rx_buffer[6])) / 32768 * 180;

        // float ceshi[2] = {0};

        // ceshi[0] = current_angle_speed;
        // ceshi[1] = omega ;

        // // new_data_available = false; // 清除标志
        // SendMultiFloat2Vofa(ceshi, 2);
      }
    }
    // }

    // HAL_UART_Transmit(&huart5, rxcmd5_app, 22 ,0xFF);

    HAL_UART_Receive_DMA(&huart5, rxcmd5_dma, RXCMD5_DMA_SIZE);
  }

  if (huart == &huart2)
  {

    if (receiveState == WAITING_FOR_HEADER)
    {
      // 检查帧头
      if (rxcmd2[0] == PACKET_TYPE_SHORT_HEADER)
      {
        receiveState = RECEIVING_SHORT_PACKET;
        // 不需要设置receivedLength，因为包长度是固定的
        HAL_UART_Receive_IT(&huart2, &rxcmd2[1], SHORT_PACKET_LENGTH - 1); // 减去帧头长度
      }
      else if (rxcmd2[0] == PACKET_TYPE_LONG_HEADER)
      {
        receiveState = RECEIVING_LONG_PACKET;
        // 不需要设置receivedLength，因为包长度是固定的
        HAL_UART_Receive_IT(&huart2, &rxcmd2[1], LONG_PACKET_LENGTH - 1); // 减去帧头长度
      }
      else
      {
        // 未知的帧头，重置状态并继续等待新的帧头
        receiveState = WAITING_FOR_HEADER;
        HAL_UART_Receive_IT(&huart2, rxcmd2, 1);
      }
    }
    else if (receiveState == RECEIVING_SHORT_PACKET || receiveState == RECEIVING_LONG_PACKET)
    {
      // 数据包接收完成
      receiveState = PACKET_RECEIVED;

      // 在这里处理接收到的数据包
      if (rxcmd2[0] == PACKET_TYPE_SHORT_HEADER)
      {
        // 处理短数据包
        // 假设packet1结构体用于存储短数据包的信息
        packet1->Identifier = rxcmd2[0];
        packet1->order1_recieved = (rxcmd2[1] << 8) | rxcmd2[2];
        packet1->order2_recieved = (rxcmd2[3] << 8) | rxcmd2[4];

        // 解算逻辑（示例）
        uint16_t ref_order1_recieved = packet1->order1_recieved;
        uint16_t ref_order2_recieved = packet1->order2_recieved;

        uint16_t ref_order1_recieved_original = ref_order1_recieved;
        uint16_t ref_order2_recieved_original = ref_order2_recieved;

        // 假设要将订单号拆分成单个数字并存储到另一个结构体中
        // 这里只是一个示例，实际解算逻辑可能不同
        packet2->order1[2] = ref_order1_recieved % 10;
        ref_order1_recieved /= 10;
        packet2->order1[1] = ref_order1_recieved % 10;
        ref_order1_recieved /= 10;
        packet2->order1[0] = ref_order1_recieved;

        packet2->order2[2] = ref_order2_recieved % 10;
        ref_order2_recieved /= 10;
        packet2->order2[1] = ref_order2_recieved % 10;
        ref_order2_recieved /= 10;
        packet2->order2[0] = ref_order2_recieved;

        // 恢复原始的订单号
        packet1->order1_recieved = ref_order1_recieved_original; // 注意：这里需要保存原始的ref_order1_recieved值，但在示例中未展示如何保存
        packet1->order2_recieved = ref_order2_recieved_original;
        // 由于我们在这里只是演示，所以实际上没有保存原始的ref_order1_recieved值，这会导致错误。
        // 在实际应用中，你应该在解算之前保存原始值，或者在解算后不使用原始值。
        // ��了简化示例，我们省略了保存和恢复原始值的步骤，并假设解算逻辑不需要它们。

        // 注意：上面的代码存在逻辑错误，因为ref_order1_recieved_original并未在代码中定义或赋值。
        // 正确的做法是在解算之前不使用任何会改变原始数据的操作，或者在使用后恢复原始数据。
        // 但由于这里的重点是展示如何在中断中处理数据包，所以我们忽略了这些细节。

        // 在实际应用中，你应该根据具体需求来处理这些数据，并确保数据的正确性和完整性。

        // 设置终止符（如果需要的话）
        packet1->Terminator = 0xFF; // 这取决于你的协议和数据包结构
      }
      else if (rxcmd2[0] == PACKET_TYPE_LONG_HEADER)
      {
        // 处理长数据包
        // 假设packet2结构体用于存储长数据包的信息
        ///
        ///
        /// 这里有个重大修改，和树莓派定义的xy方向相反，所以在输入的时候互相调整
        /// 写代码的时候不需要考虑
        packet2->Identifier = rxcmd2[0];
        packet2->ref_y = (float)((rxcmd2[1] << 8) | rxcmd2[2]);
        // 注意：下面的修正逻辑可能不正确，因为它依赖于未定义的变量和可能的错误假设。
        // 你应该根据你的具体应用场景来修正这些值。
        packet2->ref_y = packet2->ref_y * 640 / 1000; // 这个修正逻辑看起来是有问题的，因为ref_x还没有被赋值。
        packet2->ref_x = (float)((rxcmd2[3] << 8) | rxcmd2[4]);
        packet2->ref_x = packet2->ref_x * 480 / 1000; // 同样，这个修正逻辑也是有问题的。
        packet2->ref_z = (int32_t)((rxcmd2[5] << 8) | rxcmd2[6]);
        packet2->ref_z = packet2->ref_z - 26946; // 这个修正逻辑可能也是不正确的，取决于你的具体需求。
        packet2->taskID = rxcmd2[7];
        packet2->taskstate = rxcmd2[8];

        // 设置���止符（如果需要的话）
        packet2->Terminator = 0xFF; // 这取决于你的协议和数据包结构
      }

      // 准备接收下一个数据包
      receiveState = WAITING_FOR_HEADER;
      HAL_UART_Receive_IT(&huart2, rxcmd2, 1); // 开始等待新的帧头
    }
  }
}

// 这个函数没有啥必要，因为是接收指令后执行，很久之后才会传回去;
// 所以串口2的触发应该就是一个动作指令循环执行完之后，进行txdata传输完成的指令
//
//
//  之后动作执行完之后在直接在加上一个数据发送的指令就行txdata，也就是一个数字
//  void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)//有可能上�?个没玩，下一个就�?始了，所以要通过这个判断是否是发送完毕的
//  {

//   while(haurt2.gstate == HAL_UART_STATE_READY);//这里可以进行�?些防止锁死操�?
//   if(huart->Instance == USART2)//但是商家自己的函数好像是直接修改了寄存器，所以应该是自动发�?�？
//   {
//     HAL_UART_Transmit_IT(&huart2,txdata,1);//这里应该要改成商家自己的出队函数，接受到的数据也不知道是个啥，就先不管了，只要发送数据了就行
//   }

// }

/* USER CODE END 4 */

/**
 * @brief  Period elapsed callback in non blocking mode
 * @note   This function is called  when TIM7 interrupt took place, inside
 * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
 * a global variable "uwTick" used as application time base.
 * @param  htim : TIM handle
 * @retval None
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

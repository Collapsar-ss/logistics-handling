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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "bsp.h"
#include "app.h"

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
//现在的问题其实是两次进入函数，所以试着加长接受区域，就不会那啥了
uint8_t rxcmd1[4];  // 写在这看看串口有没有正确的返还数字，可以在调试的时候看全局变量
uint8_t txcmd1[16]; // 和电机通信。//这里的信号格式就不知道咋搞//其实不会读取返回信号了
//
// 数据通信格式(任务码，x,y,z,状态)
// 发送格式(状态，完成状态)
uint8_t rxcmd2[16]; // 串口2的数据 主要是不知道要接收什么数据，传输的数据就已经知道了，那就看看是不是没有使能吧（本来是uint6_t 4个，现在改一下）
uint8_t txcmd2[16]; // 和树莓派通信的。//最后还是要统一数据格式
// uint8_t txcmd3[2];//测试远程串口的数据发送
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
bool flag_jump = 0;//这里记录一个用于函数自动跳转的变量，假设这个变量是1，那么在主程序中就不执行人物的更新

static uint32_t lastReceiveTime = 0;
//#define RECEIVE_INTERVAL_MS  500  // 设定时间间隔阈值（毫秒）
// int i=0;
// uint8_t rxdata2,txdata2;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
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
  // USART_Cmd(USART1, ENABLE);//这就是先使能咯，不过就是这个？

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
  // 数据包格式固定的话就用这个就好了，也就是�?123这样的数据罢了，只要接收到然后写入，再重新打�?接收
  // 这里就先不管这些串口通信了，这就很离谱啊，我都不需要反馈我需要什么接收中断呢

  //HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rxcmd1, sizeof(rxcmd1));
  // HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rxcmd2, 8); //
  // HAL_Delay(1000);//等待启动
  /// 妈呀，被那个啥卡死了
  // 在准备开始接收树莓派数据之前，就要触发这啥
  // 这个是和上位机的信号

  HAL_UART_Receive_IT(&huart2, rxcmd2, 1);

  // 这里是有一个卡死，之后实验的时候要把这个注释掉
  ////
  ///
  /////
  ///
  ///
  //
  //
  Emm_V5_Vel_Control_Self(0, 0, 2, 1);
  while(packet2->taskID != 99);   //受到99卡死

  txcmd2[0] = 0x00; // 0号任务
  txcmd2[1] = 0x01; // 完成啦了

  HAL_UART_Transmit(&huart2, txcmd2, 2, 100); // 后面这个是超时,到时候给树莓派发信号用,开启那个拍照

  // 自动启动修改id进入下一个函数
  packet2->taskID = 0x01;
  packet2->taskstate = 0x00;

  // 这个电机的recieve,因为开的是接收中断，所以可能会受外界信号干扰。

  //HAL_UART_Receive_IT(&huart1, rxcmd1, 4);
  ///////////////////////////////////////////之后要去掉的
  
  
  // 这里假如树莓派初始化完成后，就会发送 01 00
  
  //Emm_V5_En_Control(0, 1, 0); 
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /**********************************************************
     ***	初始化板载外�???
     **********************************************************/
    // board_init();//这个board_init就是stm32自己已经完成的初始化�???

    /**********************************************************
    ***	上电延时2秒等待Emm_V5.0闭环初始化完�???
    **********************************************************/
    // delay_ms(2000);
    // if (packet2->order1[0] == 1)
    // {
    //   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET); // pc5 低电平红灯亮
    // }
    // else if (packet2->order1[0] == 2)
    // {
    //   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
    // }

    // HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_RESET);//disable first（不被需要的使能信号）
    // while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
    // {
    //   HAL_Delay(100); // 延时1秒,如果没有按下按键，就在这里循环，直到按下按键然后启动。
    // }
    // HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_5);
    // 这里说是要使能是什么意思呢。

    /// 这里都写这些测试时候的代码

    // HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_SET);//有个口子高电平使能，这个函数其实不需要用于使能，不用接线
    // HAL_Delay(1000);
    // Emm_V5_En_Control(0, 1, 0); // 我勒个中文乱码，不太清楚每一位具体啥意思（最后这个零是关闭了多机控制，之后要改）
    // HAL_Delay(1000);
    /**********************************************************
    ***	位置模式：方向CW，�?�度1000RPM，加速度0（不使用加减速直接启动），脉冲数3200�???16细分下发�???3200个脉冲电机转�???圈），相对运�???
    **********************************************************/
    // Emm_V5_Pos_Control(0, 0, 300, 10, 11000, 0, 0); // 没有问题，之前肯定是忽略了，可能这些根本就没有编译
    // Emm_V5_Vel_Control(0, 0, 300, 10, 0);
    // Emm_V5_Pos_Control_Self(1,300, 10, 11000, 0, 1);
    //  HAL_Delay(1);
    //  Emm_V5_Pos_Control_Self(2,300, 10, 11000, 0, 1);
    //  HAL_Delay(1);
    //  Emm_V5_Pos_Control_Self(3,300, 10, 11000, 0, 1);
    //  HAL_Delay(1);
    //  Emm_V5_Pos_Control_Self(4,300, 10, 11000, 0, 1);
    //  HAL_Delay(1);
    // Emm_V5_Synchronous_motion(0);
    //  delay_ms(10000);
    //  Emm_V5_Pos_Control_Self(1,300, 10, -11000, 0, 0);
    // HAL_Delay(1000);
    // Move_TransfromX(1500);///这些待会测试
    // Move_TransfromY(1500);
    // Move_TransfromZ(360);//这个函数最后测试出来和地板等有很大关系，理论值和实际测试数值相差很大
    // Move_TransformX_Micro(packet2->ref_x);
    // Move_TransformY_Micro(packet2->ref_y);
    // Move_TransformZ_Micro(packet2->ref_z);
    // HAL_UART_Transmit(&huart1, txcmd1, sizeof(txcmd1), 1000);
    // Emm_V5_Change_Subdivision_Down();
    // Emm_V5_Change_Subdivision_Up(); // 修改完细分都需要延时，请问这种怎么处理
    //
    // HAL_Delay(1000);

    // task_1(rxcmd1);
    // Move_TransfromXY(100);
    // Move_TransformXYZ_Micro(packet2);
    // Move_TransformZ_Micro_Self();
    // Move_TransfromX(-50);///1700+50+25
    // Move_TransfromY(10);//-15,-15,]
    // Move_TransfromXY(300);
    // Move_TransformXYZ_Micro( packet2 );

    // Move_TransfromZ(-90);
    // Emm_V5_Change_Subdivision_Down();
    //  rxcmd2[0]=i;
    //  i++;
    //   HAL_UART_Transmit(&huart1, rxcmd2, sizeof(rxcmd2), 100);
    // while (1);

    // while (1);     这个一定要补上去

    // 这个地方用一个串口三，用到远程串口调试校准过程，

    // 从这里开始写东西
    //  if (packet2->order1[0]==1  || packet2->order1[0]==2)
    //  {
    //    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET); // pc5 低电平红灯亮
    //  }
    //  else if (packet2->order1[0]==3)
    //  {
    //    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
    //  }

    // if (i ==0   )
    // {
    //   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET); // pc5 低电平红灯亮
    // }

    // {
    //   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
    // }
    // HAL_Delay(1000);
    // HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);

    // HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);

    // uint8_t task_2(Packet2 *packet_2);
    // Move_TransfromX(100);

    // task_sum(rxcmd1, packet2, txcmd2);
    //  HAL_UART_Transmit(&huart2, txcmd2,  2 , 100);//后面这个是超时,到时候给树莓派发信号用
    //  HAL_UART_Transmit(&huart3, txcmd3,  2 , 100);

    // if (packet1->order1_recieved >= packet1->order2_recieved)
    // {
    //   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET);
    // }

    // if (packet2->ref_x >= packet2->ref_y)
    // {
    //   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);

    // }

    // qiangzhuande = (uint8_t*)(packet1);
    // HAL_UART_Transmit(&huart1, txcmd2,  2 , 100);

    // HAL_Delay(1000);

    // Move_TransfromY(100);
    //  while (1);

    // Move_TransformZ_Micro(packet2);
    // Emm_V5_En_Control(0x00, 1, 0); // ���ʹ�ܿ���
    // Move_TransformXYZ_Micro(packet2);
    //  Emm_V5_Solve_Stop();
    // task_sum(rxcmd1, packet2, txcmd2);
    //  Emm_V5_En_Control(0, 1, 0);
    //  Emm_V5_Solve_Stop();
    // Emm_V5_Vel_Control_Self(0, 10, 1, 0);
    // task_2(packet2);

    // 现在最后面也有一个卡死，防止重复执行，但是在校准的时候，这个东西是在大循环里面，这个需要先退出
    // while (1) ;
    //  printf("%d \n", i);
    //  HAL_Delay(1000);

    // task_sum(rxcmd1, packet2, txcmd2);
    ///Move_TransfromX(100);
    
    //HAL_Delay(3000);
    
    // Move_TransfromY(-400); // 1320 400
    // while (Check_Position(rxcmd1) != 1)
    // {
    //     HAL_Delay(100);
    // }
    //Emm_V5_Solve_Stop();
    //HAL_Delay(1000);

    /**********************************************************
    ***	等待返回命令，命令数据缓存在数组rxCmd上，长度为rxCount
    **********************************************************/
    // while (rxFrameFlag == false)
    //  这里表明这里是卡死，直到。�?��?�才�???后面�???//意思是直到接收过程完成

    // rxFrameFlag = false;
    // Emm_V5_Vel_Control_Self(0, 50, 1, 0);
    // HAL_Delay(100);
    // Emm_V5_Change_Subdivision_Up();
    // HAL_Delay(100);
    // Emm_V5_Vel_Control_Self(0, 50, 1, 0);
    //
    // packet2->taskID = 1;
    // task_5(rxcmd1 , packet2 );
    // task_15(rxcmd1);

    // task_2_real(packet2, rxcmd1);
    // HAL_Delay(5000);

    // HAL_Delay(5000);
    //  Move_TransfromY(25);
    //  while (1);

    //
    // task_sum(rxcmd1, packet2, txcmd2);
    // Emm_V5_Vel_Control(2,  1,  10,  2, 0);5
    //task_15(rxcmd1);
    // Colour_Feedback(GREEN);
    // packet2->order1[0]=BLUE;
    // packet2->order1[1]=RED;
    // packet2->order1[2]=BLUE;
    // Move_TransfromY(Colour_Feedback(packet2->order1[0]));
    // HAL_Delay(2000);
    // Move_TransfromY(Colour_Feedback(packet2->order1[1]));
    // HAL_Delay(2000);
    // Move_TransfromY(Colour_Feedback(packet2->order1[2]));
    // HAL_Delay(2000);

    task_sum(rxcmd1, packet2, txcmd2);
    
    
    
    


    /**********************************************************
    ***	WHILE循环
    **********************************************************/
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
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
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

// }//注意了，有rxstate和gstate，这样可以看看是否是那啥状�??



//void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) // 这个是空闲中�?
//{
  // 获取当前时间戳
  // static uint32_t lastReceiveTime = 0; // 静态变量，用于存储上一次接收的时间戳
  //   const uint32_t RECEIVE_INTERVAL_MS = 1000; // 设定接收间隔，单位毫秒
 
  //   if (huart == &huart1)
  //   {
  //       ///uint32_t currentTime = HAL_GetTick(); // 获取当前时间戳

  //       HAL_UART_Transmit(&huart3, rxcmd1, 16, 100);//发送给远程串口用于检测的信号
 
        // 检查时间间隔，但无论是否满足条件，最后都要重新开启接收

        // if ((currentTime - lastReceiveTime) >= RECEIVE_INTERVAL_MS)
        // {
        //     // 如果时间间隔足够长，则正常处理接收到的数据
        //     // 这里可以添加数据处理代码，例如解析接收到的命令等
 
        //     // 更新上一次接收完成时间
        //     lastReceiveTime = currentTime;
        // }
        // else
        // {
        //     rxcmd1[0] = 0x01;//想着改成乱七八糟信号就好了
        //     rxcmd1[1] = 0x32;
        //     rxcmd1[2] = 0x67;
        //     rxcmd1[3] = 0x5B;
        // }
 
        // 无论是否处理数据，都需要重新开启接收
        // 注意：这里应该使用适合您硬件和HAL库版本的函数
        // 如果HAL_UARTEx_ReceiveToIdle_DMA不是标准函数，请替换为HAL_UART_Receive_DMA或其他适当的函数
        //HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rxcmd1, sizeof(rxcmd1));
        // 或者，如果您使用的是HAL_UARTEx_ReceiveToIdle_DMA（如果它是您自定义的或特定于某个库的），
        // 则确保它内部正确配置了DMA接收，并在此处调用它。
        //HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rxcmd1, sizeof(rxcmd1));
 
        // 注意：如果使用的是HAL_UART_Receive_DMA，则需要在DMA传输完成中断中
        // 重新调用HAL_UART_Receive_DMA来继续接收数据。这通常是在UART和DMA的初始化代码中设置的。
      //}
  // if (rxcmd1[0] == 0x01)
  // {                                                 // 只检查一号电机的到位情况
  //       if (rxcmd1[1] == 0xFD && rxcmd1[2] == 0x9F) // && rxcmd_1[3] == 0x6B)
  //       {
  //           rxcmd1[1] = 0x00 ;
  //           rxcmd1[2] = 0x00 ;
  //           flag_reach[0] = 1;
  //       }
  // }

  // }
  // if (huart == &huart2)
  // {
  //   if (rxcmd2[0] == 0x01)
  //   {
  //     packet1->Identifier = rxcmd2[0];
  //     packet1->order1_recieved = (rxcmd2[1] << 8) | rxcmd2[2];////////////记住这里改了
  //     packet1->order2_recieved = (rxcmd2[3] << 8) | rxcmd2[4];
  //     uint16_t ref_order1_recieved = packet1->order1_recieved;//暂存收到的数据
  //     uint16_t ref_order2_recieved = packet1->order2_recieved;
  //     packet1->Terminator = 0xFF;

  //     packet2->order1[2] = packet1->order1_recieved % 10;
  //     packet1->order1_recieved /= 10;
  //     packet2->order1[1] = packet1->order1_recieved % 10;
  //     packet1->order1_recieved /= 10;
  //     packet2->order1[0] = packet1->order1_recieved;

  //     packet2->order2[2] = packet1->order2_recieved % 10;
  //     packet1->order2_recieved /= 10;
  //     packet2->order2[1] = packet1->order2_recieved % 10;
  //     packet1->order2_recieved /= 10;
  //     packet2->order2[0] = packet1->order2_recieved;

  //     packet1->order1_recieved = ref_order1_recieved;
  //     packet1->order2_recieved = ref_order2_recieved;
  //   }
  //   else if (rxcmd2[0] == 0x02)
  //   {
  //     packet2->Identifier = rxcmd2[0];
  //     packet2->ref_y = (rxcmd2[1] << 8) | rxcmd2[2];
  //     packet2->ref_y = packet2->ref_x - 500;//进行修正，现在零就是中值了
  //     packet2->ref_x = (rxcmd2[3] << 8) | rxcmd2[4];
  //     packet2->ref_x = packet2->ref_y - 500;//修正
  //     packet2->ref_z = (rxcmd2[5] << 8) | rxcmd2[6]; //还只是解算，变成0到65535的数，（-26946，36108）
  //     packet2->ref_z = packet2->ref_z - 26946;// 格式已经好了，现在把他减去26946，就变成了真正的角度范围
  //     packet2->taskID = rxcmd2[7];
  //     packet2->taskstate = rxcmd2[8];
  //     packet2->Terminator = 0xFF;
  //   }

  //   txcmd2[0] = packet1->Identifier;

  //   txcmd2[1] = packet2->order1[0];
  //   txcmd2[2] = packet2->order1[1];
  //   txcmd2[3] = packet2->order1[2];

  //   txcmd2[4] = packet2->order2[0];
  //   txcmd2[5] = packet2->order2[1];
  //   txcmd2[6] = packet2->order2[2];

  //   txcmd2[7] = packet1->Terminator;
  //   HAL_UART_Transmit(&huart2, txcmd2, 8 ,0xFFFF);

  //   HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rxcmd2, 16); // 继续�?放接收的数据//接收返回的报错信号，就很离谱
  // }
//}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  
 
    // if (huart == &huart1)
    // {
    //    static uint32_t lastReceiveTime = 0; // 静态变量，用于存储上一次接收的时间戳
    //    const uint32_t RECEIVE_INTERVAL_MS = 100; // 设定接收间隔，单位毫秒
    //     uint32_t currentTime = HAL_GetTick(); // 获取当前时间戳
 
        //检查时间间隔，但无论是否满足条件，最后都要重新开启接收
        // if ((currentTime - lastReceiveTime) >= RECEIVE_INTERVAL_MS)
        // {
        //     // 如果时间间隔足够长，则正常处理接收到的数据
        //     // 这里可以添加数据处理代码，例如解析接收到的命令等
 
        //     // 更新上一次接收完成时间
        //     lastReceiveTime = currentTime;
        //     HAL_UART_Receive_IT(&huart1, rxcmd1, 4);
        // }
        //HAL_UART_Transmit(&huart3, rxcmd1, 4 , 0xFFFF);
        //lastReceiveTime = currentTime;
        //HAL_UART_Receive_IT(&huart1, rxcmd1, 4);
        // else
        // {
        //     rxcmd1[0] = 0x01;//想着改成乱七八糟信号就好了
        //     rxcmd1[1] = 0x32;
        //     rxcmd1[2] = 0x67;
        //     rxcmd1[3] = 0x5B;
        // }
 
        // 无论是否处理数据，都需要重新开启接收
        // 注意：这里应该使用适合您硬件和HAL库版本的函数
        // 如果HAL_UARTEx_ReceiveToIdle_DMA不是标准函数，请替换为HAL_UART_Receive_DMA或其他适当的函数
        // HAL_UART_Receive_IT(&huart1, rxcmd1, 4);
        // 或者，如果您使用的是HAL_UARTEx_ReceiveToIdle_DMA（如果它是您自定义的或特定于某个库的），
        // 则确保它内部正确配置了DMA接收，并在此处调用它。
        // HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rxcmd1, sizeof(rxcmd1));
 
        // 注意：如果使用的是HAL_UART_Receive_DMA，则需要在DMA传输完成中断中
        // 重新调用HAL_UART_Receive_DMA来继续接收数据。这通常是在UART和DMA的初始化代码中设置的。
    //}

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
        // 为了简化示例，我们省略了保存和恢复原始值的步骤，并假设解算逻辑不需要它们。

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
        packet2->ref_y = (rxcmd2[1] << 8) | rxcmd2[2];
        // 注意：下面的修正逻辑可能不正确，因为它依赖于未定义的变量和可能的错误假设。
        // 你应该根据你的具体应用场景来修正这些值。
        packet2->ref_y = packet2->ref_y - 510; // 这个修正逻辑看起来是有问题的，因为ref_x还没有被赋值。
        packet2->ref_x = (rxcmd2[3] << 8) | rxcmd2[4];
        packet2->ref_x = packet2->ref_x - 445; // 同样，这个修正逻辑也是有问题的。
        packet2->ref_z = (int32_t)((rxcmd2[5] << 8) | rxcmd2[6]);
        packet2->ref_z = packet2->ref_z - 26946; // 这个修正逻辑可能也是不正确的，取决于你的具体需求。
        packet2->taskID = rxcmd2[7];
        packet2->taskstate = rxcmd2[8];

        // 设置终止符（如果需要的话）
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

#ifdef  USE_FULL_ASSERT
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

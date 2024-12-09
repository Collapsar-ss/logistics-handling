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
#include "dma.h"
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

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t rxcmd1[16]; // 写在这看看串口有没有正确的返还数字，可以在调试的时候看全局变量
uint8_t txcmd1[16]; // 和电机通信。//这里的信号格式就不知道咋搞//其实不会读取返回信号了
//
// 数据通信格式(任务码，x,y,z,状态)
// 发送格式(状态，完成状态)
uint8_t rxcmd2[16]; // 串口2的数据 主要是不知道要接收什么数据，传输的数据就已经知道了，那就看看是不是没有使能吧（本来是uint6_t 4个，现在改一下）
uint8_t txcmd2[16]; // 和树莓派通信的。//最后还是要统一数据格式
// uint8_t taskID=0x01,taskstate=0x00;//任务码的顺序，完成状态。
// txcmd2[0]=0x01;
// txcmd2[1]=taskID;
// txcmd2[2]=taskstate;
// txcmd2[3]=0xFF;//其实这个数据格式，就是直接模仿，格式完全一样，名字差异
uint8_t flag = 1;

Packet1 packet_var1; // 这就是设置一个中间变量，最后反正只要用packet1
Packet1 *packet1 = &packet_var1;
Packet2 packet_var2; // 这就是设置一个中间变量，最后反正只要用packet1
Packet2 *packet2 = &packet_var2;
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
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  // 数据包格式固定的话就用这个就好了，也就是�?123这样的数据罢了，只要接收到然后写入，再重新打�?接收
  // 这里就先不管这些串口通信了，这就很离谱啊，我都不需要反馈我需要什么接收中断呢
  // HAL_UART_Receive_IT(&huart2,rxdata2,1);//这里有一个问题，就是会直到接收到了这么多个数据，才会进入中断的回调函�?
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, rxcmd1, 8); // 树莓派返回实时位置
  HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rxcmd2, 8); //
  txcmd2[0] = 0x01;//
  txcmd2[0] = 0x00;//0号任务
  txcmd2[0] = 0x01;//完成了
  txcmd2[0] = 0xFF;

  HAL_UART_Transmit(&huart2, txcmd2, sizeof(txcmd2), 1000);//后面这个是超时,到时候给树莓派发信号用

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
    // if(packet2->order1[0]==1)
    // {
    //       HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET); // pc5 低电平红灯亮
    //      flag=0;
    // }
    // else if (packet2->order1[0]==2)
    // {
    //      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
    //      flag=1;
    // }
    
    // HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,GPIO_PIN_RESET);//disable first（不被需要的使能信号）
    // while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
    // {
    //   HAL_Delay(100); // 延时1秒,如果没有按下按键，就在这里循环，直到按下按键然后启动。
    // }
    // HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_5);
    // 这里说是要使能是什么意思呢。



    ///这里都写这些测试时候的代码
    {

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
      //Emm_V5_Change_Subdivision_Up(); // 修改完细分都需要延时，请问这种怎么处理
      //
      //HAL_Delay(1000);

      //task_1(rxcmd1);
      //Move_TransfromXY(100);
      //Move_TransformXYZ_Micro(packet2);
      //Move_TransformZ_Micro_Self();
      //Move_TransfromX(-50);///1700+50+25
      //Move_TransfromY(10);//-15,-15,]
      //Move_TransfromXY(300);
      //Move_TransformXYZ_Micro( packet2 );

      
      //Move_TransfromZ(-90);
      //Emm_V5_Change_Subdivision_Down();
      // rxcmd2[0]=i;
      // i++;
      //  HAL_UART_Transmit(&huart1, rxcmd2, sizeof(rxcmd2), 100);
      //while (1);
       
      //while (1);     这个一定要补上去 
    }

    //从这里开始写东西
    

    task_sum(rxcmd1, packet2, txcmd2);

    /**********************************************************
    ***	等待返回命令，命令数据缓存在数组rxCmd上，长度为rxCount
    **********************************************************/
    // while (rxFrameFlag == false)
    //  这里表明这里是卡死，直到。�?��?�才�???后面�???//意思是直到接收过程完成

    // rxFrameFlag = false;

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

// }//注意了，有rxstate和gstate，这样可以看看是否是那啥状�??

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) // 这个是空闲中�?
{
  if (huart == &huart2)
  {
    if (rxcmd2[0] == 0x01)
    {
      packet1->Identifier = rxcmd2[0];
      packet1->order1_recieved = (rxcmd2[1] << 8) | rxcmd2[2];
      packet1->order2_recieved = (rxcmd2[3] << 8) | rxcmd2[4];
      uint16_t ref_order1_recieved = packet1->order1_recieved;//暂存收到的数据
      uint16_t ref_order2_recieved = packet1->order2_recieved;
      packet1->Terminator = 0xFF;

      packet2->order1[0] = packet1->order1_recieved % 10;
      packet1->order1_recieved /= 10;
      packet2->order1[1] = packet1->order1_recieved % 10;
      packet1->order1_recieved /= 10;
      packet2->order1[2] = packet1->order1_recieved; 

      packet2->order2[0] = packet1->order2_recieved % 10;
      packet1->order2_recieved /= 10;
      packet2->order2[1] = packet1->order2_recieved % 10;
      packet1->order2_recieved /= 10;
      packet2->order2[2] = packet1->order2_recieved;
       
      packet1->order1_recieved = ref_order1_recieved;
      packet1->order2_recieved = ref_order2_recieved;
    }
    else if (rxcmd2[0] == 0x02)
    {
      packet2->Identifier = rxcmd2[0];
      packet2->ref_x = (rxcmd2[1] << 8) | rxcmd2[2];
      packet2->ref_x = packet2->ref_x - 500;//进行修正，现在零就是中值了
      packet2->ref_y = (rxcmd2[3] << 8) | rxcmd2[4];
      packet2->ref_y = packet2->ref_y - 500;//修正
      packet2->ref_z = (rxcmd2[5] << 8) | rxcmd2[6]; //还只是解算，变成0到65535的数，（-26946，36108）
      packet2->ref_z = packet2->ref_z - 26946;// 格式已经好了，现在把他减去26946，就变成了真正的角度范围
      packet2->taskID = rxcmd2[7];
      packet2->taskstate = rxcmd2[8];
      packet2->Terminator = 0xFF;
    }
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, rxcmd2, 16); // 继续�?放接收的数据//接收返回的报错信号，就很离谱
  }
}

// void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)//这个是uart2用于接收上位机数据的串口中断
// {
//   if(huart->Instance == USART2)
//   {
//     HAL_UART_Receive_IT(&huart2,rxdata2,1);//这里应该要改成商家自己的入队函数
//     rxFrameFlag = true;//触发接收完毕的标志
//   }
// }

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

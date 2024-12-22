#ifndef _APP_H
#define _APP_H
#include "bsp.h"
// #include "board.h"
// #include "delay.h"
// #include "Emm_V5.h"
// #include "fifo.h"
#include "stdio.h" //重定向，然后覆写，给到串口
//写下对于信号帧的描述，反正就是按照
//要不我就直接把那些东西全部写完，就在结构体
//
//这些就
//其实主要是在APP中写东西，所以printf在这个里面也是用的最多的
//重定向




extern bool flag_jump;


enum Color
{
  RED = 1,
  GREEN = 2,
  BLUE = 3,  
}; 
enum taskNumber
{
  task1 = 1,
  task2 = 2,
  task3 = 3,
  task4 = 4,
  task5 = 5,
  task6 = 6,
  task7 = 7,
  task8 = 8,
  task9 = 9,
  task10 = 10,
  task11 = 11,
  task12 = 12,
  task13 = 13,
  task14 =14,
  task15 = 15,
  task16 = 16,
};
enum 
{
  task_unfinished = 0,
  task_finished = 1,
}; 


typedef struct
{
  uint8_t Identifier; //(0x01)
  uint16_t order1_recieved;    // 自己解析。应该是123/321
  
  uint16_t order2_recieved;
  
  uint8_t Terminator; //(0xFF)
} Packet1;
typedef struct
{
  uint8_t Identifier; //(0x02)
  int16_t ref_x;     // -500到500//后面要改pid参数，因为尺度不太一样
  int16_t ref_y;     // -500到500
  int32_t ref_z;      // （本来传过来的应该是uint16_t 转换之后我自己留一个int32_t）（-26946，36108）
  uint8_t taskID;     // 还在哪个任务·
  uint8_t taskstate;  //
  uint8_t order1[3];//有道理欸，解析完成后，就直接放在packet2里面
  uint8_t order2[3];
  uint8_t Terminator; //(0xFF)
} Packet2;
#include "stdint.h"
void Move_TransfromX(int32_t X);
void Move_TransfromY(int32_t Y);
void Move_TransfromY_Slow(int32_t Y);
void Move_TransfromZ(int32_t Z);
void Move_TransformZ_Micro(Packet2* packet);//用于角度纠偏的函数
void Move_TransformX_Micro(Packet2* packet);//加入要把三个合并在一起的话，把输出合成就好。但是角度和位置应该pid要不同
void Move_TransformY_Micro(Packet2* packet);//
//void Move_TransformXYZ_Micro(Packet2* packet);//拼接在一起罢了
uint8_t Move_TransformXYZ_Micro(Packet2* packet);
void Move_TransformZ_Micro_Self(void);//一个试试速度环的空函数
void Move_TransfromXY(int32_t XY);//刚开始的向左前，不过改版之后需要向左后
//这里最好再写一个，因为函数自己需要返回值，所以到了位置就返回1（到位）
//uint8_t 0x01 uint16_t order1 uint16_t order2  uint8_t 0xFF
//uint8_t 0x02 uint16_t ref_x  uint16_t ref_y uint16_t ref_z uint8_t taskID uint8_t taskstate  uint8_t 0xFF
//
//
//
//
//
int32_t Coulor_feedback(enum Color color);
uint8_t Check_Position(uint8_t *rxcmd_1);
int fputc(int ch, FILE *f);
uint8_t task_1(uint8_t *rxcmd_1 );
//这个才是真正的task2，接受到一个位置，然后通过位置模式移动到目标位置
uint8_t task_2_real(Packet2 *packet_2 , uint8_t *rxcmd_1);
//这个是真正的微调函数，别的之后都调用他
uint8_t task_2(Packet2 *packet_2);
uint8_t task_3(uint8_t *rxcmd_1 , Packet2 *packet_2);
//这里传入的是全局变量的指针，当然能够这么去修改，这样就可以自己手动修改全局变量id，然后自己启动
uint8_t task_4(uint8_t *rxcmd_1, Packet2 *packet_2 ,  uint8_t* txcmd_2 );
uint8_t task_5(uint8_t *rxcmd_1 , Packet2 *packet_2 );
//后面的函数就可以是前面的重复部分了，
uint8_t task_6(uint8_t *rxcmd_1,Packet2 *packet_2, uint8_t * txcmd_2 );
uint8_t task_7(uint8_t *rxcmd_1);
uint8_t task_8(Packet2 *packet_2 , uint8_t *rxcmd_1);
uint8_t task_9(uint8_t *rxcmd_1 ,Packet2 *packet_2);
uint8_t task_10(uint8_t *rxcmd_1 , Packet2 * packet_2  , uint8_t * txcmd_2 );
uint8_t task_11(uint8_t *rxcmd_1 , Packet2 *packet_2) ;
uint8_t task_12(uint8_t *rxcmd_1, Packet2 *packet_2 , uint8_t * txcmd_2);
uint8_t task_13(uint8_t *rxcmd_1);
uint8_t task_sum(uint8_t * rxcmd_1 ,    Packet2 *packet_2  , uint8_t * txcmd_2);


#endif
#ifndef TASK_H
#define TASK_H
#include "car.h"
#include "math.h"

//**********************************结构体声明*******************************************//
typedef struct
{
  float ref_x;     // 
  float ref_y;     // 
  int32_t ref_z;      // （本来传过来的应该是uint16_t 转换之后我自己留一个int32_t）（-26946，36108）
  uint8_t taskID;     // 
  uint8_t taskstate;  //
  uint8_t order1[3]; //
  uint8_t order2[3];
  float vision_current_position_x ;
  float vision_current_position_y ;
} Raspi_Date;
// 颜色序号
enum Color
{
  RED = 1,
  GREEN = 2,
  BLUE = 3,  
}; 
// 任务序号
typedef enum {
    TASK_IDLE = 0,
    TASK_1,
    TASK_2,
    TASK_3,
    TASK_4,
    TASK_5,
    TASK_6,
    TASK_7,
    TASK_8,
    TASK_9,
    TASK_10,
    TASK_11,
    TASK_12,
    TASK_13,
    TASK_MAX
} TaskState;
// 任务完成状态
enum 
{
  task_unfinished = 0,
  task_finished = 1,
}; 

extern Raspi_Date *raspi_date;

int32_t Coulor_feedback(enum Color color);
void task_1(void);
void task_2_real(void);
void task_2(void);
void task_3( void);
void task_4( void  );
void task_5( void );
void task_6(void);
void task_7(void);
void task_8(void);
void task_9(void);
void task_10(void);
void task_11( void) ;
void task_12( void );
void task_13(void);
void task_sum( void);

//**********************************全局变量声明*******************************************//










#endif
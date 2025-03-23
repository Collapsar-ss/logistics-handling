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
  float vision_current_position_x[3] ;
  float vision_current_position_y[3] ;
} Raspi_Date;
// 颜色序号（假如颜色的序号改变了，就需要在这里修改枚举变量）
enum Color
{
  RED = 1,
  GREEN = 2,
  BLUE = 3,  
}; 
// 任务序号

typedef struct {
    float delta_position_x;
    float delta_position_y;
    // 可扩展更多维度
} Delta_Position_XY;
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

 Delta_Position_XY Coulor_feedback(enum Color color);


//**********************************全局变量声明*******************************************//

void Send_and_Wait_for_Cmd(uint8_t task_id_send, uint8_t task_state_send, uint8_t task_id_wait, uint8_t task_state_wait);
/// @brief 1为从启停区    2为精确从精确调整到板子
/// @param stop_or_precise /////////////
//////这个仅仅包含跑图的逻辑，其实就是把位置移动的东西进行了封装
void Stop_or_Precise_to_Plate(uint8_t Rounds);

void Plate_to_Rough(uint8_t Rounds);

void Rough_to_Precise(uint8_t Rounds);




#endif
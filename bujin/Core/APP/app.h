#ifndef _APP_H
#define _APP_H
#include "bsp.h"
// #include "board.h"
// #include "delay.h"
// #include "Emm_V5.h"
// #include "fifo.h"
#include "stdio.h" //重定向，然后覆写，给到串口
#include "math.h"
#include "stdlib.h"
#include "stdint.h"
//写下对于信号帧的描述，反正就是按照
//要不我就直接把那些东西全部写完，就在结构体
//
//这些就
//其实主要是在APP中写东西，所以printf在这个里面也是用的最多的
//重定向






extern uint8_t txcmd_2[16];
extern uint8_t txcmd5[33];
extern float current_angle_speed ;
extern float current_w ;
extern volatile bool new_data_available;
extern uint8_t rxcmd5_dma[33];
extern uint8_t rxcmd5_app[33];//这里之前想着要在接收的时候搞一个缓冲区，
extern uint8_t data_ready ;
extern uint8_t rx_buffer[6];  // 数据缓冲区
extern float omega_1 ;
extern float omega ;
enum Color
{
  RED = 1,
  GREEN = 2,
  BLUE = 3,  
}; 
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
enum 
{
  task_unfinished = 0,
  task_finished = 1,
}; 

typedef struct {
  float kp;               // 比例系数
  float ki;               // 积分系数
  float kd;               // 微分系数
  float dt;               // 时间间隔
  float integral;         // 积分项
  float prev_error;       // 上一次的误差
  float max_output;       // 最大输出限制
} PIDController;

// 在文件头部添加补偿器结构体定义
typedef struct {
  float last_derivative;  // 上一次微分项
  float comp_hist;        // 相位补偿历史值
  float last_error;       // 用于计算误差变化率
  float last_output;      // 加速度限制使用
} AdvancedCompensator;

typedef struct {


  float current_car_Vx ;  // x方向速度(相对于车身自身坐标系)
  float current_car_Vy ;  // 
  float target_car_Vx ;
  float target_car_Vy ;
  
  float delta_car_position_x  ; //车每次相对自身x方向移动量
  float delta_car_position_y  ; 

  float target_car_position_x  ;  
  float target_car_position_y  ; 

  int16_t target_Vel1 ;
  int16_t target_Vel2 ;
  int16_t target_Vel3 ;
  int16_t target_Vel4 ;

  int16_t current_Vel1 ;
  int16_t current_Vel2 ;
  int16_t current_Vel3 ;
  int16_t current_Vel4 ;

  float current_map_Vx ;  //绝对速度，指令刚发出时候为绝对坐标系，也就是不同于车身
  float current_map_Vy ;  // 
  float target_map_Vx ;
  float target_map_Vy ;

  float  current_map_position_x ; //绝对位置，指令发出时刻为绝对坐标系的位置
  float  current_map_position_y ; 
  float  target_map_position_x ;
  float  target_map_position_y ;

  float target_angle_speed ;//目标角速度，逆时针为正，单位°/s



} Car_Status;







//之后需要什么类型的结构体，就直接在这里先声明，然后添加到app_init函数中进行“创造”
//最后在main函数中被调用时候，真正创造出来
//这里加上一个_f,有点像屎山的味道，总之就是为了区分函数和pid控制器
extern PIDController* myPIDController1;
extern PIDController* outer_PID_f;
extern PIDController* outer_PID_Y_f;
extern PIDController* outer_PID_Z_f;
extern PIDController* outer_PID_omega_f;
extern PIDController *inner_PID_X ;
extern PIDController *inner_PID_Y ;
extern Car_Status * car ;
extern uint32_t last_reveive_motor_time;
extern uint32_t last_receive_hwt_time;

float PID_calc(float error_position , PIDController * PID);
void PIDController_reset(PIDController* self);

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
  float ref_x;     // -500到500//后面要改pid参数，因为尺度不太一样
  float ref_y;     // -500到500
  int32_t ref_z;      // （本来传过来的应该是uint16_t 转换之后我自己留一个int32_t）（-26946，36108）
  uint8_t taskID;     // 还在哪个任务·
  uint8_t taskstate;  //
  uint8_t order1[3];//有道理欸，解析完成后，就直接放在packet2里面
  uint8_t order2[3];
  uint8_t Terminator; //(0xFF)
  float vision_current_position_x ;
  float vision_current_position_y ;
} Packet2;

extern Packet2 *packet2  ;


typedef enum {
    STOP = 0,
    ACCEL,
    RUN,
    DECEL
} TrapezoidalState;





void Move_TransfromX(int32_t X);
void Move_TransfromY(int32_t Y);
void Move_TransfromY_Slow(int32_t Y);
void Move_TransfromZ(int32_t Z);
void Move_TransformZ_Micro(Packet2* packet);//用于角度纠偏的函数
void Move_TransformX_Micro(Packet2* packet);//加入要把三个合并在一起的话，把输出合成就好。但是角度和位置应该pid要不同
void Move_TransformY_Micro(Packet2* packet);//
//void Move_TransformXYZ_Micro(Packet2* packet);//拼接在一起罢了
//一个角度的参数，要转到的全局的目标位置
uint8_t Move_TransformXYZ_Micro(Packet2* packet , uint32_t TIMEOUT ,float ref_omega);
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


void task_1(void);
//这个才是真正的task2，接受到一个位置，然后通过位置模式移动到目标位置
void task_2_real(Packet2 *packet_2 );
//这个是真正的微调函数，别的之后都调用他
void task_2(Packet2 *packet_2);
void task_3( Packet2 *packet_2);
//这里传入的是全局变量的指针，当然能够这么去修改，这样就可以自己手动修改全局变量id，然后自己启动
void task_4( Packet2 *packet_2  );
void task_5( Packet2 *packet_2 );
//后面的函数就可以是前面的重复部分了，
void task_6(Packet2 *packet_2);
void task_7(void);
void task_8(Packet2 *packet_2);
void task_9(Packet2 *packet_2);
void task_10( Packet2 * packet_2  );
void task_11( Packet2 *packet_2) ;
void task_12( Packet2 *packet_2 );
void task_13(Packet2 *packet_2);
void task_sum(   Packet2 *packet_2  );

//通过全局变量接收到的数据算角度
//void omega_calc(void );     最终的计算函数在回调函数里面了，不应该在接收的外面进行这种操作
void omega_zero();




uint8_t Move_To_Position(float target_x, float target_y, float target_omega ,float acceleration_deceleration, float max_speed, float dt , uint32_t TIMEOUT);
uint8_t Move_To_Position_Z(float target_omega , uint32_t TIMEOUT);
uint8_t Move_To_Position_Y(float target_position_y, uint32_t TIMEOUT);
uint8_t Move_To_Position_X(float target_position_x, uint32_t TIMEOUT);
uint8_t Move_To_Position_XYZ(float target_omega, float target_x, float target_y  ,uint32_t TIMEOUT);

void Move_To_Position_XZ(float target_position_x, float target_position_y, float target_omega, uint32_t TIMEOUT);
//然后参考别人的代码，实现速度模式控制位移，（角度纠偏）
//角度的旋转
//角度的精确调整（把精确调整都去掉//或者说直接让上位机发送默认的角度（不去修改他了））
//可以在精确调整的同时用新的omega进行调整

// 目前是只用实现pid控制器的初始化，之后要有别的初始化函数也写在这
void app_init(void);
//调试时候的东西
void SendMultiFloat2Vofa(float *values, uint8_t num);


void Emm_V5_GetFOURMotor_Status(uint32_t delay_ms) ;
void Reset_Car_Status(void);
void Publish_motor_speed(void);



#endif
/*
*
*/
typedef struct {
    float Kp, Ki, Kd;   
    float err;          // 本次误差
    float errLast;      // 上一次误差
    float iSum;         // 积分累加
    float outMax;       // 输出上限
} PID;

extern void PID_Init(PID*, float, float, float, float);

extern int PID_Calc(PID*, float, float);

extern float number1 = 0, tar1 = 4000;

extern float number2 = 0, tar2 = -4000;

extern float number3 = 0, tar3 = 8000;
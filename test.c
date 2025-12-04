#include "stdio.h"
#include "string.h"
#include "windows.h"
#include "test.h"


/*
* 函数名：PID_Init
* 变量1：
*/
void PID_Init(PID *p,
              float Kp, float Ki, float Kd,
              float outMax) {
    p->Kp = Kp;
    p->Ki = Ki;
    p->Kd = Kd;
    p->err = p->errLast = p->iSum = 0;
    p->outMax = outMax;
}
/*
* 函数名：PID_Calc
* 功能：实现PID中的三个计算，限幅输出
*/
int PID_Calc(PID *p, float target, float now) {
    float err = target - now;          // 误差
    p->iSum += err;                    // 对误差求和
    float d = err - p->errLast;        // 两次err的差用于微分
    float out = p->Kp * err + p->Ki * p->iSum + p->Kd * d;    // pid多项式          
    p->errLast = err;

    // 限幅
    if (out >  p->outMax) out =  p->outMax;
    if (out < -p->outMax) out = -p->outMax;
    return (int)out;
}




#include "stdio.h"
#include "windows.h"
#include "test.h"

int main() {
    PID pid;
    float Kp = 1.8f;
    float Ki = 0.03f;
    float Kd = 2.0f;
    float outMax = 20000;     //最大转速

    PID_Init(&pid, Kp, Ki, Kd, outMax);

    int   tick   = 0;         // 计时器
    int   grabbed= 20;        // 被拽住的时间

    while (1) {
        float spd = PID_Calc(&pid, tar1, number1); // 当前速度是PID_Calc计算返回的值
        number1 += spd * 0.01f;                    // 通过转速得到高度

        while(number1 != tar1)
        {
            number1 += 0.1 * PID_General_Cal(&pid, tar1, number1);
            printf("现在的值为： %d", number1);
            number1 -= 10;
            Sleep(300);
        }

        printf("{ \"t\":%d, \"h\":%.2f, \"spd\":%d, \"grabbed\":%d }\n",tick, high, spd, grabbed>0);
        fflush(stdout);

        if (high >= 10000) {
            printf("撞顶了\n");
            break;
        }
      
        if (tick > 150) {
            printf("电量耗尽了\n");
            break;
        }
       
        if (spd >= 20000) {
            printf("转速过快了\n");
            break;
        }
      

        ++tick;
        Sleep(300);          
    }
    return 0;
}
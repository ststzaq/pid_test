#include <stdio.h>
#include <windows.h>
#include <stdlib.h>

typedef struct 
{
    float Kp;
    float Ki;
    float Kd;
    float integral;
    float prev_err;
    float limit_threshold;
    float   integral_limit1;
    float   out_limit2;
    float   out_float

} PID;

void PID_Init(PID *p, float kp, float ki, float kd, float limit1, float limit2, float threshold)
{
    p->Kp = kp;
    p->Ki = ki;
    p->Kd = kd;
    p->integral = 0;
    p->prev_err = 0;
    p->integral_limit1 = limit1;
    p->out_limit2 = limit2;
    p->limit_threshold = threshold;

}

float PID_General_Cal(PID *p, float target, float now)
{
    float err = target - now;

    if (err > p->limit_threshold)
        p->integral = 0;
    else
        p->integral += err;

    float derivative = err - p->prev_err;
    p->prev_err = err;

    float out = p->Kp*err + p->Ki*p->integral + p->Kd*derivative;

    return out;
}

float limit_float(float value, float limit)
{
    if (value >  limit) value =  limit;
    if (value < -limit) value = -limit;
    return value;
}

int main(void)
{   

    int number1 = 0, number2 = 0, number3 = 0;
    int tar1 = 8000, tar2 = 4000, tar3 = -4000;

    for (int i = 0; abs(tar1 - number1) > 20 || i < 150; ++i)
     {
        PID pid;
        PID *p;
        
            printf("i=%d tar1=%d ", i, tar1);
            
            PID_Init(&pid, 10.5f, 0.039f, 5.0f, 9000, 4000, 1000);
            
            float output = PID_General_Cal(&pid, tar1, number1);   

            output = limit_data(&pid, output);

            p->integral = limit_float(p->integral, 9000);

            if(i<50) number1 = 0;
  
            if(output > 20000)
            {
                printf("@DATA@%ld %d\n", GetTickCount(), number1);
                printf("你的无人机因电机转速过快导致无人机坠毁！！！\n");
                break;
            }
            number1 += (float)(0.1f * output);   
            
            printf("现在的值为：%d\n", number1);  
            printf("@DATA@%ld %d\n", GetTickCount(), number1);  // 给 Python
            fflush(stdout);

            if(number1 > 10000)
            {
                printf("你的无人机撞到了房顶！！！\n");
                break;
            }
            if(i > 100)
            {
                printf("你的无人机因电量用光，坠毁！！！\n");
                break;
            }
            number1 -= 10;     // 重力
            Sleep(50);
          
        
     }
     fflush(stdout);
     system("cls");

     for (int i = 0; abs(tar2 - number2) > 20 || i < 150; ++i)
     {
        PID pid;
        PID *p;
        PID_Init(&pid, 9.5f, 0.035f, 5.0f, 9000, 4000, 200);
        pid.integral = 0;
        printf("i=%d tar2=%d ", i, tar2);
        float output = PID_General_Cal(&pid, tar2, number2);   
        output = limit_data(&pid, output);
        p->integral = limit_float(p->integral, 9000);
            if(output > 20000)
            {
                printf("@DATA@%ld %d\n", GetTickCount(), number2);
                printf("你的无人机因电机转速过快导致无人机坠毁！！！\n");
                break;
            }
            number2 += (float)(0.1f * output);   
            
            printf("现在的值为：%d\n", number2);  
            printf("@DATA@%ld %d\n", GetTickCount(), number2);  // 给 Python
            fflush(stdout);

            if(number2 > 10000)
            {
                printf("你的无人机撞到了房顶！！！\n");
                break;
            }
            if(i > 100)
            {
                printf("你的无人机因电量用光，坠毁！！！\n");
                break;
            }
           
            number2 -= 10;     // 重力
            Sleep(50);
        }
        fflush(stdout);
        system("cls");

    for (int i = 0; abs(tar3 - number3) > 20 || i < 150; ++i)
     {
        PID pid;
        PID *p;
        PID_Init(&pid, 9.5f, 0.035f, 5.0f, 9000, 4000, 200);
        pid.integral = 0;
        float output = PID_General_Cal(&pid, tar3, number3);   
        output = limit_data(&pid, output);
        p->integral = limit_float(p->integral, 9000);
        printf("i=%d tar3=%d ", i, tar3);
            
            if(output > 20000)
            {
                printf("@DATA@%ld %d\n", GetTickCount(), number3);
                printf("你的无人机因电机转速过快导致无人机坠毁！！！\n");
                break;
            }
            number3 += (float)(0.1f * output);   
            
            printf("现在的值为：%d\n", number3);  
            printf("@DATA@%ld %d\n", GetTickCount(), number3);  // 给 Python
            fflush(stdout);

            if(number3 > 10000)
            {
                printf("你的无人机撞到了房顶！！！\n");
                break;
            }
            if(i > 100)
            {
                printf("你的无人机因电量用光，坠毁！！！\n");
                break;
            }
            number3 -= 10;     // 重力
            Sleep(50);
     }
     fflush(stdout);
     system("cls");
    
    return 0;
}
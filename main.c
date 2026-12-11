#include <REGX52.H>
#include "LCD1602.h"
#include "Motor.h"
#include "Timer0.h"
#include "Key.h"
#define DisplayOffset 4
#define DisplayOffset2 2
unsigned char Speed[4]={0,50,75,100}, Gear=2;
unsigned char Sec=0,Min=0,Hour=0;
unsigned char StopHour=0;
bit CounterStart=0;
bit MotorStartStop=0;
void Motor_StartStop(bit StartStop)
{
    if (StartStop==0)
    {
        MotorStartStop=0;
        Motor_SetSpeed(0);
        TR0=0;
    }
    else
    {
        MotorStartStop=1;
        Motor_SetSpeed(Speed[Gear]);
        TL0 = 0x18;		//设置定时初值
	    TH0 = 0xFC;		//设置定时初值
        TR0=1;
    }
}
void CounterClear()
{
    Sec=0;Min=0;Hour=0;
}
void GearDisp(unsigned char Gear)
{
    switch (Gear)
    {
    case 1:P2_0=0; P2_1=1; P2_2=1;break;
    case 2:P2_0=0; P2_1=0; P2_2=1;break;
    case 3:P2_0=0; P2_1=0; P2_2=0;break;
    default:P2_0=1; P2_1=1; P2_2=1;break;
    }
}

void main()
{
    unsigned char KeyNum=0;
    Motor_Init();
    Timer0_Init();
    Motor_SetSpeed(0);
    LCD_Init();

    while (1)
    {
        GearDisp(Gear);
        LCD_ShowString(1,3+DisplayOffset,":");
        LCD_ShowString(1,6+DisplayOffset,":");
        LCD_ShowString(2,1+DisplayOffset2,"Stop hour:");
        LCD_ShowNum(1,7+DisplayOffset,Sec,2);
        LCD_ShowNum(1,4+DisplayOffset,Min,2);
        LCD_ShowNum(1,1+DisplayOffset,Hour,2);
        //LCD_ShowNum(2,1+DisplayOffset2,KeyNum,2);
        LCD_ShowNum(2,11+DisplayOffset2,StopHour,2);
        KeyNum=Key();
        if(KeyNum==1)
        {
            if(MotorStartStop==0)
            {
                CounterClear();
                Motor_StartStop(1);
                Motor_SetSpeed(Speed[Gear]);
                CounterStart=1;
            }
            else
            {
                Motor_StartStop(0);
                CounterStart=0;
            }
        }
        else if(KeyNum==2)
        {
            if(Gear!=0)
            {
                Gear++;
                if(Gear>3)
                {
                    Gear=1;
                }
                if(MotorStartStop==1)
                {
                    Motor_SetSpeed(Speed[Gear]);
                }
            }
            
        }
        else if(KeyNum==3)
        {
            if(KeyLongDn=0)
            {
                if(StopHour>15||StopHour<0)
                {
                    StopHour=0;
                }
                else
                {
                    StopHour++;
                }
            }
            else
            {
                
            }
            
        }
    }
}
void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count;
	TL0 = 0x18;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	T0Count++;
	if(T0Count>=1000)	//定时器分频，1s
	{
		T0Count=0;
        if(CounterStart==1)
        {
            Hour++;			//1秒到，Sec自增
            if(Hour>99)
            {
                Hour=0;
            }
            /*if(Sec>=60)
            {
                Sec=0;		//60秒到，Sec清0，Min自增
                Min++;
                if(Min>=60)
                {
                    Min=0;	//60分钟到，Min清0，Hour自增
                    Hour++;
                    if(Hour>=24)
                    {
                        Hour=0;	//24小时到，Hour清0
                    }
                }
            }  */

            if(Hour>=StopHour)
            {
                if(StopHour==0)
                {
                    ;
                }
                else
                {
                    Motor_StartStop(0);
                    CounterStart=0; 
                }
                
            }
        }
        
		
	}
}

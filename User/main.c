#include "stm32f10x.h"
#include "SERVO.h"
#include "Key.h"
#include "Delay.h"
#include "OLED.h"

uint8_t KeyNum = 0;
float Angle = 0;

int main(void)
{
    // 初始化
	OLED_Init();
    Servo_Init();        // PWM初始化（舵机）
    Key_Init();        // 按键初始化
	
	OLED_ShowString(1,1,"Angle:");
	Servo_SetAngle(90);
	
    while (1)
    {
        // 检测按键按下
		KeyNum = Key_GetNum();
        if (Key_GetNum() == 1)
        {
            Angle +=30;
			if(Angle > 180)
			{
				Angle = 0;
			}
        }
		OLED_ShowNum(1,7,Angle,3);
    }
}
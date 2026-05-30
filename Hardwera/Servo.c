#include "stm32f10x.h"   // Device header
#include "PWM.h"
/**
 * @brief  舵机初始化（对外接口）
 */
void Servo_Init(void)
{
    PWM_Init();
}

/**
 * @brief  设置舵机角度（核心函数）
 * @param  Angle 0~180°
 */
void Servo_SetAngle(float Angle)
{
    PWM_SetCompare2(Angle / 180*2000+500);
}
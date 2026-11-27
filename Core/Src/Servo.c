/******************************************************************************
 * Servo.c - SG90 舵机驱动（标准版，500~2500us / 2° 余量）
 * 放到 Core/Src，覆盖原有 Servo.c
 *
 * 定时器配置：TIM2_CH1, PSC=71, ARR=19999
 *   → 72 MHz / 72 = 1 MHz，1 tick = 1 us，周期 20000 us = 20 ms (50Hz)
 *   → 500 us = 0°，2500 us = 180°，线性映射
 *   → 两端各留 2° 余量：实际输出 522us ~ 2478us
 *
 * 说明：这是标准 180° 定角舵机的通用参数，能命令舵机走到满量程 180°。
 *       若末端角度舵机一直追不到并堵转发热，说明该舵机通电实际行程
 *       小于标称（电位器反馈范围不足），属于硬件限制，不是代码问题。
 ******************************************************************************/
#include "Servo.h"
#include "tim.h"          /* extern TIM_HandleTypeDef htim2; */

#define SERVO_CHANNEL      TIM_CHANNEL_1
#define SERVO_MIN_US       500.0f
#define SERVO_MAX_US       2500.0f
#define SERVO_MARGIN_DEG   2.0f

uint16_t AngleToCCR(float angle)
{
    if (angle < SERVO_MARGIN_DEG)
        angle = SERVO_MARGIN_DEG;
    else if (angle > 180.0f - SERVO_MARGIN_DEG)
        angle = 180.0f - SERVO_MARGIN_DEG;

    return (uint16_t)(SERVO_MIN_US +
                      (SERVO_MAX_US - SERVO_MIN_US) * angle / 180.0f);
}

void Servo_Start(void)
{
    HAL_TIM_PWM_Start(&htim2, SERVO_CHANNEL);
    __HAL_TIM_SET_COMPARE(&htim2, SERVO_CHANNEL, AngleToCCR(0.0f));
}

void Servo_SetAngle(float angle)
{
    __HAL_TIM_SET_COMPARE(&htim2, SERVO_CHANNEL, AngleToCCR(angle));
}

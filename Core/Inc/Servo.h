/******************************************************************************
 * Servo.h - SG90 舵机驱动（TIM2_CH1, PSC=71 / ARR=19999 → 1 tick = 1 us）
 * 放到 Core/Inc，覆盖原有 Servo.h
 ******************************************************************************/
#ifndef __SERVO_H
#define __SERVO_H

#include <stdint.h>
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

void     Servo_Start(void);          /* 启动 PWM 并回到 0° */
uint16_t AngleToCCR(float angle);    /* 角度 → CCR 值（单位 us），含 2° 余量限幅 */
void     Servo_SetAngle(float angle);/* 设置角度 0~180° */

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_H */

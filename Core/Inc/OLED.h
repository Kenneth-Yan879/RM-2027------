/******************************************************************************
 * OLED.h - SSD1306 128x64 I2C 驱动（HAL 硬件 I2C1: SCL=PB6, SDA=PB7）
 *
 * 与本工作区的 OLED_Font.h / OLED_Font.c 配套使用。
 * 放到 Core/Inc，覆盖原有 OLED.h
 ******************************************************************************/
#ifndef __OLED_H
#define __OLED_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void OLED_Init(void);
void OLED_Clear(void);
void OLED_Fill(uint8_t dat);

/* 与培训文档一致：line = 行(1~4)，column = 字符列(1~16)，字号 16 */
void OLED_ShowString(uint8_t line, uint8_t column, const char *chr);
void OLED_ShowNum(uint8_t line, uint8_t column, uint32_t num, uint8_t len);
void OLED_ShowChar(uint8_t line, uint8_t column, char ch);

#ifdef __cplusplus
}
#endif

#endif /* __OLED_H */

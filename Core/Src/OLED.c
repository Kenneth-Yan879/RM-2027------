/******************************************************************************
 * OLED.c - SSD1306 128x64 I2C 驱动（HAL_I2C1）
 *
 * 引脚：SCL = PB6，SDA = PB7（与 CubeMX 的 I2C1 配置一致）
 * 从机地址：0x3C（写地址 0x78）。若你的模块 SA0 接高，改为 0x7A。
 * 放到 Core/Src，覆盖原有 OLED.c
 ******************************************************************************/
#include "OLED.h"
#include "OLED_Font.h"
#include "main.h"         /* HAL_Delay 等 HAL 声明 */
#include "i2c.h"          /* extern I2C_HandleTypeDef hi2c1; */

#define OLED_I2C_ADDR      0x78U     /* 0x3C << 1；若扫到 0x3D 则改为 0x7A */
#define OLED_I2C_TIMEOUT   100U
#define OLED_CMD           0x00U     /* 控制字节：后面是命令 */
#define OLED_DATA          0x40U     /* 控制字节：后面是显示数据 */

static void OLED_WriteCmd(uint8_t cmd)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, OLED_CMD,
                      I2C_MEMADD_SIZE_8BIT, &cmd, 1, OLED_I2C_TIMEOUT);
}

static void OLED_WriteCmdArray(const uint8_t *cmds, uint8_t len)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, OLED_CMD,
                      I2C_MEMADD_SIZE_8BIT, (uint8_t *)cmds, len, OLED_I2C_TIMEOUT);
}

static void OLED_WriteData(uint8_t dat)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, OLED_DATA,
                      I2C_MEMADD_SIZE_8BIT, &dat, 1, OLED_I2C_TIMEOUT);
}

static void OLED_SetPos(uint8_t x, uint8_t page)
{
    OLED_WriteCmd(0xB0U | (page & 0x0FU));                 /* 设置页地址 */
    OLED_WriteCmd(0x00U | (x & 0x0FU));                    /* 列低 4 位 */
    OLED_WriteCmd(0x10U | ((x >> 4) & 0x0FU));             /* 列高 4 位 */
}

void OLED_Init(void)
{
    static const uint8_t init_cmds[] = {
        0xAE,             /* 关闭显示 */
        0x00, 0x10,       /* 起始列地址 0 */
        0x40,             /* 起始行 0 */
        0x81, 0xCF,       /* 对比度，可改 0x7F~0xFF */
        0xA1,             /* 段重映射，列 127 对应 SEG0 */
        0xA6,             /* 正常显示（0xA7 为反显） */
        0xA8, 0x3F,       /* 复用 64 行 */
        0xC8,             /* COM 扫描方向反转 */
        0xD3, 0x00,       /* 显示偏移 0 */
        0xD5, 0x80,       /* 时钟分频 / 振荡频率 */
        0xD9, 0xF1,       /* 预充电周期 */
        0xDA, 0x12,       /* COM 引脚硬件配置 */
        0xDB, 0x40,       /* VCOMH 等级 */
        0x8D, 0x14,       /* 开启电荷泵（关键！） */
        0xA4,             /* 按 RAM 内容显示 */
        0xAF              /* 开启显示 */
    };

    HAL_Delay(100);                       /* 等待 OLED 上电稳定 */
    OLED_WriteCmdArray(init_cmds, sizeof(init_cmds));
    OLED_Clear();
}

void OLED_Clear(void)
{
    OLED_Fill(0x00);
}

void OLED_Fill(uint8_t dat)
{
    uint8_t page, x;
    uint8_t buf[128];

    for (x = 0; x < 128; x++)
        buf[x] = dat;

    for (page = 0; page < 8; page++)
    {
        OLED_SetPos(0, page);
        HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, OLED_DATA,
                          I2C_MEMADD_SIZE_8BIT, buf, 128, OLED_I2C_TIMEOUT);
    }
}

/* line = 行(1~4，对应页 0/2/4/6)，column = 字符列(1~16)，每字符占 8 像素 */
void OLED_ShowChar(uint8_t line, uint8_t column, char ch)
{
    uint8_t i;
    uint8_t page = (uint8_t)((line - 1U) * 2U);
    uint8_t x = (uint8_t)((column - 1U) * 8U);
    uint16_t idx = (uint8_t)ch - 32U;

    if (line == 0U || column == 0U)
        return;
    if (idx >= 95U)
        idx = 0U;

    /* F8X16：前 8 字节为上半页 8 列，后 8 字节为下半页 8 列 */
    OLED_SetPos(x, page);
    for (i = 0; i < 8U; i++)
        OLED_WriteData(F8X16[idx * 16U + i]);
    OLED_SetPos(x, page + 1U);
    for (i = 0; i < 8U; i++)
        OLED_WriteData(F8X16[idx * 16U + 8U + i]);
}

void OLED_ShowString(uint8_t line, uint8_t column, const char *chr)
{
    while (*chr != '\0')
    {
        OLED_ShowChar(line, column, *chr);
        column++;
        chr++;
        if (column > 16U)
            break;
    }
}

/* 固定位宽显示数字，不足位前面补 0，例如 90/3 → "090" */
void OLED_ShowNum(uint8_t line, uint8_t column, uint32_t num, uint8_t len)
{
    uint8_t digits[10];
    uint8_t n = 0U;
    uint8_t i;

    if (num == 0U)
        digits[n++] = 0U;
    while (num != 0U && n < 10U)
    {
        digits[n++] = (uint8_t)(num % 10U);
        num /= 10U;
    }
    if (n > len)
        n = len;

    for (i = 0U; i < (uint8_t)(len - n); i++)
        OLED_ShowChar(line, column + i, '0');
    for (i = 0U; i < n; i++)
        OLED_ShowChar(line, column + (uint8_t)(len - n) + i,
                      (char)('0' + digits[n - 1U - i]));
}

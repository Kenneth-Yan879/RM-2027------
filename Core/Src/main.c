/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : 南海鲨第四次培训综合作业：SG90 定角序列 + OLED + 串口
  *                    OLED 沿用当前工程的 PB6(SCL)/PB7(SDA) 硬件 I2C1
  ******************************************************************************
  */
/* USER CODE END Header */
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "Servo.h"
#include "OLED.h"
/* USER CODE END Includes */

void SystemClock_Config(void);

/* USER CODE BEGIN PFP */
/* GCC + newlib-nano 的 printf 重定向（培训文档 Step 7 指定用 _write） */
int _write(int fd, char *ptr, int len)
{
    (void)fd;
    HAL_UART_Transmit(&huart1, (uint8_t *)ptr, (uint16_t)len, 100);
    return len;
}
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
/* 三行信息同步刷新到 OLED 与串口，格式与文档 9.4 Step 6/7 一致 */
static void OLED_ShowAll(float target)
{
    uint16_t ccr = AngleToCCR(target);

    OLED_ShowString(1, 1, "Target:");
    OLED_ShowNum(1, 9, (uint32_t)target, 3);
    OLED_ShowString(1, 12, "deg");

    OLED_ShowString(2, 1, "CCR   :");
    OLED_ShowNum(2, 9, ccr, 4);

    OLED_ShowString(3, 1, "Pulse :");
    OLED_ShowNum(3, 9, ccr / 1000U, 1);
    OLED_ShowString(3, 10, ".");
    OLED_ShowNum(3, 11, ccr % 1000U, 3);
    OLED_ShowString(3, 14, "ms");

    printf("Target=%3d  CCR=%4d  Pulse=%d.%03dms\r\n",
           (int)target, ccr, ccr / 1000, ccr % 1000);
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_TIM2_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  OLED_Init();                 /* OLED 三行显示，沿用 PB6/PB7 硬件 I2C1 */
  Servo_Start();               /* HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1) 并回 0° */

  printf("Servo sweep start\r\n");

  const float seq[5] = {0.0f, 45.0f, 90.0f, 135.0f, 180.0f};

  for (int i = 0; i < 5; i++)
  {
      Servo_SetAngle(seq[i]);  /* 写 CCR，含 2° 余量限幅 */
      OLED_ShowAll(seq[i]);    /* OLED 与串口同步刷新 */
      HAL_Delay(1000);         /* 每个角度停 1 秒 */
  }

  printf("Sweep done\r\n");
  OLED_ShowString(4, 1, "Sweep done");
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */
    /* USER CODE END 3 */
  }
}

/* USER CODE BEGIN 4 */
/* USER CODE END 4 */

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
}
#endif /* USE_FULL_ASSERT */

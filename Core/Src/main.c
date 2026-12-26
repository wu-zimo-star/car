/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
# include "motor.h"
# include "encoder.h"
#include<stdio.h>
#include"oled.h"
#include "bmi088.h"
#include "attitude.h"
#include "control.h"
#include "safe.h"
#include"bluetooth.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int _write(int file, char *ptr, int len) {
  (void)file;
  HAL_UART_Transmit(&huart1, (uint8_t *)ptr, (uint16_t)len,100);
  return len;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C2_Init();
  MX_SPI2_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  encoder_init();
  uint32_t last=HAL_GetTick();
  bmi088_acc_init();
  bmi088_gyro_init();
  attitude_init();
  //printf("ACC ID  = 0x%02X\r\n", bmi088_acc_id());这两个是判断id是否正确
  //printf("GYRO ID = 0x%02X\r\n", bmi088_gyro_id());
  OLED_Init();
  safety_init();
  bluetooth_init();
 uint32_t last_oled=HAL_GetTick();//下面注释掉的是motor测试电机驱动
  uint32_t last_imu =HAL_GetTick();//测acc，XYZ的定时
  float balance_out=0.0f;
  motor_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    uint32_t now=HAL_GetTick();
    uint32_t diff=now-last;
    if (diff>=10) {
      last=now;
      encoder_update((float)diff/1000.0f);
      attitude_update((float)diff/1000.0f);
      balance_out=balance_control((float)diff/1000.0f);
      safety_update();
      printf("L=%.3f,R=%.3f\r\n",encoder_left_speed(),encoder_right_speed());
      if (safety_ok()) {
        int turn  = (int)control_get_turn();
        int left  = (int)balance_out + turn;
        int right = (int)balance_out - turn;

        if (left > 100)   left = 100;
        if (left < -100)  left = -100;
        if (right > 100)  right = 100;
        if (right < -100) right = -100;

        motor_set(left, right);
      } else {
        motor_stop();
      }
      bluetooth_update();
    }
      //上面是串口调试+定时计算，下面是oled显示
    if (now - last_oled > 100) {
      last_oled = now;

      char line1[24];
      char line2[24];
      char line3[24];
      char line4[24];
      char line5[24];

      snprintf(line1, sizeof(line1), "A=%.2f %.2f %.2f",
               bmi088_acc_axis(0x12) / 10920.0f,
               bmi088_acc_axis(0x14) / 10920.0f,
               bmi088_acc_axis(0x16) / 10920.0f);

      snprintf(line2, sizeof(line2), "G=%.1f %.1f %.1f",
               bmi088_gyro_axis(0x02) / 16.384f,
               bmi088_gyro_axis(0x04) / 16.384f,
               bmi088_gyro_axis(0x06) / 16.384f);

      snprintf(line3, sizeof(line3), "ANG=%.1f GR=%.1f",
               attitude_last_angle(), attitude_gyro_angle());

      snprintf(line4, sizeof(line4), "out=%.1f %s",
               balance_out, safety_ok() ? "SAFE" : "STOP");

      snprintf(line5,sizeof(line5), "ASP=%.1f,TGA=%.1f",(encoder_left_speed()+encoder_right_speed())*0.5f,control_target_angle());

      OLED_NewFrame();
      OLED_PrintASCIIString(0,  0, line1, &afont12x6, OLED_COLOR_NORMAL);//xyz瞬时加速度
      OLED_PrintASCIIString(0, 12, line2, &afont12x6, OLED_COLOR_NORMAL);//xyz瞬时角速度
      OLED_PrintASCIIString(0, 24, line3, &afont12x6, OLED_COLOR_NORMAL);//互补滤波的俯仰视角度和去掉零编的y轴角速度
      OLED_PrintASCIIString(0, 36, line4, &afont12x6, OLED_COLOR_NORMAL);//pd解算之后直立环的占空比+上电状态
      OLED_PrintASCIIString(0, 48, line5, &afont12x6, OLED_COLOR_NORMAL);//实际速度和目标角度
      OLED_ShowFrame();
    }
    if (now - last_imu >= 100) {
      last_imu = now;
      printf("acc=%d,%d,%d\r\n",
             bmi088_acc_axis(0x12),   /* X */
             bmi088_acc_axis(0x14),   /* Y */
             bmi088_acc_axis(0x16));  /* Z */
    }

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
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

  /** Initializes the CPU, AHB and APB buses clocks
  */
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

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

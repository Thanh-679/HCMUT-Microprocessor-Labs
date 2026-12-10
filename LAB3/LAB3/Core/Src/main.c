/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "input_reading.h"
#include "input_processing.h"
#include "time_setting.h"
#include "app_fsm.h"
#include "display.h"
#include "timing_config.h"
#include "led_display.h"
#include "traffic_normal.h"
#include "timer.h"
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
TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

static uint8_t button1_event = 0U;
static uint8_t increase_event = 0U;
static uint8_t confirm_event = 0U;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_TIM2_Init();


  /* USER CODE BEGIN 2 */

  // Khoi tao nut nhan va FSM
  button_init();
  app_fsm_init();
  input_processing_init();

  // Khoi tao 3 Software Timer
  timer_init();

  // Khoi tao hien thi
  Display_SetValues(MODE_1, 0U, 0U);
  Traffic_SetBlink(MODE_1, 0U);

  // Khoi dong che do giao thong binh thuong
  traffic_normal_start();

  // Bien quet LED 7 doan
  uint8_t index7SEG = 0U;

  // Timer 2 dung de quet LED 7 doan
  setTimer2(SEVEN_SEG_SCAN_MS);

  // Reset bo dem TIM2 phan cung
  __HAL_TIM_SET_COUNTER(&htim2, 0U);
  __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

  // Bat TIM2 ngat moi 10 ms
  if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
  {
      Error_Handler();
  }

  /* USER CODE END 2 */



  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
//  ModeState mode = get_current_mode();
//  	  if (mode == MODE_1) {
//  		Display_SetValues(MODE_1, 5, 3);
//  	  }

  while (1)
  {
      /* USER CODE END WHILE */

      /* USER CODE BEGIN 3 */

      // 1. Xu ly trang thai nut, tao su kien nhan
      fsm_for_input_processing();

      // Moi nut chi lay su kien mot lan trong moi vong lap
      button1_event = button_take_press(0);
      increase_event = button_take_press(1);
      confirm_event = button_take_press(2);

      // 2. Nut 1 chuyen mode
      ModeState previous_mode = get_current_mode();

      app_fsm_run(button1_event);

      ModeState mode = get_current_mode();

      // 3. Chi thuc hien khi vua chuyen mode
      if (mode != previous_mode)
      {
          if (mode == MODE_1)
          {
              traffic_normal_start();
          }
          else
          {
              time_setting_enter_mode(mode);

              Traffic_Blink_Reset(mode);
          }

          increase_event = 0U;
          confirm_event = 0U;
      }

      // 4. Xu ly chuc nang va cap nhat du lieu hien thi
      if (mode == MODE_1)
      {
          // Den giao thong chay binh thuong
          traffic_normal_run();

          Display_SetValues(
              MODE_1,
              traffic_normal_get_time_a(),
              traffic_normal_get_time_b());
      }
      else
      {
          // Mode 2: do; Mode 3: vang; Mode 4: xanh
          time_setting_run(
              mode,
              increase_event,
              confirm_event);

          // Hai digit A hien gia tri, hai digit B hien mode
          Display_SetValues(
              mode,
              time_setting_get_edit_value(),
              0U);
      }


      // 5. Nhap nhay den khi o Mode 2, 3, 4
      if (mode != MODE_1)
      {
          Traffic_Blink_2Hz(mode);
      }

      // 6. Quet 4 LED 7 doan bang Software Timer 2
      if (timer2_flag == 1U)
      {
          // Nap lai thoi gian cho lan quet tiep theo
          setTimer2(SEVEN_SEG_SCAN_MS);

          // Hien thi digit hien tai
          update7SEG(index7SEG);

          // Chuyen sang digit tiep theo
          index7SEG = (index7SEG + 1U) % 4U;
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 7999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LA0_Pin|LA1_Pin|LA2_Pin|LA3_Pin
                          |LA4_Pin|LA5_Pin|LA6_Pin|ENA_Pin
                          |LG1_Pin|LG2_Pin|LG3_Pin|ENC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LB0_Pin|LB1_Pin|LB2_Pin|LG6_Pin
                          |END_Pin|LB3_Pin|LB4_Pin|LB5_Pin
                          |LB6_Pin|ENB_Pin|LG4_Pin|LG5_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : LA0_Pin LA1_Pin LA2_Pin LA3_Pin
                           LA4_Pin LA5_Pin LA6_Pin ENA_Pin
                           LG1_Pin LG2_Pin LG3_Pin ENC_Pin */
  GPIO_InitStruct.Pin = LA0_Pin|LA1_Pin|LA2_Pin|LA3_Pin
                          |LA4_Pin|LA5_Pin|LA6_Pin|ENA_Pin
                          |LG1_Pin|LG2_Pin|LG3_Pin|ENC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LB0_Pin LB1_Pin LB2_Pin LG6_Pin
                           END_Pin LB3_Pin LB4_Pin LB5_Pin
                           LB6_Pin ENB_Pin LG4_Pin LG5_Pin */
  GPIO_InitStruct.Pin = LB0_Pin|LB1_Pin|LB2_Pin|LG6_Pin
                          |END_Pin|LB3_Pin|LB4_Pin|LB5_Pin
                          |LB6_Pin|ENB_Pin|LG4_Pin|LG5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : B2_Pin B3_Pin */
  GPIO_InitStruct.Pin = B2_Pin|B3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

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

#ifdef  USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

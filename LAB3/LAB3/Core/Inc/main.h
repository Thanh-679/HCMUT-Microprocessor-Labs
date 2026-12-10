/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LA0_Pin GPIO_PIN_0
#define LA0_GPIO_Port GPIOA
#define LA1_Pin GPIO_PIN_1
#define LA1_GPIO_Port GPIOA
#define LA2_Pin GPIO_PIN_2
#define LA2_GPIO_Port GPIOA
#define LA3_Pin GPIO_PIN_3
#define LA3_GPIO_Port GPIOA
#define LA4_Pin GPIO_PIN_4
#define LA4_GPIO_Port GPIOA
#define LA5_Pin GPIO_PIN_5
#define LA5_GPIO_Port GPIOA
#define LA6_Pin GPIO_PIN_6
#define LA6_GPIO_Port GPIOA
#define ENA_Pin GPIO_PIN_7
#define ENA_GPIO_Port GPIOA
#define LB0_Pin GPIO_PIN_0
#define LB0_GPIO_Port GPIOB
#define LB1_Pin GPIO_PIN_1
#define LB1_GPIO_Port GPIOB
#define LB2_Pin GPIO_PIN_2
#define LB2_GPIO_Port GPIOB
#define LG6_Pin GPIO_PIN_10
#define LG6_GPIO_Port GPIOB
#define END_Pin GPIO_PIN_11
#define END_GPIO_Port GPIOB
#define B1_Pin GPIO_PIN_12
#define B1_GPIO_Port GPIOB
#define B2_Pin GPIO_PIN_13
#define B2_GPIO_Port GPIOB
#define B3_Pin GPIO_PIN_14
#define B3_GPIO_Port GPIOB
#define LG1_Pin GPIO_PIN_8
#define LG1_GPIO_Port GPIOA
#define LG2_Pin GPIO_PIN_9
#define LG2_GPIO_Port GPIOA
#define LG3_Pin GPIO_PIN_10
#define LG3_GPIO_Port GPIOA
#define ENC_Pin GPIO_PIN_11
#define ENC_GPIO_Port GPIOA
#define LB3_Pin GPIO_PIN_3
#define LB3_GPIO_Port GPIOB
#define LB4_Pin GPIO_PIN_4
#define LB4_GPIO_Port GPIOB
#define LB5_Pin GPIO_PIN_5
#define LB5_GPIO_Port GPIOB
#define LB6_Pin GPIO_PIN_6
#define LB6_GPIO_Port GPIOB
#define ENB_Pin GPIO_PIN_7
#define ENB_GPIO_Port GPIOB
#define LG4_Pin GPIO_PIN_8
#define LG4_GPIO_Port GPIOB
#define LG5_Pin GPIO_PIN_9
#define LG5_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

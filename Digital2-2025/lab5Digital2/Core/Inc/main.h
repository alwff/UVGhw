/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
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
#include "stm32f4xx_hal.h"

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
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define B1_EXTI_IRQn EXTI15_10_IRQn
#define BUT0_Pin GPIO_PIN_0
#define BUT0_GPIO_Port GPIOC
#define BUT0_EXTI_IRQn EXTI0_IRQn
#define BUT1_Pin GPIO_PIN_1
#define BUT1_GPIO_Port GPIOC
#define BUT1_EXTI_IRQn EXTI1_IRQn
#define P11_Pin GPIO_PIN_1
#define P11_GPIO_Port GPIOA
#define BUT2_Pin GPIO_PIN_4
#define BUT2_GPIO_Port GPIOA
#define BUT2_EXTI_IRQn EXTI4_IRQn
#define Fs_Pin GPIO_PIN_5
#define Fs_GPIO_Port GPIOA
#define Es_Pin GPIO_PIN_6
#define Es_GPIO_Port GPIOA
#define P23_Pin GPIO_PIN_7
#define P23_GPIO_Port GPIOA
#define P10_Pin GPIO_PIN_0
#define P10_GPIO_Port GPIOB
#define Cs_Pin GPIO_PIN_10
#define Cs_GPIO_Port GPIOB
#define P21_Pin GPIO_PIN_7
#define P21_GPIO_Port GPIOC
#define Ds_Pin GPIO_PIN_8
#define Ds_GPIO_Port GPIOA
#define P20_Pin GPIO_PIN_9
#define P20_GPIO_Port GPIOA
#define P12_Pin GPIO_PIN_10
#define P12_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define P13_Pin GPIO_PIN_3
#define P13_GPIO_Port GPIOB
#define Bs_Pin GPIO_PIN_4
#define Bs_GPIO_Port GPIOB
#define As_Pin GPIO_PIN_5
#define As_GPIO_Port GPIOB
#define P22_Pin GPIO_PIN_6
#define P22_GPIO_Port GPIOB
#define Gs_Pin GPIO_PIN_9
#define Gs_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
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
uint8_t state = 0;
uint8_t contador1 = 0;
uint8_t contador2 = 0;

// Definicion de lista de pines para el contador1
GPIO_TypeDef *port1[] = {P10_GPIO_Port, P11_GPIO_Port, P12_GPIO_Port, P13_GPIO_Port}; // Puerto de cada pin
uint16_t pin1[] = {P10_Pin, P11_Pin, P12_Pin, P13_Pin}; // Número de pin
int numPines1 = sizeof(pin1) / sizeof(pin1[0]); // Tamaño de la lista

// Definicion de lista de pines para el contador2
GPIO_TypeDef *port2[] = {P20_GPIO_Port, P21_GPIO_Port, P22_GPIO_Port, P23_GPIO_Port}; // Puerto de cada pin
uint16_t pin2[] = {P20_Pin, P21_Pin, P22_Pin, P23_Pin}; // Número de pin
int numPines2 = sizeof(pin2) / sizeof(pin2[0]); // Tamaño de la lista

// Definicion de lista de pines para el display de 7 segmentos
GPIO_TypeDef *d7sPort[] = {As_GPIO_Port, Bs_GPIO_Port, Cs_GPIO_Port, Ds_GPIO_Port, Es_GPIO_Port, Fs_GPIO_Port, Gs_GPIO_Port};
uint16_t d7sPin[] = {As_Pin, Bs_Pin, Cs_Pin, Ds_Pin, Es_Pin, Fs_Pin, Gs_Pin};
int numd7s = sizeof(d7sPin) / sizeof(d7sPin[0]);

uint8_t disp7segNum[10][7] = {
  {1, 1, 1, 1, 1, 1, 0}, // 0
  {0, 1, 1, 0, 0, 0, 0}, // 1
  {1, 1, 0, 1, 1, 0, 1}, // 2
  {1, 1, 1, 1, 0, 0, 1}, // 3
  {0, 1, 1, 0, 0, 1, 1}, // 4
  {1, 0, 1, 1, 0, 1, 1}, // 5
  {1, 0, 1, 1, 1, 1, 1}, // 6
  {1, 1, 1, 0, 0, 0, 0}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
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
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1) {
		if(state==1){
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[5][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 5 en el display
			HAL_Delay(1000);
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[4][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 4 en el display
			HAL_Delay(1000);
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[3][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 3 en el display
			HAL_Delay(1000);
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[2][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 2 en el display
			HAL_Delay(1000);
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[1][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 1 en el display
			HAL_Delay(1000);
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[0][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 0 en el display
			HAL_Delay(1000);
			state=2;
			}
		}

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 84;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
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

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, P11_Pin|Fs_Pin|Es_Pin|P23_Pin
                          |Ds_Pin|P20_Pin|P12_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, P10_Pin|Cs_Pin|P13_Pin|Bs_Pin
                          |As_Pin|P22_Pin|Gs_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(P21_GPIO_Port, P21_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : BUT0_Pin BUT1_Pin */
  GPIO_InitStruct.Pin = BUT0_Pin|BUT1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : P11_Pin Fs_Pin Es_Pin P23_Pin
                           Ds_Pin P20_Pin P12_Pin */
  GPIO_InitStruct.Pin = P11_Pin|Fs_Pin|Es_Pin|P23_Pin
                          |Ds_Pin|P20_Pin|P12_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BUT2_Pin */
  GPIO_InitStruct.Pin = BUT2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(BUT2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : P10_Pin Cs_Pin P13_Pin Bs_Pin
                           As_Pin P22_Pin Gs_Pin */
  GPIO_InitStruct.Pin = P10_Pin|Cs_Pin|P13_Pin|Bs_Pin
                          |As_Pin|P22_Pin|Gs_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : P21_Pin */
  GPIO_InitStruct.Pin = P21_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(P21_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin == BUT0_Pin && state==0){
		state=1;

	}
	if(GPIO_Pin == BUT1_Pin && state==2 && contador2<4 && contador1<4){
		if (contador1>0) HAL_GPIO_WritePin(port1[contador1-1],pin1[contador1-1], GPIO_PIN_RESET);
		HAL_GPIO_WritePin(port1[contador1],pin1[contador1], GPIO_PIN_SET);
		if (contador1>=3){
			for (int i = 0; i < numPines2; i++) HAL_GPIO_WritePin(port2[i], pin2[i], GPIO_PIN_RESET);    // Apagar todos los pines del contador2 al ganar p1
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[1][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 1 en el display
			for (int i = 0; i < numPines1; i++) HAL_GPIO_WritePin(port1[i], pin1[i], GPIO_PIN_SET);    // Encender todos los pines del contador1 al ganar p1
		}
		contador1++;
		//if (contador1>3) contador1=3;

	}
	if(GPIO_Pin == BUT2_Pin  && state==2 && contador1<4 && contador2<4){
		if (contador2>0) HAL_GPIO_WritePin(port2[contador2-1],pin2[contador2-1], GPIO_PIN_RESET);
		HAL_GPIO_WritePin(port2[contador2],pin2[contador2], GPIO_PIN_SET);
		if (contador2>=3){
			for (int i = 0; i < numPines1; i++) HAL_GPIO_WritePin(port1[i], pin1[i], GPIO_PIN_RESET);    // Apagar todos los pines del contador1 al ganar p2
			for (int i = 0; i < 7; i++) HAL_GPIO_WritePin(d7sPort[i], d7sPin[i], disp7segNum[2][i]? GPIO_PIN_SET : GPIO_PIN_RESET); //Mostrar 2 en el display
			for (int i = 0; i < numPines2; i++) HAL_GPIO_WritePin(port2[i], pin2[i], GPIO_PIN_SET);    // Encender todos los pines del contador2 al ganar p2
		}
		contador2++;

		//if (contador2>3) contador2=3;

	}
}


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
	while (1) {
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

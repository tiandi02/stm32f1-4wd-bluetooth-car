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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
volatile uint8_t  rx_byte;
volatile uint8_t  rx_ready;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM2_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_TIM4_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// ====================== 第一组 TB6612（前轮） ======================
#define STBY_Pin        GPIO_PIN_0
#define STBY_GPIO_Port  GPIOA

#define AIN1_Pin        GPIO_PIN_1
#define AIN1_GPIO_Port  GPIOA
#define AIN2_Pin        GPIO_PIN_2
#define AIN2_GPIO_Port  GPIOA

#define BIN1_Pin        GPIO_PIN_1
#define BIN1_GPIO_Port  GPIOB
#define BIN2_Pin        GPIO_PIN_10
#define BIN2_GPIO_Port  GPIOB

// ====================== 第二组 TB6612（后轮） ======================
#define STBY2_Pin       GPIO_PIN_4
#define STBY2_GPIO_Port GPIOA

#define CIN1_Pin        GPIO_PIN_5
#define CIN1_GPIO_Port  GPIOA
#define CIN2_Pin        GPIO_PIN_6
#define CIN2_GPIO_Port  GPIOA

#define DIN1_Pin        GPIO_PIN_12
#define DIN1_GPIO_Port  GPIOB
#define DIN2_Pin        GPIO_PIN_13
#define DIN2_GPIO_Port  GPIOB

// 前左电机：PA3 = TIM2_CH4
void Motor_L(int16_t speed)
{
    if(speed > 0)
    {
        HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 1);
        HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 0);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, speed);
    }
    else if(speed < 0)
    {
        HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 0);
        HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 1);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, -speed);
    }
    else
    {
        HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, 0);
        HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, 0);
    }
}

// 前右电机：PB0 = TIM3_CH3
void Motor_R(int16_t speed)
{
    if(speed > 0)
    {
        HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 1);
        HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, speed);
    }
    else if(speed < 0)
    {
        HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 0);
        HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 1);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, -speed);
    }
    else
    {
        HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, 0);
        HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, 0);
    }
}

// 后左电机：PA7 = TIM3_CH2
void Motor_BL(int16_t speed)
{
    if(speed > 0)
    {
        HAL_GPIO_WritePin(CIN1_GPIO_Port, CIN1_Pin, 1);
        HAL_GPIO_WritePin(CIN2_GPIO_Port, CIN2_Pin, 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, speed);
    }
    else if(speed < 0)
    {
        HAL_GPIO_WritePin(CIN1_GPIO_Port, CIN1_Pin, 0);
        HAL_GPIO_WritePin(CIN2_GPIO_Port, CIN2_Pin, 1);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, -speed);
    }
    else
    {
        HAL_GPIO_WritePin(CIN1_GPIO_Port, CIN1_Pin, 0);
        HAL_GPIO_WritePin(CIN2_GPIO_Port, CIN2_Pin, 0);
    }
}

// 后右电机：PB8 = TIM4_CH3
void Motor_BR(int16_t speed)
{
    if(speed > 0)
    {
        HAL_GPIO_WritePin(DIN1_GPIO_Port, DIN1_Pin, 1);
        HAL_GPIO_WritePin(DIN2_GPIO_Port, DIN2_Pin, 0);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, speed);
    }
    else if(speed < 0)
    {
        HAL_GPIO_WritePin(DIN1_GPIO_Port, DIN1_Pin, 0);
        HAL_GPIO_WritePin(DIN2_GPIO_Port, DIN2_Pin, 1);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, -speed);
    }
    else
    {
        HAL_GPIO_WritePin(DIN1_GPIO_Port, DIN1_Pin, 0);
        HAL_GPIO_WritePin(DIN2_GPIO_Port, DIN2_Pin, 0);
    }
}

// 停止所有4个电机
void Motor_Stop(void)
{
    Motor_L(0);
    Motor_R(0);
    Motor_BL(0);
    Motor_BR(0);
}

// TB6612 初始化
void TB6612_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    // 第一组
    GPIO_InitStruct.Pin = STBY_Pin | AIN1_Pin | AIN2_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = BIN1_Pin | BIN2_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 第二组
    GPIO_InitStruct.Pin = STBY2_Pin | CIN1_Pin | CIN2_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = DIN1_Pin | DIN2_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 使能驱动
    HAL_GPIO_WritePin(STBY_GPIO_Port, STBY_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(STBY2_GPIO_Port, STBY2_Pin, GPIO_PIN_SET);

    Motor_Stop();
}

// 四驱小车动作
void Car_Forward(void)
{
  Motor_L(999);
  Motor_R(999);
  Motor_BL(999);
  Motor_BR(999);
}

void Car_Back(void)
{
  Motor_L(-999);
  Motor_R(-999);
  Motor_BL(-999);
  Motor_BR(-999);
}

void Car_Left(void)
{
  Motor_L(-500);
  Motor_R(999);
  Motor_BL(-500);
  Motor_BR(999);
}

void Car_Right(void)
{
  Motor_L(999);
  Motor_R(-500);
  Motor_BL(999);
  Motor_BR(-500);
}

void Car_Stop(void)
{
  Motor_L(0);
  Motor_R(0);
  Motor_BL(0);
  Motor_BR(0);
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
  HAL_Init();
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_TIM2_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  // 启动所有 PWM
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);

  TB6612_Init();
  HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while(1)
  {
    if (rx_ready)
    {
      rx_ready = 0;
      switch(rx_byte)
      {
        case 'W': case 'w': Car_Forward(); break;
        case 'S': case 's': Car_Back();    break;
        case 'A': case 'a': Car_Left();    break;
        case 'D': case 'd': Car_Right();   break;
        case ' ': case 'X': case 'x': Car_Stop(); break;
        default: break;
      }
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) { Error_Handler(); }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK) { Error_Handler(); }
}

/**
  * @brief TIM2 Initialization Function
  */
static void MX_TIM2_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 999;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK) { Error_Handler(); }

  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK) { Error_Handler(); }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK) { Error_Handler(); }

  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK) { Error_Handler(); }

  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_4) != HAL_OK) { Error_Handler(); }

  HAL_TIM_MspPostInit(&htim2);
}

/**
  * @brief TIM3 Initialization Function
  */
static void MX_TIM3_Init(void)
{
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK) { Error_Handler(); }

  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK) { Error_Handler(); }

  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2);
  HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3);

  HAL_TIM_MspPostInit(&htim3);
}

/**
  * @brief TIM4 Initialization Function
  */
static void MX_TIM4_Init(void)
{
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 0;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 999;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK) { Error_Handler(); }

  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_3);

  HAL_TIM_MspPostInit(&htim4);
}

/**
  * @brief USART1 Initialization Function
  */
static void MX_USART1_UART_Init(void)
{
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK) { Error_Handler(); }
}

/**
  * @brief GPIO Initialization Function
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1|GPIO_PIN_10|GPIO_PIN_12|GPIO_PIN_13, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = GPIO_PIN_1|GPIO_PIN_10|GPIO_PIN_12|GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {
    rx_ready = 1;
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
  }
}

/* USER CODE END 4 */

void Error_Handler(void)
{
  __disable_irq();
  __BKPT(0);
  while (1) {}
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif /* USE_FULL_ASSERT */

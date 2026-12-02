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
#include "string.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "queue.h"
#include "semphr.h"
#include "spectrometerConfig.h"
#include "sample.h"
#include "SEGGER_SYSVIEW.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* One log line: [tick] your message. 1 tick = 1 ms if TICK_RATE_HZ = 1000 */
#define LOG(fmt, ...) \
 printf("[%lu] " fmt "\r\n", (unsigned long)xTaskGetTickCount(), ##__VA_ARGS__)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
#if defined ( __ICCARM__ ) /*!< IAR Compiler */
#pragma location=0x2007c000
ETH_DMADescTypeDef  DMARxDscrTab[ETH_RX_DESC_CNT]; /* Ethernet Rx DMA Descriptors */
#pragma location=0x2007c0a0
ETH_DMADescTypeDef  DMATxDscrTab[ETH_TX_DESC_CNT]; /* Ethernet Tx DMA Descriptors */

#elif defined ( __CC_ARM )  /* MDK ARM Compiler */

__attribute__((at(0x2007c000))) ETH_DMADescTypeDef  DMARxDscrTab[ETH_RX_DESC_CNT]; /* Ethernet Rx DMA Descriptors */
__attribute__((at(0x2007c0a0))) ETH_DMADescTypeDef  DMATxDscrTab[ETH_TX_DESC_CNT]; /* Ethernet Tx DMA Descriptors */

#elif defined ( __GNUC__ ) /* GNU Compiler */

ETH_DMADescTypeDef DMARxDscrTab[ETH_RX_DESC_CNT] __attribute__((section(".RxDecripSection"))); /* Ethernet Rx DMA Descriptors */
ETH_DMADescTypeDef DMATxDscrTab[ETH_TX_DESC_CNT] __attribute__((section(".TxDecripSection")));   /* Ethernet Tx DMA Descriptors */
#endif

ETH_TxPacketConfig TxConfig;

ADC_HandleTypeDef hadc1;

ETH_HandleTypeDef heth;

TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart3;

PCD_HandleTypeDef hpcd_USB_OTG_FS;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* USER CODE BEGIN PV */
	static uint32_t reference_bin[BIN_COUNT];
	static uint32_t measure_bin[BIN_COUNT];
	static volatile uint32_t state = 0;

	QueueHandle_t rawDataQueueHandle = NULL; // Queue for raw data to process task
	QueueHandle_t processedDataQueueHandle = NULL; // Queue for processed data to printing task
	static StaticQueue_t rawDataQueue;
	static StaticQueue_t processedDataQueue;
	uint8_t rawDataQueueStack[QUEUE_DEPTH * sizeof(sample_t)];
	uint8_t processedDataQueueStack[QUEUE_DEPTH * sizeof(sample_t)];


	SemaphoreHandle_t motorSem = NULL; // Signal flag to control motor stepping
	SemaphoreHandle_t motorReturnSem = NULL; // Signal flag to return the motor position
	SemaphoreHandle_t refdataMutex = NULL; // Mutex to prevent reference data changing while printing
	SemaphoreHandle_t mesdataMutex = NULL; // Mutex to prevent measured data changing while printing

	StaticSemaphore_t motorSemBuffer;
	StaticSemaphore_t motorReturnSemBuffer;
	StaticSemaphore_t refdataMutexBuffer;
	StaticSemaphore_t mesdataMutexBuffer;
	// Stack buffers for static tasks
	StackType_t  dataProcessBuffer[DATA_PROCESS_SIZE];
	StackType_t  dataUpdateBuffer[DATA_UPDATE_SIZE];
	StackType_t  reportPrintBuffer[REPORT_PRINT_SIZE];
	StackType_t  motorControlBuffer[MOTOR_CONTROL_SIZE];
	StackType_t  motorReturnBuffer[MOTOR_RETURN_SIZE];

	// Task TCB for static tasks
	// Task handles should be added if task notification is used
	StaticTask_t  dataProcessTaskTCB;
	StaticTask_t  dataUpdateTaskTCB;
	StaticTask_t  reportPrintTaskTCB;
	StaticTask_t  motorControlTaskTCB;
	StaticTask_t  motorReturnTaskTCB;


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_ETH_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_USB_OTG_FS_PCD_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */
// Initialize motor configuration pins
void motorInit(void);
//
// Change the state of LED lights onboard
void ledConfigure(uint32_t RED_STATE, uint32_t GREEN_STATE, uint32_t BLUE_STATE);
//
// Takes data from queue, check the batch and process it through MA filter,
// Outputs data to an update queue
//
void dataProcess(void *argument);
//
// Checks the state of the machine, takes data from a queue and updates it accordingly
// Increments state by 1 after TICKS_PER_BIN ticks, until it leaves CALIBRATION state
// At states >= MEASURE, it will update the data and increment state every TICKS_PER_BIN ticks
//
void dataUpdate(void *argument);
//
// Prints the result through UART at state edge = BIN_COUNT -> WAIT and state = PRT, then moves state back to WAIT
// Lowest priority of all tasks
//
void reportPrint(void *argument);
//
// Steps the motor by MOTOR_STEP_SIZE when semaphor arrives under CALIBRAION and MEASURE states.
// Has highest prio of all tasks
//
void motorControl(void *argument);
//
// Used to return the motor to the original position after each measurement
//
void motorReturn(void *argument);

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

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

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
  MX_ADC1_Init();
  MX_ETH_Init();
  MX_TIM3_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  /* USER CODE BEGIN 2 */

  //Initialize
  setvbuf(stdout, NULL, _IONBF, 0); /* no buffering: print immediately */
  motorInit(); // Setup the motor
  ledConfigure(1,0,0); //

  SEGGER_SYSVIEW_Conf();
  SEGGER_SYSVIEW_Start();
  // Establish RTOS System

  //Static Queues
  rawDataQueueHandle = xQueueCreateStatic(QUEUE_DEPTH, sizeof(sample_t), rawDataQueueStack, &rawDataQueue);
  processedDataQueueHandle = xQueueCreateStatic(QUEUE_DEPTH, sizeof(sample_t), processedDataQueueStack, &processedDataQueue);

  //Static Mutex & Semaphors
  motorSem = xSemaphoreCreateCountingStatic(MOTOR_STEP_SIZE, 0, &motorSemBuffer);
  motorReturnSem = xSemaphoreCreateBinaryStatic(&motorReturnSemBuffer);
  refdataMutex = xSemaphoreCreateMutexStatic(&refdataMutexBuffer);
  mesdataMutex = xSemaphoreCreateMutexStatic(&mesdataMutexBuffer);


  //Static Tasks
  //(Disable some task now for unit testing)
  xTaskCreateStatic(dataProcess, "Data Process", DATA_PROCESS_SIZE, NULL,
  			tskIDLE_PRIORITY + DATA_PROCESS_PRIO, dataProcessBuffer,  &dataProcessTaskTCB);
  xTaskCreateStatic(dataUpdate, "Data Update", DATA_UPDATE_SIZE, NULL,
  			tskIDLE_PRIORITY + DATA_UPDATE_PRIO, dataUpdateBuffer,  &dataUpdateTaskTCB);
  xTaskCreateStatic(reportPrint, "Report Print", REPORT_PRINT_SIZE, NULL,
  			tskIDLE_PRIORITY + REPORT_PRINT_PRIO, reportPrintBuffer,  &reportPrintTaskTCB);
  xTaskCreateStatic(motorControl, "Motor Control", MOTOR_CONTROL_SIZE, NULL,
  			tskIDLE_PRIORITY + MOTOR_CONTROL_PRIO, motorControlBuffer,  &motorControlTaskTCB);
  xTaskCreateStatic(motorReturn, "Motor Return", MOTOR_RETURN_SIZE, NULL,
  		tskIDLE_PRIORITY + MOTOR_RETURN_PRIO, motorReturnBuffer,  &motorReturnTaskTCB);

  HAL_TIM_Base_Start_IT(&htim3);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief ETH Initialization Function
  * @param None
  * @retval None
  */
static void MX_ETH_Init(void)
{

  /* USER CODE BEGIN ETH_Init 0 */

  /* USER CODE END ETH_Init 0 */

   static uint8_t MACAddr[6];

  /* USER CODE BEGIN ETH_Init 1 */

  /* USER CODE END ETH_Init 1 */
  heth.Instance = ETH;
  MACAddr[0] = 0x00;
  MACAddr[1] = 0x80;
  MACAddr[2] = 0xE1;
  MACAddr[3] = 0x00;
  MACAddr[4] = 0x00;
  MACAddr[5] = 0x00;
  heth.Init.MACAddr = &MACAddr[0];
  heth.Init.MediaInterface = HAL_ETH_RMII_MODE;
  heth.Init.TxDesc = DMATxDscrTab;
  heth.Init.RxDesc = DMARxDscrTab;
  heth.Init.RxBuffLen = 1524;

  /* USER CODE BEGIN MACADDRESS */

  /* USER CODE END MACADDRESS */

  if (HAL_ETH_Init(&heth) != HAL_OK)
  {
    Error_Handler();
  }

  memset(&TxConfig, 0 , sizeof(ETH_TxPacketConfig));
  TxConfig.Attributes = ETH_TX_PACKETS_FEATURES_CSUM | ETH_TX_PACKETS_FEATURES_CRCPAD;
  TxConfig.ChecksumCtrl = ETH_CHECKSUM_IPHDR_PAYLOAD_INSERT_PHDR_CALC;
  TxConfig.CRCPadCtrl = ETH_CRC_PAD_INSERT;
  /* USER CODE BEGIN ETH_Init 2 */

  /* USER CODE END ETH_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 9599;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 99;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief USB_OTG_FS Initialization Function
  * @param None
  * @retval None
  */
static void MX_USB_OTG_FS_PCD_Init(void)
{

  /* USER CODE BEGIN USB_OTG_FS_Init 0 */

  /* USER CODE END USB_OTG_FS_Init 0 */

  /* USER CODE BEGIN USB_OTG_FS_Init 1 */

  /* USER CODE END USB_OTG_FS_Init 1 */
  hpcd_USB_OTG_FS.Instance = USB_OTG_FS;
  hpcd_USB_OTG_FS.Init.dev_endpoints = 6;
  hpcd_USB_OTG_FS.Init.speed = PCD_SPEED_FULL;
  hpcd_USB_OTG_FS.Init.dma_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.phy_itface = PCD_PHY_EMBEDDED;
  hpcd_USB_OTG_FS.Init.Sof_enable = ENABLE;
  hpcd_USB_OTG_FS.Init.low_power_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.lpm_enable = DISABLE;
  hpcd_USB_OTG_FS.Init.vbus_sensing_enable = ENABLE;
  hpcd_USB_OTG_FS.Init.use_dedicated_ep1 = DISABLE;
  if (HAL_PCD_Init(&hpcd_USB_OTG_FS) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USB_OTG_FS_Init 2 */

  /* USER CODE END USB_OTG_FS_Init 2 */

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LD1_Pin|LD3_Pin|LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, STEPPER_DIRECTION_Pin|STEPPER_STEP_Pin|STEPPER_ENABLE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(USB_PowerSwitchOn_GPIO_Port, USB_PowerSwitchOn_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LD1_Pin LD3_Pin LD2_Pin */
  GPIO_InitStruct.Pin = LD1_Pin|LD3_Pin|LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : STEPPER_DIRECTION_Pin STEPPER_STEP_Pin STEPPER_ENABLE_Pin */
  GPIO_InitStruct.Pin = STEPPER_DIRECTION_Pin|STEPPER_STEP_Pin|STEPPER_ENABLE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pin : USB_PowerSwitchOn_Pin */
  GPIO_InitStruct.Pin = USB_PowerSwitchOn_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(USB_PowerSwitchOn_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : USB_OverCurrent_Pin */
  GPIO_InitStruct.Pin = USB_OverCurrent_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(USB_OverCurrent_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/* retarget printf to USART3 (the ST-Link virtual COM port) */
int __io_putchar(int ch) {
 HAL_UART_Transmit(&huart3, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
 return ch;
}

// Initialize motor configuration pins
void motorInit(void) {
	HAL_GPIO_WritePin(STEPPER_ENABLE_GPIO_Port,STEPPER_ENABLE_Pin, GPIO_PIN_RESET ); //Enable low the motor driver
	HAL_GPIO_WritePin(STEPPER_DIRECTION_GPIO_Port,STEPPER_DIRECTION_Pin, GPIO_PIN_RESET ); // Set direction pin low
}
//
// Change the led state
void ledConfigure(uint32_t RED_STATE, uint32_t GREEN_STATE, uint32_t BLUE_STATE) {
	uint32_t states[3] = {GREEN_STATE, BLUE_STATE, RED_STATE};
	GPIO_TypeDef * ports[3] = {LD1_GPIO_Port, LD2_GPIO_Port, LD3_GPIO_Port};
	uint16_t pins[3] = {LD1_Pin, LD2_Pin, LD3_Pin};
	for (uint32_t i = 0; i < 3; i++) {
		if (states[i]) {
			HAL_GPIO_WritePin(ports[i], pins[i], GPIO_PIN_SET);
		} else {
			HAL_GPIO_WritePin(ports[i], pins[i], GPIO_PIN_RESET);
		}
	}
}
//
// Takes data from queue, check the batch and process it through MA filter,
// Outputs data to an update queue
//
void dataProcess(void *argument) {
	(void)argument;
	sample_t current_sample; // Place to save data from queue
	double saved_samples[PRT]; // Saves processing samples
	// Init the array to avoid problems
	for (uint32_t i = 0; i < PRT; i++) {
		saved_samples[i] = 0;
	}
	uint32_t measure_count = 0; // Count measures for each batch
	for (;;) {
		if (xQueueReceive(rawDataQueueHandle, &current_sample , portMAX_DELAY) != pdFALSE) {
			// Run the MA filter and record new value
			saved_samples[current_sample.batch] = saved_samples[current_sample.batch] * (1 - MA_FILTER_WEIGHT);
			saved_samples[current_sample.batch] +=  current_sample.value * MA_FILTER_WEIGHT;
			measure_count++;

			// Send to processed queue when enough samples are taken
			if (measure_count >= MEASURES_PER_BIN) {
				sample_t processed_sample;
				processed_sample.tick = xTaskGetTickCount();
				processed_sample.value = saved_samples[current_sample.batch];
				processed_sample.batch = current_sample.batch;
				xQueueSend(processedDataQueueHandle, &processed_sample, portMAX_DELAY);
				measure_count = 0;
			}
		}


	}
}
//
// Checks the state of the machine, takes data from a queue and updates it accordingly
// Increments state by 1 after TICKS_PER_BIN ticks, until it leaves CALIBRATION state
// At states >= MEASURE, it will update the data and increment state every TICKS_PER_BIN ticks
//
void dataUpdate(void *argument) {
	(void)argument;
	sample_t processed_sample;
	for (uint32_t i = 0; i < MOTOR_STEP_SIZE; i++) {
		xSemaphoreGive(motorSem);
	}
	for (;;) {
		if (xQueueReceive(processedDataQueueHandle, &processed_sample, portMAX_DELAY) != pdFALSE) {

			// Update state when sample received
			if ((state < (PRT - 1)) && (state != WAIT)) {
				state += 1;
				for (uint32_t i = 0; i < MOTOR_STEP_SIZE; i++) {
					xSemaphoreGive(motorSem);
				}
			}

			// Update the data according to state
			if (processed_sample.batch < WAIT) {
				// Update calibration array
				xSemaphoreTake(refdataMutex, portMAX_DELAY);
				reference_bin[processed_sample.batch] = processed_sample.value;
				xSemaphoreGive(refdataMutex);
			} else {
				// Update measure array
				xSemaphoreTake(mesdataMutex, portMAX_DELAY);
				measure_bin[processed_sample.batch - BIN_COUNT - 1] = processed_sample.value;
				if (processed_sample.batch == (PRT - 1)) {state += 1;}
				xSemaphoreGive(mesdataMutex);
			}


		}
	}
}
//
// Prints the result through UART at state = MEASURE - 1 and state = PRT, then moves state to FIN
// Lowest priority of all tasks
//
void reportPrint(void *argument) {
	(void)argument;
	TickType_t lastTick = xTaskGetTickCount();
	uint32_t calibrated = 0;
	uint32_t printed = 0;
	for (;;) {
		// Prints the calibrated data
		if ((state == WAIT) && (calibrated == 0)) {
			xSemaphoreTake(refdataMutex, portMAX_DELAY);
			// Prints calibrated data
			LOG("Calibrated Data");
			LOG("----------");
			for (uint32_t i = 0; i < BIN_COUNT; i++) { LOG("%d | %d", i, (unsigned) reference_bin[i]); }
			LOG("----------");
			xSemaphoreGive(refdataMutex);
			xSemaphoreGive(motorReturnSem); // Return motor to original position
			calibrated = 1;
		}

		if ((state == PRT) && (printed == 0)) {
			ledConfigure(0,1,1);
			xSemaphoreTake(mesdataMutex, portMAX_DELAY);
			// Prints measured data
			LOG("Measured Data");
			LOG("----------");
			for (uint32_t i = 0; i < BIN_COUNT; i++) { LOG("%d | %d", i, (unsigned) measure_bin[i]); }
			LOG("----------");
			xSemaphoreGive(mesdataMutex);
			xSemaphoreGive(motorReturnSem); // Return motor to original position
			printed = 1;
		}
		if (state == WAIT) {
			printed = 0; // Prevents the previous block from running during motor movement
		}

		//LOG("Test Value: [%d]", (unsigned) printing_sample.value);
		vTaskDelayUntil(&lastTick, pdMS_TO_TICKS(MIN_PRINT_DELAY));
	}
}
//
// Steps the motor by 1 when semaphor arrives under CALIBRAION and MEASURE states.
// Has highest prio of all tasks
//
void motorControl(void *argument) {
	(void)argument;
	TickType_t lastTick = xTaskGetTickCount();
	for (;;) {
		 if ((xSemaphoreTake(motorSem, portMAX_DELAY)) != pdFALSE) {
			 HAL_GPIO_WritePin(STEPPER_STEP_GPIO_Port,STEPPER_STEP_Pin, GPIO_PIN_SET );
			 vTaskDelay(pdMS_TO_TICKS(MOTOR_STEP_WIDTH));
			 HAL_GPIO_WritePin(STEPPER_STEP_GPIO_Port,STEPPER_STEP_Pin, GPIO_PIN_RESET );
			 vTaskDelay(pdMS_TO_TICKS(MOTOR_STEP_WIDTH));
		 }
			vTaskDelayUntil(&lastTick, pdMS_TO_TICKS(MIN_MOTOR_DELAY));
	}
}

void motorReturn(void *argument) {
	(void)argument;
	for (;;) {
		// Toggles direction, move motor N times and toggles direction back
		 if ((xSemaphoreTake(motorReturnSem, portMAX_DELAY)) != pdFALSE) {
			 HAL_GPIO_TogglePin(STEPPER_DIRECTION_GPIO_Port, STEPPER_DIRECTION_Pin);

			 for (uint32_t i = 0; i < ((BIN_COUNT-1) * MOTOR_STEP_SIZE); i++) {
				 HAL_GPIO_TogglePin(STEPPER_STEP_GPIO_Port,STEPPER_STEP_Pin);
				 vTaskDelay(pdMS_TO_TICKS(MOTOR_STEP_WIDTH));
				 HAL_GPIO_TogglePin(STEPPER_STEP_GPIO_Port,STEPPER_STEP_Pin);
				 vTaskDelay(pdMS_TO_TICKS(MOTOR_STEP_WIDTH));
			 }

				state = WAIT; // Gets ready for next measurement once motor is back
				ledConfigure(0,1,0);
			 HAL_GPIO_TogglePin(STEPPER_DIRECTION_GPIO_Port, STEPPER_DIRECTION_Pin);
		}
	}
}


// GPIO External Input Interrupt ISR
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) /* runs inside the ISR */
{
 if (GPIO_Pin == B1_Pin) {
 BaseType_t woken = pdFALSE;
 // User button ISR
 SEGGER_SYSVIEW_RecordEnterISR();
 	 if (state == WAIT) {
 		ledConfigure(0,0,1);
 		 state = MEASURE;
 	 }
 	 // Put extra things here for unit testing
 	 //
 	SEGGER_SYSVIEW_RecordExitISR();
 portYIELD_FROM_ISR(woken);
 }
}





/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
	  // Timer 3 ISR
	  /*Runs at 100Hz, Reads from ADC and sends the data into raw data queue.
		If the queue is full, the current data is dropped.
		Each sample is recorded as the valuve from ADC, current tick count, and the state into batch.
	  */
	  if (htim->Instance == TIM3)
	  {
		  BaseType_t woken = pdFALSE;
		  SEGGER_SYSVIEW_RecordEnterISR();
		  // Collect data from ADC1_3, and send into queue
		  // Data should not be taken during WAIT state
		  if ((state != WAIT) && (state != PRT)) {
			  if (HAL_ADC_Start(&hadc1) == HAL_OK) {
				  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
					  sample_t s = {xTaskGetTickCount(), HAL_ADC_GetValue(&hadc1), state};
					  if (xQueueSendFromISR(rawDataQueueHandle, &s, &woken) != pdPASS) {
						  	// If data is sent
					  } else {
						  // If data is dropped
					  }
				  }
			   }
			  HAL_ADC_Stop(&hadc1);
		  }
		  SEGGER_SYSVIEW_RecordExitISR();
		  portYIELD_FROM_ISR(woken);
	  }


  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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

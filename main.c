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
<<<<<<< HEAD
=======

>>>>>>> 88dd95f (Initial commit)
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
<<<<<<< HEAD
#include "adc_pot.h"
=======
>>>>>>> 88dd95f (Initial commit)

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
<<<<<<< HEAD
ADC_HandleTypeDef hadc1;
DMA_HandleTypeDef hdma_adc1;

FDCAN_HandleTypeDef hfdcan1;

/* USER CODE BEGIN PV */



volatile uint16_t pot_data[32];




=======
FDCAN_HandleTypeDef hfdcan1;

/* USER CODE BEGIN PV */
FDCAN_TxHeaderTypeDef TxHeader;
FDCAN_RxHeaderTypeDef RxHeader;
uint8_t TxData[8] = {150, 5, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
uint8_t RxData[8];

volatile uint8_t  rxDelayMs    = 0;
volatile uint8_t  rxBlinkCount = 0;
volatile uint8_t  newRxMsg     = 0;
>>>>>>> 88dd95f (Initial commit)
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
<<<<<<< HEAD
static void MX_DMA_Init(void);
static void MX_ADC1_Init(void);
=======
>>>>>>> 88dd95f (Initial commit)
static void MX_FDCAN1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
<<<<<<< HEAD
FDCAN_TxHeaderTypeDef Txheader;
FDCAN_RxHeaderTypeDef Rxheader;
uint32_t Txmailbox;
uint8_t txdata[8];
uint8_t rxdata[8];
volatile uint16_t received_pot_value = 0;

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
	// Check if the interrupt belongs to FDCAN1 and FIFO 0
	    if (hfdcan->Instance == FDCAN1 && (RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE))
	    {
	        // Retrieve the received message
	        if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &Rxheader, rxdata) == HAL_OK)
	        {
	            // Verify the message identifier matches what you sent (0x123)
	            if (Rxheader.Identifier == 0x123)
	            {
	                // Reconstruct the 16-bit value from bytes 0 (low byte) and 1 (high byte)
	                received_pot_value = (uint16_t)((rxdata[1] << 8) | rxdata[0]);
	            }
	        }
	    }

}
=======
>>>>>>> 88dd95f (Initial commit)

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

<<<<<<< HEAD

=======
>>>>>>> 88dd95f (Initial commit)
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
<<<<<<< HEAD
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_FDCAN1_Init();
  /* USER CODE BEGIN 2 */
  HAL_FDCAN_Start(&hfdcan1);
   HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE,0);

   Txheader.Identifier          = 0x123;
   Txheader.IdType              = FDCAN_STANDARD_ID;
   Txheader.TxFrameType         = FDCAN_DATA_FRAME;
   Txheader.DataLength          = FDCAN_DLC_BYTES_8;
   Txheader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
   Txheader.BitRateSwitch       = FDCAN_BRS_OFF;
   Txheader.FDFormat            = FDCAN_CLASSIC_CAN;
   Txheader.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
   Txheader.MessageMarker       = 0;
   HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &Txheader, txdata);


   HAL_ADC_Start_DMA(&hadc1, (uint32_t*)pot_data, 32);


  adc_pot_init(pot_data, 32);


=======
  MX_FDCAN1_Init();

  /* USER CODE BEGIN 2 */
  FDCAN_FilterTypeDef sFilterConfig;

  sFilterConfig.IdType       = FDCAN_STANDARD_ID;
  sFilterConfig.FilterIndex  = 0;
  sFilterConfig.FilterType   = FDCAN_FILTER_MASK;
  sFilterConfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
  sFilterConfig.FilterID1    = 0x11;
  sFilterConfig.FilterID2    = 0x7FF;

  if (HAL_FDCAN_ConfigFilter(&hfdcan1, &sFilterConfig) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_FDCAN_ConfigGlobalFilter(&hfdcan1,
                                   FDCAN_REJECT,
                                   FDCAN_REJECT,
                                   FDCAN_FILTER_REMOTE,
                                   FDCAN_FILTER_REMOTE) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_FDCAN_Start(&hfdcan1) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
  {
    Error_Handler();
  }

  uint32_t lastTxTick = 0;
>>>>>>> 88dd95f (Initial commit)
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
<<<<<<< HEAD
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  uint32_t sum = 0;
	        for (int i = 0; i < 32; i++)
	        {
	            sum += pot_data[i];
	        }

	        // 2. Compute the average 12-bit ADC value
	        uint16_t avg_pot_value = (uint16_t)(sum / 32);

	        // 3. Populate txdata with the live average
	        txdata[0] = (uint8_t)(avg_pot_value & 0xFF);         // Low byte
	        txdata[1] = (uint8_t)(avg_pot_value >> 8);           // High byte

	        // Clear remaining bytes
	        for (int i = 2; i < 8; i++)
	        {
	            txdata[i] = 0;
	        }

	        // 4. Send the message if the FDCAN Tx FIFO has space
	        if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
	        {
	            HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &Txheader, txdata);
	        }

	        // 5. Delay to throttle transmission rate
	        HAL_Delay(100);




=======
    if (HAL_GetTick() - lastTxTick >= 2000)
    {
      lastTxTick = HAL_GetTick();

      TxHeader.Identifier          = 0x22;
      TxHeader.IdType              = FDCAN_STANDARD_ID;
      TxHeader.TxFrameType         = FDCAN_DATA_FRAME;
      TxHeader.DataLength          = FDCAN_DLC_BYTES_8;
      TxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
      TxHeader.BitRateSwitch       = FDCAN_BRS_OFF;
      TxHeader.FDFormat            = FDCAN_CLASSIC_CAN;
      TxHeader.TxEventFifoControl  = FDCAN_NO_TX_EVENTS;
      TxHeader.MessageMarker       = 0;

      if (HAL_FDCAN_GetTxFifoFreeLevel(&hfdcan1) > 0)
      {
        if (HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &TxHeader, TxData) != HAL_OK)
        {
          Error_Handler();
        }
      }
    }

    if (newRxMsg)
    {
      uint32_t delayMs = rxDelayMs;
      uint8_t  count   = rxBlinkCount;
      newRxMsg = 0;

      for (uint8_t i = 0; i < count; i++)
      {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        HAL_Delay(delayMs);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        HAL_Delay(delayMs);
      }
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
>>>>>>> 88dd95f (Initial commit)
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

<<<<<<< HEAD
  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
=======
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState            = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM           = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN           = 25;
  RCC_OscInitStruct.PLL.PLLP           = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ           = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR           = RCC_PLLR_DIV2;
>>>>>>> 88dd95f (Initial commit)
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

<<<<<<< HEAD
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
=======
  RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                   | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
>>>>>>> 88dd95f (Initial commit)
  {
    Error_Handler();
  }
}

/**
<<<<<<< HEAD
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.GainCompensation = 0;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = ENABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_2CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
=======
>>>>>>> 88dd95f (Initial commit)
  * @brief FDCAN1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_FDCAN1_Init(void)
{

  /* USER CODE BEGIN FDCAN1_Init 0 */

  /* USER CODE END FDCAN1_Init 0 */

  /* USER CODE BEGIN FDCAN1_Init 1 */

  /* USER CODE END FDCAN1_Init 1 */
<<<<<<< HEAD
  hfdcan1.Instance = FDCAN1;
  hfdcan1.Init.ClockDivider = FDCAN_CLOCK_DIV1;
  hfdcan1.Init.FrameFormat = FDCAN_FRAME_CLASSIC;
  hfdcan1.Init.Mode = FDCAN_MODE_INTERNAL_LOOPBACK;
  hfdcan1.Init.AutoRetransmission = DISABLE;
  hfdcan1.Init.TransmitPause = DISABLE;
  hfdcan1.Init.ProtocolException = DISABLE;
  hfdcan1.Init.NominalPrescaler = 10;
  hfdcan1.Init.NominalSyncJumpWidth = 1;
  hfdcan1.Init.NominalTimeSeg1 = 13;
  hfdcan1.Init.NominalTimeSeg2 = 2;
  hfdcan1.Init.DataPrescaler = 1;
  hfdcan1.Init.DataSyncJumpWidth = 1;
  hfdcan1.Init.DataTimeSeg1 = 1;
  hfdcan1.Init.DataTimeSeg2 = 1;
  hfdcan1.Init.StdFiltersNbr = 0;
  hfdcan1.Init.ExtFiltersNbr = 0;
  hfdcan1.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;
=======

  hfdcan1.Instance                   = FDCAN1;
  hfdcan1.Init.ClockDivider          = FDCAN_CLOCK_DIV1;
  hfdcan1.Init.FrameFormat           = FDCAN_FRAME_CLASSIC;
  hfdcan1.Init.Mode                  = FDCAN_MODE_NORMAL;
  hfdcan1.Init.AutoRetransmission    = ENABLE;
  hfdcan1.Init.TransmitPause         = DISABLE;
  hfdcan1.Init.ProtocolException     = DISABLE;
  hfdcan1.Init.NominalPrescaler      = 1;
  hfdcan1.Init.NominalSyncJumpWidth  = 15;
  hfdcan1.Init.NominalTimeSeg1       = 84;
  hfdcan1.Init.NominalTimeSeg2       = 15;
  hfdcan1.Init.DataPrescaler         = 5;
  hfdcan1.Init.DataSyncJumpWidth     = 9;
  hfdcan1.Init.DataTimeSeg1          = 10;
  hfdcan1.Init.DataTimeSeg2          = 9;
  hfdcan1.Init.StdFiltersNbr         = 1;
  hfdcan1.Init.ExtFiltersNbr         = 0;
  hfdcan1.Init.TxFifoQueueMode       = FDCAN_TX_FIFO_OPERATION;

>>>>>>> 88dd95f (Initial commit)
  if (HAL_FDCAN_Init(&hfdcan1) != HAL_OK)
  {
    Error_Handler();
  }
<<<<<<< HEAD
  /* USER CODE BEGIN FDCAN1_Init 2 */
  FDCAN_FilterTypeDef fdcanfilterconfig;
    fdcanfilterconfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
    fdcanfilterconfig.FilterID1 = 0;
    fdcanfilterconfig.FilterID2 = 0;
    fdcanfilterconfig.IdType = FDCAN_STANDARD_ID;
    fdcanfilterconfig.FilterType =FDCAN_FILTER_MASK;
    fdcanfilterconfig.FilterIndex = 0;

    HAL_FDCAN_ConfigFilter(&hfdcan1, &fdcanfilterconfig);


  /* USER CODE END FDCAN1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMAMUX1_CLK_ENABLE();
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

=======

  /* USER CODE BEGIN FDCAN1_Init 2 */

  /* USER CODE END FDCAN1_Init 2 */
>>>>>>> 88dd95f (Initial commit)
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
<<<<<<< HEAD
=======

>>>>>>> 88dd95f (Initial commit)
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

<<<<<<< HEAD
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pins : LPUART1_TX_Pin LPUART1_RX_Pin */
  GPIO_InitStruct.Pin = LPUART1_TX_Pin|LPUART1_RX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF12_LPUART1;
=======
  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitStruct.Pin       = GPIO_PIN_11 | GPIO_PIN_12;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF9_FDCAN1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin       = GPIO_PIN_5;
  GPIO_InitStruct.Mode      = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = 0;
>>>>>>> 88dd95f (Initial commit)
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
<<<<<<< HEAD

=======
void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
  if ((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET)
  {
    if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
    {
      Error_Handler();
    }

    rxDelayMs    = RxData[0];
    rxBlinkCount = RxData[1];
    newRxMsg     = 1;

    if (HAL_FDCAN_ActivateNotification(hfdcan, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
    {
      Error_Handler();
    }
  }
}
>>>>>>> 88dd95f (Initial commit)
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
<<<<<<< HEAD
  /* User can add his own implementation to report the HAL error return state */
=======
>>>>>>> 88dd95f (Initial commit)
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
<<<<<<< HEAD
=======

>>>>>>> 88dd95f (Initial commit)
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
<<<<<<< HEAD
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
=======
>>>>>>> 88dd95f (Initial commit)
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

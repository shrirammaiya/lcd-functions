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
#include "test.h"
#include "lcd.h"
#include "GUI.h"
#include "string.h"
#include "pic.h"

//extern const unsigned char IMAGE;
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

SPI_HandleTypeDef hspi2;
DMA_HandleTypeDef hdma_spi2_tx;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void TFT_WriteCommand(uint8_t cmd) {
    HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_RESET); // Command Mode
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET); // Select Chip
    HAL_SPI_Transmit(&hspi2, &cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET);   // Deselect
}

void TFT_WriteData(uint8_t data) {
    HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_SET);   // Data Mode
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET); // Select Chip
    HAL_SPI_Transmit(&hspi2, &data, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET);   // Deselect
}

void TFT_Reset(void) {
    HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(50);
    HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(120);
}

/* Minimal Universal Initialization (ST7735 / ST7789 / ILI9341 compatible) */
void TFT_Init_Basic(void) {
    TFT_Reset();

    TFT_WriteCommand(0x01); // Software Reset
    HAL_Delay(150);

    TFT_WriteCommand(0x11); // Sleep Out (Exit Sleep Mode)
    HAL_Delay(120);

    TFT_WriteCommand(0x3A); // Pixel Format Set
    TFT_WriteData(0x05);    // 16-bit color (RGB565)

    TFT_WriteCommand(0x29); // Display ON
    HAL_Delay(50);
}

/* Sets drawing window to full screen and streams color pixels */
void TFT_FillScreen(uint16_t color) {
    uint8_t high_byte = (color >> 8) & 0xFF;
    uint8_t low_byte = color & 0xFF;

    // Set Column Address (X: 0 to 239/319)
    TFT_WriteCommand(0x2A);
    TFT_WriteData(0x00);
    TFT_WriteData(0x00);
    TFT_WriteData(0x00);
    TFT_WriteData(0xEF); // 239

    // Set Page Address (Y: 0 to 319)
    TFT_WriteCommand(0x2B);
    TFT_WriteData(0x00);
    TFT_WriteData(0x00);
    TFT_WriteData(0x01);
    TFT_WriteData(0x3F); // 319

    // Write to RAM Command
    TFT_WriteCommand(0x2C);

    // Stream 320x240 pixels (76,800 total pixels, 2 bytes per pixel)
    HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_SET);   // Data mode
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET); // Keep CS LOW for speed

    uint8_t pixel_bytes[2] = {high_byte, low_byte};
    for (uint32_t i = 0; i < (320 * 240); i++) {
        HAL_SPI_Transmit(&hspi2, pixel_bytes, 2, HAL_MAX_DELAY);
    }

    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET);   // Deselect
}

void Raw_SendCmd(uint8_t cmd) {
    // 1. Pull DC LOW (Command Mode)
    HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_RESET);
    // 2. Pull CS LOW (Select Display)
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET);

    // 3. Send 1 Byte over SPI
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);

    // 4. Pull CS HIGH (Deselect)
    HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET);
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
  MX_DMA_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */


  //  TFT_Init_Basic();
  LCD_Init();          // Runs display init sequence
  LCD_direction(1);
  LCD_Clear(BLACK);    // Clears background to black
  //	HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_RESET);
//	HAL_Delay(100);
//	HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_SET);
//	HAL_Delay(100);
	/* 2. EXIT SLEEP */
//	  Raw_SendCmd(0x11); // Sleep Out
//	  HAL_Delay(120);


//	  		  Rotate_Test();
//  unsigned char msg[] = "Hello world";
//  DrawTestPage("Hello");
//  GUI_DrawPoint(200, 200, GREEN);
//  Gui_Drawbmp16(0, 0, gImage_qq);
  Pic_test();
//  LCD_ShowString(100, 100, 50, msg, 0);
//  Pic_test();
  POINT_COLOR = WHITE;

//  LCD_DrawFillRectangle(123, 286,186, 289);
//  LCD_DrawFillRectangle(190, 135, 193, 195);
//  LCD_DrawLine(190, 136, 219, 195);
//  LCD_DrawLine(190, 135, 218, 195);
//  LCD_DrawLine(190, 137, 220, 195);
//  LCD_DrawFillRectangle(218, 135, 193, 195);

  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED2);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_GPIO);
  const char msg[] = "A";
//  LCD_ShowString(100, 100, 100, msg, 1);
  //LCD_ShowChar(100, 100, BLUE, BACK_COLOR, 65, 16, 1);
  //LCD_ShowChar(110, 100, BLUE, BACK_COLOR, 70, 16, 0);
//  LCD_ShowChar(200, 100, BLUE, BACK_COLOR, 65, 17, 1);
//  English_Font_test();
//  HAL_Delay(100);
//  LCD_ShowString(10, 300, 30, msg, 1);
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  int state, old_state = 0;

  const unsigned char *p = &IMAGE;

  unsigned char cx = *(p+480*215*2 + 2*180);
  unsigned char cy = *(p+480*215*2 + 2*180+1);
  u16 clear_color = (cx<<8 | cy);
//  Gui_Drawbmp16(0, 0, 480, 320, IMAGE);
  while (1)
    {
  LCD_Draw_Large_Gear(185, 125, 'N', WHITE, 3);
  HAL_Delay(3000);
  LCD_Fill(181, 105, 234, 212, clear_color);
  HAL_Delay(500);
  LCD_Draw_Large_Gear(185, 125, 'D', GREEN, 3);
  HAL_Delay(3000);
  LCD_Fill(181, 105, 234, 212, clear_color);
  HAL_Delay(500);
  //	  LCD_DrawFillRectangle(0, 0, 300, 400);

      /* USER CODE BEGIN WHILE */


//	  main_test(); 		//����������
//	  			Test_Color();  		//��ˢ��������
//	  			Test_FillRec();		//GUI���λ�ͼ����
//	  			Test_Circle(); 		//GUI��Բ����
//	  			Test_Triangle();    //GUI�����λ�ͼ����
//	  			English_Font_test();//Ӣ������ʾ������
//	  			Chinese_Font_test();//��������ʾ������
//	  			Pic_test();			//ͼƬ��ʾʾ������
//	  Rotate_Test();
//	  if(DMA_EN){
//		  DMA_EN = 0;
//	  }
//	  else{
//		  DMA_EN = 1;
//	  }
//     // RED (0xF800)
//      TFT_FillScreen(0xF800);
//      HAL_Delay(1000);
//
//      // GREEN (0x07E0)
//      TFT_FillScreen(0x07E0);
//      HAL_Delay(1000);
//
//      // BLUE (0x001F)
//      TFT_FillScreen(0x001F);
//      HAL_Delay(1000);
//
//      // BLACK (0x0000)
//      TFT_FillScreen(0x0000);
//      HAL_Delay(1000);
//
//      // WHITE (0xFFFF)
//      TFT_FillScreen(0xFFFF);
//      HAL_Delay(1000);
	  // Turn Display OFF (Screen should go DARK/BLACK)
//	        Raw_SendCmd(0x28);
//	        HAL_Delay(1000);
//
//	        // Turn Display ON (Screen should go WHITE)
//	        Raw_SendCmd(0x29);
//	        HAL_Delay(1000);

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream4_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream4_IRQn);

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
  HAL_GPIO_WritePin(GPIOB, TFT_DC_Pin|TFT_RST_Pin|GPIO_PIN_12, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, TFT_CS_Pin|TFT_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : USART_TX_Pin USART_RX_Pin */
  GPIO_InitStruct.Pin = USART_TX_Pin|USART_RX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_DC_Pin */
  GPIO_InitStruct.Pin = TFT_DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(TFT_DC_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : TFT_RST_Pin TFT_CS_Pin PB12 TFT_LED_Pin */
  GPIO_InitStruct.Pin = TFT_RST_Pin|TFT_CS_Pin|GPIO_PIN_12|TFT_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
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

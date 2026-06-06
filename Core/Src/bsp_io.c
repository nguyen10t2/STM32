#include "main.h"
#include "stm32f4xx_hal.h"

/* Extern peripherals from main.c */
extern I2C_HandleTypeDef hi2c3;
extern SPI_HandleTypeDef hspi5;

/* LCD and Touch Control pins - Adjust if necessary */
/* For STM32F429I-DISCO:
   CS:  PC1
   WRX: PD13 (D/C)
*/
#define LCD_CS_PORT SPI5_NCS_GPIO_Port
#define LCD_CS_PIN  SPI5_NCS_Pin
#define LCD_WRX_PORT GPIOD
#define LCD_WRX_PIN  GPIO_PIN_13

/* missing variable in STM32TouchController.cpp */
uint8_t isRevD = 1; 

/**
  * @brief  Initializes the LCD IO.
  */
void LCD_IO_Init(void) 
{
  /* SPI5 and GPIOs are already initialized in main.c */
}

/**
  * @brief  Writes a register address to the LCD.
  */
void LCD_IO_WriteReg(uint8_t Reg) 
{
  HAL_GPIO_WritePin(LCD_WRX_PORT, LCD_WRX_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET);
  HAL_SPI_Transmit(&hspi5, &Reg, 1, 10);
  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET);
}

/**
  * @brief  Writes data to the LCD.
  */
void LCD_IO_WriteData(uint8_t Data) 
{
  HAL_GPIO_WritePin(LCD_WRX_PORT, LCD_WRX_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET);
  HAL_SPI_Transmit(&hspi5, &Data, 1, 10);
  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET);
}

/**
  * @brief  Reads data from the LCD.
  */
uint16_t LCD_IO_ReadData(void) 
{
  uint8_t data = 0;
  HAL_GPIO_WritePin(LCD_WRX_PORT, LCD_WRX_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET);
  HAL_SPI_Receive(&hspi5, &data, 1, 10);
  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET);
  return data;
}

/**
  * @brief  LCD Delay
  */
void LCD_Delay(uint32_t delay) 
{
  HAL_Delay(delay);
}

/* --- Touch Controller IO Functions (IOE) --- */

void IOE_Init(void) 
{
  /* I2C3 is already initialized in main.c */
}

void IOE_ITConfig(void) 
{
  /* Implement if touch interrupts are used */
}

void IOE_Delay(uint32_t delay) 
{
  HAL_Delay(delay);
}

void IOE_Write(uint8_t addr, uint8_t reg, uint8_t value) 
{
  HAL_I2C_Mem_Write(&hi2c3, addr, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, 100);
}

uint8_t IOE_Read(uint8_t addr, uint8_t reg) 
{
  uint8_t value = 0;
  HAL_I2C_Mem_Read(&hi2c3, addr, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, 100);
  return value;
}

uint16_t IOE_ReadMultiple(uint8_t addr, uint8_t reg, uint8_t *buffer, uint16_t length) 
{
  return HAL_I2C_Mem_Read(&hi2c3, addr, reg, I2C_MEMADD_SIZE_8BIT, buffer, length, 100);
}

void IOE_WriteMultiple(uint8_t addr, uint8_t reg, uint8_t *buffer, uint16_t length) 
{
  HAL_I2C_Mem_Write(&hi2c3, addr, reg, I2C_MEMADD_SIZE_8BIT, buffer, length, 100);
}

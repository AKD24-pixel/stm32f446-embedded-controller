/*
 * main.c
 *
 * STM32F446 Embedded Controller
 * I2C1 + SSD1306 Controller Test
 *
 */

#include "stm32f446xx.h"

#include "ssd1306_driver.h"
#include "ssd1306_ui.h"

#include "stm32f4xx_i2c_driver.h"
#include "stm32f4xx_gpio_driver.h"


/*
 * ================================================================
 * Peripheral Handles
 * ================================================================
 */

I2C_Handle_t I2C1Handle;

GPIO_Handle_t I2C1_SCL;
GPIO_Handle_t I2C1_SDA;

SSD1306_Handle_t OLED1;


/*
 * ================================================================
 * Controller UI State
 * ================================================================
 */

SSD1306_UI_State_t ControllerState;


/*
 * ================================================================
 * Main
 * ================================================================
 */

int main(void)
{
	/*
	 * ============================================================
	 * GPIOB CLOCK
	 * ============================================================
	 */

	GPIO_PeriClockControl(GPIOB, ENABLE);


	/*
	 * ============================================================
	 * I2C1 SCL CONFIGURATION
	 *
	 * PB8 -> I2C1_SCL
	 * AF4
	 * Open Drain
	 * High Speed
	 * No internal pull-up
	 *
	 * OLED module provides I2C pull-ups.
	 * ============================================================
	 */

	I2C1_SCL.pGPIOx = GPIOB;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinAltFunMode = 4;

	GPIO_Init(&I2C1_SCL);


	/*
	 * ============================================================
	 * I2C1 SDA CONFIGURATION
	 *
	 * PB9 -> I2C1_SDA
	 * AF4
	 * Open Drain
	 * High Speed
	 * No internal pull-up
	 * ============================================================
	 */

	I2C1_SDA.pGPIOx = GPIOB;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinAltFunMode = 4;

	GPIO_Init(&I2C1_SDA);


	/*
	 * ============================================================
	 * I2C1 CONFIGURATION
	 * ============================================================
	 */

	I2C1Handle.pI2Cx = I2C1;

	/*
	 * I2C clock speed = 100 kHz
	 */

	I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

	/*
	 * STM32 own address.
	 *
	 * Relevant when STM32 operates as an I2C slave.
	 */

	I2C1Handle.I2C_Config.I2C_DeviceAddress = 0x61;

	/*
	 * Enable ACK.
	 */

	I2C1Handle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE;

	/*
	 * Fast-mode duty cycle.
	 *
	 * Not used in Standard Mode.
	 */

	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;


	/*
	 * ============================================================
	 * INITIALIZE I2C1
	 * ============================================================
	 */

	I2C_Init(&I2C1Handle);


	/*
	 * ============================================================
	 * ENABLE I2C1 PERIPHERAL
	 * ============================================================
	 */

	I2C_PeripheralControl(I2C1, ENABLE);


	/*
	 * ============================================================
	 * SSD1306 CONFIGURATION
	 * ============================================================
	 */

	OLED1.pI2CHandle = &I2C1Handle;

	OLED1.I2CAddress = SSD1306_I2C_ADDRESS;

	OLED1.Width = SSD1306_WIDTH;

	OLED1.Height = SSD1306_HEIGHT;


	/*
	 * ============================================================
	 * INITIALIZE SSD1306
	 * ============================================================
	 */

	SSD1306_Init(&OLED1);


	/*
	 * ============================================================
	 * INITIALIZE UI
	 * ============================================================
	 */

	SSD1306_UI_Init(&OLED1);


	/*
	 * ============================================================
	 * INITIAL CONTROLLER STATE
	 * ============================================================
	 */

	ControllerState.Frequency = 2450;

	ControllerState.Bandwidth = 20;

	ControllerState.Channel = 5;

	ControllerState.RFEnabled = 0;


	/*
	 * ============================================================
	 * SEND CONTROLLER STATE TO UI
	 * ============================================================
	 */

	SSD1306_UI_SetState(&ControllerState);


	/*
	 * ============================================================
	 * DISPLAY HOME SCREEN
	 * ============================================================
	 */

	SSD1306_UI_ShowHomeScreen(&OLED1);


	/*
	 * ============================================================
	 * MAIN LOOP
	 * ============================================================
	 */

	while(1)
	{
	}
}

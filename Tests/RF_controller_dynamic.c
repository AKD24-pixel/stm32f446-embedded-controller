/*
 * main.c
 *
 * STM32F446 Embedded Controller
 *
 * Dynamic RF Controller UI Test
 *
 * I2C1 -> SSD1306 OLED
 *
 */

#include "stm32f446xx.h"

#include "ssd1306_driver.h"
#include "ssd1306_ui.h"
#include "ssd1306_text.h"
#include "ssd1306_graphics.h"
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
 * Delay Function
 *
 * Simple blocking delay for demonstration purposes.
 *
 * Not intended for accurate timing.
 * ================================================================
 */

void Delay(volatile uint32_t Count)
{
	while(Count--)
	{
		__asm volatile("nop");
	}
}


/*
 * ================================================================
 * Update Controller State
 *
 * Simulates changing RF controller parameters.
 * ================================================================
 */

void UpdateControllerState(void)
{
	/*
	 * ------------------------------------------------------------
	 * Frequency
	 *
	 * Increase by 10 MHz.
	 * ------------------------------------------------------------
	 */

	ControllerState.Frequency += 10;


	/*
	 * Reset frequency after reaching 2500 MHz.
	 */

	if(ControllerState.Frequency > 2500)
	{
		ControllerState.Frequency = 2400;
	}


	/*
	 * ------------------------------------------------------------
	 * Channel
	 *
	 * Cycle from channel 1 to channel 10.
	 * ------------------------------------------------------------
	 */

	ControllerState.Channel++;


	if(ControllerState.Channel > 10)
	{
		ControllerState.Channel = 1;
	}


	/*
	 * ------------------------------------------------------------
	 * Bandwidth
	 *
	 * Cycle through:
	 *
	 * 10 MHz
	 * 20 MHz
	 * 40 MHz
	 * ------------------------------------------------------------
	 */

	if(ControllerState.Bandwidth == 10)
	{
		ControllerState.Bandwidth = 20;
	}

	else if(ControllerState.Bandwidth == 20)
	{
		ControllerState.Bandwidth = 40;
	}

	else
	{
		ControllerState.Bandwidth = 10;
	}


	/*
	 * ------------------------------------------------------------
	 * RF Status
	 *
	 * Toggle ON/OFF.
	 * ------------------------------------------------------------
	 */

	ControllerState.RFEnabled =
			!ControllerState.RFEnabled;
}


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

	I2C1_SCL.GPIO_PinConfig.GPIO_PinNumber =
			GPIO_PIN_NO_8;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinMode =
			GPIO_MODE_ALTFN;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinSpeed =
			GPIO_SPEED_HIGH;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinPuPdControl =
			GPIO_NO_PUPD;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinOPType =
			GPIO_OP_TYPE_OD;

	I2C1_SCL.GPIO_PinConfig.GPIO_PinAltFunMode =
			4;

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

	I2C1_SDA.GPIO_PinConfig.GPIO_PinNumber =
			GPIO_PIN_NO_9;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinMode =
			GPIO_MODE_ALTFN;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinSpeed =
			GPIO_SPEED_HIGH;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinPuPdControl =
			GPIO_NO_PUPD;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinOPType =
			GPIO_OP_TYPE_OD;

	I2C1_SDA.GPIO_PinConfig.GPIO_PinAltFunMode =
			4;

	GPIO_Init(&I2C1_SDA);


	/*
	 * ============================================================
	 * I2C1 CONFIGURATION
	 * ============================================================
	 */

	I2C1Handle.pI2Cx = I2C1;


	/*
	 * I2C clock speed = 100 kHz.
	 */

	I2C1Handle.I2C_Config.I2C_SCLSpeed =
			I2C_SCL_SPEED_SM;


	/*
	 * STM32 own address.
	 *
	 * Relevant when STM32 operates as an I2C slave.
	 */

	I2C1Handle.I2C_Config.I2C_DeviceAddress =
			0x61;


	/*
	 * Enable ACK.
	 */

	I2C1Handle.I2C_Config.I2C_AckControl =
			I2C_ACK_ENABLE;


	/*
	 * Fast-mode duty cycle.
	 *
	 * Not used in Standard Mode.
	 */

	I2C1Handle.I2C_Config.I2C_FMDutyCycle =
			I2C_FM_DUTY_2;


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
	 * FINAL SSD1306 INTEGRATION TEST
	 * ============================================================
	 */

	int16_t BallX = 10;
	int16_t BallY = 55;

	int8_t BallDX = 1;
	int8_t BallDY = 1;

	uint16_t Temperature = 25;
	uint8_t Humidity = 65;

	uint8_t FrameCount = 0;


	/*
	 * ============================================================
	 * MAIN LOOP
	 * ============================================================
	 */

	while(1)
	{
	    /*
	     * Clear framebuffer
	     */

	    SSD1306_Clear(&OLED1);


	    /*
	     * ========================================================
	     * TITLE
	     *
	     * Tests lowercase input conversion.
	     * ========================================================
	     */

	    SSD1306_WriteStringAt(
	            &OLED1,
	            8,
	            2,
	            "embedded controller");


	    /*
	     * ========================================================
	     * TITLE SEPARATOR
	     * ========================================================
	     */

	    SSD1306_DrawLine(
	            &OLED1,
	            0,
	            11,
	            127,
	            11);


	    /*
	     * ========================================================
	     * TEMPERATURE
	     * ========================================================
	     */

	    SSD1306_WriteStringAt(
	            &OLED1,
	            2,
	            14,
	            "TEMP:");


	    SSD1306_SetCursor(
	            &OLED1,
	            38,
	            14);


	    SSD1306_WriteUInt(
	            &OLED1,
	            Temperature);


	    SSD1306_WriteDegreeSymbol(
	            &OLED1);


	    SSD1306_WriteChar(
	            &OLED1,
	            'C');


	    /*
	     * ========================================================
	     * HUMIDITY
	     * ========================================================
	     */

	    SSD1306_WriteStringAt(
	            &OLED1,
	            2,
	            24,
	            "HUM: 65%");


	    /*
	     * ========================================================
	     * VOLTAGE
	     *
	     * Tests + and .
	     * ========================================================
	     */

	    SSD1306_WriteStringAt(
	            &OLED1,
	            2,
	            34,
	            "VOLT: +12.5V");


	    /*
	     * ========================================================
	     * MODE
	     *
	     * Tests /
	     * ========================================================
	     */

	    SSD1306_WriteStringAt(
	            &OLED1,
	            2,
	            44,
	            "MODE: ON/OFF");


	    /*
	     * ========================================================
	     * FAULT
	     *
	     * Tests #
	     * ========================================================
	     */

	    SSD1306_WriteStringAt(
	            &OLED1,
	            2,
	            54,
	            "FAULT #03");


	    /*
	     * ========================================================
	     * STATUS GRAPHICS
	     *
	     * Rectangle + Circle
	     * ========================================================
	     */

	    SSD1306_DrawRectangle(
	            &OLED1,
	            92,
	            22,
	            30,
	            25);


	    SSD1306_DrawCircle(
	            &OLED1,
	            107,
	            34,
	            7);


	    /*
	     * ========================================================
	     * UPDATE DISPLAY
	     * ========================================================
	     */

	    SSD1306_Update(&OLED1);


	    /*
	     * ========================================================
	     * UPDATE SIMULATED VALUES
	     * ========================================================
	     */

	    FrameCount++;


	    if(FrameCount >= 50)
	    {
	        FrameCount = 0;

	        Temperature++;

	        if(Temperature > 30)
	        {
	            Temperature = 25;
	        }


	        Humidity++;

	        if(Humidity > 70)
	        {
	            Humidity = 65;
	        }
	    }


	    /*
	     * ========================================================
	     * TEMPORARY SOFTWARE DELAY
	     * ========================================================
	     */

	    for(volatile uint32_t i = 0;
	        i < 100000;
	        i++)
	    {
	    }
	}


	/*
	 * This will never be reached because of while(1),
	 * but main() still needs its final closing brace.
	 */

	return 0;

	}

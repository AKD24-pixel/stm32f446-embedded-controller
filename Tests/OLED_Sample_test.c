/*
 * main.c
 *
 *  Created on: Aug 29, 2026
 *      Author: Aryan
 */


#include "stm32f446xx.h"

#include "stm32f4xx_gpio_driver.h"
#include "stm32f4xx_i2c_driver.h"
#include "ssd1306_driver.h"
#include "ssd1306_framebuffer.h"

#define OLED_I2C_ADDRESS     0x3C

I2C_Handle_t I2C1Handle;

SSD1306_Handle_t OLED1;


/* ================================================================
 * Delay
 * ================================================================ */

static void delay(void)
{
    for (volatile uint32_t i = 0; i < 500000; i++);
}


/* ================================================================
 * I2C1 GPIO Configuration
 *
 * PB8  -> I2C1_SCL
 * PB9  -> I2C1_SDA
 * ================================================================ */

static void I2C1_GPIO_Init(void)
{
    GPIO_Handle_t I2CPins;

    I2CPins.pGPIOx = GPIOB;

    I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
    I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;

    /* SCL -> PB8 */
    I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;
    GPIO_Init(&I2CPins);

    /* SDA -> PB9 */
    I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_9;
    GPIO_Init(&I2CPins);
}


/* ================================================================
 * I2C1 Configuration
 * ================================================================ */

static void I2C1_Init(void)
{
    I2C1Handle.pI2Cx = I2C1;

    I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;
    I2C1Handle.I2C_Config.I2C_DeviceAddress = 0;
    I2C1Handle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE;
    I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;

    I2C_Init(&I2C1Handle);
}


/* ================================================================
 * Main
 * ================================================================ */

int main(void)
{
    /*
     * 1. Configure I2C GPIO pins
     */
    I2C1_GPIO_Init();


    /*
     * 2. Configure I2C peripheral
     */
    I2C1_Init();


    /*
     * 3. Enable I2C peripheral
     */
    I2C_PeripheralControl(I2C1, ENABLE);


    /*
     * Give OLED time to power up
     */
    delay();


    /*
     * 4. Configure OLED handle
     */
    OLED1.pI2CHandle = &I2C1Handle;

    OLED1.I2CAddress = OLED_I2C_ADDRESS;

    OLED1.Width = 128;
    OLED1.Height = 64;


    /*
     * 5. Initialize OLED
     */


    SSD1306_Init(&OLED1);

    /*
     * Fill the ENTIRE framebuffer with zeros.
     */
    for (uint16_t i = 0; i < SSD1306_FRAMEBUFFER_SIZE; i++)
    {
        OLED1.FrameBuffer[i] = 0xFF;
    }

    /*
     * Send framebuffer once.
     */
    SSD1306_FrameBufferUpdate(&OLED1);

    while (1)
    {


    }
}

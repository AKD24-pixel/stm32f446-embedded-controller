/*
 * ssd1306_driver.c
 *
 * Created on: Aug 24, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 * SSD1306 OLED Display Driver
 */

#include "ssd1306_driver.h"
#include "ssd1306_framebuffer.h"


/*
 * ================================================================
 * Private Function Prototypes
 * ================================================================
 */

static void SSD1306_SendCommandList(SSD1306_Handle_t *pSSD1306,
                                    const uint8_t *pCommands,
                                    uint32_t Len);


/*
 * ================================================================
 * SSD1306_SendCommand
 * ================================================================
 */

void SSD1306_SendCommand(SSD1306_Handle_t *pSSD1306,
                         uint8_t Command)
{
    uint8_t data[2];

    if(pSSD1306 == 0)
    {
        return;
    }

    data[0] = SSD1306_CONTROL_COMMAND;
    data[1] = Command;

    I2C_MasterSendData(pSSD1306->pI2CHandle,
                       data,
                       2,
                       pSSD1306->I2CAddress,
                       I2C_DISABLE_SR);
}


/*
 * ================================================================
 * SSD1306_SendCommandList
 * ================================================================
 */

static void SSD1306_SendCommandList(SSD1306_Handle_t *pSSD1306,
                                    const uint8_t *pCommands,
                                    uint32_t Len)
{
    uint8_t data[129];

    if(pSSD1306 == 0)
    {
        return;
    }

    if(pCommands == 0)
    {
        return;
    }

    if(Len > 128)
    {
        return;
    }

    data[0] = SSD1306_CONTROL_COMMAND;

    for(uint32_t i = 0; i < Len; i++)
    {
        data[i + 1] = pCommands[i];
    }

    I2C_MasterSendData(pSSD1306->pI2CHandle,
                       data,
                       Len + 1,
                       pSSD1306->I2CAddress,
                       I2C_DISABLE_SR);
}


/*
 * ================================================================
 * SSD1306_SendData
 * ================================================================
 */

void SSD1306_SendData(SSD1306_Handle_t *pSSD1306,
                      uint8_t *pData,
                      uint32_t Len)
{
    uint8_t data[129];

    if(pSSD1306 == 0)
    {
        return;
    }

    if(pData == 0)
    {
        return;
    }

    if(Len > 128)
    {
        return;
    }

    data[0] = SSD1306_CONTROL_DATA;

    for(uint32_t i = 0; i < Len; i++)
    {
        data[i + 1] = pData[i];
    }

    I2C_MasterSendData(pSSD1306->pI2CHandle,
                       data,
                       Len + 1,
                       pSSD1306->I2CAddress,
                       I2C_DISABLE_SR);
}


/*
 * ================================================================
 * SSD1306_DisplayOff
 * ================================================================
 */

void SSD1306_DisplayOff(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SendCommand(pSSD1306, 0xAE);
}


/*
 * ================================================================
 * SSD1306_DisplayOn
 * ================================================================
 */

void SSD1306_DisplayOn(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SendCommand(pSSD1306, 0xAF);
}


/*
 * ================================================================
 * SSD1306_Clear
 * ================================================================
 */

void SSD1306_Clear(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_FrameBufferClear(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_Fill
 * ================================================================
 */

void SSD1306_Fill(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_FrameBufferFill(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_Update
 * ================================================================
 */

void SSD1306_Update(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_FrameBufferUpdate(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_Init
 * ================================================================
 */

void SSD1306_Init(SSD1306_Handle_t *pSSD1306)
{
    static const uint8_t initCommands[] =
    {
        0xAE,

        0xD5,
        0x80,

        0xA8,
        0x3F,

        0xD3,
        0x00,

        0x40,

        0x8D,
        0x14,

        0x20,
        0x00,

        0xA1,

        0xC8,

        0xDA,
        0x12,

        0x81,
        0xCF,

        0xD9,
        0xF1,

        0xDB,
        0x40,

        0xA4,

        0xA6,

        0xAF
    };

    if(pSSD1306 == 0)
    {
        return;
    }

    if(pSSD1306->Width == 0)
    {
        pSSD1306->Width = SSD1306_WIDTH;
    }

    if(pSSD1306->Height == 0)
    {
        pSSD1306->Height = SSD1306_HEIGHT;
    }

    if(pSSD1306->I2CAddress == 0)
    {
        pSSD1306->I2CAddress = SSD1306_I2C_ADDRESS;
    }

    SSD1306_FrameBufferInit(pSSD1306);

    pSSD1306->CursorX = 0;
    pSSD1306->CursorY = 0;

    SSD1306_SendCommandList(pSSD1306,
                            initCommands,
                            sizeof(initCommands));
}


/*
 * ================================================================
 * SSD1306_SetContrast
 * ================================================================
 */

void SSD1306_SetContrast(SSD1306_Handle_t *pSSD1306,
                         uint8_t Contrast)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SendCommand(pSSD1306, 0x81);
    SSD1306_SendCommand(pSSD1306, Contrast);
}


/*
 * ================================================================
 * SSD1306_SetInvert
 * ================================================================
 */

void SSD1306_SetInvert(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SendCommand(pSSD1306, 0xA7);
}


/*
 * ================================================================
 * SSD1306_SetNormal
 * ================================================================
 */

void SSD1306_SetNormal(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SendCommand(pSSD1306, 0xA6);
}

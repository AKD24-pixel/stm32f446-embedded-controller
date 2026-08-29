/*
 * ssd1306_framebuffer.c
 *
 * Created on: Aug 28, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 * SSD1306 Framebuffer Implementation
 *
 */

#include "ssd1306_framebuffer.h"


/*
 * ================================================================
 * SSD1306_FrameBufferInit
 * ================================================================
 *
 * Initialize the framebuffer.
 *
 * The framebuffer represents the complete SSD1306 display RAM.
 *
 */

void SSD1306_FrameBufferInit(SSD1306_Handle_t *pSSD1306)
{
    SSD1306_FrameBufferClear(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_FrameBufferClear
 * ================================================================
 *
 * Clear the framebuffer.
 *
 * Every pixel is turned OFF.
 *
 */

void SSD1306_FrameBufferClear(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    for(uint16_t i = 0;
        i < SSD1306_FRAMEBUFFER_SIZE;
        i++)
    {
        pSSD1306->FrameBuffer[i] = 0x00U;
    }
}


/*
 * ================================================================
 * SSD1306_FrameBufferFill
 * ================================================================
 *
 * Fill the framebuffer.
 *
 * Every pixel is turned ON.
 *
 */

void SSD1306_FrameBufferFill(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    for(uint16_t i = 0;
        i < SSD1306_FRAMEBUFFER_SIZE;
        i++)
    {
        pSSD1306->FrameBuffer[i] = 0xFFU;
    }
}


/*
 * ================================================================
 * SSD1306_FrameBufferSetPixel
 * ================================================================
 *
 * Modify one pixel in the framebuffer.
 *
 */

void SSD1306_FrameBufferSetPixel(SSD1306_Handle_t *pSSD1306,
                                 uint8_t X,
                                 uint8_t Y,
                                 uint8_t State)
{
    uint16_t index;
    uint8_t bit;

    if(pSSD1306 == 0)
    {
        return;
    }

    if(X >= pSSD1306->Width)
    {
        return;
    }

    if(Y >= pSSD1306->Height)
    {
        return;
    }

    /*
     * SSD1306 framebuffer organization:
     *
     * Page = Y / 8
     *
     * Index = Page * Width + X
     */

    index = ((uint16_t)(Y / 8U) *
             pSSD1306->Width) + X;

    /*
     * Select pixel bit inside the page byte.
     */

    bit = (uint8_t)(1U << (Y % 8U));

    if(State == SSD1306_PIXEL_ON)
    {
        pSSD1306->FrameBuffer[index] |= bit;
    }
    else if(State == SSD1306_PIXEL_OFF)
    {
        pSSD1306->FrameBuffer[index] &= (uint8_t)(~bit);
    }
    else if(State == SSD1306_PIXEL_INVERT)
    {
        pSSD1306->FrameBuffer[index] ^= bit;
    }
}


/*
 * ================================================================
 * SSD1306_FrameBufferGetPixel
 * ================================================================
 *
 * Read one pixel from the framebuffer.
 *
 */

uint8_t SSD1306_FrameBufferGetPixel(SSD1306_Handle_t *pSSD1306,
                                    uint8_t X,
                                    uint8_t Y)
{
    uint16_t index;
    uint8_t bit;

    if(pSSD1306 == 0)
    {
        return SSD1306_PIXEL_OFF;
    }

    if(X >= pSSD1306->Width)
    {
        return SSD1306_PIXEL_OFF;
    }

    if(Y >= pSSD1306->Height)
    {
        return SSD1306_PIXEL_OFF;
    }

    index = ((uint16_t)(Y / 8U) *
             pSSD1306->Width) + X;

    bit = (uint8_t)(1U << (Y % 8U));

    if((pSSD1306->FrameBuffer[index] & bit) != 0U)
    {
        return SSD1306_PIXEL_ON;
    }

    return SSD1306_PIXEL_OFF;
}


/*
 * ================================================================
 * SSD1306_FrameBufferUpdate
 * ================================================================
 *
 * Transfer the complete framebuffer to the SSD1306.
 *
 */

void SSD1306_FrameBufferUpdate(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    /*
     * Set column address:
     *
     * Start = 0
     * End   = 127
     */

    SSD1306_SendCommand(pSSD1306, 0x21);
    SSD1306_SendCommand(pSSD1306, 0x00);
    SSD1306_SendCommand(pSSD1306, 0x7F);


    /*
     * Set page address:
     *
     * Start = 0
     * End   = 7
     */

    SSD1306_SendCommand(pSSD1306, 0x22);
    SSD1306_SendCommand(pSSD1306, 0x00);
    SSD1306_SendCommand(pSSD1306, 0x07);


    /*
     * Send the framebuffer one page at a time.
     *
     * Each page contains Width bytes.
     */

    for(uint8_t page = 0;
        page < SSD1306_PAGES;
        page++)
    {
        SSD1306_SendData(
            pSSD1306,
            &pSSD1306->FrameBuffer[
                (uint16_t)page * pSSD1306->Width
            ],
            pSSD1306->Width
        );
    }
}


/*
 * ================================================================
 * SSD1306_FrameBufferWritePage
 * ================================================================
 *
 * Overwrite an entire SSD1306 page in the framebuffer.
 *
 */

void SSD1306_FrameBufferWritePage(
    SSD1306_Handle_t *pSSD1306,
    uint8_t Page,
    const uint8_t *pPageBuffer)
{
    uint16_t targetIndex;

    if((pSSD1306 == 0) ||
       (pPageBuffer == 0))
    {
        return;
    }

    if(Page >= SSD1306_PAGES)
    {
        return;
    }

    /*
     * Each SSD1306 page contains Width bytes.
     */

    targetIndex =
        (uint16_t)Page * pSSD1306->Width;


    /*
     * Copy the supplied page into the framebuffer.
     */

    for(uint16_t x = 0;
        x < pSSD1306->Width;
        x++)
    {
        pSSD1306->FrameBuffer[targetIndex + x] =
            pPageBuffer[x];
    }
}

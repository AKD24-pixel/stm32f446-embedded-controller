/*
 * ssd1306_framebuffer.c
 *
 *  Created on: Aug 28, 2026
 *      Author: Aryan
 *
 * 	STM32F446 Embedded Controller
 * 	SSD1306 Framebuffer Implementation
 *
 */

#include <stm32f446xx.h>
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
 * 128 x 64 display:
 *
 *     128 x 64 / 8 = 1024 bytes
 *
 * The framebuffer is cleared during initialization.
 *
 */

void SSD1306_FrameBufferInit(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	for(uint16_t i = 0; i < SSD1306_FRAMEBUFFER_SIZE; i++)
	{
		pSSD1306->FrameBuffer[i] = 0x00;
	}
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
 * Note:
 *
 * This only modifies the framebuffer.
 *
 * The OLED is updated when SSD1306_Update()
 * is called.
 *
 */

void SSD1306_FrameBufferClear(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	for(uint16_t i = 0; i < SSD1306_FRAMEBUFFER_SIZE; i++)
	{
		pSSD1306->FrameBuffer[i] = 0x00;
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

	for(uint16_t i = 0; i < SSD1306_FRAMEBUFFER_SIZE; i++)
	{
		pSSD1306->FrameBuffer[i] = 0xFF;
	}
}


/*
 * ================================================================
 * SSD1306_FrameBufferSetPixel
 * ================================================================
 *
 * Modify one pixel in the framebuffer.
 *
 * SSD1306 display memory is organized into pages.
 *
 * Each page contains 8 vertical pixels.
 *
 * Pixel location:
 *
 *     X = 0 ... 127
 *     Y = 0 ... 63
 *
 * Byte index:
 *
 *     (Y / 8) * WIDTH + X
 *
 * Bit position:
 *
 *     Y % 8
 *
 */

void SSD1306_FrameBufferSetPixel(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t State)
{
	uint16_t index;

	uint8_t bit;


	if(pSSD1306 == 0)
	{
		return;
	}


	/*
	 * Check X coordinate.
	 */
	if(X >= pSSD1306->Width)
	{
		return;
	}


	/*
	 * Check Y coordinate.
	 */
	if(Y >= pSSD1306->Height)
	{
		return;
	}


	/*
	 * Calculate framebuffer byte.
	 *
	 * Each page contains WIDTH bytes.
	 */
	index = (Y / 8) * pSSD1306->Width + X;


	/*
	 * Calculate bit inside the byte.
	 */
	bit = 1 << (Y % 8);


	/*
	 * Modify the requested pixel.
	 */
	if(State == SSD1306_PIXEL_ON)
	{
		pSSD1306->FrameBuffer[index] |= bit;
	}
	else if(State == SSD1306_PIXEL_OFF)
	{
		pSSD1306->FrameBuffer[index] &= ~bit;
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
 * Returns:
 *
 *     1 -> Pixel ON
 *     0 -> Pixel OFF
 *
 */

uint8_t SSD1306_FrameBufferGetPixel(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y)
{
	uint16_t index;

	uint8_t bit;


	if(pSSD1306 == 0)
	{
		return SSD1306_PIXEL_OFF;
	}


	/*
	 * Check X coordinate.
	 */
	if(X >= pSSD1306->Width)
	{
		return SSD1306_PIXEL_OFF;
	}


	/*
	 * Check Y coordinate.
	 */
	if(Y >= pSSD1306->Height)
	{
		return SSD1306_PIXEL_OFF;
	}


	/*
	 * Calculate framebuffer byte.
	 */
	index = (Y / 8) * pSSD1306->Width + X;


	/*
	 * Calculate bit inside the byte.
	 */
	bit = 1 << (Y % 8);


	/*
	 * Return pixel state.
	 */
	if(pSSD1306->FrameBuffer[index] & bit)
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
 * Send the complete framebuffer to the SSD1306.
 *
 * The framebuffer is organized as:
 *
 *     8 pages x 128 columns
 *
 * Each page is transferred independently.
 *
 */
void SSD1306_FrameBufferUpdate(SSD1306_Handle_t *pSSD1306)
{
    if (pSSD1306 == NULL)
    {
        return;
    }

    /*
     * Set Column Address
     *
     * Start: 0
     * End:   127
     */

    SSD1306_SendCommand(pSSD1306, 0x21);
    SSD1306_SendCommand(pSSD1306, 0x00);
    SSD1306_SendCommand(pSSD1306, 0x7F);


    /*
     * Set Page Address
     *
     * Start: 0
     * End:   7
     */

    SSD1306_SendCommand(pSSD1306, 0x22);
    SSD1306_SendCommand(pSSD1306, 0x00);
    SSD1306_SendCommand(pSSD1306, 0x07);


    /*
     * Send the complete framebuffer.
     *
     * The current SSD1306_SendData() supports
     * a maximum of 128 bytes per transaction,
     * so send the framebuffer in 8 chunks.
     */

    for (uint8_t page = 0; page < SSD1306_PAGES; page++)
    {
        SSD1306_SendData(
            pSSD1306,
            &pSSD1306->FrameBuffer[page * SSD1306_WIDTH],
            SSD1306_WIDTH
        );
    }
}

/*
 * ================================================================
 * SSD1306_FrameBufferWritePage
 * ================================================================
 *
 * Overwrites an entire single page inside the internal framebuffer.
 *
 */
void SSD1306_FrameBufferWritePage(SSD1306_Handle_t *pSSD1306, uint8_t Page, uint8_t *pPageBuffer)
{
	if((pSSD1306 == 0) || (pPageBuffer == 0))
	{
		return;
	}

	if(Page >= SSD1306_PAGES)
	{
		return;
	}

	/* Calculate the offset inside the FrameBuffer array */
	uint16_t targetIndex = Page * pSSD1306->Width;

	/* Copy the display columns into the framebuffer memory zone */
	for(uint16_t x = 0; x < pSSD1306->Width; x++)
	{
		pSSD1306->FrameBuffer[targetIndex + x] = pPageBuffer[x];
	}
}


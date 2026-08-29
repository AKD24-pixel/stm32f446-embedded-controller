/*
 * ssd1306_framebuffer.h
 *
 * Created on: Aug 28, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 * SSD1306 Framebuffer API
 *
 */

#ifndef INC_SSD1306_FRAMEBUFFER_H_
#define INC_SSD1306_FRAMEBUFFER_H_

#include "ssd1306_driver.h"


/*
 * ================================================================
 * Framebuffer APIs
 * ================================================================
 */

/*
 * Initialize the framebuffer.
 */

void SSD1306_FrameBufferInit(SSD1306_Handle_t *pSSD1306);


/*
 * Clear the framebuffer.
 */

void SSD1306_FrameBufferClear(SSD1306_Handle_t *pSSD1306);


/*
 * Fill the framebuffer.
 */

void SSD1306_FrameBufferFill(SSD1306_Handle_t *pSSD1306);


/*
 * Set a pixel in the framebuffer.
 *
 * X:
 *     Horizontal pixel coordinate.
 *
 * Y:
 *     Vertical pixel coordinate.
 *
 * State:
 *     SSD1306_PIXEL_ON
 *     SSD1306_PIXEL_OFF
 */

void SSD1306_FrameBufferSetPixel(SSD1306_Handle_t *pSSD1306,
                                 uint8_t X,
                                 uint8_t Y,
                                 uint8_t State);


/*
 * Get the state of a pixel from the framebuffer.
 *
 * Returns:
 *
 *     SSD1306_PIXEL_ON
 *     SSD1306_PIXEL_OFF
 */

uint8_t SSD1306_FrameBufferGetPixel(SSD1306_Handle_t *pSSD1306,
                                    uint8_t X,
                                    uint8_t Y);


/*
 * Write an entire SSD1306 page into the framebuffer.
 *
 * Page:
 *     SSD1306 page number.
 *
 * pPageBuffer:
 *     Pointer to a buffer containing SSD1306_WIDTH bytes.
 */

void SSD1306_FrameBufferWritePage(SSD1306_Handle_t *pSSD1306,
                                  uint8_t Page,
                                  const uint8_t *pPageBuffer);


/*
 * Transfer the complete framebuffer to the SSD1306 display.
 */

void SSD1306_FrameBufferUpdate(SSD1306_Handle_t *pSSD1306);


#endif /* INC_SSD1306_FRAMEBUFFER_H_ */

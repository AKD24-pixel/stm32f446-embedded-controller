/*
 * ssd1306_framebuffer.h
 *
 *  Created on: Aug 28, 2026
 *      Author: Aryan
 *
 * 	STM32F446 Embedded Controller
 * 	SSD1306 Framebuffer API
 *
 */

#ifndef INC_SSD1306_FRAMEBUFFER_H_
#define INC_SSD1306_FRAMEBUFFER_H_

#include "ssd1306_driver.h"


/*
 * ================================================================
 * Framebuffer Size
 * ================================================================
 */

#define SSD1306_FRAMEBUFFER_SIZE (SSD1306_WIDTH * SSD1306_HEIGHT / 8)


/*
 * ================================================================
 * Framebuffer APIs
 * ================================================================
 */


/*
 * Initialize framebuffer.
 */
void SSD1306_FrameBufferInit(SSD1306_Handle_t *pSSD1306);


/*
 * Clear framebuffer.
 */
void SSD1306_FrameBufferClear(SSD1306_Handle_t *pSSD1306);


/*
 * Fill framebuffer.
 */
void SSD1306_FrameBufferFill(SSD1306_Handle_t *pSSD1306);


/*
 * Set framebuffer pixel.
 */
void SSD1306_FrameBufferSetPixel(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t State);


/*
 * Get framebuffer pixel.
 */
uint8_t SSD1306_FrameBufferGetPixel(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y);


/*
 * Send framebuffer to SSD1306.
 */
void SSD1306_FrameBufferUpdate(SSD1306_Handle_t *pSSD1306);

/*
 * Write an entire page (128 columns) into the framebuffer.
 */
void SSD1306_FrameBufferWritePage(SSD1306_Handle_t *pSSD1306, uint8_t Page, uint8_t *pPageBuffer);


#endif /* INC_SSD1306_FRAMEBUFFER_H_ */

/*
 * ssd1306_graphics.h
 *
 *  Created on: Aug 28, 2026
 *      Author: Aryan
 *
 *  STM32F446 Embedded Controller
 * 	SSD1306 Graphics API
 */

#ifndef INC_SSD1306_GRAPHICS_H_
#define INC_SSD1306_GRAPHICS_H_

#include "ssd1306_driver.h"



/*
 * ================================================================
 * Pixel State
 * ================================================================
 */

#define SSD1306_PIXEL_OFF    0
#define SSD1306_PIXEL_ON     1
#define SSD1306_PIXEL_INVERT 2

/*
 * ================================================================
 * Graphics APIs
 * ================================================================
 */


/*
 * Pixel
 */
void SSD1306_DrawPixel(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t State);


/*
 * Line
 */
void SSD1306_DrawLine(SSD1306_Handle_t *pSSD1306,
                      int16_t X1,
                      int16_t Y1,
                      int16_t X2,
                      int16_t Y2);

/*
 * Rectangle
 */
void SSD1306_DrawRectangle(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);

void SSD1306_FillRectangle(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);


/*
 * Circle
 */
void SSD1306_DrawCircle(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t Radius);

void SSD1306_FillCircle(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t Radius);


/*
 * Bitmap
 */
void SSD1306_DrawBitmap(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, const uint8_t *pBitmap, uint8_t Width, uint8_t Height);


#endif /* INC_SSD1306_GRAPHICS_H_ */

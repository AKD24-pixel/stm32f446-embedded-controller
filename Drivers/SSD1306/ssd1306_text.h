/*
 * ssd1306_text.h
 *
 * Created on: Aug 28, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 *
 * SSD1306 Text Rendering APIs
 *
 */

#ifndef INC_SSD1306_TEXT_H_
#define INC_SSD1306_TEXT_H_

#include "ssd1306_driver.h"
#include "ssd1306_font.h"


/*
 * ================================================================
 * Cursor Control
 * ================================================================
 */

/*
 * Set the text cursor position.
 *
 * X:
 *     Horizontal pixel position.
 *
 * Y:
 *     Vertical pixel position.
 *
 */

void SSD1306_SetCursor(SSD1306_Handle_t *pSSD1306,
                       int16_t X,
                       int16_t Y);


/*
 * ================================================================
 * Character and String Rendering
 * ================================================================
 */

/*
 * Draw a single character at the current cursor position.
 *
 */

void SSD1306_WriteChar(SSD1306_Handle_t *pSSD1306,
                       char Character);


/*
 * Draw a string starting from the current cursor position.
 *
 */

void SSD1306_WriteString(SSD1306_Handle_t *pSSD1306,
                         const char *pString);


/*
 * Draw a string at a specific pixel position.
 *
 */

void SSD1306_WriteStringAt(SSD1306_Handle_t *pSSD1306,
                           int16_t X,
                           int16_t Y,
                           const char *pString);


/*
 * Draw a horizontally centered string.
 *
 * Y:
 *     Vertical pixel position.
 *
 */

void SSD1306_WriteStringCentered(SSD1306_Handle_t *pSSD1306,
                                 int16_t Y,
                                 const char *pString);


/*
 * Draw a degree symbol at the current cursor position.
 */

void SSD1306_WriteDegreeSymbol(
        SSD1306_Handle_t *pSSD1306);




/*
 * ================================================================
 * Numeric Rendering
 * ================================================================
 */

/*
 * Draw an unsigned integer at the current cursor position.
 *
 */

void SSD1306_WriteUInt(SSD1306_Handle_t *pSSD1306,
                       uint32_t Value);


/*
 * Draw a signed integer at the current cursor position.
 *
 */

void SSD1306_WriteInt(SSD1306_Handle_t *pSSD1306,
                      int32_t Value);


/*
 * Draw an unsigned integer at a specific pixel position.
 *
 */

void SSD1306_WriteUIntAt(SSD1306_Handle_t *pSSD1306,
                         int16_t X,
                         int16_t Y,
                         uint32_t Value);


/*
 * Draw a signed integer at a specific pixel position.
 *
 */

void SSD1306_WriteIntAt(SSD1306_Handle_t *pSSD1306,
                        int16_t X,
                        int16_t Y,
                        int32_t Value);


/*
 * ================================================================
 * Text Utilities
 * ================================================================
 */

/*
 * Get the width of a string in pixels.
 *
 */

uint16_t SSD1306_GetTextWidth(const char *pString);


/*
 * Clear the display framebuffer.
 *
 * Since text and graphics share the same framebuffer,
 * this clears all framebuffer contents.
 *
 */

void SSD1306_ClearText(SSD1306_Handle_t *pSSD1306);


/*
 * Draw a string using column and page coordinates.
 *
 * Column:
 *     Horizontal pixel position.
 *
 * Page:
 *     SSD1306 page number.
 *
 */

void SSD1306_DrawStringAtColumn(SSD1306_Handle_t *pSSD1306,
                                int16_t Column,
                                uint8_t Page,
                                const char *pString);



#endif /* INC_SSD1306_TEXT_H_ */

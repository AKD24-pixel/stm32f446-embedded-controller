/*
 * ssd1306_driver.h
 *
 * STM32F446 Embedded Controller
 * SSD1306 OLED Display Driver
 *
 * Created on: Aug 24, 2026
 * Author: Aryan
 */

#ifndef INC_SSD1306_DRIVER_H_
#define INC_SSD1306_DRIVER_H_


#include "stm32f446xx.h"
#include "stm32f4xx_i2c_driver.h"


/*
 * ================================================================
 * SSD1306 Display Dimensions
 * ================================================================
 */

#define SSD1306_WIDTH     128
#define SSD1306_HEIGHT    64

#define SSD1306_PAGES     (SSD1306_HEIGHT / 8)

#define SSD1306_FRAMEBUFFER_SIZE    (SSD1306_WIDTH * SSD1306_HEIGHT / 8)


/*
 * ================================================================
 * SSD1306 I2C Address
 * ================================================================
 */

#define SSD1306_I2C_ADDRESS    0x3C


/*
 * ================================================================
 * SSD1306 Control Bytes
 * ================================================================
 *
 * 0x00 -> Command
 * 0x40 -> Display data
 *
 */

#define SSD1306_CONTROL_COMMAND    0x00
#define SSD1306_CONTROL_DATA       0x40


/*
 * ================================================================
 * Pixel States
 * ================================================================
 */

#define SSD1306_PIXEL_OFF       0
#define SSD1306_PIXEL_ON        1
#define SSD1306_PIXEL_INVERT    2


/*
 * ================================================================
 * SSD1306 Configuration Structure
 * ================================================================
 */

typedef struct
{
	I2C_Handle_t *pI2CHandle;

	uint8_t I2CAddress;

	uint8_t Width;

	uint8_t Height;

	uint8_t CursorX;

	uint8_t CursorY;

	uint8_t FrameBuffer[SSD1306_FRAMEBUFFER_SIZE];

} SSD1306_Handle_t;


/*
 * ================================================================
 * SSD1306 Initialization
 * ================================================================
 */

void SSD1306_Init(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * Display Control
 * ================================================================
 */

void SSD1306_DisplayOn(SSD1306_Handle_t *pSSD1306);

void SSD1306_DisplayOff(SSD1306_Handle_t *pSSD1306);

void SSD1306_SetContrast(SSD1306_Handle_t *pSSD1306, uint8_t Contrast);

void SSD1306_SetInvert(SSD1306_Handle_t *pSSD1306);

void SSD1306_SetNormal(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * Display Memory
 * ================================================================
 */

void SSD1306_Clear(SSD1306_Handle_t *pSSD1306);

void SSD1306_Fill(SSD1306_Handle_t *pSSD1306);

void SSD1306_Update(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * Cursor / Addressing
 * ================================================================
 */

void SSD1306_SetCursor(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y);


/*
 * ================================================================
 * Raw Command / Data
 * ================================================================
 */

void SSD1306_SendCommand(SSD1306_Handle_t *pSSD1306, uint8_t Command);

void SSD1306_SendData(SSD1306_Handle_t *pSSD1306, uint8_t *pData, uint32_t Len);


/*
 * ================================================================
 * Text Display
 * ================================================================
 */

void SSD1306_WriteChar(SSD1306_Handle_t *pSSD1306, char Character);

void SSD1306_WriteString(SSD1306_Handle_t *pSSD1306, char *pString);

void SSD1306_ClearText(SSD1306_Handle_t *pSSD1306);

void SSD1306_DrawStringAtColumn(SSD1306_Handle_t *pSSD1306, int16_t Column, uint8_t Page, char *pString);


/*
 * ================================================================
 * Numeric Display
 * ================================================================
 */

void SSD1306_WriteInt(SSD1306_Handle_t *pSSD1306, int32_t Value);

void SSD1306_WriteUInt(SSD1306_Handle_t *pSSD1306, uint32_t Value);



/*
 * ================================================================
 * Text Positioning
 * ================================================================
 */

uint16_t SSD1306_GetTextWidth(char *pString);

void SSD1306_WriteStringAt(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, char *pString);

void SSD1306_WriteUIntAt(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint32_t Value);

void SSD1306_WriteIntAt(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, int32_t Value);

void SSD1306_WriteStringCentered(SSD1306_Handle_t *pSSD1306, uint8_t Y, char *pString);


/*
 * ================================================================
 * Text Box
 * ================================================================
 */

void SSD1306_DrawTextBox(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, char *pString);


#endif /* INC_SSD1306_DRIVER_H_ */

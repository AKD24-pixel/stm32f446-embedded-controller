/*
 * ssd1306_driver.c
 *
 *  Created on: Aug 24, 2026
 *      Author: Aryan
 */


/*
 *
 * STM32F446 Embedded Controller
 * SSD1306 OLED Display Driver
 */

#include "ssd1306_driver.h"
#include "ssd1306_framebuffer.h"
#include "ssd1306_font.h"
#include "ssd1306_graphics.h"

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
 *
 * Send a single command to the SSD1306.
 *
 * I2C transaction:
 *
 * START
 * Slave Address + WRITE
 * 0x00
 * Command
 * STOP
 *
 */
void SSD1306_SendCommand(SSD1306_Handle_t *pSSD1306, uint8_t Command)
{
	uint8_t data[2];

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
 *
 * Send multiple commands in a single I2C transaction.
 *
 * data[0] = control byte
 * data[1...] = commands
 *
 */
static void SSD1306_SendCommandList(SSD1306_Handle_t *pSSD1306,
                                    const uint8_t *pCommands,
                                    uint32_t Len)
{
	uint8_t data[129];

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
 *
 * Send display RAM data.
 *
 * data[0] = 0x40
 * data[1...] = display data
 *
 */
void SSD1306_SendData(SSD1306_Handle_t *pSSD1306,
                      uint8_t *pData,
                      uint32_t Len)
{
	uint8_t data[129];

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
 * SSD1306_WriteChar
 * ================================================================
 *
 * Render one character into the framebuffer.
 *
 * Character:
 *
 *     5 pixels wide
 *     7 pixels high
 *
 * Character spacing:
 *
 *     1 pixel
 *
 * Character advance:
 *
 *     6 pixels
 *
 * Supported:
 *
 *     A - Z
 *     a - z
 *     0 - 9
 *     Space
 *     -
 *     :
 *     .
 *     %
 *
 */

void SSD1306_WriteChar(SSD1306_Handle_t *pSSD1306, char Character)
{
	uint8_t fontIndex;
	uint8_t fontColumn;
	uint8_t fontRow;
	uint8_t fontData;

	uint8_t X;
	uint8_t Y;


	/*
	 * Validate handle.
	 */

	if(pSSD1306 == 0)
	{
		return;
	}


	/*
	 * Convert lowercase letters to uppercase.
	 */

	if((Character >= 'a') && (Character <= 'z'))
	{
		Character = Character - ('a' - 'A');
	}


	/*
	 * Determine font index.
	 */

	if((Character >= '0') && (Character <= '9'))
	{
		fontIndex = SSD1306_FONT_0_INDEX + (Character - '0');
	}
	else if((Character >= 'A') && (Character <= 'Z'))
	{
		fontIndex = SSD1306_FONT_A_INDEX + (Character - 'A');
	}
	else if(Character == ' ')
	{
		fontIndex = SSD1306_FONT_SPACE_INDEX;
	}
	else if(Character == '-')
	{
		fontIndex = SSD1306_FONT_MINUS_INDEX;
	}
	else if(Character == ':')
	{
		fontIndex = SSD1306_FONT_COLON_INDEX;
	}
	else if(Character == '.')
	{
		fontIndex = SSD1306_FONT_DOT_INDEX;
	}
	else if(Character == '%')
	{
		fontIndex = SSD1306_FONT_PERCENT_INDEX;
	}
	else
	{
		/*
		 * Unsupported character.
		 *
		 * Render it as a blank character.
		 */

		fontIndex = SSD1306_FONT_SPACE_INDEX;
	}


	/*
	 * Get current cursor position.
	 */

	X = pSSD1306->CursorX;
	Y = pSSD1306->CursorY;


	/*
	 * Render the five font columns.
	 */

	for(fontColumn = 0; fontColumn < SSD1306_FONT_WIDTH; fontColumn++)
	{
		fontData = SSD1306_Font5x7[fontIndex][fontColumn];


		/*
		 * Render the seven font rows.
		 */

		for(fontRow = 0; fontRow < SSD1306_FONT_HEIGHT; fontRow++)
		{
			if(fontData & (1 << fontRow))
			{
				SSD1306_FrameBufferSetPixel(pSSD1306, X + fontColumn, Y + fontRow, SSD1306_PIXEL_ON);
			}
			else
			{
				SSD1306_FrameBufferSetPixel(pSSD1306, X + fontColumn, Y + fontRow, SSD1306_PIXEL_OFF);
			}
		}
	}


	/*
	 * Add one blank spacing column.
	 */

	for(fontRow = 0; fontRow < SSD1306_FONT_HEIGHT; fontRow++)
	{
		SSD1306_FrameBufferSetPixel(pSSD1306, X + SSD1306_FONT_WIDTH, Y + fontRow, SSD1306_PIXEL_OFF);
	}


	/*
	 * Advance cursor safely:
	 *     5 pixels character width + 1 pixel spacing = 6 pixels total advance
	 */
	if (pSSD1306->CursorX + SSD1306_FONT_WIDTH + 1 < pSSD1306->Width)
	{
		pSSD1306->CursorX += SSD1306_FONT_WIDTH + 1;
	}
	else
	{
		/* Force clamping to the absolute display edge to stop page spilling */
		pSSD1306->CursorX = pSSD1306->Width;
	}

}




/*
 * ================================================================
 * SSD1306_WriteString
 * ================================================================
 *
 * Write a null-terminated string.
 *
 * Example:
 *
 *     SSD1306_WriteString(pSSD1306, "ARYAN KAUSHIK");
 *
 * The caller should first position the cursor using:
 *
 *     SSD1306_SetCursor(...)
 *
 */
void SSD1306_WriteString(SSD1306_Handle_t *pSSD1306, char *pString)
{
	if(pString == 0)
	{
		return;
	}


	while(*pString != '\0')
	{
		SSD1306_WriteChar(pSSD1306, *pString);

		pString++;
	}
}

/*
 * ================================================================
 * SSD1306_WriteUInt
 * ================================================================
 *
 * Write an unsigned integer to the display.
 *
 * The value is converted to decimal without using
 * printf/sprintf.
 *
 */

void SSD1306_WriteUInt(SSD1306_Handle_t *pSSD1306, uint32_t Value)
{
	char buffer[11];

	uint8_t index;


	if(pSSD1306 == 0)
	{
		return;
	}


	/*
	 * Maximum uint32_t value:
	 *
	 * 4,294,967,295
	 *
	 * Therefore 10 decimal digits plus
	 * one null terminator are required.
	 */
	index = 10;

	buffer[index] = '\0';


	/*
	 * Special case for zero.
	 */
	if(Value == 0)
	{
		buffer[--index] = '0';
	}
	else
	{
		while(Value > 0)
		{
			buffer[--index] = '0' + (Value % 10);

			Value /= 10;
		}
	}


	/*
	 * Write the converted number.
	 */
	SSD1306_WriteString(pSSD1306, &buffer[index]);
}


/*
 * ================================================================
 * SSD1306_WriteInt
 * ================================================================
 *
 * Write a signed integer to the display.
 *
 * Negative values are displayed with a '-' sign.
 *
 */

void SSD1306_WriteInt(SSD1306_Handle_t *pSSD1306, int32_t Value)
{
	if(pSSD1306 == 0)
	{
		return;
	}


	/*
	 * Handle negative values.
	 */
	if(Value < 0)
	{
		SSD1306_WriteChar(pSSD1306, '-');

		/*
		 * Convert to unsigned magnitude safely.
		 *
		 * This also handles INT32_MIN correctly.
		 */
		SSD1306_WriteUInt(pSSD1306, (uint32_t)(-(Value + 1)) + 1);
	}
	else
	{
		SSD1306_WriteUInt(pSSD1306, (uint32_t)Value);
	}
}


/*
 * ================================================================
 * SSD1306_WriteIntAt
 * ================================================================
 *
 * Write a signed integer at a specific pixel position.
 *
 */
void SSD1306_WriteIntAt(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, int32_t Value)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_SetCursor(pSSD1306, X, Y);
	SSD1306_WriteInt(pSSD1306, Value);
}


/*
 * ================================================================
 * SSD1306_GetTextWidth
 * ================================================================
 *
 * Return the width of a null-terminated string in pixels.
 *
 * Character:
 *
 *     5 pixels
 *
 * Spacing:
 *
 *     1 pixel
 *
 * Character advance:
 *
 *     6 pixels
 *
 */

uint16_t SSD1306_GetTextWidth(char *pString)
{
	uint16_t Width = 0;


	if(pString == 0)
	{
		return 0;
	}


	while(*pString != '\0')
	{
		Width += SSD1306_FONT_WIDTH + 1;

		pString++;
	}


	return Width;
}



/*
 * ================================================================
 * SSD1306_WriteStringAt
 * ================================================================
 *
 * Write a string at a specific pixel position.
 *
 * X:
 *     Horizontal pixel position.
 *
 * Y:
 *     Vertical pixel position.
 *
 */

void SSD1306_WriteStringAt(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, char *pString)
{
	if(pSSD1306 == 0 || pString == 0)
	{
		return;
	}


	SSD1306_SetCursor(pSSD1306, X, Y);

	SSD1306_WriteString(pSSD1306, pString);
}



/*
 * ================================================================
 * SSD1306_WriteUIntAt
 * ================================================================
 *
 * Write an unsigned integer at a specific pixel position.
 *
 */

void SSD1306_WriteUIntAt(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint32_t Value)
{
	if(pSSD1306 == 0)
	{
		return;
	}


	SSD1306_SetCursor(pSSD1306, X, Y);

	SSD1306_WriteUInt(pSSD1306, Value);
}


/*
 * ================================================================
 * SSD1306_WriteStringCentered
 * ================================================================
 *
 * Write a string horizontally centered on the display.
 *
 * Y:
 *     Vertical pixel position.
 *
 */

void SSD1306_WriteStringCentered(SSD1306_Handle_t *pSSD1306, uint8_t Y, char *pString)
{
	uint16_t TextWidth;
	uint8_t X;


	if(pSSD1306 == 0 || pString == 0)
	{
		return;
	}


	TextWidth = SSD1306_GetTextWidth(pString);


	if(TextWidth >= pSSD1306->Width)
	{
		X = 0;
	}
	else
	{
		X = (pSSD1306->Width - TextWidth) / 2;
	}


	SSD1306_WriteStringAt(pSSD1306, X, Y, pString);
}


/*
 * ================================================================
 * SSD1306_ClearText
 * ================================================================
 *
 * Clear the display.
 *
 * Currently this clears the complete display RAM.
 *
 * This is useful when updating text-based screens.
 *
 */
void SSD1306_ClearText(SSD1306_Handle_t *pSSD1306)
{
	SSD1306_Clear(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_DisplayOff
 * ================================================================
 *
 * Turn the display OFF.
 *
 * Command:
 * 0xAE
 *
 */
void SSD1306_DisplayOff(SSD1306_Handle_t *pSSD1306)
{
	SSD1306_SendCommand(pSSD1306, 0xAE);
}


/*
 * ================================================================
 * SSD1306_DisplayOn
 * ================================================================
 *
 * Turn the display ON.
 *
 * Command:
 * 0xAF
 *
 */
void SSD1306_DisplayOn(SSD1306_Handle_t *pSSD1306)
{
	SSD1306_SendCommand(pSSD1306, 0xAF);
}

/*
 * ================================================================
 * SSD1306_SetCursor
 * ================================================================
 *
 * Set the software text cursor position.
 *
 * X coordinate:
 *
 *     0 - 127
 *
 * Y coordinate:
 *
 *     0 - 63
 *
 * The cursor position is stored in the SSD1306 handle.
 *
 * No I2C transaction is performed here.
 *
 */

void SSD1306_SetCursor(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y)
{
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

	pSSD1306->CursorX = X;
	pSSD1306->CursorY = Y;
}



/*
 * ================================================================
 * SSD1306_Clear
 * ================================================================
 *
 * Clear the framebuffer.
 *
 * The OLED itself is updated when SSD1306_Update()
 * is called.
 *
 */

void SSD1306_Clear(SSD1306_Handle_t *pSSD1306)
{
	SSD1306_FrameBufferClear(pSSD1306);
}



/*
 * ================================================================
 * SSD1306_Fill
 * ================================================================
 *
 * Fill the framebuffer.
 *
 * The OLED itself is updated when SSD1306_Update()
 * is called.
 *
 */

void SSD1306_Fill(SSD1306_Handle_t *pSSD1306)
{
	SSD1306_FrameBufferFill(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_Update
 * ================================================================
 *
 * Transfer the framebuffer to the OLED.
 *
 */

void SSD1306_Update(SSD1306_Handle_t *pSSD1306)
{
	SSD1306_FrameBufferUpdate(pSSD1306);
}





/*
 * ================================================================
 * SSD1306_Init
 * ================================================================
 *
 * Initialize a 128x64 SSD1306 display.
 *
 */
void SSD1306_Init(SSD1306_Handle_t *pSSD1306)
{
	static const uint8_t initCommands[] =
	{
		/*
		 * Display OFF
		 */
		0xAE,

		/*
		 * Set display clock divide ratio / oscillator frequency
		 */
		0xD5,
		0x80,

		/*
		 * Set multiplex ratio
		 *
		 * 0x3F = 64 multiplex lines
		 */
		0xA8,
		0x3F,

		/*
		 * Set display offset
		 */
		0xD3,
		0x00,

		/*
		 * Set display start line
		 */
		0x40,

		/*
		 * Enable charge pump
		 */
		0x8D,
		0x14,

		/*
		 * Set memory addressing mode
		 *
		 * 0x00 = Horizontal Addressing Mode
		 */
		0x20,
		0x00,

		/*
		 * Segment remap
		 */
		0xA1,

		/*
		 * COM output scan direction
		 */
		0xC8,

		/*
		 * Set COM pins hardware configuration
		 */
		0xDA,
		0x12,

		/*
		 * Set contrast
		 */
		0x81,
		0xCF,

		/*
		 * Set pre-charge period
		 */
		0xD9,
		0xF1,

		/*
		 * Set VCOMH deselect level
		 */
		0xDB,
		0x40,

		/*
		 * Resume display from RAM
		 */
		0xA4,

		/*
		 * Normal display
		 */
		0xA6,

		/*
		 * Display ON
		 */
		0xAF
	};


	/*
	 * Set default geometry if the caller
	 * has not configured it.
	 */
	if(pSSD1306->Width == 0)
	{
		pSSD1306->Width = SSD1306_WIDTH;
	}


	if(pSSD1306->Height == 0)
	{
		pSSD1306->Height = SSD1306_HEIGHT;
	}


	/*
	 * Set default I2C address if none was supplied.
	 */
	if(pSSD1306->I2CAddress == 0)
	{
		pSSD1306->I2CAddress = SSD1306_I2C_ADDRESS;
	}

	/*
	 * Initialize framebuffer.
	 */
	SSD1306_FrameBufferInit(pSSD1306);

	pSSD1306->CursorX = 0;
	pSSD1306->CursorY = 0;

	/*
	 * Send initialization sequence.
	 */
	SSD1306_SendCommandList(pSSD1306,
	                        initCommands,
	                        sizeof(initCommands));
}


/*
 * ================================================================
 * SSD1306_DrawStringAtColumn
 * ================================================================
 *
 * Draw a string at an arbitrary horizontal position.
 *
 * Column:
 *
 *     Signed X position.
 *
 *     Allows the string to partially exist outside the
 *     left or right side of the display.
 *
 * Page:
 *
 *     SSD1306 page number.
 *
 *     0 - 7
 *
 * Character:
 *
 *     5 pixels wide
 *     7 pixels high
 *
 * Character advance:
 *
 *     6 pixels
 *
 * This function renders directly into the framebuffer page.
 *
 */

void SSD1306_DrawStringAtColumn(SSD1306_Handle_t *pSSD1306,
                                int16_t Column,
                                uint8_t Page,
                                char *pString)
{
	uint8_t frameBuffer[SSD1306_WIDTH];

	uint16_t textColumn = 0;

	int16_t displayColumn;

	uint8_t fontIndex;

	char Character;


	/*
	 * Validate page.
	 */

	if(Page >= SSD1306_PAGES)
	{
		return;
	}


	/*
	 * Validate string.
	 */

	if(pString == 0)
	{
		return;
	}


	/*
	 * Clear temporary page buffer.
	 */

	for(uint16_t i = 0; i < SSD1306_WIDTH; i++)
	{
		frameBuffer[i] = 0x00;
	}


	/*
	 * Render string into temporary buffer.
	 */

	while(*pString != '\0')
	{
		Character = *pString;


		/*
		 * Convert lowercase letters to uppercase.
		 */

		if((Character >= 'a') && (Character <= 'z'))
		{
			Character = Character - ('a' - 'A');
		}


		/*
		 * Determine font index.
		 */

		if((Character >= '0') && (Character <= '9'))
		{
			fontIndex = SSD1306_FONT_0_INDEX + (Character - '0');
		}
		else if((Character >= 'A') && (Character <= 'Z'))
		{
			fontIndex = SSD1306_FONT_A_INDEX + (Character - 'A');
		}
		else if(Character == ' ')
		{
			fontIndex = SSD1306_FONT_SPACE_INDEX;
		}
		else if(Character == '-')
		{
			fontIndex = SSD1306_FONT_MINUS_INDEX;
		}
		else if(Character == ':')
		{
			fontIndex = SSD1306_FONT_COLON_INDEX;
		}
		else if(Character == '.')
		{
			fontIndex = SSD1306_FONT_DOT_INDEX;
		}
		else if(Character == '%')
		{
			fontIndex = SSD1306_FONT_PERCENT_INDEX;
		}
		else
		{
			fontIndex = SSD1306_FONT_SPACE_INDEX;
		}


		/*
		 * Copy five font columns.
		 */

		for(uint8_t fontColumn = 0;
		    fontColumn < SSD1306_FONT_WIDTH;
		    fontColumn++)
		{
			displayColumn =
					Column +
					textColumn +
					fontColumn;


			/*
			 * Clip to display boundaries.
			 */

			if((displayColumn >= 0) &&
			   (displayColumn < SSD1306_WIDTH))
			{
				frameBuffer[displayColumn] =
						SSD1306_Font5x7[fontIndex][fontColumn];
			}
		}


		/*
		 * Move to next character.
		 *
		 * 5 pixels + 1 spacing pixel.
		 */

		textColumn += SSD1306_FONT_WIDTH + 1;


		/*
		 * Move to next character.
		 */

		pString++;
	}


	/*
	 * Write the completed page into the framebuffer.
	 */

	SSD1306_FrameBufferWritePage(pSSD1306,
	                             Page,
	                             frameBuffer);
}

/*
 * ================================================================
 * SSD1306_SetContrast
 * ================================================================
 *
 * Set the display contrast.
 *
 * Contrast range:
 *
 *     0x00 -> minimum
 *     0xFF -> maximum
 *
 * SSD1306 command sequence:
 *
 *     0x81
 *     Contrast
 *
 */

void SSD1306_SetContrast(SSD1306_Handle_t *pSSD1306, uint8_t Contrast)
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
 *
 * Invert the display.
 *
 * Normal:
 *
 *     RAM 0 -> pixel OFF
 *     RAM 1 -> pixel ON
 *
 * Inverted:
 *
 *     RAM 0 -> pixel ON
 *     RAM 1 -> pixel OFF
 *
 * Command:
 *
 *     0xA7
 *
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
 *
 * Return the display to normal mode.
 *
 * Command:
 *
 *     0xA6
 *
 */

void SSD1306_SetNormal(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_SendCommand(pSSD1306, 0xA6);
}


/*
 * ================================================================
 * SSD1306_DrawTextBox
 * ================================================================
 *
 * Draw a rectangular text box.
 *
 * X, Y:
 *     Top-left corner of the box.
 *
 * Width:
 *     Width of the box in pixels.
 *
 * Height:
 *     Height of the box in pixels.
 *
 * pString:
 *     Text displayed inside the box.
 *
 * The text is horizontally centered inside the box.
 *
 * The box and text are rendered into the framebuffer.
 *
 */

void SSD1306_DrawTextBox(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, char *pString)
{
	uint16_t TextWidth;
	uint8_t TextX;
	uint8_t TextY;


	if(pSSD1306 == 0 || pString == 0)
	{
		return;
	}


	if(Width < 2 || Height < 2)
	{
		return;
	}


	/*
	 * Draw the box outline.
	 */
	SSD1306_DrawRectangle(pSSD1306, X, Y, Width, Height);


	/*
	 * Calculate text width.
	 */
	TextWidth = SSD1306_GetTextWidth(pString);


	/*
	 * Position the text horizontally inside the box.
	 */
	if(TextWidth >= (Width - 2))
	{
		TextX = X + 1;
	}
	else
	{
		TextX = X + ((Width - TextWidth) / 2);
	}


	/*
	 * Center the 7-pixel-high font vertically.
	 */
	if(Height > SSD1306_FONT_HEIGHT)
	{
		TextY = Y + ((Height - SSD1306_FONT_HEIGHT) / 2);
	}
	else
	{
		TextY = Y;
	}


	/*
	 * Draw the text.
	 */
	SSD1306_WriteStringAt(pSSD1306, TextX, TextY, pString);
}



/*
 * ssd1306_text.c
 *
 * Created on: Aug 28, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 *
 * SSD1306 Text Rendering Implementation
 *
 */

#include "ssd1306_text.h"
#include "ssd1306_graphics.h"
#include "ssd1306_framebuffer.h"


/*
 * ================================================================
 * Private Functions
 * ================================================================
 */

/*
 * Convert an ASCII character into its font table index.
 *
 */

static int16_t SSD1306_GetFontIndex(char Character)
{
    if(Character == ' ')
    {
        return SSD1306_FONT_SPACE_INDEX;
    }

    if((Character >= '0') && (Character <= '9'))
    {
        return SSD1306_FONT_0_INDEX + (Character - '0');
    }

    if((Character >= 'A') && (Character <= 'Z'))
    {
        return SSD1306_FONT_A_INDEX + (Character - 'A');
    }

    /*
     * Convert lowercase characters to uppercase.
     */

    if((Character >= 'a') && (Character <= 'z'))
    {
        Character = Character - ('a' - 'A');

        return SSD1306_FONT_A_INDEX + (Character - 'A');
    }

    if(Character == '-')
    {
        return SSD1306_FONT_MINUS_INDEX;
    }

    if(Character == ':')
    {
        return SSD1306_FONT_COLON_INDEX;
    }

    if(Character == '.')
    {
        return SSD1306_FONT_DOT_INDEX;
    }

    if(Character == '%')
    {
        return SSD1306_FONT_PERCENT_INDEX;
    }

    if(Character == '+')
    {
        return SSD1306_FONT_PLUS_INDEX;
    }

    if(Character == '/')
    {
        return SSD1306_FONT_SLASH_INDEX;
    }

    if(Character == '#')
    {
        return SSD1306_FONT_HASH_INDEX;
    }

    /*
     * Unsupported character.
     */

    return -1;
}


/*
 * ================================================================
 * Cursor Control
 * ================================================================
 */

void SSD1306_SetCursor(SSD1306_Handle_t *pSSD1306,
                       int16_t X,
                       int16_t Y)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    pSSD1306->CursorX = X;

    pSSD1306->CursorY = Y;
}


/*
 * ================================================================
 * SSD1306_WriteChar
 * ================================================================
 */

void SSD1306_WriteChar(SSD1306_Handle_t *pSSD1306,
                       char Character)
{
    int16_t fontIndex;
    int16_t x;
    int16_t y;

    if(pSSD1306 == 0)
    {
        return;
    }

    /*
     * Get font table index.
     */

    fontIndex = SSD1306_GetFontIndex(Character);

    if(fontIndex < 0)
    {
        return;
    }

    /*
     * Draw the 5x7 character.
     */

    for(x = 0; x < SSD1306_FONT_WIDTH; x++)
    {
        for(y = 0; y < SSD1306_FONT_HEIGHT; y++)
        {
            if((SSD1306_Font5x7[fontIndex][x] &
                (1U << y)) != 0U)
            {
                SSD1306_DrawPixel(pSSD1306,
                                  pSSD1306->CursorX + x,
                                  pSSD1306->CursorY + y,
                                  SSD1306_PIXEL_ON);
            }
            else
            {
                SSD1306_DrawPixel(pSSD1306,
                                  pSSD1306->CursorX + x,
                                  pSSD1306->CursorY + y,
                                  SSD1306_PIXEL_OFF);
            }
        }
    }

    /*
     * Move cursor to next character.
     *
     * Character width = 5
     * Spacing         = 1
     */

    pSSD1306->CursorX +=
            SSD1306_FONT_WIDTH + 1;
}


/*
 * ================================================================
 * SSD1306_WriteString
 * ================================================================
 */

void SSD1306_WriteString(SSD1306_Handle_t *pSSD1306,
                         const char *pString)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    if(pString == 0)
    {
        return;
    }

    while(*pString != '\0')
    {
        SSD1306_WriteChar(pSSD1306,
                          *pString);

        pString++;
    }
}


/*
 * ================================================================
 * SSD1306_WriteStringAt
 * ================================================================
 */

void SSD1306_WriteStringAt(SSD1306_Handle_t *pSSD1306,
                           int16_t X,
                           int16_t Y,
                           const char *pString)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    if(pString == 0)
    {
        return;
    }

    SSD1306_SetCursor(pSSD1306,
                      X,
                      Y);

    SSD1306_WriteString(pSSD1306,
                        pString);
}


/*
 * ================================================================
 * SSD1306_GetTextWidth
 * ================================================================
 */

uint16_t SSD1306_GetTextWidth(const char *pString)
{
    uint16_t Length = 0;

    if(pString == 0)
    {
        return 0;
    }

    while(pString[Length] != '\0')
    {
        Length++;
    }

    if(Length == 0)
    {
        return 0;
    }

    return (Length * SSD1306_FONT_WIDTH) +
           (Length - 1);
}

/*
 * ================================================================
 * SSD1306_WriteStringCentered
 * ================================================================
 */

void SSD1306_WriteStringCentered(SSD1306_Handle_t *pSSD1306,
                                 int16_t Y,
                                 const char *pString)
{
    uint16_t TextWidth;
    int16_t X;

    if(pSSD1306 == 0)
    {
        return;
    }

    if(pString == 0)
    {
        return;
    }

    /*
     * Calculate text width.
     */

    TextWidth =
        SSD1306_GetTextWidth((char *)pString);

    /*
     * Calculate centered X position.
     */

    if(TextWidth >= pSSD1306->Width)
    {
        X = 0;
    }
    else
    {
        X =
            (pSSD1306->Width -
             TextWidth) / 2;
    }

    SSD1306_WriteStringAt(pSSD1306,
                          X,
                          Y,
                          pString);
}

/*
 * ================================================================
 * SSD1306_WriteDegreeSymbol
 * ================================================================
 */

void SSD1306_WriteDegreeSymbol(
        SSD1306_Handle_t *pSSD1306)
{
    int16_t x;
    int16_t y;

    if(pSSD1306 == 0)
    {
        return;
    }

    /*
     * Draw degree symbol directly from font table.
     */

    for(x = 0;
        x < SSD1306_FONT_WIDTH;
        x++)
    {
        for(y = 0;
            y < SSD1306_FONT_HEIGHT;
            y++)
        {
            if((SSD1306_Font5x7
                [SSD1306_FONT_DEGREE_INDEX][x]
                & (1U << y)) != 0U)
            {
                SSD1306_DrawPixel(
                        pSSD1306,
                        pSSD1306->CursorX + x,
                        pSSD1306->CursorY + y,
                        SSD1306_PIXEL_ON);
            }
            else
            {
                SSD1306_DrawPixel(
                        pSSD1306,
                        pSSD1306->CursorX + x,
                        pSSD1306->CursorY + y,
                        SSD1306_PIXEL_OFF);
            }
        }
    }

    /*
     * Move cursor forward.
     */

    pSSD1306->CursorX +=
            SSD1306_FONT_WIDTH + 1;
}


/*
 * ================================================================
 * SSD1306_WriteUInt
 * ================================================================
 */

void SSD1306_WriteUInt(SSD1306_Handle_t *pSSD1306,
                       uint32_t Number)
{
    char Buffer[11];
    uint8_t index = 0;

    if(pSSD1306 == 0)
    {
        return;
    }

    /*
     * Special case.
     */

    if(Number == 0U)
    {
        SSD1306_WriteChar(pSSD1306,
                          '0');

        return;
    }

    /*
     * Convert number to digits in reverse order.
     */

    while(Number > 0U)
    {
        Buffer[index] =
            (char)((Number % 10U) + '0');

        Number /= 10U;

        index++;
    }

    /*
     * Print digits in correct order.
     */

    while(index > 0U)
    {
        index--;

        SSD1306_WriteChar(pSSD1306,
                          Buffer[index]);
    }
}


/*
 * ================================================================
 * SSD1306_WriteInt
 * ================================================================
 */

void SSD1306_WriteInt(SSD1306_Handle_t *pSSD1306,
                      int32_t Value)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    if(Value < 0)
    {
        SSD1306_WriteChar(pSSD1306,
                          '-');

        /*
         * Handles INT32_MIN safely.
         */

        SSD1306_WriteUInt(
                pSSD1306,
                (uint32_t)(-(Value + 1)) + 1U);
    }
    else
    {
        SSD1306_WriteUInt(
                pSSD1306,
                (uint32_t)Value);
    }
}


/*
 * ================================================================
 * SSD1306_WriteUIntAt
 * ================================================================
 */

void SSD1306_WriteUIntAt(SSD1306_Handle_t *pSSD1306,
                         int16_t Y,
                         int16_t X,
                         uint32_t Value)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SetCursor(pSSD1306,
                      X,
                      Y);

    SSD1306_WriteUInt(pSSD1306,
                      Value);
}


/*
 * ================================================================
 * SSD1306_WriteIntAt
 * ================================================================
 */

void SSD1306_WriteIntAt(SSD1306_Handle_t *pSSD1306,
                        int16_t X,
                        int16_t Y,
                        int32_t Value)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    SSD1306_SetCursor(pSSD1306,
                      X,
                      Y);

    SSD1306_WriteInt(pSSD1306,
                     Value);
}


/*
 * ================================================================
 * SSD1306_ClearText
 * ================================================================
 */

void SSD1306_ClearText(SSD1306_Handle_t *pSSD1306)
{
    if(pSSD1306 == 0)
    {
        return;
    }

    /*
     * Text exists inside the same framebuffer
     * as graphics, so clearing text means
     * clearing the framebuffer.
     */

    SSD1306_Clear(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_DrawStringAtColumn
 * ================================================================
 */

void SSD1306_DrawStringAtColumn(SSD1306_Handle_t *pSSD1306,
                                int16_t Column,
                                uint8_t Page,
                                const char *pString)
{
    uint8_t frameBuffer[SSD1306_WIDTH];

    uint16_t textColumn = 0;

    int16_t displayColumn;

    int16_t fontIndex;

    uint8_t fontColumn;

    uint16_t i;

    char Character;

    if(pSSD1306 == 0)
    {
        return;
    }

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
     * Clear temporary buffer.
     */

    for(i = 0;
        i < SSD1306_WIDTH;
        i++)
    {
        frameBuffer[i] = 0x00;
    }

    /*
     * Render string.
     */

    while(*pString != '\0')
    {
        Character = *pString;

        fontIndex =
            SSD1306_GetFontIndex(Character);

        /*
         * Unsupported characters become spaces.
         */

        if(fontIndex < 0)
        {
            fontIndex =
                SSD1306_FONT_SPACE_INDEX;
        }

        /*
         * Copy five font columns.
         */

        for(fontColumn = 0;
            fontColumn < SSD1306_FONT_WIDTH;
            fontColumn++)
        {
            displayColumn =
                Column +
                textColumn +
                fontColumn;

            /*
             * Clip to display.
             */

            if((displayColumn >= 0) &&
               (displayColumn < SSD1306_WIDTH))
            {
                frameBuffer[displayColumn] =
                    SSD1306_Font5x7
                    [fontIndex]
                    [fontColumn];
            }
        }

        /*
         * Move to next character.
         */

        textColumn +=
            SSD1306_FONT_WIDTH + 1;

        pString++;
    }

    /*
     * Write completed page into framebuffer.
     */

    SSD1306_FrameBufferWritePage(
            pSSD1306,
            Page,
            frameBuffer);
}

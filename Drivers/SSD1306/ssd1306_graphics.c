/*
 * ssd1306_graphics.c
 *
 *  Created on: Aug 28, 2026
 *      Author: Aryan
 *
 * STM32F446 Embedded Controller
 * SSD1306 Graphics Implementation
 */

#include "ssd1306_graphics.h"
#include "ssd1306_framebuffer.h"


/*
 * ================================================================
 * SSD1306_DrawPixel
 * ================================================================
 *
 * Draw a single pixel in the framebuffer.
 *
 * X:
 *     0 - 127
 *
 * Y:
 *     0 - 63
 *
 * The pixel is not immediately sent to the OLED.
 *
 * Call:
 *
 *     SSD1306_Update()
 *
 * to transfer the framebuffer to the display.
 *
 */

void SSD1306_DrawPixel(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, uint8_t State)
{
	SSD1306_FrameBufferSetPixel(pSSD1306, X, Y, State);
}

/*
 * ================================================================
 * SSD1306_DrawLine
 * ================================================================
 *
 * Draw a line between two points using Bresenham's algorithm.
 *
 * Start point:
 *
 *     (X1, Y1)
 *
 * End point:
 *
 *     (X2, Y2)
 *
 * Only integer arithmetic is used.
 *
 */

void SSD1306_DrawLine(SSD1306_Handle_t *pSSD1306,
                      int16_t X1,
                      int16_t Y1,
                      int16_t X2,
                      int16_t Y2)
{
    int16_t dx;
    int16_t dy;

    int16_t sx;
    int16_t sy;

    int16_t err;
    int16_t e2;

    if(pSSD1306 == 0)
    {
        return;
    }

    dx = (X1 > X2) ? (X1 - X2) : (X2 - X1);
    dy = (Y1 > Y2) ? (Y1 - Y2) : (Y2 - Y1);

    sx = (X1 < X2) ? 1 : -1;
    sy = (Y1 < Y2) ? 1 : -1;

    err = dx - dy;

    while(1)
    {
        /*
         * Clip before converting to uint8_t.
         */
        if((X1 >= 0) && (X1 < pSSD1306->Width) &&
           (Y1 >= 0) && (Y1 < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)X1,
                              (uint8_t)Y1,
                              SSD1306_PIXEL_ON);
        }

        if((X1 == X2) && (Y1 == Y2))
        {
            break;
        }

        e2 = 2 * err;

        if(e2 > -dy)
        {
            err -= dy;
            X1 += sx;
        }

        if(e2 < dx)
        {
            err += dx;
            Y1 += sy;
        }
    }
}


/*
 * ================================================================
 * SSD1306_DrawRectangle
 * ================================================================
 *
 * Draw an unfilled rectangle.
 *
 * X, Y:
 *     Top-left corner
 *
 * Width:
 *     Rectangle width in pixels
 *
 * Height:
 *     Rectangle height in pixels
 *
 */

void SSD1306_DrawRectangle(SSD1306_Handle_t *pSSD1306,
                           uint8_t X,
                           uint8_t Y,
                           uint8_t Width,
                           uint8_t Height)
{
    int16_t X2;
    int16_t Y2;

    if(pSSD1306 == 0)
    {
        return;
    }

    if((Width == 0) || (Height == 0))
    {
        return;
    }

    X2 = (int16_t)X + Width - 1;
    Y2 = (int16_t)Y + Height - 1;

    SSD1306_DrawLine(pSSD1306,
                     X,
                     Y,
                     X2,
                     Y);

    SSD1306_DrawLine(pSSD1306,
                     X2,
                     Y,
                     X2,
                     Y2);

    SSD1306_DrawLine(pSSD1306,
                     X2,
                     Y2,
                     X,
                     Y2);

    SSD1306_DrawLine(pSSD1306,
                     X,
                     Y2,
                     X,
                     Y);
}


/*
 * ================================================================
 * SSD1306_FillRectangle
 * ================================================================
 *
 * Draw a filled rectangle.
 *
 * X, Y:
 *     Top-left corner
 *
 * Width:
 *     Rectangle width in pixels
 *
 * Height:
 *     Rectangle height in pixels
 *
 */

void SSD1306_FillRectangle(SSD1306_Handle_t *pSSD1306,
                           uint8_t X,
                           uint8_t Y,
                           uint8_t Width,
                           uint8_t Height)
{
    int16_t Y2;

    if(pSSD1306 == 0)
    {
        return;
    }

    if((Width == 0) || (Height == 0))
    {
        return;
    }

    Y2 = (int16_t)Y + Height - 1;

    for(int16_t y = Y; y <= Y2; y++)
    {
        SSD1306_DrawLine(pSSD1306,
                         X,
                         y,
                         (int16_t)X + Width - 1,
                         y);
    }
}

/*
 * ================================================================
 * SSD1306_DrawCircle
 * ================================================================
 *
 * Draw an unfilled circle.
 *
 * X, Y:
 *     Center of the circle
 *
 * Radius:
 *     Radius in pixels
 *
 */

void SSD1306_DrawCircle(SSD1306_Handle_t *pSSD1306,
                        uint8_t X,
                        uint8_t Y,
                        uint8_t Radius)
{
    int16_t x;
    int16_t y;
    int16_t decision;

    int16_t px;
    int16_t py;

    if(pSSD1306 == 0)
    {
        return;
    }

    x = Radius;
    y = 0;

    decision = 1 - x;

    while(x >= y)
    {
        /*
         * Octant 1
         */
        px = (int16_t)X + x;
        py = (int16_t)Y + y;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 2
         */
        px = (int16_t)X + y;
        py = (int16_t)Y + x;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 3
         */
        px = (int16_t)X - y;
        py = (int16_t)Y + x;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 4
         */
        px = (int16_t)X - x;
        py = (int16_t)Y + y;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 5
         */
        px = (int16_t)X - x;
        py = (int16_t)Y - y;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 6
         */
        px = (int16_t)X - y;
        py = (int16_t)Y - x;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 7
         */
        px = (int16_t)X + y;
        py = (int16_t)Y - x;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        /*
         * Octant 8
         */
        px = (int16_t)X + x;
        py = (int16_t)Y - y;

        if((px >= 0) && (px < pSSD1306->Width) &&
           (py >= 0) && (py < pSSD1306->Height))
        {
            SSD1306_DrawPixel(pSSD1306,
                              (uint8_t)px,
                              (uint8_t)py,
                              SSD1306_PIXEL_ON);
        }

        y++;

        if(decision <= 0)
        {
            decision += (2 * y) + 1;
        }
        else
        {
            x--;
            decision += (2 * (y - x)) + 1;
        }
    }
}


/*
 * ================================================================
 * SSD1306_FillCircle
 * ================================================================
 *
 * Draw a filled circle.
 *
 * X, Y:
 *     Center of the circle
 *
 * Radius:
 *     Radius in pixels
 *
 */

void SSD1306_FillCircle(SSD1306_Handle_t *pSSD1306,
                        uint8_t X,
                        uint8_t Y,
                        uint8_t Radius)
{
    int16_t x;
    int16_t y;
    int16_t decision;

    if(pSSD1306 == 0)
    {
        return;
    }

    x = Radius;
    y = 0;

    decision = 1 - x;

    while(x >= y)
    {
        SSD1306_DrawLine(pSSD1306,
                         (int16_t)X - x,
                         (int16_t)Y + y,
                         (int16_t)X + x,
                         (int16_t)Y + y);

        SSD1306_DrawLine(pSSD1306,
                         (int16_t)X - x,
                         (int16_t)Y - y,
                         (int16_t)X + x,
                         (int16_t)Y - y);

        SSD1306_DrawLine(pSSD1306,
                         (int16_t)X - y,
                         (int16_t)Y + x,
                         (int16_t)X + y,
                         (int16_t)Y + x);

        SSD1306_DrawLine(pSSD1306,
                         (int16_t)X - y,
                         (int16_t)Y - x,
                         (int16_t)X + y,
                         (int16_t)Y - x);

        y++;

        if(decision <= 0)
        {
            decision += (2 * y) + 1;
        }
        else
        {
            x--;
            decision += (2 * (y - x)) + 1;
        }
    }
}


/*
 * ================================================================
 * SSD1306_DrawBitmap
 * ================================================================
 *
 * Draw a bitmap into the framebuffer.
 *
 * X, Y:
 *     Top-left position of the bitmap.
 *
 * Width:
 *     Bitmap width in pixels.
 *
 * Height:
 *     Bitmap height in pixels.
 *
 * pBitmap:
 *     Pointer to bitmap data.
 *
 * Bitmap format:
 *
 *     1 bit per pixel
 *
 * The bitmap is stored in rows.
 *
 * Each byte contains 8 horizontal pixels.
 *
 * Bit 0 -> first pixel
 * Bit 1 -> second pixel
 * ...
 * Bit 7 -> eighth pixel
 *
 */

void SSD1306_DrawBitmap(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, const uint8_t *pBitmap, uint8_t Width, uint8_t Height)
{
	uint16_t byteIndex;
	uint8_t bitIndex;
	uint8_t pixelState;


	if(pSSD1306 == 0)
	{
		return;
	}


	if(pBitmap == 0)
	{
		return;
	}


	if(Width == 0 || Height == 0)
	{
		return;
	}


	/*
	 * Each row contains enough bytes to represent
	 * Width pixels.
	 */
	uint8_t bytesPerRow = (Width + 7) / 8;


	byteIndex = 0;


	for(uint8_t y = 0; y < Height; y++)
	{
		for(uint8_t x = 0; x < Width; x++)
		{
			/*
			 * Determine which byte contains this pixel.
			 */
			byteIndex = (y * bytesPerRow) + (x / 8);


			/*
			 * Determine the bit inside that byte.
			 */
			bitIndex = x % 8;


			/*
			 * Check whether the bitmap pixel is ON.
			 */
			if(pBitmap[byteIndex] & (1 << bitIndex))
			{
				pixelState = SSD1306_PIXEL_ON;
			}
			else
			{
				pixelState = SSD1306_PIXEL_OFF;
			}


			/*
			 * Draw the pixel into the framebuffer.
			 *
			 * FramebufferSetPixel() performs boundary
			 * checking, so bitmap clipping is handled
			 * automatically.
			 */
			SSD1306_DrawPixel(pSSD1306, X + x, Y + y, pixelState);
		}
	}
}

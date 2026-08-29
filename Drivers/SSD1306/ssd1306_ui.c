/*/*
 * ssd1306_ui.c
 *
 * Created on: Aug 28, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 * SSD1306 User Interface
 *
 */

#include "ssd1306_ui.h"
#include "ssd1306_text.h"

/*
 * ================================================================
 * Private UI State
 * ================================================================
 */

static SSD1306_UI_State_t UIState;


/*
 * ================================================================
 * UI Initialization
 * ================================================================
 *
 * Initialize the UI layer.
 *
 * The SSD1306 hardware and framebuffer should already have been
 * initialized by SSD1306_Init().
 *
 */

void SSD1306_UI_Init(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_UI_Clear(pSSD1306);
}

/*
 * ================================================================
 * SSD1306_UI_SetState
 * ================================================================
 *
 * Copy the current controller state into the UI module.
 *
 */

void SSD1306_UI_SetState(SSD1306_UI_State_t *pState)
{
	if(pState == 0)
	{
		return;
	}


	UIState.Frequency = pState->Frequency;
	UIState.Bandwidth = pState->Bandwidth;
	UIState.Channel = pState->Channel;
	UIState.RFEnabled = pState->RFEnabled;
}


/*
 * ================================================================
 * Screen Control
 * ================================================================
 *
 * Clear the framebuffer.
 *
 */

void SSD1306_UI_Clear(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_Clear(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_UI_Show
 * ================================================================
 *
 * Transfer the current UI framebuffer to the OLED.
 *
 */

void SSD1306_UI_Show(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_Update(pSSD1306);
}


/*
 * ================================================================
 * Text
 * ================================================================
 *
 * UI title.
 *
 * The title is horizontally centered near the top of the display.
 *
 */

void SSD1306_UI_Title(SSD1306_Handle_t *pSSD1306, char *pTitle)
{
	if(pSSD1306 == 0 || pTitle == 0)
	{
		return;
	}

	SSD1306_WriteStringCentered(pSSD1306, 0, pTitle);
}


/*
 * ================================================================
 * SSD1306_UI_Label
 * ================================================================
 *
 * Draw a normal text label.
 *
 */

void SSD1306_UI_Label(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, char *pText)
{
	if(pSSD1306 == 0 || pText == 0)
	{
		return;
	}

	SSD1306_WriteStringAt(pSSD1306, X, Y, pText);
}


/*
 * ================================================================
 * SSD1306_UI_Value
 * ================================================================
 *
 * Draw a value.
 *
 * Currently this is equivalent to a normal text label.
 *
 * Keeping it as a separate API allows the visual representation
 * of values to be changed later without modifying application code.
 *
 */

void SSD1306_UI_Value(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, char *pValue)
{
	if(pSSD1306 == 0 || pValue == 0)
	{
		return;
	}

	SSD1306_WriteStringAt(pSSD1306, X, Y, pValue);
}


/*
 * ================================================================
 * Status
 * ================================================================
 *
 * Display a status message.
 *
 */

void SSD1306_UI_Status(SSD1306_Handle_t *pSSD1306, char *pStatus)
{
	if(pSSD1306 == 0 || pStatus == 0)
	{
		return;
	}

	SSD1306_WriteStringAt(pSSD1306, 0, 56, pStatus);
}


/*
 * ================================================================
 * Warning
 * ================================================================
 *
 * Display a warning message.
 *
 */

void SSD1306_UI_Warning(SSD1306_Handle_t *pSSD1306, char *pMessage)
{
	if(pSSD1306 == 0 || pMessage == 0)
	{
		return;
	}

	SSD1306_WriteStringCentered(pSSD1306, 48, pMessage);
}


/*
 * ================================================================
 * Controller Screens
 * ================================================================
 *
 * These are initial screen definitions.
 *
 * The actual controller-specific content will be added once the
 * application requirements are defined.
 *
 */


/*
 * ================================================================
 * SSD1306_UI_ShowHomeScreen
 * ================================================================
 *
 * Display the controller home screen.
 *
 */

void SSD1306_UI_ShowHomeScreen(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}


	SSD1306_UI_Clear(pSSD1306);


	/*
	 * Screen title.
	 */
	SSD1306_UI_Title(pSSD1306, "RF CONTROLLER");


	/*
	 * Frequency.
	 */
	SSD1306_UI_Label(pSSD1306, 0, 16, "FREQ:");

	SSD1306_SetCursor(pSSD1306, 36, 16);

	SSD1306_WriteUInt(pSSD1306, UIState.Frequency);

	SSD1306_WriteString(pSSD1306, " MHZ");


	/*
	 * Bandwidth.
	 */
	SSD1306_UI_Label(pSSD1306, 0, 28, "BW:");

	SSD1306_SetCursor(pSSD1306, 36, 28);

	SSD1306_WriteUInt(pSSD1306, UIState.Bandwidth);

	SSD1306_WriteString(pSSD1306, " MHZ");


	/*
	 * Channel.
	 */
	SSD1306_UI_Label(pSSD1306, 0, 40, "CH:");

	SSD1306_SetCursor(pSSD1306, 36, 40);

	SSD1306_WriteUInt(pSSD1306, UIState.Channel);


	/*
	 * RF status.
	 */
	if(UIState.RFEnabled)
	{
		SSD1306_UI_Status(pSSD1306, "RF ON");
	}
	else
	{
		SSD1306_UI_Status(pSSD1306, "RF OFF");
	}


	SSD1306_UI_Show(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_UI_ShowStatusScreen
 * ================================================================
 *
 * Basic status screen.
 *
 */

void SSD1306_UI_ShowStatusScreen(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_UI_Clear(pSSD1306);

	SSD1306_UI_Title(pSSD1306, "STATUS");

	SSD1306_UI_Label(pSSD1306, 0, 16, "SYSTEM:");

	SSD1306_UI_Label(pSSD1306, 0, 32, "RF:");

	SSD1306_UI_Status(pSSD1306, "READY");

	SSD1306_UI_Show(pSSD1306);
}


/*
 * ================================================================
 * SSD1306_UI_ShowSettingsScreen
 * ================================================================
 *
 * Basic settings screen.
 *
 */

void SSD1306_UI_ShowSettingsScreen(SSD1306_Handle_t *pSSD1306)
{
	if(pSSD1306 == 0)
	{
		return;
	}

	SSD1306_UI_Clear(pSSD1306);

	SSD1306_UI_Title(pSSD1306, "SETTINGS");

	SSD1306_UI_Label(pSSD1306, 0, 16, "FREQ:");

	SSD1306_UI_Label(pSSD1306, 0, 32, "BW:");

	SSD1306_UI_Status(pSSD1306, "SELECT");

	SSD1306_UI_Show(pSSD1306);
}






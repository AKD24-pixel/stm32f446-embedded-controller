/*
 * ssd1306_ui.h
 *
 * Created on: Aug 28, 2026
 *
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 *
 * SSD1306 User Interface API
 *
 */

#ifndef INC_SSD1306_UI_H_
#define INC_SSD1306_UI_H_

#include "ssd1306_driver.h"


/*
 * ================================================================
 * UI State
 * ================================================================
 */

typedef struct
{
    uint32_t Frequency;

    uint32_t Bandwidth;

    uint8_t Channel;

    uint8_t RFEnabled;

} SSD1306_UI_State_t;


/*
 * ================================================================
 * UI State Control
 * ================================================================
 */

/*
 * Update the UI state.
 *
 */

void SSD1306_UI_SetState(SSD1306_UI_State_t *pState);


/*
 * ================================================================
 * UI Initialization
 * ================================================================
 */

/*
 * Initialize the SSD1306 UI layer.
 *
 */

void SSD1306_UI_Init(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * Screen Control
 * ================================================================
 */

/*
 * Clear the current UI screen.
 *
 */

void SSD1306_UI_Clear(SSD1306_Handle_t *pSSD1306);


/*
 * Update the OLED with the current UI framebuffer.
 *
 */

void SSD1306_UI_Show(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * UI Text Elements
 * ================================================================
 */

/*
 * Draw a centered title.
 *
 */

void SSD1306_UI_Title(SSD1306_Handle_t *pSSD1306,
                      char *pTitle);


/*
 * Draw a text label.
 *
 */

void SSD1306_UI_Label(SSD1306_Handle_t *pSSD1306,
                      uint8_t X,
                      uint8_t Y,
                      char *pText);


/*
 * Draw a text value.
 *
 */

void SSD1306_UI_Value(SSD1306_Handle_t *pSSD1306,
                      uint8_t X,
                      uint8_t Y,
                      char *pValue);


/*
 * ================================================================
 * UI Status Messages
 * ================================================================
 */

/*
 * Display a status message.
 *
 */

void SSD1306_UI_Status(SSD1306_Handle_t *pSSD1306,
                       char *pStatus);


/*
 * Display a warning message.
 *
 */

void SSD1306_UI_Warning(SSD1306_Handle_t *pSSD1306,
                        char *pMessage);


/*
 * ================================================================
 * Controller Screens
 * ================================================================
 */

/*
 * Display the controller home screen.
 *
 */

void SSD1306_UI_ShowHomeScreen(SSD1306_Handle_t *pSSD1306);


/*
 * Display the controller status screen.
 *
 */

void SSD1306_UI_ShowStatusScreen(SSD1306_Handle_t *pSSD1306);


/*
 * Display the controller settings screen.
 *
 */

void SSD1306_UI_ShowSettingsScreen(SSD1306_Handle_t *pSSD1306);


#endif /* INC_SSD1306_UI_H_ */

/*
 * ssd1306_ui.h
 *
 * Created on: Aug 28, 2026
 * Author: Aryan
 *
 * STM32F446 Embedded Controller
 * SSD1306 User Interface API
 *
 */

#ifndef INC_SSD1306_UI_H_
#define INC_SSD1306_UI_H_


#include "ssd1306_driver.h"
#include "ssd1306_graphics.h"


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

void SSD1306_UI_SetState(SSD1306_UI_State_t *pState);


/*
 * ================================================================
 * UI Initialization
 * ================================================================
 */

void SSD1306_UI_Init(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * Screen Control
 * ================================================================
 */

void SSD1306_UI_Clear(SSD1306_Handle_t *pSSD1306);

void SSD1306_UI_Show(SSD1306_Handle_t *pSSD1306);


/*
 * ================================================================
 * Text
 * ================================================================
 */

void SSD1306_UI_Title(SSD1306_Handle_t *pSSD1306, char *pTitle);

void SSD1306_UI_Label(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, char *pText);

void SSD1306_UI_Value(SSD1306_Handle_t *pSSD1306, uint8_t X, uint8_t Y, char *pValue);


/*
 * ================================================================
 * Status
 * ================================================================
 */

void SSD1306_UI_Status(SSD1306_Handle_t *pSSD1306, char *pStatus);

void SSD1306_UI_Warning(SSD1306_Handle_t *pSSD1306, char *pMessage);


/*
 * ================================================================
 * Controller Screens
 * ================================================================
 */

void SSD1306_UI_ShowHomeScreen(SSD1306_Handle_t *pSSD1306);

void SSD1306_UI_ShowStatusScreen(SSD1306_Handle_t *pSSD1306);

void SSD1306_UI_ShowSettingsScreen(SSD1306_Handle_t *pSSD1306);


#endif /* INC_SSD1306_UI_H_ */

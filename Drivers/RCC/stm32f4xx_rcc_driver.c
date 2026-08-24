/*
 * stm32f446xx_rcc_driver.c
 *
 *  Created on: Aug 24, 2026
 *      Author: Aryan
 */


#include <stm32f4xx_rcc_driver.h>


/*
 * AHB prescaler values corresponding to HPRE[3:0]
 *
 * 0xxx -> /1
 * 1000 -> /2
 * 1001 -> /4
 * 1010 -> /8
 * 1011 -> /16
 * 1100 -> /64
 * 1101 -> /128
 * 1110 -> /256
 * 1111 -> /512
 */
static uint16_t AHB_PreScaler[8] = {2, 4, 8, 16, 64, 128, 256, 512};


/*
 * APB prescaler values corresponding to PPRE1/PPRE2[2:0]
 *
 * 0xx -> /1
 * 100 -> /2
 * 101 -> /4
 * 110 -> /8
 * 111 -> /16
 */
static uint8_t APB_PreScaler[4] = {2, 4, 8, 16};


/*
 * @fn             - RCC_GetPCLK1Value
 *
 * @brief          - Returns APB1 peripheral clock frequency
 *
 * @param[in]      - None
 *
 * @return         - APB1 clock frequency in Hz
 */
uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1;
	uint32_t SystemClk;

	uint8_t clksrc;
	uint8_t temp;
	uint16_t ahbp;
	uint8_t apb1p;


	/*
	 * Determine system clock source
	 *
	 * 00 = HSI
	 * 01 = HSE
	 * 10 = PLL
	 */
	clksrc = ((RCC->CFGR >> 2) & 0x3);


	if (clksrc == 0)
	{
		/*
		 * HSI = 16 MHz
		 */
		SystemClk = HSI_VALUE;
	}
	else if (clksrc == 1)
	{
		/*
		 * HSE
		 *
		 * The HSE frequency is board dependent.
		 * For now this project uses 8 MHz.
		 */
		SystemClk = HSE_VALUE;
	}
	else if (clksrc == 2)
	{
		/*
		 * PLL
		 */
		SystemClk = RCC_GetPLLOutputClock();
	}
	else
	{
		SystemClk = 16000000U;
	}


	/*
	 * Determine AHB prescaler
	 *
	 * HPRE = bits 7:4
	 */
	temp = ((RCC->CFGR >> 4) & 0xF);


	if (temp < 8)
	{
		ahbp = 1;
	}
	else
	{
		ahbp = AHB_PreScaler[temp - 8];
	}


	/*
	 * Determine APB1 prescaler
	 *
	 * PPRE1 = bits 12:10
	 */
	temp = ((RCC->CFGR >> 10) & 0x7);


	if (temp < 4)
	{
		apb1p = 1;
	}
	else
	{
		apb1p = APB_PreScaler[temp - 4];
	}


	/*
	 * PCLK1 = SYSCLK / AHB prescaler / APB1 prescaler
	 */
	pclk1 = (SystemClk / ahbp) / apb1p;


	return pclk1;
}


/*
 * @fn             - RCC_GetPCLK2Value
 *
 * @brief          - Returns APB2 peripheral clock frequency
 *
 * @param[in]      - None
 *
 * @return         - APB2 clock frequency in Hz
 */
uint32_t RCC_GetPCLK2Value(void)
{
	uint32_t pclk2;
	uint32_t SystemClk;

	uint8_t clksrc;
	uint8_t temp;
	uint16_t ahbp;
	uint8_t apb2p;


	/*
	 * Determine system clock source
	 */
	clksrc = ((RCC->CFGR >> 2) & 0x3);


	if (clksrc == 0)
	{
		/*
		 * HSI = 16 MHz
		 */
		SystemClk = 16000000U;
	}
	else if (clksrc == 1)
	{
		/*
		 * HSE = 8 MHz
		 */
		SystemClk = 8000000U;
	}
	else if (clksrc == 2)
	{
		/*
		 * PLL
		 */
		SystemClk = RCC_GetPLLOutputClock();
	}
	else
	{
		SystemClk = 16000000U;
	}


	/*
	 * Determine AHB prescaler
	 */
	temp = ((RCC->CFGR >> 4) & 0xF);


	if (temp < 8)
	{
		ahbp = 1;
	}
	else
	{
		ahbp = AHB_PreScaler[temp - 8];
	}


	/*
	 * Determine APB2 prescaler
	 *
	 * PPRE2 = bits 15:13
	 */
	temp = ((RCC->CFGR >> 13) & 0x7);


	if (temp < 4)
	{
		apb2p = 1;
	}
	else
	{
		apb2p = APB_PreScaler[temp - 4];
	}


	/*
	 * PCLK2 = SYSCLK / AHB prescaler / APB2 prescaler
	 */
	pclk2 = (SystemClk / ahbp) / apb2p;


	return pclk2;
}


/*
 * @fn             - RCC_GetPLLOutputClock
 *
 * @brief          - Returns main PLL output clock frequency
 *
 * @param[in]      - None
 *
 * @return         - PLL output clock frequency in Hz
 */
uint32_t RCC_GetPLLOutputClock(void)
{
	uint32_t pll_input_clock;
	uint32_t vco_frequency;
	uint32_t pll_output_clock;

	uint32_t pllm;
	uint32_t plln;
	uint32_t pllp;

	uint8_t pll_source;


	/*
	 * Read PLL source
	 *
	 * PLLSRC bit:
	 * 0 = HSI
	 * 1 = HSE
	 */
	pll_source = ((RCC->PLLCFGR >> 22) & 0x1);


	if (pll_source == 0)
	{
		/*
		 * HSI = 16 MHz
		 */
		pll_input_clock = 16000000U;
	}
	else
	{
		/*
		 * HSE = 8 MHz
		 *
		 * This assumes the board/project uses an 8 MHz HSE.
		 */
		pll_input_clock = 8000000U;
	}


	/*
	 * PLLM
	 *
	 * PLLM = bits 5:0
	 */
	pllm = RCC->PLLCFGR & 0x3F;


	/*
	 * PLLN
	 *
	 * PLLN = bits 14:6
	 */
	plln = (RCC->PLLCFGR >> 6) & 0x1FF;


	/*
	 * PLLP
	 *
	 * PLLP encoding:
	 *
	 * 00 -> /2
	 * 01 -> /4
	 * 10 -> /6
	 * 11 -> /8
	 */
	pllp = ((RCC->PLLCFGR >> 16) & 0x3);


	if (pllp == 0)
	{
		pllp = 2;
	}
	else if (pllp == 1)
	{
		pllp = 4;
	}
	else if (pllp == 2)
	{
		pllp = 6;
	}
	else
	{
		pllp = 8;
	}


	/*
	 * VCO input:
	 *
	 * VCO input = PLL input / PLLM
	 *
	 * VCO output:
	 *
	 * VCO output = VCO input * PLLN
	 */
	vco_frequency = (pll_input_clock / pllm) * plln;


	/*
	 * Main PLL output:
	 *
	 * PLL output = VCO output / PLLP
	 */
	pll_output_clock = vco_frequency / pllp;


	return pll_output_clock;
}

/*
 * system_stm32f4xx.c
 *
 * Minimal system configuration for STM32F446
 *
 * This project uses custom peripheral drivers and the
 * custom STM32F446 device header instead of the STM32 HAL/CMSIS
 * system implementation.
 */

#include <stdint.h>


/*
 * System core clock frequency.
 *
 * STM32F446 starts with the HSI clock at 16 MHz after reset.
 */
uint32_t SystemCoreClock = 16000000U;


/*
 * System initialization.
 *
 * This function is called from the startup code before main().
 *
 * For now, we are leaving the system clock at its reset/default
 * configuration (HSI = 16 MHz).
 *
 * Clock configuration can be added here later when we study RCC
 * and PLL configuration.
 */
void SystemInit(void)
{
}


/*
 * Update SystemCoreClock variable.
 *
 * Since we are currently leaving the clock configuration at the
 * default 16 MHz HSI, there is nothing to calculate yet.
 */
void SystemCoreClockUpdate(void)
{
    SystemCoreClock = 16000000U;
}

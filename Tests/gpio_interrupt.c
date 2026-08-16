#include "gpio_driver.h"


int main(void)
{
    GPIO_Handle_t GPIO_Led;
    GPIO_Handle_t GPIO_Button;


    /* LED configuration */

    GPIO_Led.pGPIOx = GPIOA;

    GPIO_Led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_Led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GPIO_Led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_Led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_Led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_Led.GPIO_PinConfig.GPIO_PinAltFunMode = 0;

    GPIO_Init(&GPIO_Led);


    /* Button configuration */

    GPIO_Button.pGPIOx = GPIOC;

    GPIO_Button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GPIO_Button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;
    GPIO_Button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_Button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_Button.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_Button.GPIO_PinConfig.GPIO_PinAltFunMode = 0;

    GPIO_Init(&GPIO_Button);


    /* Configure NVIC */

    GPIO_IRQPriorityConfig(EXTI15_10_IRQn, NVIC_IRQ_PRI15);
    GPIO_IRQInterruptConfig(EXTI15_10_IRQn, ENABLE);


    while (1)
    {
    }
}


void EXTI15_10_IRQHandler(void)
{
    GPIO_IRQHandling(GPIO_PIN_NO_13);

    GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
}

#include "gpio_driver.h"

int main(void)
{
    GPIO_Handle_t GPIO_Led;
    GPIO_Handle_t GPIO_Button;

    /* LED configuration: PA5 */

    GPIO_Led.pGPIOx = GPIOA;

    GPIO_Led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
    GPIO_Led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GPIO_Led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_Led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_Led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_Led.GPIO_PinConfig.GPIO_PinAltFunMode = 0;

    GPIO_Init(&GPIO_Led);

    /* Button configuration: PC13 */

    GPIO_Button.pGPIOx = GPIOC;

    GPIO_Button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GPIO_Button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
    GPIO_Button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    GPIO_Button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPIO_Button.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_Button.GPIO_PinConfig.GPIO_PinAltFunMode = 0;

    GPIO_Init(&GPIO_Button);

    /* Initial button state */
    uint8_t button_state = GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13);

    while (1)
    {
        uint8_t current_state = GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13);

        /*
         * Button is active-low.
         *
         * Detect the transition:
         *
         * Released → Pressed
         *
         * Released = 1
         * Pressed  = 0
         */
        if ((button_state == GPIO_PIN_SET) &&
            (current_state == GPIO_PIN_RESET))
        {
            GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
        }

        button_state = current_state;
    }
}

/**
 * @file button_hal.c
 * @brief GPIO-backed hardware implementation for the Button driver.
 */

#include "button_hal.h"
#include "gpio/gpio.h"

void BUTTON_HAL_Init(void)
{
    /*
     * GPIO_Init() is owned by system initialization and configures all
     * logical board pins, including GPIO_BUTTON. Do not call it here:
     * doing so would reinitialize unrelated pins.
     */
}

BUTTON_HAL_State_t BUTTON_HAL_Read(BUTTON_HAL_Id_t button)
{
    static const GPIO_Name_t button_gpio_map[BUTTON_HAL_ID_COUNT] =
    {
        [BUTTON_HAL_MODE]      = GPIO_BUTTON,
        [BUTTON_HAL_INTENSITY] = GPIO_INTENSITY_BUTTON
    };

    if (button >= BUTTON_HAL_ID_COUNT)
    {
        return BUTTON_HAL_RELEASED;
    }

    /* Board buttons are active-low with pull-up configuration. */
    return (GPIO_Read(button_gpio_map[button]) == GPIO_LOW)
           ? BUTTON_HAL_PRESSED
           : BUTTON_HAL_RELEASED;
}

void BUTTON_HAL_Deinit(void)
{
    /*
     * GPIO_BUTTON belongs to the shared GPIO driver. Its lifecycle is
     * intentionally not changed when the Button module is deinitialized.
     */
}

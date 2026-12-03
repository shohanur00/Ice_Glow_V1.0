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

BUTTON_HAL_State_t BUTTON_HAL_Read(void)
{
    /* Board configuration: GPIO_BUTTON is active-low with pull-up. */
    return (GPIO_Read(GPIO_BUTTON) == GPIO_LOW)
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

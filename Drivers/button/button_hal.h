/**
 * @file button_hal.h
 * @brief Hardware interface for the generic Button driver.
 *
 * The Button core depends only on this interface. GPIO polarity and
 * hardware access are handled by button_hal.c.
 */

#ifndef BUTTON_HAL_H
#define BUTTON_HAL_H

#include <stdint.h>

typedef enum
{
    BUTTON_HAL_RELEASED = 0U,
    BUTTON_HAL_PRESSED  = 1U
} BUTTON_HAL_State_t;

typedef enum
{
    BUTTON_HAL_MODE = 0U,
    BUTTON_HAL_INTENSITY,
    BUTTON_HAL_ID_COUNT
} BUTTON_HAL_Id_t;

/**
 * @brief Initialize the button hardware interface.
 *
 * The board GPIO driver owns physical pin configuration. Therefore
 * GPIO_Init() must be called by system initialization before BUTTON_Init().
 */
void BUTTON_HAL_Init(void);

/** @brief Return the logical button state, independent of pin polarity. */
BUTTON_HAL_State_t BUTTON_HAL_Read(BUTTON_HAL_Id_t button);

/**
 * @brief Release resources owned by this HAL.
 *
 * The shared GPIO driver owns the pin lifecycle; this function must not
 * deinitialize the shared GPIO subsystem.
 */
void BUTTON_HAL_Deinit(void);

#endif /* BUTTON_HAL_H */

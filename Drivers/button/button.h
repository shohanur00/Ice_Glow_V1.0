/**
 * @file button.h
 * @brief Generic single-button driver with debounce and press events.
 *
 * The driver uses the logical GPIO_BUTTON pin and millisecond reference time.
 * BUTTON_Scan() must be called periodically. Alternatively,
 * BUTTON_Scan_Mainloop_Service() may be called from a 1 ms service loop.
 */

#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

/* Default timing configuration (milliseconds). */
#ifndef BUTTON_DEBOUNCE_TIME
#define BUTTON_DEBOUNCE_TIME          (30U)
#endif

#ifndef BUTTON_SHORT_PRESS_TIME_MIN
#define BUTTON_SHORT_PRESS_TIME_MIN   (5U)
#endif

#ifndef BUTTON_SHORT_PRESS_TIME_MAX
#define BUTTON_SHORT_PRESS_TIME_MAX   (700U)
#endif

#ifndef BUTTON_LONG_PRESS_TIME
#define BUTTON_LONG_PRESS_TIME        (1800U)
#endif

typedef enum
{
    BUTTON_STATE_RELEASED = 0U,
    BUTTON_STATE_PRESSED  = 1U
} BUTTON_State_t;

typedef enum
{
    BUTTON_TRIGGER_NOT_PRESSED = 0U,
    BUTTON_TRIGGER_JUST_PRESSED,
    BUTTON_TRIGGER_CONSTANT_PRESSED,
    BUTTON_TRIGGER_RELEASED
} BUTTON_Trigger_t;

/* Module initialization and processing. */
void BUTTON_Init(void);
void BUTTON_Deinit(void);

/**
 * @brief Process button input using a monotonic millisecond timestamp.
 * @param ref_time Current time in milliseconds. Unsigned wraparound is safe.
 */
void BUTTON_Scan(uint32_t ref_time);

/**
 * @brief Convenience service for a loop called at exactly 1 ms intervals.
 */
void BUTTON_Scan_Mainloop_Service(void);

/* State and event APIs. Event getters are one-shot (read-and-clear). */
uint8_t BUTTON_Result_Get(void);
uint8_t BUTTON_Constant_Pressed(void);
uint8_t BUTTON_Short_Pressed(void);
uint8_t BUTTON_Long_Pressed(void);

/* Diagnostics and counters. */
uint32_t BUTTON_Press_Duration_Get(void);
uint8_t BUTTON_Trigger_Method_Get(void);
uint8_t BUTTON_Long_Press_Reg_Get(void);
uint16_t BUTTON_Short_Press_Counter_Get(void);
uint16_t BUTTON_Long_Press_Counter_Get(void);

#endif /* BUTTON_H */

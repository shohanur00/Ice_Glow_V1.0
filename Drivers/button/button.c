#include "button.h"
#include "button_hal.h"

#include <stddef.h>

#define BUTTON_COUNTER_MAX (0xFFFFU)

typedef struct
{
    uint8_t  initialized;
    uint8_t  stable_state;
    uint8_t  candidate_state;
    uint8_t  long_press_fired;
    uint8_t  press_timing_armed;
    uint8_t  short_press_event;
    uint8_t  long_press_event;
    uint8_t  long_press_reg;
    uint8_t  trigger_method;

    uint32_t candidate_since;
    uint32_t press_started_at;
    uint32_t press_duration;

    uint16_t short_press_counter;
    uint16_t long_press_counter;
    uint32_t mainloop_time;
} BUTTON_Control_t;

static BUTTON_Control_t Button;

/* Hardware polarity and GPIO access are isolated in the HAL. */
static uint8_t BUTTON_ReadRawState(void)
{
    return (BUTTON_HAL_Read() == BUTTON_HAL_PRESSED)
           ? BUTTON_STATE_PRESSED
           : BUTTON_STATE_RELEASED;
}

void BUTTON_Init(void)
{
    uint8_t initial_state;

    BUTTON_HAL_Init();
    initial_state = BUTTON_ReadRawState();

    Button.initialized         = 1U;
    Button.stable_state        = initial_state;
    Button.candidate_state     = initial_state;
    Button.long_press_fired    = 0U;
    Button.press_timing_armed  = 0U;
    Button.short_press_event   = 0U;
    Button.long_press_event    = 0U;
    Button.long_press_reg      = 0U;
    Button.trigger_method      = BUTTON_TRIGGER_NOT_PRESSED;
    Button.candidate_since     = 0U;
    Button.press_started_at    = 0U;
    Button.press_duration      = 0U;
    Button.short_press_counter = 0U;
    Button.long_press_counter  = 0U;
    Button.mainloop_time       = 0U;

}

void BUTTON_Deinit(void)
{
    BUTTON_HAL_Deinit();
    Button.initialized = 0U;
    Button.stable_state = BUTTON_STATE_RELEASED;
    Button.candidate_state = BUTTON_STATE_RELEASED;
    Button.short_press_event = 0U;
    Button.long_press_event = 0U;
    Button.long_press_reg = 0U;
    Button.trigger_method = BUTTON_TRIGGER_NOT_PRESSED;
}

void BUTTON_Scan(uint32_t ref_time)
{
    uint8_t raw_state;
    uint32_t elapsed;

    if (Button.initialized == 0U)
    {
        return;
    }

    raw_state = BUTTON_ReadRawState();

    /* Track a possible transition until it remains stable for debounce time. */
    if (raw_state != Button.candidate_state)
    {
        Button.candidate_state = raw_state;
        Button.candidate_since = ref_time;
    }

    if (Button.candidate_state != Button.stable_state)
    {
        elapsed = ref_time - Button.candidate_since;

        if (elapsed >= BUTTON_DEBOUNCE_TIME)
        {
            Button.stable_state = Button.candidate_state;

            if (Button.stable_state == BUTTON_STATE_PRESSED)
            {
                Button.trigger_method = BUTTON_TRIGGER_JUST_PRESSED;
                Button.press_started_at = ref_time;
                Button.press_timing_armed = 1U;
                Button.press_duration = 0U;
                Button.long_press_fired = 0U;
                Button.long_press_reg = 0U;
                Button.short_press_event = 0U;
                Button.long_press_event = 0U;
            }
            else
            {
                Button.trigger_method = BUTTON_TRIGGER_RELEASED;
                Button.press_duration = ref_time - Button.press_started_at;
                Button.long_press_reg = 0U;
                Button.press_timing_armed = 0U;

                if ((Button.long_press_fired == 0U) &&
                    (Button.press_duration >= BUTTON_SHORT_PRESS_TIME_MIN) &&
                    (Button.press_duration <= BUTTON_SHORT_PRESS_TIME_MAX))
                {
                    Button.short_press_event = 1U;

                    if (Button.short_press_counter < BUTTON_COUNTER_MAX)
                    {
                        Button.short_press_counter++;
                    }
                }
            }
        }
        else
        {
            Button.trigger_method = (Button.stable_state == BUTTON_STATE_PRESSED)
                                    ? BUTTON_TRIGGER_CONSTANT_PRESSED
                                    : BUTTON_TRIGGER_NOT_PRESSED;
        }
    }
    else if (Button.stable_state == BUTTON_STATE_PRESSED)
    {
        Button.trigger_method = BUTTON_TRIGGER_CONSTANT_PRESSED;
    }
    else
    {
        Button.trigger_method = BUTTON_TRIGGER_NOT_PRESSED;
    }

    if (Button.stable_state == BUTTON_STATE_PRESSED)
    {
        /* If the input was already held at init, start timing on first scan. */
        if (Button.press_timing_armed == 0U)
        {
            Button.press_started_at = ref_time;
            Button.press_timing_armed = 1U;
        }

        Button.press_duration = ref_time - Button.press_started_at;

        if ((Button.press_duration >= BUTTON_LONG_PRESS_TIME) &&
            (Button.long_press_fired == 0U))
        {
            Button.long_press_fired = 1U;
            Button.long_press_reg = 1U;
            Button.long_press_event = 1U;

            if (Button.long_press_counter < BUTTON_COUNTER_MAX)
            {
                Button.long_press_counter++;
            }
        }
    }
}

void BUTTON_Scan_Mainloop_Service(void)
{
    Button.mainloop_time++;
    BUTTON_Scan(Button.mainloop_time);
}

uint8_t BUTTON_Result_Get(void)
{
    return Button.stable_state;
}

uint8_t BUTTON_Constant_Pressed(void)
{
    return (Button.stable_state == BUTTON_STATE_PRESSED) ? 1U : 0U;
}

uint8_t BUTTON_Short_Pressed(void)
{
    uint8_t event = Button.short_press_event;
    Button.short_press_event = 0U;
    return event;
}

uint8_t BUTTON_Long_Pressed(void)
{
    uint8_t event = Button.long_press_event;
    Button.long_press_event = 0U;
    return event;
}

uint32_t BUTTON_Press_Duration_Get(void)
{
    return Button.press_duration;
}

uint8_t BUTTON_Trigger_Method_Get(void)
{
    return Button.trigger_method;
}

uint8_t BUTTON_Long_Press_Reg_Get(void)
{
    return Button.long_press_reg;
}

uint16_t BUTTON_Short_Press_Counter_Get(void)
{
    return Button.short_press_counter;
}

uint16_t BUTTON_Long_Press_Counter_Get(void)
{
    return Button.long_press_counter;
}

/* ============================================================================
 * Instance-based multi-button implementation
 * ============================================================================
 *
 * Each handle owns its debounce state, press timing, and pending events.
 * The application supplies the GPIO read callback through BUTTON_Config_t.
 */

static uint32_t BUTTON_GetConfigTime(uint32_t configured,
                                     uint32_t default_value)
{
    return (configured == 0U) ? default_value : configured;
}

uint8_t BUTTON_InitInstance(BUTTON_Handle_t *handle,
                            const BUTTON_Config_t *config,
                            uint32_t ref_time)
{
    BUTTON_State_t initial_state;

    if ((handle == NULL) || (config == NULL) || (config->read == NULL))
    {
        return 0U;
    }

    handle->config = *config;
    handle->config.debounce_time_ms =
        BUTTON_GetConfigTime(config->debounce_time_ms, BUTTON_DEBOUNCE_TIME);
    handle->config.short_press_min_ms =
        BUTTON_GetConfigTime(config->short_press_min_ms, BUTTON_SHORT_PRESS_TIME_MIN);
    handle->config.short_press_max_ms =
        BUTTON_GetConfigTime(config->short_press_max_ms, BUTTON_SHORT_PRESS_TIME_MAX);
    handle->config.long_press_time_ms =
        BUTTON_GetConfigTime(config->long_press_time_ms, BUTTON_LONG_PRESS_TIME);
    handle->config.multi_click_timeout_ms =
        BUTTON_GetConfigTime(config->multi_click_timeout_ms, BUTTON_MULTI_CLICK_TIMEOUT);

    if ((handle->config.short_press_min_ms > handle->config.short_press_max_ms) ||
        (handle->config.long_press_time_ms == 0U) ||
        (handle->config.multi_click_timeout_ms == 0U))
    {
        handle->initialized = 0U;
        return 0U;
    }

    initial_state = handle->config.read(handle->config.context);

    handle->raw_state = initial_state;
    handle->stable_state = initial_state;
    handle->raw_state_since = ref_time;
    handle->press_started_at = ref_time;
    handle->last_release_at = ref_time;
    handle->pending_press_duration = 0U;
    handle->pending_events = BUTTON_EVENT_NONE;
    handle->click_count = 0U;
    handle->long_press_reported = 0U;
    handle->initialized = 1U;

    return 1U;
}

void BUTTON_DeinitInstance(BUTTON_Handle_t *handle)
{
    if (handle == NULL)
    {
        return;
    }

    handle->initialized = 0U;
    handle->stable_state = BUTTON_STATE_RELEASED;
    handle->raw_state = BUTTON_STATE_RELEASED;
    handle->pending_events = BUTTON_EVENT_NONE;
    handle->click_count = 0U;
    handle->long_press_reported = 0U;
}

void BUTTON_Process(BUTTON_Handle_t *handle, uint32_t ref_time)
{
    BUTTON_State_t raw_state;
    uint32_t press_duration;

    if ((handle == NULL) || (handle->initialized == 0U))
    {
        return;
    }

    raw_state = handle->config.read(handle->config.context);

    if (raw_state != handle->raw_state)
    {
        handle->raw_state = raw_state;
        handle->raw_state_since = ref_time;
    }

    if ((handle->raw_state != handle->stable_state) &&
        ((uint32_t)(ref_time - handle->raw_state_since) >=
         handle->config.debounce_time_ms))
    {
        handle->stable_state = handle->raw_state;

        if (handle->stable_state == BUTTON_STATE_PRESSED)
        {
            handle->press_started_at = ref_time;
            handle->pending_events |= BUTTON_EVENT_PRESSED;
        }
        else
        {
            press_duration = (uint32_t)(ref_time - handle->press_started_at);
            handle->pending_press_duration = press_duration;
            handle->last_release_at = ref_time;
            if (press_duration >= handle->config.long_press_time_ms)
            {
                handle->long_press_reported = 1U;
            }

            handle->pending_events |= BUTTON_EVENT_RELEASED;

            if ((press_duration >= handle->config.short_press_min_ms) &&
                ((press_duration <= handle->config.short_press_max_ms) ||
                 (handle->long_press_reported != 0U)))
            {
                if (handle->click_count < 3U)
                {
                    handle->click_count++;
                }
            }
            else
            {
                /* An invalid-duration press breaks the pending click sequence. */
                handle->click_count = 0U;
                handle->long_press_reported = 0U;
            }
        }
    }

    if (handle->stable_state == BUTTON_STATE_PRESSED)
    {
        handle->pending_press_duration =
            (uint32_t)(ref_time - handle->press_started_at);
    }
    else if ((handle->click_count != 0U) &&
             ((uint32_t)(ref_time - handle->last_release_at) >=
              handle->config.multi_click_timeout_ms))
    {
        if (handle->long_press_reported != 0U)
        {
            if (handle->click_count == 1U)
            {
                handle->pending_events |= BUTTON_EVENT_LONG_PRESS;
            }
            else if (handle->click_count == 2U)
            {
                handle->pending_events |= BUTTON_EVENT_DOUBLE_LONG_PRESS;
            }
            else
            {
                handle->pending_events |= BUTTON_EVENT_TRIPLE_LONG_PRESS;
            }
        }
        else
        {
            if (handle->click_count == 1U)
            {
                handle->pending_events |= BUTTON_EVENT_SHORT_PRESS;
            }
            else if (handle->click_count == 2U)
            {
                handle->pending_events |= BUTTON_EVENT_DOUBLE_SHORT_PRESS;
            }
            else
            {
                handle->pending_events |= BUTTON_EVENT_TRIPLE_SHORT_PRESS;
            }
        }

        handle->click_count = 0U;
        handle->long_press_reported = 0U;
    }
}

uint16_t BUTTON_GetEvents(BUTTON_Handle_t *handle)
{
    uint16_t events;

    if ((handle == NULL) || (handle->initialized == 0U))
    {
        return BUTTON_EVENT_NONE;
    }

    events = handle->pending_events;
    handle->pending_events = BUTTON_EVENT_NONE;

    return events;
}

BUTTON_State_t BUTTON_GetState(const BUTTON_Handle_t *handle)
{
    if ((handle == NULL) || (handle->initialized == 0U))
    {
        return BUTTON_STATE_RELEASED;
    }

    return handle->stable_state;
}

uint32_t BUTTON_GetPressDuration(const BUTTON_Handle_t *handle)
{
    if ((handle == NULL) || (handle->initialized == 0U))
    {
        return 0U;
    }

    return handle->pending_press_duration;
}

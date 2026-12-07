/**
 * @file button.h
 * @brief Generic multi-button interface with debounce and multi-click events.
 *
 * Each physical button is represented by an independent BUTTON_Handle_t.
 * The application supplies a read callback, keeping this driver independent
 * from the board GPIO implementation.
 *
 * BUTTON_Process() must be called periodically for every initialized handle.
 * All timestamps are monotonic milliseconds; unsigned wraparound is safe.
 */

#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

/* Default timing configuration (milliseconds). */
#ifndef BUTTON_DEBOUNCE_TIME
#define BUTTON_DEBOUNCE_TIME              (30U)
#endif

#ifndef BUTTON_SHORT_PRESS_TIME_MIN
#define BUTTON_SHORT_PRESS_TIME_MIN       (5U)
#endif

#ifndef BUTTON_SHORT_PRESS_TIME_MAX
#define BUTTON_SHORT_PRESS_TIME_MAX       (700U)
#endif

#ifndef BUTTON_LONG_PRESS_TIME
#define BUTTON_LONG_PRESS_TIME            (3000U)
#endif

#ifndef BUTTON_MULTI_CLICK_TIMEOUT
#define BUTTON_MULTI_CLICK_TIMEOUT        (350U)
#endif

typedef enum
{
    BUTTON_STATE_RELEASED = 0U,
    BUTTON_STATE_PRESSED  = 1U
} BUTTON_State_t;

/**
 * @brief Events are bit flags. One call to BUTTON_GetEvents() returns and
 *        clears all events accumulated since the previous call.
 *
 * For a click sequence, only its final classification is reported:
 * single, double, or triple. A sequence does not also report its shorter
 * prefixes.
 */
typedef enum
{
    BUTTON_EVENT_NONE                = 0x0000U,
    BUTTON_EVENT_PRESSED             = 0x0001U,
    BUTTON_EVENT_RELEASED            = 0x0002U,
    BUTTON_EVENT_SHORT_PRESS         = 0x0004U,
    BUTTON_EVENT_LONG_PRESS          = 0x0008U,
    BUTTON_EVENT_DOUBLE_SHORT_PRESS  = 0x0010U,
    BUTTON_EVENT_DOUBLE_LONG_PRESS   = 0x0020U,
    BUTTON_EVENT_TRIPLE_SHORT_PRESS  = 0x0040U,
    BUTTON_EVENT_TRIPLE_LONG_PRESS   = 0x0080U,
    BUTTON_EVENT_LONG_PRESS_HOLD     = 0x0100U,
    BUTTON_EVENT_SHORT_PRESS_IMMEDIATE = 0x0200U
} BUTTON_Event_t;

/** @brief Hardware-independent button input callback. */
typedef BUTTON_State_t (*BUTTON_ReadCallback_t)(void *context);

/** @brief Per-button configuration. Zero timing fields select defaults. */
typedef struct
{
    BUTTON_ReadCallback_t read;
    void *context;
    uint32_t debounce_time_ms;
    uint32_t short_press_min_ms;
    uint32_t short_press_max_ms;
    uint32_t long_press_time_ms;
    uint32_t multi_click_timeout_ms;
} BUTTON_Config_t;

/**
 * @brief Per-button runtime state.
 *
 * Application code should allocate one handle per physical button and treat
 * its members as driver-owned. Initialize it with BUTTON_InitInstance().
 */
typedef struct
{
    BUTTON_Config_t config;
    BUTTON_State_t raw_state;
    BUTTON_State_t stable_state;
    uint32_t raw_state_since;
    uint32_t press_started_at;
    uint32_t last_release_at;
    uint32_t pending_press_duration;
    uint16_t pending_events;
    uint8_t click_count;
    uint8_t initialized;
    uint8_t long_press_reported;
    uint8_t long_press_hold_reported;
} BUTTON_Handle_t;

/*
 * Instance-based multi-button API.
 * Each button requires its own BUTTON_Handle_t and BUTTON_Config_t.
 */
uint8_t BUTTON_InitInstance(BUTTON_Handle_t *handle,
                            const BUTTON_Config_t *config,
                            uint32_t ref_time);

void BUTTON_DeinitInstance(BUTTON_Handle_t *handle);

/**
 * @brief Process one button instance using a monotonic millisecond timestamp.
 * @param handle Button instance to process.
 * @param ref_time Current time in milliseconds. Unsigned wraparound is safe.
 */
void BUTTON_Process(BUTTON_Handle_t *handle, uint32_t ref_time);

/**
 * @brief Return all pending event flags and clear them (read-and-clear).
 * @param handle Button instance.
 */
uint16_t BUTTON_GetEvents(BUTTON_Handle_t *handle);

/** @brief Return the debounced state of one button. */
BUTTON_State_t BUTTON_GetState(const BUTTON_Handle_t *handle);

/** @brief Return the current or most recently completed press duration in ms. */
uint32_t BUTTON_GetPressDuration(const BUTTON_Handle_t *handle);

/*
 * Legacy single-button API.
 *
 * The driver uses the logical GPIO_BUTTON pin and millisecond reference time.
 * BUTTON_Scan() must be called periodically. Alternatively,
 * BUTTON_Scan_Mainloop_Service() may be called from a 1 ms service loop.
 */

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

typedef enum
{
    BUTTON_TRIGGER_NOT_PRESSED = 0U,
    BUTTON_TRIGGER_JUST_PRESSED,
    BUTTON_TRIGGER_CONSTANT_PRESSED,
    BUTTON_TRIGGER_RELEASED
} BUTTON_Trigger_t;


/*
 * Simple logical-button API.
 * Call BUTTON_InitAll() after GPIO_Init(), then call BUTTON_ProcessAll()
 * periodically. BUTTON_Check() and BUTTON_CheckDouble() are read-and-clear.
 */
typedef enum
{
    BUTTON_MODE = 0U,
    BUTTON_INTENSITY,
    BUTTON_ID_COUNT
} BUTTON_Id_t;

uint8_t BUTTON_InitAll(uint32_t ref_time);
void BUTTON_ProcessAll(uint32_t ref_time);
uint8_t BUTTON_Check(BUTTON_Id_t button, BUTTON_Event_t event);
uint8_t BUTTON_CheckDouble(BUTTON_Id_t button_a,
                           BUTTON_Id_t button_b,
                           BUTTON_Event_t event);

#endif /* BUTTON_H */

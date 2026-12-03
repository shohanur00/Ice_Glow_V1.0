#include "firmware.h"

#include <stdint.h>

#include "cdefs/cdefs.h"
#include "stm32g030xx.h"

#include "board.h"
#include "systemclock/systemclock.h"
#include "gpio/gpio.h"
#include "timecore/timecore.h"
#include "logger/frontend/logger.h"
#include "ws2812/ws2812.h"
#include "button/button.h"


static uint8_t button_update_state = 0U;

uint8_t LED_Timer;


static void Wheel(uint8_t pos, uint8_t *r, uint8_t *g, uint8_t *b)
{
    pos = 255U - pos;
    if (pos < 85U)
    {
        *r = 255U - pos * 3U;  *g = 0U;             *b = pos * 3U;
    }
    else if (pos < 170U)
    {
        pos -= 85U;
        *r = 0U;               *g = pos * 3U;       *b = 255U - pos * 3U;
    }
    else
    {
        pos -= 170U;
        *r = pos * 3U;         *g = 255U - pos * 3U; *b = 0U;
    }
}

void Firmware_Setup(void)
{
    /* System initialization */
    SystemClock_Init();
    
    GPIO_Init();
    BUTTON_Init();
    // WS2812_Init();
    TimeCore_Init();

    // LED_Timer = TimeCore_CreateTimer(500);
    // TimeCore_StartTimer(LED_Timer);
    // LOG_Init();

}


/* ============================================================================
 * Application Main Loop
 * ========================================================================== */

void Firmware_Loop(void)
{
    /* WS2812 test: send pixel 0 = red repeatedly so a logic analyzer can
     * trigger on it (a single frame at boot is easy to miss). */
    // WS2812_SetPixel(0, 255, 0, 0);   /* r, g, b */
    // WS2812_SetPixel(1, 0, 255, 0);   /* r, g, b */
    // WS2812_SetPixel(2, 0, 0, 255);   /* r, g, b */
    // WS2812_SetPixel(3, 255, 0, 0);   /* r, g, b */
    // WS2812_SetPixel(4, 0, 255, 0);   /* r, g, b */
    // WS2812_SetPixel(5, 0, 0, 255);   /* r, g, b */
    // WS2812_SetPixel(6, 255, 0, 0);   /* r, g, b */
    // WS2812_SetPixel(7, 0, 255, 0);   /* r, g, b */
    // WS2812_SetPixel(8, 0, 0, 255);   /* r, g, b */
    // WS2812_Clear();
    // WS2812_Show();
    // WS2812_Fill(255, 255, 255);
    // WS2812_Show();
    // WS2812_Show();
    // for (volatile uint32_t d = 0U; d < 200000U; d++)
    // {
    // }

    /* ------------------------------------------------------------------------
     * Time Services
     * ---------------------------------------------------------------------- */

    // if(TimeCore_ContinousExpiredEvent(LED_Timer)){
    //     GPIO_Toggle(GPIO_LED);
    // }

    if (BUTTON_Short_Pressed())
    {
        // GPIO_Toggle(GPIO_LED);
    }

    TimeCore_MainLoop();
    BUTTON_Scan(TimeCore_GetTick());

    /* ------------------------------------------------------------------------
     * Logger Processing
     * ---------------------------------------------------------------------- */

    // LOG_MainLoop(
    //     TimeCore_GetTick()
    // );
}

// void Firmware_Loop(void)
// {
//     static uint8_t offset = 0U;

//     for (uint32_t i = 0U; i < WS2812_PIXEL_COUNT; i++)
//     {
//         uint8_t r, g, b;
//         Wheel((uint8_t)((i * 256U / WS2812_PIXEL_COUNT) + offset), &r, &g, &b);

//         /* উজ্জ্বলতা 1/8, যাতে ব্যাটারি আর LED কম গরম হয় */
//         WS2812_SetPixel(i, r, g, b);
//     }
//     WS2812_Show();

//     offset += 4U;                               /* গতি: বড় মান = দ্রুত */

//     for (volatile uint32_t d = 0U; d < 150000U; d++)   /* delay, নিজে বদলাও */
//     {
//     }
// }
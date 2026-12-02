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



uint8_t LED_Timer;

void Firmware_Setup(void)
{
    /* System initialization */
    SystemClock_Init();
    WS2812_Init();
    WS2812_SetPixel(0, 255, 0, 0);   /* r, g, b */
    WS2812_Show();
    // GPIO_Init();
    // TimeCore_Init();

    // LED_Timer = TimeCore_CreateTimer(500);
    // TimeCore_StartTimer(LED_Timer);
    // LOG_Init();

}


/* ============================================================================
 * Application Main Loop
 * ========================================================================== */

void Firmware_Loop(void)
{

    /* ------------------------------------------------------------------------
     * Time Services
     * ---------------------------------------------------------------------- */

    // if(TimeCore_ContinousExpiredEvent(LED_Timer)){
    //     GPIO_Toggle(GPIO_LED);
    // }


    // TimeCore_MainLoop();


    /* ------------------------------------------------------------------------
     * Logger Processing
     * ---------------------------------------------------------------------- */

    // LOG_MainLoop(
    //     TimeCore_GetTick()
    // );
}

#include "bootloader_app.h"

#include <stdint.h>

#include "cdefs/cdefs.h"
#include "stm32g030xx.h"

#include "board.h"
#include "systemclock/systemclock.h"
#include "gpio/gpio.h"
#include "timecore/timecore.h"
#include "logger/frontend/logger.h"





void Firmware_Setup(void)
{
    /* System initialization */
    SystemClock_Init();
    GPIO_Init();
    TimeCore_Init();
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

    TimeCore_MainLoop();


    /* ------------------------------------------------------------------------
     * Logger Processing
     * ---------------------------------------------------------------------- */

    // LOG_MainLoop(
    //     TimeCore_GetTick()
    // );
}

/* Application module implementation. */
#include "app.h"
#include "stm32g030xx.h"
// #include "bootloader_app.h"
#include "firmware.h"

void App_Setup(void)
{
      Firmware_Setup();
}


void App_Loop(void)
{   
      Firmware_Loop();
}
#include "firmware.h"

#include <stdint.h>

#include "systemclock/systemclock.h"
#include "gpio/gpio.h"
#include "timecore/timecore.h"
#include "ws2812/ws2812.h"
#include "button/button.h"

/* Button long-press duration for this application is 3 seconds. */
#define ICE_GLOW_COLOR_COUNT    (8U)

static uint8_t led_is_on = 0U;
static uint8_t color_index = 0U;

static const uint8_t colors[ICE_GLOW_COLOR_COUNT][3] =
{
    {255U, 183U,   0U},
    {178U, 248U,   0U},
    {255U,   0U, 157U},
    { 11U, 142U,  54U},
    {  0U, 255U, 255U},
    {115U,   0U, 181U},
    {207U,  15U,  54U},
    {  0U, 146U, 255U}
};

static void LED_TurnOn(void)
{
    led_is_on = 1U;
    color_index = 0U;

    /* Every power-on starts with full-brightness white. */
    WS2812_Fill(255U, 255U, 255U);
    WS2812_Show();
}

static void LED_TurnOff(void)
{
    WS2812_Clear();
    WS2812_Show();

    led_is_on = 0U;
    color_index = 0U;
}

static void LED_NextColor(void)
{
    WS2812_Fill(
        colors[color_index][0],
        colors[color_index][1],
        colors[color_index][2]
    );
    WS2812_Show();

    color_index++;

    if (color_index >= ICE_GLOW_COLOR_COUNT)
    {
        color_index = 0U;
    }
}

void Firmware_Setup(void)
{
    SystemClock_Init();
    GPIO_Init();

    /* Initialize the 1 ms time base before scanning the button. */
    TimeCore_Init();

    /* WS2812_Init() clears the strip, so startup state is OFF. */
    WS2812_Init();

    BUTTON_Init();

    led_is_on = 0U;
    color_index = 0U;
}

void Firmware_Loop(void)
{
    TimeCore_MainLoop();
    BUTTON_Scan(TimeCore_GetTick());

    /* Long press toggles the complete LED strip ON/OFF. */
    if (BUTTON_Long_Pressed())
    {
        if (led_is_on == 0U)
        {
            LED_TurnOn();
        }
        else
        {
            LED_TurnOff();
        }
    }
    /* Short press changes color only while the strip is ON. */
    else if (BUTTON_Short_Pressed())
    {
        if (led_is_on != 0U)
        {
            LED_NextColor();
        }
    }
}

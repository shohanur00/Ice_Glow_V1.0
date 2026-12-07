#include "firmware.h"

#include <stdint.h>

#include "systemclock/systemclock.h"
#include "gpio/gpio.h"
#include "timecore/timecore.h"
#include "ws2812/ws2812.h"
#include "button/button.h"

#define ICE_GLOW_COLOR_COUNT       (8U)
#define ICE_GLOW_ANIMATION_COUNT   (5U)
#define ICE_GLOW_FIRST_COLOR_MODE  (1U)
#define ICE_GLOW_FIRST_ANIM_MODE  (ICE_GLOW_FIRST_COLOR_MODE + ICE_GLOW_COLOR_COUNT)
#define ICE_GLOW_LAST_MODE         (ICE_GLOW_FIRST_ANIM_MODE + ICE_GLOW_ANIMATION_COUNT - 1U)
#define ICE_GLOW_ANIMATION_PERIOD  (80U)

static uint8_t led_is_on = 0U;
/* Mode 0: white; modes 1..8: fixed colors; modes 9..13: animations. */
static uint8_t selected_mode = 0U;
static uint32_t animation_last_update = 0U;
static uint16_t animation_step = 0U;
static uint32_t random_state = 0x6D2B79F5UL;

/* LED brightness is changed in 10% steps, with a final 5% level. */
static uint8_t brightness_percent = 100U;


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

static void LED_SetAll(uint8_t r, uint8_t g, uint8_t b)
{
    WS2812_Fill(r, g, b);
    WS2812_Show();
}

static void LED_TurnOn(void)
{
    led_is_on = 1U;
    selected_mode = 0U;
    animation_step = 0U;
    brightness_percent = 100U;
    WS2812_SetBrightness(255U);
    LED_SetAll(255U, 255U, 255U);
}

/* Apply a new brightness level to the currently displayed WS2812 frame. */
static void LED_SetBrightnessPercent(uint8_t percent)
{
    brightness_percent = percent;
    WS2812_SetBrightness((uint8_t)(((uint16_t)percent * 255U) / 100U));
    WS2812_Show();
}

/* 100% -> 90% -> 80% -> ... -> 10% -> 5% -> 100%. */
static void LED_NextIntensity(void)
{
    if (led_is_on == 0U)
    {
        return;
    }

    if (brightness_percent <= 5U)
    {
        LED_SetBrightnessPercent(100U);
    }
    else if (brightness_percent <= 10U)
    {
        LED_SetBrightnessPercent(5U);
    }
    else
    {
        LED_SetBrightnessPercent((uint8_t)(brightness_percent - 10U));
    }
}

static void LED_TurnOff(void)
{
    WS2812_Clear();
    WS2812_Show();
    led_is_on = 0U;
    selected_mode = 0U;
    animation_step = 0U;
}

static void LED_ShowSelectedColor(void)
{
    uint8_t color = (uint8_t)(selected_mode - ICE_GLOW_FIRST_COLOR_MODE);
    LED_SetAll(colors[color][0], colors[color][1], colors[color][2]);
}

static void LED_Wheel(uint8_t position, uint8_t *r, uint8_t *g, uint8_t *b)
{
    position = (uint8_t)(255U - position);

    if (position < 85U)
    {
        *r = (uint8_t)(255U - position * 3U);
        *g = 0U;
        *b = (uint8_t)(position * 3U);
    }
    else if (position < 170U)
    {
        position = (uint8_t)(position - 85U);
        *r = 0U;
        *g = (uint8_t)(position * 3U);
        *b = (uint8_t)(255U - position * 3U);
    }
    else
    {
        position = (uint8_t)(position - 170U);
        *r = (uint8_t)(position * 3U);
        *g = (uint8_t)(255U - position * 3U);
        *b = 0U;
    }
}

static uint32_t LED_RandomNext(void)
{
    random_state ^= random_state << 13;
    random_state ^= random_state >> 17;
    random_state ^= random_state << 5;
    return random_state;
}

/* Animation 1: smoothly flowing rainbow. */
static void LED_Animation_Rainbow(void)
{
    for (uint32_t i = 0U; i < WS2812_PIXEL_COUNT; i++)
    {
        uint8_t r, g, b;
        uint8_t position = (uint8_t)(
            ((i * 256U) / WS2812_PIXEL_COUNT) + (animation_step * 4U)
        );
        LED_Wheel(position, &r, &g, &b);
        WS2812_SetPixel(i, r, g, b);
    }
    WS2812_Show();
}

/* Animation 2: color wipe, changing color after each full pass. */
static void LED_Animation_ColorWipe(void)
{
    uint16_t cycle_length = (uint16_t)(WS2812_PIXEL_COUNT + 1U);
    uint16_t pixel_count = (uint16_t)(animation_step % cycle_length);
    uint8_t color_index = (uint8_t)(
        (animation_step / cycle_length) % ICE_GLOW_COLOR_COUNT
    );

    WS2812_Clear();
    for (uint32_t i = 0U; i < pixel_count; i++)
    {
        WS2812_SetPixel(i, colors[color_index][0],
                        colors[color_index][1], colors[color_index][2]);
    }
    WS2812_Show();
}

/* Animation 3: three-pixel theater chase. */
static void LED_Animation_TheaterChase(void)
{
    uint8_t phase = (uint8_t)(animation_step % 3U);
    uint8_t color_index = (uint8_t)(
        (animation_step / 3U) % ICE_GLOW_COLOR_COUNT
    );

    WS2812_Clear();
    for (uint32_t i = 0U; i < WS2812_PIXEL_COUNT; i++)
    {
        if (((i + phase) % 3U) == 0U)
        {
            WS2812_SetPixel(i, colors[color_index][0],
                            colors[color_index][1], colors[color_index][2]);
        }
    }
    WS2812_Show();
}

/* Animation 4: full-brightness scanner moving back and forth. */
static void LED_Animation_Scanner(void)
{
    uint16_t travel = (WS2812_PIXEL_COUNT > 1U)
                    ? (uint16_t)(2U * (WS2812_PIXEL_COUNT - 1U)) : 1U;
    uint16_t position = (uint16_t)(animation_step % travel);
    uint8_t color_index = (uint8_t)(
        (animation_step / travel) % ICE_GLOW_COLOR_COUNT
    );

    if (position >= WS2812_PIXEL_COUNT)
    {
        position = (uint16_t)(travel - position);
    }

    WS2812_Clear();
    WS2812_SetPixel(position, colors[color_index][0],
                    colors[color_index][1], colors[color_index][2]);
    WS2812_Show();
}

/* Animation 5: random twinkling; lit pixels always use full color values. */
static void LED_Animation_Twinkle(void)
{
    uint8_t color_index = (uint8_t)(
        (animation_step / 8U) % ICE_GLOW_COLOR_COUNT
    );

    for (uint32_t i = 0U; i < WS2812_PIXEL_COUNT; i++)
    {
        if ((LED_RandomNext() & 0x03U) == 0U)
        {
            WS2812_SetPixel(i, colors[color_index][0],
                            colors[color_index][1], colors[color_index][2]);
        }
        else
        {
            WS2812_SetPixel(i, 0U, 0U, 0U);
        }
    }
    WS2812_Show();
}

static void LED_Animation_Update(uint32_t now)
{
    if ((uint32_t)(now - animation_last_update) < ICE_GLOW_ANIMATION_PERIOD)
    {
        return;
    }

    animation_last_update = now;
    animation_step++;

    switch (selected_mode - ICE_GLOW_FIRST_ANIM_MODE)
    {
        case 0U: LED_Animation_Rainbow();     break;
        case 1U: LED_Animation_ColorWipe();   break;
        case 2U: LED_Animation_TheaterChase();break;
        case 3U: LED_Animation_Scanner();     break;
        case 4U: LED_Animation_Twinkle();     break;
        default: break;
    }
}

static void LED_NextMode(uint32_t now)
{
    selected_mode++;
    if (selected_mode > ICE_GLOW_LAST_MODE)
    {
        selected_mode = ICE_GLOW_FIRST_COLOR_MODE;
    }

    if (selected_mode < ICE_GLOW_FIRST_ANIM_MODE)
    {
        LED_ShowSelectedColor();
    }
    else
    {
        animation_step = 0U;
        animation_last_update = now - ICE_GLOW_ANIMATION_PERIOD;
        LED_Animation_Update(now);
    }
}

void Firmware_Setup(void)
{
    SystemClock_Init();
    GPIO_Init();
    TimeCore_Init();
    WS2812_Init();
    WS2812_SetBrightness(255U);
    BUTTON_InitAll(TimeCore_GetTick());

    led_is_on = 0U;
    selected_mode = 0U;
    animation_step = 0U;
    brightness_percent = 100U;
}

void Firmware_Loop(void)
{
    uint32_t now;

    TimeCore_MainLoop();
    now = TimeCore_GetTick();
    BUTTON_ProcessAll(now);

    /* Mode: toggle LED immediately when the 3-second hold threshold is reached. */
    if (BUTTON_Check(BUTTON_MODE, BUTTON_EVENT_LONG_PRESS_HOLD) != 0U)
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
    else if (BUTTON_Check(BUTTON_MODE, BUTTON_EVENT_SHORT_PRESS) != 0U)
    {
        if (led_is_on != 0U)
        {
            LED_NextMode(now);
        }
    }

    /* Consume the release-classified long event; hold action already happened. */
    (void)BUTTON_Check(BUTTON_MODE, BUTTON_EVENT_LONG_PRESS);

    /* Intensity: brightness decreases by 10% to 10%, then 5%, then wraps to 100%. */
    if (BUTTON_Check(BUTTON_INTENSITY, BUTTON_EVENT_SHORT_PRESS_IMMEDIATE) != 0U)
    {
        LED_NextIntensity();
    }

    /* Consume the delayed single-click classification; intensity was updated already. */
    (void)BUTTON_Check(BUTTON_INTENSITY, BUTTON_EVENT_SHORT_PRESS);

    if ((led_is_on != 0U) && (selected_mode >= ICE_GLOW_FIRST_ANIM_MODE))
    {
        LED_Animation_Update(now);
    }
}

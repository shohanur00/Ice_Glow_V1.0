#include "ws2812.h"

/* Pixel buffer, stored in wire order: G, R, B */
static uint8_t s_buf[WS2812_PIXEL_COUNT * 3U];
static uint8_t s_brightness = 255U;

#define WS_SET()    (WS2812_PORT->BSRR = (1UL << WS2812_PIN))
#define WS_CLR()    (WS2812_PORT->BSRR = (1UL << (WS2812_PIN + 16U)))

/* N compile-time NOPs */
#define WS_NOPS(n)  __asm volatile(".rept %c0\n\tnop\n\t.endr" :: "i"(n))

static void ws_send_byte(uint8_t v)
{
    for (uint32_t i = 0U; i < 8U; i++)
    {
        if (v & 0x80U)
        {
            WS_SET();
            WS_NOPS(WS2812_NOPS_T1H);
            WS_CLR();
            WS_NOPS(WS2812_NOPS_T1L);
        }
        else
        {
            WS_SET();
            WS_NOPS(WS2812_NOPS_T0H);
            WS_CLR();
            WS_NOPS(WS2812_NOPS_T0L);
        }
        v <<= 1;
    }
}

void WS2812_SetBrightness(uint8_t brightness)
{
    s_brightness = brightness;
}

uint8_t WS2812_GetBrightness(void)
{
    return s_brightness;
}

void WS2812_Init(void)
{
    WS2812_GPIO_CLK_EN();

    WS2812_PORT->MODER   &= ~(3UL << (WS2812_PIN * 2U));
    WS2812_PORT->MODER   |=  (1UL << (WS2812_PIN * 2U));    /* output */
    WS2812_PORT->OTYPER  &= ~(1UL << WS2812_PIN);           /* push-pull */
    WS2812_PORT->OSPEEDR |=  (3UL << (WS2812_PIN * 2U));    /* fastest edges */
    WS2812_PORT->PUPDR   &= ~(3UL << (WS2812_PIN * 2U));    /* no pull */

    WS_CLR();
    WS2812_Clear();
    WS2812_Show();
}

void WS2812_SetPixel(uint32_t index, uint8_t r, uint8_t g, uint8_t b)
{
    if (index >= WS2812_PIXEL_COUNT)
    {
        return;
    }
    s_buf[index * 3U + 0U] = g;
    s_buf[index * 3U + 1U] = r;
    s_buf[index * 3U + 2U] = b;
}

void WS2812_Fill(uint8_t r, uint8_t g, uint8_t b)
{
    for (uint32_t i = 0U; i < WS2812_PIXEL_COUNT; i++)
    {
        WS2812_SetPixel(i, r, g, b);
    }
}

void WS2812_Clear(void)
{
    WS2812_Fill(0U, 0U, 0U);
}

void WS2812_Show(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();                    /* timing is cycle-critical */

    for (uint32_t i = 0U; i < (WS2812_PIXEL_COUNT * 3U); i++)
    {
        uint8_t value = (uint8_t)(((uint16_t)s_buf[i] * s_brightness) / 255U);
        ws_send_byte(value);
    }
    WS_CLR();

    __set_PRIMASK(primask);

    /* Latch: keep line low for WS2812_RESET_US (rough busy-wait @ 64 MHz) */
    for (volatile uint32_t d = 0U; d < (WS2812_RESET_US * 64U / 8U); d++)
    {
        __NOP();
    }
}
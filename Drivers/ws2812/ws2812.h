#ifndef WS2812_H
#define WS2812_H

#include <stdint.h>
#include "stm32g030xx.h"

/* ============================================================================
 * Configuration (override these from board_firmware.h if you like)
 * ========================================================================== */

#ifndef WS2812_PORT
#define WS2812_PORT             GPIOA           /* ASSUMED pin: change to your data pin */
#endif

#ifndef WS2812_PIN
#define WS2812_PIN              0U              /* ASSUMED pin: PA1 (PA0 is the LED) */
#endif

#ifndef WS2812_GPIO_CLK_EN
#define WS2812_GPIO_CLK_EN()    (RCC->IOPENR |= RCC_IOPENR_GPIOAEN)
#endif

#ifndef WS2812_PIXEL_COUNT
#define WS2812_PIXEL_COUNT      10U
#endif

/* Latch/reset time in microseconds (datasheet: > 50 us; longer is harmless) */
#ifndef WS2812_RESET_US
#define WS2812_RESET_US         300U
#endif

/* ============================================================================
 * Bit timing as NOP counts @ 64 MHz (1 cycle = 15.625 ns)
 *
 * Targets (WS2812B datasheet, +/-150 ns): T0H 0.40us, T0L 0.85us,
 *                                         T1H 0.80us, T1L 0.45us
 *
 * These are STARTING ESTIMATES, not measured. They must be checked with a
 * scope / logic analyzer on the real board and tuned.
 * ========================================================================== */

#ifndef WS2812_NOPS_T0H
#define WS2812_NOPS_T0H         23U
#endif
#ifndef WS2812_NOPS_T0L
#define WS2812_NOPS_T0L         44U
#endif
#ifndef WS2812_NOPS_T1H
#define WS2812_NOPS_T1H         49U
#endif
#ifndef WS2812_NOPS_T1L
#define WS2812_NOPS_T1L         19U
#endif

/* ============================================================================
 * API
 * ========================================================================== */

void WS2812_Init(void);
void WS2812_SetBrightness(uint8_t brightness);
uint8_t WS2812_GetBrightness(void);
void WS2812_SetPixel(uint32_t index, uint8_t r, uint8_t g, uint8_t b);
void WS2812_Fill(uint8_t r, uint8_t g, uint8_t b);
void WS2812_Clear(void);
void WS2812_Show(void);

#endif /* WS2812_H */
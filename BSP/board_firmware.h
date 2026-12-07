#ifndef BOARD_FIRMWARE_H
#define BOARD_FIRMWARE_H

#include "stm32g030xx.h"
#include "cdefs/cdefs.h"



/* ============================================================================
 * Logger UART Configuration
 * ============================================================================
 *
 * LOG_UART_INSTANCE selects the UART peripheral used by the Logger.
 *
 * Supported values:
 *   1U - USART1
 *   2U - USART2
 *   3U - USART3
 *   4U - UART4
 *   5U - UART5
 *   6U - LPUART1
 *   0U - DISABLE
 * ========================================================================== */

#define LOG_USE_UART                 ENABLE
#define LOG_USE_FLASH                DISABLE
#define LOG_USE_USB                  DISABLE
#define LOG_USE_RTT                  DISABLE

#define LOG_UART_INSTANCE            1U
#define LOG_UART_BAUDRATE            115200U
#define LOG_UART_PARITY              UART_PARITY_NONE
#define LOG_UART_STOP_BITS           UART_STOPBITS_1


#if LOG_USE_UART == ENABLE

#define LOG_UART_TX_PORT             GPIOB
#define LOG_UART_TX_PIN              6U

#else

#define LOG_UART_TX_PORT             NULL
#define LOG_UART_TX_PIN              0

#endif



/* ============================================================================
 * GPIO Configuration
 * ========================================================================== */

#define LED_PORT                            GPIOA
#define LED_PIN                             0U

#define BUTTON_PORT                         GPIOA
#define BUTTON_PIN                          2U

/* LED intensity control button */
#define INTENSITY_BUTTON_PORT               GPIOA
#define INTENSITY_BUTTON_PIN                13U


#endif /* BOARD_FIRMWARE_H */
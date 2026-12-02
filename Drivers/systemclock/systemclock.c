#include "systemclock.h"
#include "stm32g030xx.h"


void SystemClock_Init(void)
{
    /* 1. Flash: 2 wait state, prefetch + instruction cache */
    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY)
               | FLASH_ACR_LATENCY_1 | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN;
    while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_1);

    /* 2. PLL: src=HSI16, M=/1, N=x8, R=/2 -> VCO 128 MHz, PLLR 64 MHz */
    RCC->PLLCFGR = (2U << RCC_PLLCFGR_PLLSRC_Pos)
                 | (0U << RCC_PLLCFGR_PLLM_Pos)
                 | (8U << RCC_PLLCFGR_PLLN_Pos)
                 | (1U << RCC_PLLCFGR_PLLR_Pos)
                 | RCC_PLLCFGR_PLLREN;

    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    /* 3. SYSCLK = PLLRCLK */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | (2U << RCC_CFGR_SW_Pos);
    while ((RCC->CFGR & RCC_CFGR_SWS) != (2U << RCC_CFGR_SWS_Pos));

}


uint32_t SystemClock_GetFrequency(void)
{
    return SYSTEMCLOCK_FREQ_HZ;
}
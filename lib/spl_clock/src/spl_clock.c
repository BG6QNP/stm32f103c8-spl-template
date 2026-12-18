/*
 * Copyright (c) 2026 BG6QNP
 * SPDX-License-Identifier: MIT
 */

#include "spl_clock.h"
#include "stm32f10x.h"

/* Bounded polling timeouts (loop counts, run on HSI 8 MHz before the switch). */
#define CLOCK_HSE_TIMEOUT       0x100000UL
#define CLOCK_PLL_TIMEOUT       0x100000UL
#define CLOCK_SYSCLK_TIMEOUT    0x10000UL

/**
 * @brief Wait until all bits in @p mask are set in register @p reg.
 * @return 1 if the bits became set, 0 on timeout.
 */
static int wait_flag(volatile uint32_t *reg, uint32_t mask, uint32_t timeout)
{
    while (timeout--) {
        if ((*reg & mask) == mask) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Restore the safe reset state: HSI 8 MHz, PLL off, Flash 0 WS.
 */
static void clock_recover_hsi(void)
{
    RCC_DeInit();
    FLASH_SetLatency(FLASH_Latency_0);
    SystemCoreClockUpdate();
}

clock_status_t clock_init_72mhz_hse(void)
{
    RCC_DeInit();   /* HSI 8 MHz on SYSCLK, HSE/PLL/CSS off */

    /* 1. Start the 8 MHz external crystal and wait for HSERDY. */
    RCC_HSEConfig(RCC_HSE_ON);
    if (!wait_flag(&RCC->CR, RCC_CR_HSERDY, CLOCK_HSE_TIMEOUT)) {
        clock_recover_hsi();
        return CLOCK_ERR_HSE_TIMEOUT;
    }

    /* 2. Flash: 48-72 MHz requires 2 wait states + prefetch buffer. */
    FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);
    FLASH_SetLatency(FLASH_Latency_2);

    /* 3. Bus prescalers (limits: PCLK1 <= 36 MHz, PCLK2 <= 72 MHz, ADC <= 14 MHz). */
    RCC_HCLKConfig(RCC_SYSCLK_Div1);    /* HCLK = 72 MHz */
    RCC_PCLK2Config(RCC_HCLK_Div1);     /* APB2 = 72 MHz */
    RCC_PCLK1Config(RCC_HCLK_Div2);     /* APB1 = 36 MHz */
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);   /* ADC  = 12 MHz */

    /* 4. PLL: HSE 8 MHz x 9 = 72 MHz, wait for PLLRDY. */
    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);
    RCC_PLLCmd(ENABLE);
    if (!wait_flag(&RCC->CR, RCC_CR_PLLRDY, CLOCK_PLL_TIMEOUT)) {
        clock_recover_hsi();
        return CLOCK_ERR_PLL_TIMEOUT;
    }

    /* 5. Switch SYSCLK to PLL and verify the switch status bits. */
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    if (!wait_flag(&RCC->CFGR, RCC_CFGR_SWS_PLL, CLOCK_SYSCLK_TIMEOUT)) {
        clock_recover_hsi();
        return CLOCK_ERR_SYSCLK_TIMEOUT;
    }

    SystemCoreClockUpdate();
    return CLOCK_OK;
}

/*
 * Copyright (c) 2026 BG6QNP
 * SPDX-License-Identifier: MIT
 */

#include "spl_delay.h"
#include "stm32f10x.h"

/* SysTick is a 24-bit down counter: reload values 0x000000 .. 0xFFFFFF. */
#define SYSTICK_MAX_TICKS   0x01000000UL

static uint32_t s_ticks_per_us = 0;
static uint32_t s_ticks_per_ms = 0;

void delay_init(void)
{
    /* Make sure SystemCoreClock reflects the current RCC configuration. */
    SystemCoreClockUpdate();

    s_ticks_per_us = SystemCoreClock / 1000000UL;
    s_ticks_per_ms = SystemCoreClock / 1000UL;

    SysTick->CTRL = 0;
}

static void delay_ticks(uint64_t ticks)
{
    while (ticks > 0) {
        uint32_t chunk = (ticks > SYSTICK_MAX_TICKS) ? (uint32_t)SYSTICK_MAX_TICKS
                                                     : (uint32_t)ticks;

        /* Polling mode: HCLK as SysTick clock source, no interrupt. */
        SysTick->LOAD = chunk - 1UL;
        SysTick->VAL = 0UL;
        SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0UL) {
        }

        ticks -= chunk;
    }

    SysTick->CTRL = 0;
}

void delay_us(uint32_t us)
{
    if (s_ticks_per_us == 0) {
        delay_init();
    }
    if (us == 0) {
        return;
    }
    delay_ticks((uint64_t)us * s_ticks_per_us);
}

void delay_ms(uint32_t ms)
{
    if (s_ticks_per_ms == 0) {
        delay_init();
    }
    if (ms == 0) {
        return;
    }
    delay_ticks((uint64_t)ms * s_ticks_per_ms);
}

void delay_s(uint32_t s)
{
    if (s_ticks_per_ms == 0) {
        delay_init();
    }
    if (s == 0) {
        return;
    }
    delay_ticks((uint64_t)s * 1000ULL * s_ticks_per_ms);
}

/*
 * Copyright (c) 2026 BG6QNP
 * SPDX-License-Identifier: MIT
 */

#ifndef SPL_CLOCK_H
#define SPL_CLOCK_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Status codes returned by clock configuration functions.
 */
typedef enum {
    CLOCK_OK = 0,
    CLOCK_ERR_HSE_TIMEOUT,    /* HSE crystal failed to start in time */
    CLOCK_ERR_PLL_TIMEOUT,    /* PLL failed to lock in time */
    CLOCK_ERR_SYSCLK_TIMEOUT  /* Switching SYSCLK to PLL timed out */
} clock_status_t;

/**
 * @brief Configure the system clock to 72 MHz from an 8 MHz HSE crystal.
 *
 * Clock tree:
 *   HSE 8 MHz -> PLL x9 -> SYSCLK 72 MHz
 *   AHB  = 72 MHz, APB2 = 72 MHz, APB1 = 36 MHz, ADC = 12 MHz
 *   Flash latency = 2 wait states, prefetch buffer enabled.
 *
 * On failure the clock tree is restored to a safe default
 * (HSI 8 MHz, PLL off, Flash 0 wait state) and SystemCoreClock is updated
 * to match the real hardware state, then an error code is returned.
 *
 * Call delay_init() after a successful call (SystemCoreClock has been
 * updated by this function).
 *
 * @return CLOCK_OK on success, otherwise an error code.
 */
clock_status_t clock_init_72mhz_hse(void);

#ifdef __cplusplus
}
#endif

#endif /* SPL_CLOCK_H */

/*
 * Copyright (c) 2026 BG6QNP
 * SPDX-License-Identifier: MIT
 */

#ifndef SPL_DELAY_H
#define SPL_DELAY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the delay library (SysTick based on HCLK).
 *
 * Call it once after the system clock (SystemCoreClock) has been configured.
 * It may be called again after a clock change to refresh the tick counts.
 */
void delay_init(void);

/**
 * @brief Blocking delay in microseconds.
 * @param us Number of microseconds to wait.
 */
void delay_us(uint32_t us);

/**
 * @brief Blocking delay in milliseconds.
 * @param ms Number of milliseconds to wait.
 */
void delay_ms(uint32_t ms);

/**
 * @brief Blocking delay in seconds.
 * @param s Number of seconds to wait.
 */
void delay_s(uint32_t s);

#ifdef __cplusplus
}
#endif

#endif /* SPL_DELAY_H */

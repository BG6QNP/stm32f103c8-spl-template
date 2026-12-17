/*
 * Copyright (c) 2026 BG6QNP
 * SPDX-License-Identifier: MIT
 */

#include "stm32f10x.h"

/*
 * STM32F103C8T6 Blue Pill:
 *   HSE = 8 MHz crystal, SYSCLK = 72 MHz, AHB = 72 MHz,
 *   APB2 = 72 MHz, APB1 = 36 MHz, ADC = 12 MHz.
 *
 * framework = cmsis only provides an empty SystemInit(), so the clock tree
 * is configured here with the Standard Peripheral Library RCC driver.
 */
static void system_clock_72mhz(void)
{
    RCC_DeInit();

    RCC_HSEConfig(RCC_HSE_ON);
    if (RCC_WaitForHSEStartUp() != SUCCESS) {
        for (;;) {
            /* HSE failed to start; check the 8 MHz crystal / load capacitors. */
        }
    }

    FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);
    FLASH_SetLatency(FLASH_Latency_2);

    RCC_HCLKConfig(RCC_SYSCLK_Div1);
    RCC_PCLK2Config(RCC_HCLK_Div1);
    RCC_PCLK1Config(RCC_HCLK_Div2);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9);
    RCC_PLLCmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET) {
    }

    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    while (RCC_GetSYSCLKSource() != 0x08) {
        /* 0x08: PLL is used as system clock source. */
    }

    SystemCoreClockUpdate();
}

static void led_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    gpio.GPIO_Pin = GPIO_Pin_13;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOC, &gpio);
}

static void delay_loop(volatile uint32_t count)
{
    while (count--) {
        __NOP();
    }
}

int main(void)
{
    system_clock_72mhz();
    led_init();

    for (;;) {
        /* The on-board PC13 LED is active-low on a standard Blue Pill. */
        GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_RESET);
        delay_loop(720000);

        GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_SET);
        delay_loop(720000);
    }
}

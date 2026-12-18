#include "stm32f10x.h"
#include "spl_clock.h"
#include "spl_delay.h"

/*
 * STM32F103C8T6 Blue Pill:
 *   HSE = 8 MHz crystal, SYSCLK = 72 MHz, AHB = 72 MHz,
 *   APB2 = 72 MHz, APB1 = 36 MHz, ADC = 12 MHz.
 *
 * Clock configuration lives in lib/spl_clock: it returns a status code
 * instead of hanging forever if the crystal or PLL fails.
 */

static void led_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    gpio.GPIO_Pin = GPIO_Pin_13;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;
    gpio.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOC, &gpio);
}

/* Clock init failed: the chip stays on HSI 8 MHz, fast-blink to signal it. */
static void clock_error_halt(void)
{
    delay_init();   /* SystemCoreClock already reflects the recovered HSI clock */
    led_init();

    for (;;) {
        GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_RESET);
        delay_ms(100);
        GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_SET);
        delay_ms(100);
    }
}

int main(void)
{
    if (clock_init_72mhz_hse() != CLOCK_OK) {
        clock_error_halt();
    }

    delay_init();
    led_init();

    for (;;) {
        /* PC13 LED is active-low (on-board LED and external LED to 3.3V). */
        GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_RESET);
        delay_ms(500);

        GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_SET);
        delay_ms(500);
    }
}

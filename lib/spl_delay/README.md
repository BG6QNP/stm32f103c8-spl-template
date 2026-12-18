# spl_delay — STM32F10x SPL 阻塞延时库

基于 Cortex-M3 SysTick 定时器（HCLK 时钟源、轮询方式、不占用中断）的阻塞延时库，
提供人类可读的 `us` / `ms` / `s` 单位接口，适用于 PlatformIO + SPL（`framework = cmsis`）工程。

## 文件结构

```text
lib/spl_delay/
├── library.json        # PlatformIO 库描述
├── README.md
└── src/
    ├── spl_delay.h     # 公开接口
    └── spl_delay.c     # 实现
```

## 使用方法

PlatformIO 会自动发现并编译 `lib/` 下的库，无需手动修改 `platformio.ini`：

```c
#include "stm32f10x.h"
#include "spl_delay.h"

int main(void)
{
    system_clock_72mhz();   /* 先把系统时钟配置好 */
    delay_init();           /* 时钟确定后初始化一次 */

    for (;;) {
        LED_TOGGLE();
        delay_ms(500);      /* 阻塞 500 毫秒 */
    }
}
```

## API

| 函数 | 说明 | 参数上限示例（72 MHz） |
| --- | --- | --- |
| `void delay_init(void)` | 初始化/刷新延时参数（读取 `SystemCoreClock`） | — |
| `void delay_us(uint32_t us)` | 阻塞延时，单位微秒 | 约 233 秒（内部自动分段） |
| `void delay_ms(uint32_t ms)` | 阻塞延时，单位毫秒 | 约 49 天（内部自动分段） |
| `void delay_s(uint32_t s)` | 阻塞延时，单位秒 | 全范围（内部 64 位计算） |

## 说明

- **先配时钟，再调用 `delay_init()`**：库用 `SystemCoreClock` 计算每微秒/毫秒的 tick 数。
  若忘记调用 `delay_init()`，第一次调用延时函数时会自动按当前 `SystemCoreClock` 初始化；
  之后如果修改了系统时钟，需重新调用 `delay_init()`。
- SysTick 为 24 位递减计数器，库内部会按 16,777,216 tick 自动分段，支持任意长度延时。
- 时钟源固定为 HCLK，不开启 SysTick 中断，不会与用户的中断处理函数冲突。
- 属于**忙等（blocking）**延时：延时期间 CPU 不执行其他任务；不适用于 RTOS 调度任务或低功耗休眠场景。
- 微秒级延时含函数调用与轮询开销（约 1 µs 左右误差），毫秒级精度典型误差在 ±1% 以内。

## License

MIT License，Copyright (c) 2026 BG6QNP。

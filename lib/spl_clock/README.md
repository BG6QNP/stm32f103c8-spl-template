# spl_clock — STM32F103 系统时钟配置库

基于 SPL RCC/FLASH 驱动的 STM32F103 系统时钟配置库，带超时检测和失败恢复。

## 文件结构

```text
lib/spl_clock/
├── library.json        # PlatformIO 库描述
├── README.md
└── src/
    ├── spl_clock.h     # 公开接口
    └── spl_clock.c     # 实现
```

## 使用方法

PlatformIO 会自动发现并编译 `lib/` 下的库，无需手动修改 `platformio.ini`：

```c
#include "stm32f10x.h"
#include "spl_clock.h"
#include "spl_delay.h"

int main(void)
{
    if (clock_init_72mhz_hse() != CLOCK_OK) {
        /* 时钟配置失败：芯片仍在 HSI 8 MHz 安全运行，可闪灯报警/停机 */
    }

    delay_init();   /* 必须在时钟配置成功后调用 */
    ...
}
```

## API

| 函数 | 说明 |
| --- | --- |
| `clock_status_t clock_init_72mhz_hse(void)` | HSE 8 MHz → PLL ×9 → SYSCLK 72 MHz，返回状态码 |

**返回状态码 `clock_status_t`：**

| 值 | 含义 |
| --- | --- |
| `CLOCK_OK` | 配置成功，`SystemCoreClock` 已更新 |
| `CLOCK_ERR_HSE_TIMEOUT` | 外部 8 MHz 晶振未在超时内起振（HSERDY 未置位） |
| `CLOCK_ERR_PLL_TIMEOUT` | PLL 未在超时内锁定（PLLRDY 未置位） |
| `CLOCK_ERR_SYSCLK_TIMEOUT` | SYSCLK 切换至 PLL 超时（SWS 未变为 PLL） |

## 配置结果

| 时钟 | 频率 | 约束 |
| --- | --- | --- |
| SYSCLK / HCLK | 72 MHz | ≤ 72 MHz |
| APB2 (PCLK2) | 72 MHz | ≤ 72 MHz |
| APB1 (PCLK1) | 36 MHz | ≤ 36 MHz |
| ADC | 12 MHz | ≤ 14 MHz |
| Flash 等待周期 | 2 WS + 预取缓冲 | 48–72 MHz 需 2 WS |

## 设计说明

- 所有等待（HSERDY / PLLRDY / SWS）都是**带超时**的轮询，不会因晶振或硬件故障永久卡死。
- 任一环节失败都会调用 `RCC_DeInit()` 恢复 HSI 8 MHz、关闭 PLL/HSE、恢复 Flash 0 等待周期，并调用 `SystemCoreClockUpdate()`，保证 `SystemCoreClock` 与真实频率一致（之后 `delay_init()` 会按 8 MHz 计算）。
- 使用 `RCC_CFGR_SWS_PLL` 等寄存器位宏代替魔法数字。
- 依赖 `stm32f10x.h`，工程的 `build_flags` 需包含 `-Iinclude -Isrc/spl/inc -Isrc/spl/cmsis`。
- 复制整个 `lib/spl_clock/` 目录到其他 STM32F103 SPL 工程即可复用；换晶振频率或目标主频时修改 `spl_clock.c` 中对应的 RCC 参数和 Flash 等待周期。

## License

MIT License，Copyright (c) 2026 BG6QNP。

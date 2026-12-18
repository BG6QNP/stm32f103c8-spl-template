# STM32F103C8T6 + SPL V3.5.0 PlatformIO 工程模板

一个可直接用于新建项目的 **STM32F103C8T6（Blue Pill）+ STM32F10x 标准外设库（SPL V3.5.0）** PlatformIO 裸机工程模板。

- 构建系统：PlatformIO（`platform = ststm32`，`framework = cmsis`）
- 外设库：ST 官方 STM32F10x Standard Peripheral Library V3.5.0（完整 23 个外设驱动，随工程编译）
- 默认功能：HSE 8 MHz 经 PLL ×9 → SYSCLK 72 MHz，PC13 板载 LED 以 500 ms 间隔闪烁
- 内置个人延时库：`lib/spl_delay`，提供 `delay_us()` / `delay_ms()` / `delay_s()`
- 下载/调试：ST-Link V2（SWD）

## 快速开始

### 方式一：GitHub 模板（推荐）

在 GitHub 仓库页面点击 **Use this template → Create a new repository**，然后把新仓库克隆到本地。

### 方式二：本地克隆

```bash
git clone ~/PlatformIO/templates/stm32f103c8-spl ~/PlatformIO/Projects/你的项目名
cd ~/PlatformIO/Projects/你的项目名
git remote remove origin   # 避免误 push 回模板仓库
```

### 编译与烧录

```bash
pio run                 # 编译
pio run -t upload       # 通过 ST-Link 烧录
pio device monitor      # 串口监视器（115200）
```

> 若 `pio` 不在 PATH 中，可使用 `~/.platformio/penv/bin/pio`。
> 首次编译后 PlatformIO 会自动重新生成 `.pio/` 和 `.vscode/`。

## 硬件接线（ST-Link V2 ↔ Blue Pill）

| ST-Link V2 | Blue Pill |
| --- | --- |
| SWDIO | PA13 |
| SWCLK | PA14 |
| GND | GND |
| 3.3V | 3.3V |

`BOOT0 = 0`、`BOOT1 = 0`。使用其他下载器时修改 `platformio.ini` 中的 `upload_protocol`（如 `jlink`、`cmsis-dap`、`serial`）。

## 工程结构

```text
.
├── platformio.ini              # 环境、板卡、编译宏
├── include/
│   └── stm32f10x_conf.h        # SPL 模块裁剪配置
├── lib/
│   └── spl_delay/              # 个人延时库（SysTick，us / ms / s）
│       ├── library.json
│       ├── README.md
│       └── src/
│           ├── spl_delay.h
│           └── spl_delay.c
└── src/
    ├── main.c                  # 72 MHz 时钟配置 + PC13 闪灯
    └── spl/
        ├── cmsis/              # stm32f10x.h、system_stm32f10x.h
        ├── inc/                # SPL 外设头文件（23 个模块）
        └── src/                # SPL 外设驱动源码
```

## 设计说明

- `framework = cmsis`：由 PlatformIO 提供正确的启动文件 `startup_stm32f103xb.S`、链接脚本和 CMSIS 内核头文件。
- 外设驱动使用工程内的 ST 官方 SPL V3.5.0，不引入 HAL。
- **刻意不包含** SPL 自带的启动文件和 `system_stm32f10x.c`，避免与 CMSIS framework 重复定义。
- CMSIS framework 的 `SystemInit()` 不配置时钟，因此 `main.c` 中的 `system_clock_72mhz()` 使用 SPL 的 RCC 驱动把系统时钟配置到 72 MHz（AHB 72 MHz、APB2 72 MHz、APB1 36 MHz、ADC 12 MHz）。

## 更换芯片 / 板卡

- **引脚兼容的 F103C8 板卡**：修改 `platformio.ini` 中的 `board` 即可。
- **其他 F103 型号**：同时修改 `build_flags` 中的容量宏：

| 宏 | 容量 | 典型型号 |
| --- | --- | --- |
| `STM32F10X_LD` | 小容量 | STM32F103C4/C6 |
| `STM32F10X_MD` | 中容量（默认） | STM32F103C8/CB/RB |
| `STM32F10X_HD` | 大容量 | STM32F103RC/VC/ZE |
| `STM32F10X_CL` | 互联型 | STM32F105/107 |

- 换成 F4 等其他系列时，本模板的 SPL 驱动不适用，需要更换对应外设库。

## 延时库 spl_delay

`lib/spl_delay/` 是一个可独立复制到其他工程的个人 PlatformIO 库（基于 SysTick 轮询，不占用中断）：

```c
#include "spl_delay.h"

delay_init();       /* 系统时钟配置完成后调用一次 */
delay_us(100);      /* 100 微秒 */
delay_ms(500);      /* 500 毫秒 */
delay_s(1);         /* 1 秒 */
```

- 支持任意长度延时（内部自动按 SysTick 24 位计数分段，使用 64 位计算）。
- 修改系统时钟后需重新调用 `delay_init()`。
- 阻塞式忙等，不适合在 RTOS 任务中做长时间延时（应使用 RTOS 自身的延时 API，如 `vTaskDelay()`）。
- 在工程中复用时直接拷贝整个 `lib/spl_delay/` 目录即可；确保 `platformio.ini` 的 `build_flags` 含 `-Iinclude -Isrc/spl/inc -Isrc/spl/cmsis`。

## 添加外设

- 所有 23 个 SPL 外设头文件和源码已在 `src/spl/inc`、`src/spl/src` 中，直接 `#include "stm32f10x.h"` 后调用对应 API 即可。
- 模块裁剪或开启 `USE_FULL_ASSERT`：修改 `include/stm32f10x_conf.h`。

## License

- **作者原创部分**（`platformio.ini`、`src/main.c`、`.gitignore`、`README.md` 等本模板新增文件）：采用 [MIT License](LICENSE)，Copyright (c) 2026 BG6QNP。
- **第三方内容**：`src/spl/` 与 `include/stm32f10x_conf.h` 来自 STMicroelectronics 的 STM32F10x Standard Peripheral Library V3.5.0，为原样收录、未作修改，版权归 STMicroelectronics 所有，**不受本仓库 MIT 许可约束**。详见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。
- 本项目与 STMicroelectronics 无关联；"ST"、"STM32" 为其商标，仅作兼容性描述使用。

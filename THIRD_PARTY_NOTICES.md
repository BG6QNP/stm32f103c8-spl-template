# Third-Party Notices / 第三方声明

本文件说明本仓库中不属于作者原创的第三方内容及其权利归属。

## 1. STM32F10x Standard Peripheral Library (SPL) V3.5.0

- **权利人**：STMicroelectronics（意法半导体）
- **组件**：STM32F10x Standard Peripheral Library V3.5.0（STSW-STM32054，发布于 2011-04-08）
- **来源**：ST 官方发布的 `STM32F10x_StdPeriph_Lib_V3.5.0` 软件包
  <https://www.st.com/en/embedded-software/stsw-stm32054.html>
- **仓库内位置**：
  - `src/spl/inc/`：SPL 外设头文件（23 个模块）
  - `src/spl/src/`：SPL 外设驱动源码（23 个模块）
  - `src/spl/cmsis/stm32f10x.h`、`src/spl/cmsis/system_stm32f10x.h`
  - `include/stm32f10x_conf.h`
- **修改情况**：以上文件均从原始软件包**原样收录，未作任何修改**，文件头部的 ST 版权声明与免责声明保持完整。
- **权利声明**：上述文件版权归 STMicroelectronics 所有（`COPYRIGHT 2011 STMicroelectronics`）。ST 原始软件包中的 Release Notes 明确说明该固件及相关文档
  “are not covered by a License Agreement”，即并未附带再分发许可；文件头部的声明仅为免责声明（“FOR GUIDANCE ONLY”）。
- **本仓库的立场**：收录这些文件仅为方便本模板直接构建；**它们不受本仓库 `LICENSE`（MIT）约束**，也不构成对 ST 代码的再许可或权利主张。任何使用、复制或再分发均应以 ST 的官方条款为准。
- **权利人通知**：如 STMicroelectronics 或任何权利人认为本仓库收录相关内容不妥，请通过 GitHub Issues 联系，我们将在确认后立即移除相关文件。

## 2. 其他说明

- PlatformIO 的 CMSIS framework（启动文件、链接脚本、CMSIS 内核头文件）**未**包含在本仓库中，由 PlatformIO 在构建时从官方平台包自动获取，遵循各自的许可。
- `src/main.c`、`platformio.ini`、`.gitignore`、`README.md` 及本模板新增的其他文件为作者原创，适用根目录下的 `LICENSE`（MIT）。
- “ST”、“STM32” 为 STMicroelectronics 的商标，本仓库仅在描述兼容芯片型号时使用，与 STMicroelectronics 无关联，亦未获其背书。

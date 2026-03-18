# STM32F103C8T6 标准库模板

这是一个面向新手的 `STM32F103C8T6` 裸机模板工程，使用 `VS Code + CMake + Ninja + ARM-GCC + OpenOCD + STM32 标准外设库`。

默认状态下：

- 芯片目标为 `STM32F103C8T6`
- 构建方式为裸机标准库
- `main.c` 为最小空白主循环
- FreeRTOS 默认关闭，但保留可选接入路径
- 如需启用，请修改 `project/CMakeLists.txt` 中的 `ENABLE_FREERTOS` 默认值

## 文档导航

- [快速开始](doc/getting-started.md)
- [工程结构](doc/project-structure.md)
- [启用 FreeRTOS](doc/freertos.md)

## 快速说明

1. 先准备 `cmake`、`ninja`、`arm-none-eabi-gcc`、`openocd`
2. 在工程根目录执行 `CMake Configure`
3. 再执行 `CMake Build`
4. 需要下载时执行 `Flash`

Windows 用户开始前，建议先看 [快速开始](doc/getting-started.md) 里的“推荐目录布局”和“环境变量”部分。当前模板优先推荐使用 STM32CubeCLT，并且当前仓库内的 `.vscode/c_cpp_properties.json` 对 GNU 工具链头文件路径有固定目录假设。

如果你想继续扩展 BSP、APP 或中间件模块，直接在 `mcu/app`、`mcu/bsp`、`mcu/middleware`、`mcu/libx` 下新增目录即可，VS Code 的头文件路径已经支持递归扫描。

# 工程结构

[返回 README](../README.md) | [快速开始](getting-started.md) | [启用 FreeRTOS](freertos.md)

## 根目录

```text
.
|-- .vscode
|-- crm
|-- doc
|-- mcu
|-- project
`-- README.md
```

## 关键目录

- `.vscode`
  VS Code 的构建、烧录、调试和 IntelliSense 配置。
- `crm`
  可选的 FreeRTOS 源码目录，默认不参与构建。
- `doc`
  详细文档。
- `mcu`
  MCU 相关源码和库文件。
- `project`
  CMake 与工具链配置。

## `mcu` 目录说明

```text
mcu
|-- Libraries
|   |-- CMSIS
|   |-- STM32F10x_StdPeriph_Driver
|   `-- ld
|-- app
|-- bsp
|-- libx
|-- middleware
`-- user
```

- `Libraries/CMSIS`
  启动文件、系统时钟文件、设备头文件、SVD。
- `Libraries/STM32F10x_StdPeriph_Driver`
  STM32F1 标准外设库。
- `Libraries/ld`
  链接脚本。
- `user`
  入口文件、中断模板、系统调用、可选 FreeRTOS 配置。
- `bsp`
  板级驱动。
- `app`
  应用层模块。
- `middleware`
  中间件模块。

## 当前模板默认行为

- `main.c` 仅保留空白主循环
- 不默认初始化任何外设
- 不默认创建任务
- 不默认启用 FreeRTOS

## 如何扩展

- 新增板级驱动：放到 `mcu/bsp/<module>/`
- 新增应用模块：放到 `mcu/app/<module>/`
- 新增中间件：放到 `mcu/middleware/<module>/`
- 新增工具库：放到 `mcu/libx/<module>/`

VS Code 的头文件搜索已支持递归扫描，CMake 也会递归收集这些目录中的 `.c` 文件。

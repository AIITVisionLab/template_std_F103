# 启用 FreeRTOS

[返回 README](../README.md) | [快速开始](getting-started.md) | [工程结构](project-structure.md)

## 为什么默认关闭

这个模板面向新手，默认先提供一个最小可编译、最小可烧录的 `STM32F103C8T6` 裸机标准库工程。这样更容易先确认：

- 工具链是否正常
- CMake 是否正常
- OpenOCD 是否正常
- 芯片启动、下载、调试是否正常

在这些基础路径都跑通之后，再接入 FreeRTOS 会更清晰。

## 当前模板的 FreeRTOS 状态

- `crm/freeRTOS` 目录保留
- `mcu/user/FreeRTOSConfig.h` 保留为参考配置
- `project/CMakeLists.txt` 中默认 `ENABLE_FREERTOS=OFF`
- 默认构建不会编译 FreeRTOS 源码
- `mcu/user/FreeRTOSConfig.h` 也默认保持“模板禁用态”

## 重新启用步骤

1. 确认移植层使用 `crm/freeRTOS/portable/GCC/ARM_CM3`
2. 打开 `project/CMakeLists.txt`，把 `option(ENABLE_FREERTOS ... OFF)` 最后的 `OFF` 改成 `ON`
3. 打开 `mcu/user/FreeRTOSConfig.h`，把 `FREERTOS_TEMPLATE_ENABLED` 从 `0` 改成 `1`
4. 检查 `mcu/user/FreeRTOSConfig.h` 中与当前板级配置相关的关键参数
5. 在 `stm32f10x_it.c` 中恢复 RTOS 所需的 `SysTick/SVC/PendSV` 接管
6. 用任务创建和调度器启动逻辑替换当前空白 `main.c`
7. 重新执行一次 `CMake Configure` 和 `CMake Build`

## 启用前必须检查的 FreeRTOSConfig 参数

至少先检查这些参数，再把 `FREERTOS_TEMPLATE_ENABLED` 改成 `1`：

- `configCPU_CLOCK_HZ`
  必须和你的系统时钟一致。当前工程使用 F103 标准库的默认 72MHz 配置时，这里通常保持 `SystemCoreClock` 即可。
- `configTICK_RATE_HZ`
  任务节拍频率。默认是 `1000`，也就是 1ms 一个 tick。
- `configTOTAL_HEAP_SIZE`
  FreeRTOS 堆大小。F103C8T6 RAM 只有 20KB，不能照搬大 RAM 板子的值。
- `configMAX_PRIORITIES`
  任务优先级数量。默认 `32` 可以用，但如果任务很少，可以按需缩小。
- `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY`
  会影响哪些中断里可以调用 FreeRTOS API。这个值必须和你的 NVIC 设计一致。
- `xPortPendSVHandler` / `vPortSVCHandler`
  一般保持映射到 `PendSV_Handler` 和 `SVC_Handler`。
- `xPortSysTickHandler`
  需要决定是用宏映射接管，还是在 `stm32f10x_it.c` 的 `SysTick_Handler()` 中手动调用。

## 中断接管说明

启用 FreeRTOS 后，通常需要至少恢复：

- `SVC_Handler`
- `PendSV_Handler`
- `SysTick_Handler`

其中 `SysTick_Handler` 不应该继续保持空实现，而是要在合适的位置调用 `xPortSysTickHandler()`。

## main 的恢复方向

当前模板的 `main.c` 是空白主循环。启用 FreeRTOS 后，一般需要改回以下流程：

1. 硬件初始化
2. 创建任务
3. 调用 `vTaskStartScheduler()`
4. 保留错误回退死循环

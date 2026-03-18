#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>
#include <stdio.h>

#include "stm32f10x.h"

/*
 * FreeRTOSConfig.h 目前处于“模板默认关闭”状态。
 *
 * 当前工程默认是裸机模板，因此这里故意要求你在启用 FreeRTOS 前
 * 手动检查并确认关键配置，而不是直接拿默认值启动调度器。
 *
 * 启用 FreeRTOS 前，至少需要同步检查：
 * 1. project/CMakeLists.txt 中的 ENABLE_FREERTOS 是否改为 ON
 * 2. configCPU_CLOCK_HZ 是否与当前系统时钟一致
 * 3. configTICK_RATE_HZ 是否符合你的节拍需求
 * 4. configTOTAL_HEAP_SIZE 是否符合 F103C8T6 的 RAM 预算
 * 5. configMAX_PRIORITIES / 中断优先级参数是否符合你的任务设计
 * 6. stm32f10x_it.c 是否恢复了 SVC/PendSV/SysTick 的 RTOS 接管
 *
 * 如果你已经完成这些检查，就把下面这个宏从 0 改成 1。
 */
#define FREERTOS_TEMPLATE_ENABLED 0

#if FREERTOS_TEMPLATE_ENABLED == 0
#error "FreeRTOSConfig.h is still in disabled template mode. Review the config items in this file, then change FREERTOS_TEMPLATE_ENABLED to 1 before enabling FreeRTOS."
#endif

#define vAssertCalled(file, line) printf("Error: %s:%d\r\n", (file), (line))
#define configASSERT(x) do { if ((x) == 0) { vAssertCalled(__FILE__, __LINE__); } } while (0)

#if defined(__ICCARM__) || defined(__CC_ARM) || defined(__GNUC__)
extern uint32_t SystemCoreClock;
#endif

#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_TIME_SLICING                  1
#define configUSE_TICKLESS_IDLE                 0
#define configCPU_CLOCK_HZ                      (SystemCoreClock)
#define configTICK_RATE_HZ                      ((TickType_t)1000)
#define configMAX_PRIORITIES                    32
#define configMINIMAL_STACK_SIZE                ((unsigned short)128)
#define configMAX_TASK_NAME_LEN                 16
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_QUEUE_SETS                    0
#define configUSE_TASK_NOTIFICATIONS            1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configQUEUE_REGISTRY_SIZE               10
#define configUSE_APPLICATION_TASK_TAG          0

#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configSUPPORT_STATIC_ALLOCATION         0
#define configTOTAL_HEAP_SIZE                   ((size_t)(10 * 1024))

#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configUSE_MALLOC_FAILED_HOOK            1
#define configCHECK_FOR_STACK_OVERFLOW          2

#define configGENERATE_RUN_TIME_STATS           0
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    1

#define configUSE_CO_ROUTINES                   0
#define configMAX_CO_ROUTINE_PRIORITIES         2

#define configUSE_TIMERS                        0
#define configTIMER_TASK_PRIORITY               (configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            (configMINIMAL_STACK_SIZE * 2)

#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskCleanUpResources           1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_eTaskGetState                   1
#define INCLUDE_xTimerPendFunctionCall          0

#ifdef __NVIC_PRIO_BITS
#define configPRIO_BITS                         __NVIC_PRIO_BITS
#else
#define configPRIO_BITS                         4
#endif

#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5
#define configKERNEL_INTERRUPT_PRIORITY              (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY         (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/* 启用 FreeRTOS 后，通常需要让下面两个处理函数由内核接管。 */
#define xPortPendSVHandler                      PendSV_Handler
#define vPortSVCHandler                         SVC_Handler

/*
 * SysTick 有两种常见接法：
 * 1. 不在这里做宏映射，而是在 stm32f10x_it.c 的 SysTick_Handler() 里
 *    手动调用 xPortSysTickHandler()
 * 2. 直接打开下面这行宏映射，让移植层接管 SysTick_Handler
 *
 * 当前模板默认保持注释，交给用户在真正启用 FreeRTOS 时自己决定。
 */
/* #define xPortSysTickHandler                 SysTick_Handler */

#endif

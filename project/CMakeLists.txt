# ============================================================================
# STM32F103C8T6 标准库模板工程 - CMake 配置文件
# ----------------------------------------------------------------------------
# 这个文件的职责是：
# 1. 告诉 CMake 这是一个什么类型的工程
# 2. 告诉编译器要针对哪一类 MCU 生成代码
# 3. 告诉编译器头文件和源文件在哪里
# 4. 告诉链接器使用哪一个链接脚本
# 5. 在编译完成后额外生成 .hex / .bin 固件文件
#
# 当前模板默认是：
# - STM32F103C8T6
# - Cortex-M3
# - STM32 标准外设库
# - 裸机工程
# - FreeRTOS 默认关闭，可按需开启
# ============================================================================

# 指定 CMake 最低版本要求。
# 版本不够时，CMake 会直接报错并停止配置。
cmake_minimum_required(VERSION 3.20)

# 定义工程名，并声明本工程只使用 C 和汇编。
# 这里只启用 C / ASM，不启用 C++，可以减少初学者的环境负担。
project(template LANGUAGES C ASM)

# 指定 C 语言标准。
# C17 对这个模板来说已经足够，而且兼容性比更激进的标准更稳。
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# ----------------------------------------------------------------------------
# 可选功能开关
# ----------------------------------------------------------------------------
# ENABLE_FREERTOS:
# - OFF: 默认模式，构建纯裸机模板
# - ON : 将 FreeRTOS 源码、头文件、移植层一起加入工程
#
# 这个模板面向新手，因此建议直接修改下面这一行最后的 OFF / ON：
# - 保持 OFF：继续使用裸机模板
# - 改成 ON ：把 FreeRTOS 加入默认构建
# 修改后重新执行一次 CMake Configure 即可生效。
option(ENABLE_FREERTOS "Enable FreeRTOS support for STM32F103C8T6" OFF)

# ----------------------------------------------------------------------------
# 目录与芯片基础配置
# ----------------------------------------------------------------------------

# 目标内核。STM32F103C8T6 使用 Cortex-M3。
set(MCU cortex-m3)

# MCU 相关目录
set(MCU_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../mcu)
set(LIB_DIR ${MCU_DIR}/Libraries)
set(LD_DIR ${LIB_DIR}/ld)
set(USER_DIR ${MCU_DIR}/user)
set(BSP_DIR ${MCU_DIR}/bsp)
set(APP_DIR ${MCU_DIR}/app)
set(MIDDLEWARE_DIR ${MCU_DIR}/middleware)
set(LIBX_DIR ${MCU_DIR}/libx)

# 可选的 FreeRTOS 目录
set(CRM_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../crm)
set(FREERTOS_DIR ${CRM_DIR}/freeRTOS)
set(FREERTOS_INC_DIR ${FREERTOS_DIR}/include)
set(FREERTOS_PORT_DIR ${FREERTOS_DIR}/portable/GCC/ARM_CM3)
set(FREERTOS_MEM_DIR ${FREERTOS_DIR}/portable/MemMang)

# 链接脚本和启动文件。
# 启动文件负责上电后的最早期初始化，然后跳转到 main。
# 链接脚本负责描述 Flash / RAM 的布局。
set(LINKER_SCRIPT ${LD_DIR}/STM32F103XB_FLASH.ld)
set(STARTUP_FILE ${LIB_DIR}/CMSIS/startup_stm32f103xb.s)

# 预定义宏：
# - STM32F10X_MD：告诉标准库当前目标是 F1 中密度器件
# - USE_STDPERIPH_DRIVER：启用标准外设库配置头 stm32f10x_conf.h
add_compile_definitions(
    STM32F10X_MD
    USE_STDPERIPH_DRIVER
)

# ----------------------------------------------------------------------------
# 编译与链接参数
# ----------------------------------------------------------------------------

# 通用编译参数：
# -mcpu=${MCU}               指定目标 CPU
# -mthumb                    使用 Thumb 指令集
# -ffunction-sections        每个函数独立放段，方便链接时裁剪无用代码
# -fdata-sections            每个数据对象独立放段
# -g                         生成调试信息
set(COMMON_FLAGS "-mcpu=${MCU} -mthumb -ffunction-sections -fdata-sections -g")
set(CMAKE_C_FLAGS "${COMMON_FLAGS}")
set(CMAKE_ASM_FLAGS "${COMMON_FLAGS}")

# 链接参数：
# -T                         指定链接脚本
# --gc-sections              删除没有被使用到的代码段和数据段
# -Map=xxx.map               生成 map 文件，便于分析固件大小和符号分布
# --print-memory-usage       在链接结束后打印各内存区域的占用情况
# -static                    生成静态链接的嵌入式固件
set(CMAKE_EXE_LINKER_FLAGS "-T\"${LINKER_SCRIPT}\" -Wl,--gc-sections -Wl,-Map=${PROJECT_NAME}.map -Wl,--print-memory-usage -static")

# 查找 arm-none-eabi-size 工具。
# 这个工具会在构建完成后额外输出 text / data / bss / dec / hex 摘要，
# 方便直接从终端观察固件体积。
find_program(ARM_SIZE_TOOL arm-none-eabi-size)

# ----------------------------------------------------------------------------
# 自动收集头文件目录
# ----------------------------------------------------------------------------
# 这里的思路是：
# 1. 初学者不想每新增一个模块就手动改 CMake
# 2. 因此对 bsp / app / middleware / libx 递归扫描 Inc 或 inc 目录
# 3. 只要目录结构保持规范，新模块就会被自动纳入头文件搜索路径

file(GLOB_RECURSE BSP_INCLUDE_DIRS CONFIGURE_DEPENDS
    ${BSP_DIR}/*/Inc
    ${BSP_DIR}/*/*/Inc
    ${BSP_DIR}/*/inc
    ${BSP_DIR}/*/*/inc
)

file(GLOB_RECURSE APP_INCLUDE_DIRS CONFIGURE_DEPENDS
    ${APP_DIR}/*/Inc
    ${APP_DIR}/*/*/Inc
    ${APP_DIR}/*/inc
    ${APP_DIR}/*/*/inc
)

file(GLOB_RECURSE MIDDLEWARE_INCLUDE_DIRS CONFIGURE_DEPENDS
    ${MIDDLEWARE_DIR}/Inc
    ${MIDDLEWARE_DIR}/*/Inc
    ${MIDDLEWARE_DIR}/*/*/Inc
    ${MIDDLEWARE_DIR}/inc
    ${MIDDLEWARE_DIR}/*/inc
    ${MIDDLEWARE_DIR}/*/*/inc
)

file(GLOB_RECURSE LIBX_INCLUDE_DIRS CONFIGURE_DEPENDS
    ${LIBX_DIR}/Inc
    ${LIBX_DIR}/*/Inc
    ${LIBX_DIR}/*/*/Inc
    ${LIBX_DIR}/inc
    ${LIBX_DIR}/*/inc
    ${LIBX_DIR}/*/*/inc
)

# 汇总所有需要加入编译器搜索路径的头文件目录。
set(PROJECT_INCLUDE_DIRS
    ${LIB_DIR}/CMSIS
    ${LIB_DIR}/STM32F10x_StdPeriph_Driver
    ${USER_DIR}
    ${BSP_INCLUDE_DIRS}
    ${APP_INCLUDE_DIRS}
    ${MIDDLEWARE_INCLUDE_DIRS}
    ${LIBX_INCLUDE_DIRS}
)

# ----------------------------------------------------------------------------
# 基础源文件
# ----------------------------------------------------------------------------
# 这部分是模板最小可运行骨架：
# - system_stm32f10x.c   系统时钟与 SystemInit
# - main.c               主函数
# - stm32f10x_it.c       中断处理模板
# - syscalls.c           newlib 的基础系统调用
# - startup 文件         上电入口
set(PROJECT_SOURCES
    ${LIB_DIR}/CMSIS/system_stm32f10x.c
    ${USER_DIR}/main.c
    ${USER_DIR}/stm32f10x_it.c
    ${USER_DIR}/syscalls.c
    ${STARTUP_FILE}
)

# ----------------------------------------------------------------------------
# 自动收集标准库与用户模块源码
# ----------------------------------------------------------------------------
# 这里继续使用自动扫描，让新手在新增模块时少改配置。

# STM32 标准外设库全部源文件
file(GLOB STDPERIPH_SOURCES CONFIGURE_DEPENDS ${LIB_DIR}/STM32F10x_StdPeriph_Driver/*.c)

# 用户自定义模块源文件
file(GLOB BSP_SOURCES CONFIGURE_DEPENDS ${BSP_DIR}/**/*.c)
file(GLOB APP_SOURCES CONFIGURE_DEPENDS ${APP_DIR}/**/*.c)
file(GLOB MIDDLEWARE_SOURCES CONFIGURE_DEPENDS ${MIDDLEWARE_DIR}/**/*.c)
file(GLOB LIBX_SOURCES CONFIGURE_DEPENDS ${LIBX_DIR}/**/*.c)

# 把上面收集到的源码并入总源文件列表。
list(APPEND PROJECT_SOURCES
    ${STDPERIPH_SOURCES}
    ${BSP_SOURCES}
    ${APP_SOURCES}
    ${MIDDLEWARE_SOURCES}
    ${LIBX_SOURCES}
)

# ----------------------------------------------------------------------------
# 可选接入 FreeRTOS
# ----------------------------------------------------------------------------
# 默认情况下这段不会生效，因为 ENABLE_FREERTOS 默认为 OFF。
# 如果启用：
# 1. 先检查 FreeRTOS 核心头文件是否存在
# 2. 再检查 ARM_CM3 移植层是否存在
# 3. 然后把 FreeRTOS 头文件和源码加入工程
if(ENABLE_FREERTOS)
    if(NOT EXISTS ${FREERTOS_INC_DIR}/FreeRTOS.h)
        message(FATAL_ERROR "FreeRTOS core headers not found under ${FREERTOS_INC_DIR}")
    endif()

    if(NOT EXISTS ${FREERTOS_PORT_DIR}/port.c)
        message(FATAL_ERROR "STM32F103C8T6 requires the FreeRTOS ARM_CM3 port. Add crm/freeRTOS/portable/GCC/ARM_CM3 and reconfigure.")
    endif()

    # FreeRTOS 核心源码与堆管理实现
    file(GLOB FREERTOS_CORE_SOURCES CONFIGURE_DEPENDS ${FREERTOS_DIR}/src/*.c)
    file(GLOB FREERTOS_MEM_SOURCES CONFIGURE_DEPENDS ${FREERTOS_MEM_DIR}/heap_*.c)

    # 启用 FreeRTOS 后，额外把内核头文件和移植层头文件加入 include 路径
    list(APPEND PROJECT_INCLUDE_DIRS
        ${FREERTOS_INC_DIR}
        ${FREERTOS_PORT_DIR}
    )

    # 启用 FreeRTOS 后，把内核源码、堆管理、移植层 port.c 一起并入
    list(APPEND PROJECT_SOURCES
        ${FREERTOS_CORE_SOURCES}
        ${FREERTOS_MEM_SOURCES}
        ${FREERTOS_PORT_DIR}/port.c
    )
endif()

# ----------------------------------------------------------------------------
# 生成最终目标文件
# ----------------------------------------------------------------------------

# 生成最终 ELF 文件。
# ELF 是调试、反汇编、生成 bin/hex 的基础产物。
add_executable(${PROJECT_NAME}.elf ${PROJECT_SOURCES})

# 把头文件搜索路径挂到目标上。
target_include_directories(${PROJECT_NAME}.elf PRIVATE ${PROJECT_INCLUDE_DIRS})

# ----------------------------------------------------------------------------
# 后处理：从 ELF 生成 HEX / BIN
# ----------------------------------------------------------------------------
# arm-none-eabi-objcopy 会在链接完成后自动执行：
# - .hex 常用于烧录工具
# - .bin 是更纯粹的二进制固件
# 如果系统里能找到 arm-none-eabi-size，还会额外打印一次固件大小摘要。
set(POST_BUILD_COMMANDS
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
)

if(ARM_SIZE_TOOL)
    list(APPEND POST_BUILD_COMMANDS
        COMMAND ${ARM_SIZE_TOOL} --format=berkeley ${PROJECT_NAME}.elf
    )
endif()

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    ${POST_BUILD_COMMANDS}
    COMMENT "Generating HEX/BIN firmware images and printing size summary"
)

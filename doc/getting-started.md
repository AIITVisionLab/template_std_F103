# 快速开始

[返回 README](../README.md) | [工程结构](project-structure.md) | [启用 FreeRTOS](freertos.md)

## 1. 先看清这个模板依赖什么

这个模板默认依赖以下命令：

- `cmake`
- `ninja`
- `arm-none-eabi-gcc`
- `arm-none-eabi-objcopy`
- `openocd`

其中：

- `arm-none-eabi-objcopy` 不需要单独下载，它和 `arm-none-eabi-gcc` 在同一个工具链里
- 当前仓库里的 `.vscode/c_cpp_properties.json` 是按 Windows 写死了一组 GNU 工具链头文件路径
- 所以 Windows 用户如果想“开箱即用”，最好按下面推荐的目录安装工具

## 2. Windows 安装建议

### 2.1 推荐目录布局

为了和当前仓库内的 `.vscode/c_cpp_properties.json` 直接匹配，推荐你把 Windows 工具装成下面这样：

```text
D:\
|-- STM32CubeCLT_1.18.0
|   |-- GNU-tools-for-STM32
|   |   |-- bin
|   |   |-- lib\gcc\arm-none-eabi\13.3.1\include
|   |   |-- lib\gcc\arm-none-eabi\13.3.1\include-fixed
|   |   `-- arm-none-eabi\include
|   `-- Ninja\bin
`-- OpenOCD
    `-- bin
```

如果你不按这个目录安装，也不是不能用，但你必须自己同步修改：

- `.vscode/c_cpp_properties.json`
- `.vscode/settings.json` 中的 CMake 相关配置
- 你自己的系统 `PATH`

### 2.2 CMake

- 官方下载页：<https://cmake.org/download/>
- Windows 推荐直接安装官方 `x64 Installer`
- 安装时勾选加入 `PATH`，或者手动把 `CMake\bin` 加入系统环境变量

### 2.3 Ninja

有两种方式：

1. 直接使用 `STM32CubeCLT` 自带的 `Ninja\bin\ninja.exe`
2. 单独从官方 Release 下载

- 官方 Release：<https://github.com/ninja-build/ninja/releases>

如果你走“开箱即用”方案，推荐直接使用 `STM32CubeCLT` 自带的 Ninja。

### 2.4 arm-none-eabi-gcc / arm-none-eabi-objcopy

Windows 下最省事的方式，是直接安装 `STM32CubeCLT`，因为它自带：

- `arm-none-eabi-gcc`
- `arm-none-eabi-objcopy`
- `ninja`
- 以及 STM32 相关命令行工具

参考资料：

- STM32CubeCLT 数据简介：<https://www.st.com/resource/en/data_brief/stm32cubeclt.pdf>
- STM32CubeCLT 发布说明：<https://www.st.com/resource/en/release_note/rn0132-stm32cube-commandline-toolset-release-v1210-stmicroelectronics.pdf>

如果你不想用 STM32CubeCLT，也可以单独安装 Arm GNU Toolchain：

- 官方下载页：<https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads>

但请注意：如果你不用 `D:\STM32CubeCLT_1.18.0\GNU-tools-for-STM32\...` 这套目录，当前仓库内的 IntelliSense 头文件路径就要自己改。

### 2.5 OpenOCD

OpenOCD 官方文档在这里：

- <https://openocd.org/pages/documentation.html>

Windows 下如果你需要现成二进制，比较方便的是 xPack OpenOCD：

- 安装说明：<https://xpack-dev-tools.github.io/openocd-xpack/docs/install/>
- 版本说明：<https://xpack-dev-tools.github.io/openocd-xpack/blog/2025/02/05/openocd-v0-12-0-5-released/>

推荐你把它解压到类似下面的位置：

```text
D:\OpenOCD
└─ bin
   └─ openocd.exe
```

### 2.6 Windows 环境变量

至少把下面这些目录加入系统 `PATH`：

```text
C:\Program Files\CMake\bin
D:\STM32CubeCLT_1.18.0\GNU-tools-for-STM32\bin
D:\STM32CubeCLT_1.18.0\Ninja\bin
D:\OpenOCD\bin
```

加完后重开终端，执行：

```bash
cmake --version
ninja --version
arm-none-eabi-gcc --version
arm-none-eabi-objcopy --version
openocd --version
```

全部能输出版本号，说明工具链和环境变量已经通了。

## 3. Linux 安装建议

### 3.1 Ubuntu / Debian

```bash
sudo apt update
sudo apt install cmake ninja-build gcc-arm-none-eabi binutils-arm-none-eabi openocd
```

说明：

- `arm-none-eabi-objcopy` 来自 `binutils-arm-none-eabi`
- 如果你还需要调试器，可以额外安装 `gdb-multiarch` 或 `arm-none-eabi-gdb`

### 3.2 Fedora

```bash
sudo dnf install cmake ninja-build arm-none-eabi-gcc-cs arm-none-eabi-binutils-cs openocd
```

说明：

- `arm-none-eabi-objcopy` 来自 `arm-none-eabi-binutils-cs`

### 3.3 Arch Linux

```bash
sudo pacman -S cmake ninja arm-none-eabi-gcc arm-none-eabi-binutils arm-none-eabi-newlib openocd
```

说明：

- `arm-none-eabi-objcopy` 来自 `arm-none-eabi-binutils`
- `arm-none-eabi-newlib` 不是每个最小用例都必须，但装上更稳

## 4. macOS 安装建议

如果你已经安装 Homebrew，可以直接：

```bash
brew install cmake ninja arm-none-eabi-gcc open-ocd
```

说明：

- `arm-none-eabi-objcopy` 会随着 `arm-none-eabi-gcc` 的依赖一起提供
- Homebrew 里的 `open-ocd` 就是 OpenOCD

如果你不想用 Homebrew，也可以单独从官方页面下载：

- CMake：<https://cmake.org/download/>
- Arm GNU Toolchain：<https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads>
- OpenOCD 二进制分发：<https://xpack-dev-tools.github.io/openocd-xpack/docs/install/>

## 5. VS Code 路径要求一定要看

当前仓库里的 `.vscode/c_cpp_properties.json` 写的是这组 Windows 头文件路径：

```json
"name": "Win32",
"includePath": [
    "${workspaceFolder}/mcu/Libraries/CMSIS",
    "${workspaceFolder}/mcu/Libraries/STM32F10x_StdPeriph_Driver",
    "${workspaceFolder}/mcu/user",
    "D:/STM32CubeCLT_1.18.0/GNU-tools-for-STM32/lib/gcc/arm-none-eabi/13.3.1/include",
    "D:/STM32CubeCLT_1.18.0/GNU-tools-for-STM32/lib/gcc/arm-none-eabi/13.3.1/include-fixed",
    "D:/STM32CubeCLT_1.18.0/GNU-tools-for-STM32/arm-none-eabi/include"
]
```

这意味着：

- Windows 用户如果想不改配置直接用，就请把 GNU 工具链放到 `D:/STM32CubeCLT_1.18.0/` 下面
- 如果你安装到了别的目录，必须手动改这里的路径
- Linux / macOS 用户也必须按自己机器上的真实路径改这几项，否则 VS Code 的 Microsoft C/C++ 插件找不到标准头文件

## 6. 配置工程

在工程根目录执行：

```bash
cmake -S project -B build -G Ninja ^
  -DCMAKE_TOOLCHAIN_FILE=project/arm-gnu-none-eabi.cmake ^
  -DCMAKE_SYSTEM_NAME=Generic
```

如果你使用 VS Code，可以直接运行任务栏中的 `CMake Configure`。

## 7. 编译工程

```bash
cmake --build build --target all
```

编译成功后会在 `build/` 下生成：

- `template.elf`
- `template.hex`
- `template.bin`

## 8. 烧录工程

默认烧录命令等价于：

```bash
openocd -f interface/cmsis-dap.cfg -f target/stm32f1x.cfg ^
  -c "transport select swd" ^
  -c "program build/template.elf verify reset exit"
```

如果你使用 VS Code，可以直接运行 `Flash` 任务。

## 9. 调试工程

`.vscode/launch.json` 已默认配置为：

- 目标芯片：`STM32F103C8T6`
- OpenOCD 目标：`target/stm32f1x.cfg`
- SVD：`mcu/Libraries/CMSIS/STM32F103xx.svd`

直接在 VS Code 中启动 `Debug with OpenOCD` 即可。

# AGENTS.md

## Build

STM32F411 bare-metal project using CMake + Ninja + arm-none-eabi-gcc cross-compiler.

```
cmake --preset Debug          # configure (generates build/Debug/)
cmake --build build/Debug     # compile → build/Debug/ZrO2_Analyzer.elf
```

Presets: `Debug` (`-O0 -g3`), `Release` (`-Os`). Toolchain file: `cmake/gcc-arm-none-eabi.cmake`.

No tests, no lint, no CI. Code quality is manual.

## Directory Structure

| Directory | Role |
|-----------|------|
| `App/Src/`, `App/Inc/` | **User application code** — add new modules here |
| `Core/Src/`, `Core/Inc/` | CubeMX-generated peripheral init — **do NOT edit** outside `USER CODE` blocks |
| `lib/modbus/` | FreeModbus RTU library + STM32F4 porting layer |
| `Drivers/` | STM32 HAL and CMSIS — vendor code, do not modify |
| `Middlewares/Third_Party/FreeRTOS/` | FreeRTOS kernel — vendor code |
| `cmake/stm32cubemx/` | CubeMX-generated CMake glue — do NOT edit |
| `Docs/` | Chinese-language hardware docs, pin assignments, CubeMX config guides |

## CubeMX Boundary

Files in `Core/Src/` contain `/* USER CODE BEGIN */` / `/* USER CODE END */` markers. Only edit between these markers. Re-running CubeMX will overwrite anything outside them.

To add new peripheral config: edit `ZrO2_Analyzer.ioc` in CubeMX, regenerate, then re-apply any manual `USER CODE` blocks.

## App Conventions

- New modules: create `App/Src/foo.c` + `App/Inc/foo.h`, they are auto-collected by `file(GLOB_RECURSE APP_SOURCES)`.
- Include paths are set in root `CMakeLists.txt` — add new include dirs there if needed.
- FreeRTOS tasks use CMSIS-RTOS v2 API (`cmsis_os2.h`), not the older `cmsis_os.h` port.
- Modbus RTU slave on USART1 (PA9/PA10), TIM4 for inter-frame timeout. Config in `App/Inc/modbus_app.h`.
- ADS1115 ADC driver communicates via I2C1 (address `0x48` left-shifted).
- All `.c` files under `App/Src/` are compiled — there is no per-file opt-in.

## Debug

OpenOCD via CMSIS-DAP adapter. Launch config in `.vscode/launch.json` points to `build/Debug/ZrO2_Analyzer.elf`.

clangd uses `build/Debug/compile_commands.json` (see `.clangd`). Run `cmake --preset Debug` before editing for accurate IDE indexing.

## Linker

`STM32F411XX_FLASH.ld` — 256 KB Flash, 128 KB RAM. Stack/heap sizes set there; adjust if heap_4 FreeRTOS allocation fails at runtime.

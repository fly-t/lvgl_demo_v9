# EEZ UI 工程接入记录

本目录包含从 EEZ Studio 导出的 LVGL UI 和 EEZ Flow 运行时代码。当前工程使用 ESP-IDF、LVGL 9 和 Waveshare ESP32-P4 BSP。

## 本次移植修改

1. **注册为 ESP-IDF 组件**
   - `CMakeLists.txt` 使用 `idf_component_register()` 注册 EEZ Flow、UI、页面、样式、图片和动作源文件。
   - 组件通过 `REQUIRES lvgl__lvgl` 声明对工程 LVGL 组件的依赖。

    ```c
    idf_component_register(
        SRCS
            "eez-flow.cpp"
            "ui.c"
            "screens.c"
            "styles.c"
            "images.c"
            "actions.cpp"
        INCLUDE_DIRS
            "."
        REQUIRES
            lvgl__lvgl
    )
    ```

2. **加入主程序依赖**
   - `main/CMakeLists.txt` 将 `eez_ui` 加入主组件的 `REQUIRES`，使主程序可以包含并调用 `ui.h` 中的接口。

    ```c
        idf_component_register(
        SRCS main.c
        INCLUDE_DIRS .
        REQUIRES lvgl__lvgl esp32_p4_platform eez_ui)

        idf_component_get_property(LVGL_LIB lvgl__lvgl COMPONENT_LIB)
        target_compile_options(
            ${LVGL_LIB} 
            PRIVATE
                -DLV_LVGL_H_INCLUDE_SIMPLE
        )
    ```


3. **启动 EEZ 界面**
   - BSP 初始化显示设备和背光后，主程序在 `bsp_display_lock()` 保护下调用 `ui_init()`。
   - `ui_init()` 初始化 EEZ Flow 运行时；当前生成代码的初始页面和对象由 EEZ 导出文件管理。
 - 
4. **周期驱动 EEZ Flow**
   - 主程序创建 `eez_ui` FreeRTOS 任务，每 20 ms 获取显示锁并调用 `ui_tick()`。
   - `ui_tick()` 调用 `eez_flow_tick()`，并更新当前页面的周期逻辑。
   - EEZ UI 与 LVGL 的操作在 BSP 显示锁内执行。
5. **替换演示界面**
   - 移除了启动时调用的 `lv_demo_widgets()`，设备启动后显示 EEZ 导出的 UI。

## 重新生成 UI 时

从 EEZ Studio 导出代码到本目录时，请保留 ESP-IDF 组件结构，并确认生成文件仍提供 `ui_init()` 和 `ui_tick()` 接口。若新导出的界面加入图片、字体、动作或其他 Flow 扩展，也要把对应源码和依赖加入 `CMakeLists.txt`。

## 构建

在 ESP-IDF 环境已启用的终端中，从工程根目录运行：

```sh
idf.py build
```


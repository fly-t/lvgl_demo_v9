# EEZ UI 组件说明

本目录包含 EEZ Studio 导出的 LVGL UI、EEZ Flow 运行时代码，以及项目自定义的页面动作。工程基于 ESP-IDF、LVGL 9 和 Waveshare ESP32-P4 BSP。

## 文件职责

- `screens.c`、`screens.h`、`ui.c`、`ui.h`、`styles.c`、`styles.h`、`images.c`、`images.h`、`eez-flow.cpp`、`eez-flow.h` 等文件由 EEZ Studio 生成。重新导出界面时可能被覆盖；项目自定义逻辑不要写入这些文件。
- `actions.h` 声明供生成界面调用的动作回调。
- `screen_wifi_action.cpp` 放置 Wi-Fi 页面动作，包括扫描列表、刷新状态、Wi-Fi 项选择和连接。
- `actions.cpp` 放置其他页面动作；当前包含版本按钮连续点击五次后显示开发者入口的逻辑。
- `CMakeLists.txt` 将生成文件和自定义动作文件注册为 `eez_ui` ESP-IDF 组件，并声明 `lvgl__lvgl`、`wifi_c6` 依赖。

按页面拆分自定义动作时，新增的 `.c` 或 `.cpp` 文件必须加入 `CMakeLists.txt` 的 `SRCS`。不要在另一个 `.cpp` 文件中 `#include` 实现文件；跨文件调用通过头文件中的函数声明和组件构建链接完成。

## UI 启动与周期更新

主程序初始化 BSP 显示和背光后，在显示锁保护下调用 `ui_init()`。随后由周期任务调用 `ui_tick()`；它驱动 EEZ Flow 并更新当前页面。UI 与 LVGL 的操作需遵守 BSP 显示锁和 LVGL 线程约定。

## 重新导出 UI

从 EEZ Studio 导出代码后，保留 ESP-IDF 组件结构和自定义动作文件。确认导出代码仍提供 `ui_init()`、`ui_tick()`，并检查新增的字体、图片、动作和 Flow 依赖是否已加入 `CMakeLists.txt`。自定义动作应继续放在 `screen_<页面>_action.cpp` 等非生成文件中。

## 构建

在已配置 ESP-IDF 环境的终端中，从工程根目录运行：

```sh
idf.py build
```
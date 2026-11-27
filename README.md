# ESP32-P4 LVGL 9 / EEZ UI 示例

本项目基于 ESP-IDF、LVGL 9 和 Waveshare ESP32-P4 BSP，在 Guition JC8012P4A1C 开发板上运行 EEZ Studio 导出的界面。工程包含屏幕与触摸初始化、背光控制，以及 EEZ Flow 周期更新任务。

## 硬件

- **主控板：** Guition JC8012P4A1C（ESP32-P4）
- **显示屏：** 10.1 英寸 MIPI DSI，800 × 1280，JD9365
- **触摸：** GSL3680，I²C
- **内存：** 配置启用 PSRAM

项目本地 BSP 位于 `components/waveshare__esp32_p4_platform`，并由 `main/idf_component.yml` 的 `override_path` 指向。当前 `sdkconfig` 选择 800 × 1280 10.1 英寸面板和 I²C0。若使用其他板卡或面板，请相应调整 BSP 与触摸配置。

## 界面与运行方式

应用入口在 `main/main.c`：启动 BSP 显示和触摸、打开背光，在显示锁内调用 `ui_init()`，然后创建 FreeRTOS 任务每 20 ms 调用一次 `ui_tick()`。界面和 Flow 代码由 EEZ Studio 导出，位于 `components/eez_ui`；当前包含 Main 和 SysInfo 页面。

显示配置使用 90° 旋转、三缓冲局部防撕裂模式；触摸配置启用 XY 交换。触摸方向与实际面板不符时，可在 `main/main.c` 调整 `touch_flags`。

## 软件依赖

本项目的 ESP32-P4 通过 SDIO 使用 ESP32-C6 协处理器提供 Wi-Fi。Wi-Fi 扫描依赖 ESP-Hosted host 组件和 `esp_wifi_remote`；C6 需要运行与 host 组件版本及 SDIO 配置兼容的 ESP-Hosted slave 固件。首次接入时请在 `menuconfig` 中核对 Hosted 传输方式和本板 SDIO 配置，并确认 C6 固件已烧录。

- ESP-IDF 5.5 或更高版本（本地 BSP 声明 `idf: >=5.5`）
- LVGL 9.5.0
- ESP-IDF Component Manager（用于解析 `main/idf_component.yml` 中声明的依赖）

首次配置或依赖变更后，在已加载 ESP-IDF 环境的终端中从项目根目录运行：

```powershell
idf.py set-target esp32p4
idf.py reconfigure
```

## 构建、烧录和监视

```powershell
idf.py build
idf.py -p COMx flash monitor
```

将 `COMx` 替换为开发板实际串口号。也可以分别执行 `idf.py flash` 和 `idf.py monitor`。退出串口监视器通常使用 `Ctrl+]`。

## 目录结构

```text
main/                                  应用入口与组件依赖声明
components/eez_ui/                     EEZ Studio 导出的 UI 与 Flow 代码
components/waveshare__esp32_p4_platform/项目使用的本地 ESP32-P4 BSP
managed_components/                    ESP-IDF Component Manager 管理的依赖
partitions.csv                         8 MB 应用分区与 7 MB SPIFFS 分区
sdkconfig.defaults                     ESP32-P4、PSRAM、LVGL 等默认配置
```

## 更新 EEZ 界面

将 EEZ Studio 导出的文件更新到 `components/eez_ui` 时，保留 ESP-IDF 组件结构，并确认生成代码提供 `ui_init()` 与 `ui_tick()` 接口。新增源文件或依赖时，也要同步更新该目录下的 `CMakeLists.txt`。

## 配置提示

- `sdkconfig.defaults` 和当前 `sdkconfig` 为 ESP32-P4、PSRAM、LVGL 9 及 800 × 1280 面板准备。修改目标面板后，检查 BSP 面板选项、触摸方向和显示旋转是否匹配。
- 分区表包含 8 MB factory 应用分区和 7 MB SPIFFS 数据分区，适用于配置的 16 MB Flash。
- 若更换屏幕或观察到画面方向、触摸坐标不匹配，请检查 `main/main.c` 中的 `.rotation` 与 `.touch_flags`，以及 BSP 面板配置。

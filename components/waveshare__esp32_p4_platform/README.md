# ESP32-P4 显示与触摸 BSP（JC8012P4A1C）

本组件是 Waveshare ESP32-P4 平台 BSP 在当前工程中的本地副本，针对 **Guition JC8012P4A1C** 屏幕完成了显示、GSL3680 触摸和背光适配。它提供 LCD 初始化、LVGL 显示/触摸输入、I²C、背光以及开发板其他外设的 BSP 接口。

本地副本位于 `components/waveshare__esp32_p4_platform`，由 `main/idf_component.yml` 的 `override_path` 指向。工程构建使用此目录中的组件代码；`managed_components` 中的同名组件是组件管理器下载的原始副本。

## 屏幕与触摸参数

| 项目 | 参数 |
| --- | --- |
| 屏幕型号 | Guition JC8012P4A1C |
| LCD 控制器 | JD9365 |
| 分辨率 | 800 × 1280 |
| MIPI DSI 数据通道 | 2 lanes |
| 每 lane 速率 | 1500 Mbps |
| 屏幕时序 | HSync/HBP/HFP：20/20/40；VSync/VBP/VFP：4/10/30 |
| 屏幕复位 | GPIO27 |
| DSI PHY 供电 | 芯片内部 LDO 通道 3，2500 mV |
| 触摸控制器 | GSL3680，I²C 地址 `0x40`（7 位地址） |
| 触摸 I²C | I²C0，SDA GPIO7，SCL GPIO8，400 kHz |
| 触摸复位 / 中断 | GPIO22 / GPIO21，均为低电平有效 |
| 触摸坐标范围 | 800 × 1280 |
| 触摸方向建议 | `swap_xy=false`、`mirror_x=false`、`mirror_y=true` |
| 触点数 | 驱动最多解码 2 点；LVGL 当前按单点输入使用 |
| 背光 | GPIO23，LEDC PWM 20 kHz；屏幕资料给出的默认亮度为 40% |

### 当前代码中的参数差异

屏幕资料给出的 DPI 像素时钟是 **70 MHz**，但当前依赖的 `waveshare__esp_lcd_jd9365` 中 `JD9365_800_1280_PANEL_60HZ_DPI_CONFIG` 宏设置为 **80 MHz**。另外，本地 BSP 的 `LCD_DEFAULT_BRIGHTNESS_PERCENT` 当前为 **50%**，与屏幕资料中的 40% 不同。若要让运行配置与屏幕资料完全一致，还需要分别调整 JD9365 驱动宏和本地 BSP 的默认亮度常量。

## 工程配置

当前 `sdkconfig` 选择 10.1 英寸 800 × 1280 面板。工程默认配置将 BSP I²C 总线设为 I²C0，以避开 JD9365 驱动面板控制所使用的 I²C1：

```ini
CONFIG_BSP_LCD_TYPE_800_1280_10_1_INCH_A=y
CONFIG_BSP_I2C_NUM=0
```

触摸驱动依赖在本地 BSP 的 `idf_component.yml` 中声明，主工程通过 `override_path` 使用本地 BSP。首次配置或依赖变更后，在 ESP-IDF 终端运行：

```powershell
idf.py reconfigure
idf.py build
```

## 初始化示例

`bsp_display_start_with_config()` 会初始化 LCD、GSL3680 触摸和 LVGL 输入设备。触摸方向由应用传入的 `touch_flags` 控制：

```c
bsp_display_cfg_t cfg = {
    .lv_adapter_cfg = ESP_LV_ADAPTER_DEFAULT_CONFIG(),
    .rotation = ESP_LV_ADAPTER_ROTATE_0,
    .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
    .touch_flags = {
        .swap_xy = 0,
        .mirror_x = 0,
        .mirror_y = 1,
    },
};

bsp_display_start_with_config(&cfg);
bsp_display_backlight_on();
```

如果触摸坐标与画面方向不一致，可调整 `swap_xy`、`mirror_x` 和 `mirror_y`。

## 背光接口

背光由 GPIO23 的 LEDC PWM 控制，频率为 20 kHz。BSP 提供以下接口：

```c
bsp_display_brightness_set(40);  // 设置为 40%
bsp_display_backlight_on();      // 设置为本地 BSP 默认亮度
bsp_display_backlight_off();     // 关闭背光
```

亮度范围为 0–100%。修改默认亮度请调整 `esp32_p4_platform.c` 中的 `LCD_DEFAULT_BRIGHTNESS_PERCENT`。

## 常用显示接口

- `bsp_display_start_with_config()`：按配置启动 LCD、LVGL 和触摸。
- `bsp_display_start()`：使用 BSP 默认显示配置启动。
- `bsp_display_lock()` / `bsp_display_unlock()`：访问 LVGL 对象前后使用锁。
- `bsp_display_get_input_dev()`：获取 LVGL 输入设备句柄。
- `bsp_display_brightness_set()`：设置背光亮度。
- `bsp_display_backlight_on()` / `bsp_display_backlight_off()`：打开或关闭背光。

本地副本保留了原 BSP 的音频、SD 卡及其他板级接口；本 README 的屏幕参数和使用说明以当前工程的 JC8012P4A1C 配置为准。

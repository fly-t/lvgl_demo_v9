# 构建版本号递增

`idf.py build` 和 VS Code ESP-IDF 插件的 Build 按钮走不同的构建入口：命令行通过 ESP-IDF 的扩展钩子递增版本号；插件 Build 按钮直接调用 CMake/Ninja，不会触发 `idf_ext.py`，所以仅配置扩展钩子时版本号不会递增。

当前在 `.vscode/settings.json` 中配置 `idf.preBuildTask`，由插件在每次 Build 前运行 `tools/build/increment_version.py`。`idf_ext.py` 用于命令行构建，两者分别覆盖各自入口。构建输出出现 `Project version: 旧版本 -> 新版本` 表示递增脚本已执行。

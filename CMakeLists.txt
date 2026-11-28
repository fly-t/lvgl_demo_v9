# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.5)


include($ENV{IDF_PATH}/tools/cmake/project.cmake)

add_compile_options(-Wno-format)
# 设置 PROJECT_VER，并将文件登记为 CMake 配置依赖
# 下次构建时，文件变化会触发 CMake 重新配置，再把新版本编入固件。此次没有运行构建或烧录
set(VERSION_FILE "${CMAKE_CURRENT_LIST_DIR}/version.txt")
file(STRINGS "${VERSION_FILE}" PROJECT_VER LIMIT_COUNT 1)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${VERSION_FILE}")
project(lvgl_demo_v9)

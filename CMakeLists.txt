# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.5)

# 版本号编译递增
set(VERSION_FILE "${CMAKE_CURRENT_LIST_DIR}/version.txt")
file(STRINGS "${VERSION_FILE}" CURRENT_VERSION LIMIT_COUNT 1)
if(NOT CURRENT_VERSION MATCHES "^(.+\\.)([0-9]+)$")
    message(FATAL_ERROR "version.txt must use a dotted version such as 1.0.1")
endif()
set(VERSION_PREFIX "${CMAKE_MATCH_1}")
math(EXPR NEXT_VERSION_PART "${CMAKE_MATCH_2} + 1")
set(PROJECT_VER "${VERSION_PREFIX}${NEXT_VERSION_PART}")
file(WRITE "${VERSION_FILE}" "${PROJECT_VER}\n")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

add_compile_options(-Wno-format)
project(lvgl_demo_v9)

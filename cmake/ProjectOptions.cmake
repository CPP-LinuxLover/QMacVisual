# ProjectOptions.cmake - QMacVisual 全局构建选项与输出目录
#
# 目录约定（参考 AXStudio，单仓结构）：
#   中间产物: out/build/<preset>/            （由 CMakePresets.json 的 binaryDir 决定）
#   最终产物: Bin/<Config>/
#             ├── QMacVisual.exe             主程序
#             ├── Plugins/*.dll              运行时加载的插件
#             ├── ExtLibrary/*.dll           扩展库示例
#             ├── lib/                       导入库
#             ├── plugins/                   平台插件等 Qt 运行库（windeployqt 生成）
#             ├── opencv_*500*.dll           OpenCV 5.0 运行库
#             ├── MVCAMSDK_X64.dll           MindVision 相机 SDK
#             └── Camera/Database/Image/Log/Parameters/TestImg  运行数据

get_filename_component(QMACVISUAL_SOURCE_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

set(QMACVISUAL_OUTPUT_ROOT "${QMACVISUAL_SOURCE_ROOT}/Bin")
set(QMACVISUAL_OUTPUT_DIR "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>/lib")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(QMACVISUAL_BUILD_PLUGINS "Build runtime plugins" ON)
option(QMACVISUAL_BUILD_SCRIPTEDIT
    "Build the legacy ScriptEdit plugin (requires Qt Script / Qt 5; OFF for Qt 6.10)" OFF)
option(QMACVISUAL_DEPLOY_RUNTIME
    "Automatically deploy Qt/OpenCV/MindVision runtime and data into Bin/<Config>" ON)
option(QMACVISUAL_DEPLOY_TEST_IMAGES
    "Also deploy the large TestImg sample data folder" ON)

# ---------------------------------------------------------------------------
# Platform / compiler settings
# ---------------------------------------------------------------------------
if(MSVC)
    # OpenCV 5 moved many 2D/3D geometry functions out of opencv.hpp into geometry.hpp.
    # NOMINMAX avoids conflicts between Windows min/max macros and OpenCV 5 templates.
    add_compile_options("/FIopencv2/geometry.hpp")
    add_compile_definitions(NOMINMAX)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # MSVC-only #pragma region/#pragma execution_character_set are harmless here.
    add_compile_options(-Wno-unknown-pragmas)
endif()

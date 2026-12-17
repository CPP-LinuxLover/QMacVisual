# QMacVisual (CMake + Qt 6.10.3)

本项目由原 Visual Studio / Qt VS Tools 工程转换为 CMake 工程，Qt 依赖已切换为本地安装的 **Qt 6.10.3 (msvc2022_64)**。

## 环境要求

- CMake >= 3.21
- MSVC x64（Visual Studio 2022 / 2026）
- Qt 6.10.3 msvc2022_64，默认路径：`F:/Qt/6.10.3/msvc2022_64`
  - 如本机路径不同，配置时传入 `-DQT610_ROOT=<Qt路径>`
- 项目自带第三方依赖：
  - OpenCV 4.6：`QMainPro/QMacVisual/include`、`QMainPro/QMacVisual/lib/{debug,release}`
  - MindVision 相机 SDK：`QMainPro/QMacVisual/CommTools/Camera/MindVision`

## 配置与构建

### Ninja（推荐，单配置）

```bat
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

调试构建：

```bat
cmake -S . -B build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug --parallel
```

### Visual Studio 生成器（多配置）

```bat
cmake -S . -B build -G "Visual Studio 18 2026" -A x64 -DQT610_ROOT=F:/Qt/6.10.3/msvc2022_64
cmake --build build --config Release --parallel
```

> CMake 会自动在 `QT610_ROOT/lib/cmake/Qt6/Qt6Config.cmake` 查找 Qt 6.10。

## 构建产物

- 主程序：`build/bin/QMacVisual.exe`
- 插件：`build/bin/Plugins/*.dll`
- 扩展库示例：`build/bin/ExtLibrary/ExtLibraryCase.dll`
- 插件导入库：`build/bin/lib/`

运行前需要将 Qt 运行库部署到 `QMacVisual.exe` 所在目录（例如执行 `windeployqt build/bin/QMacVisual.exe`），并确保以下运行库与数据目录位于工作目录：

- `opencv_world460.dll`（Debug 为 `opencv_world460d.dll`）
- `MVCAMSDK_X64.dll`
- 数据目录：`Camera`、`Database`、`Image`、`Log`、`Parameters`、`TestImg`

## 项目结构

```text
CMakeLists.txt                      顶层 CMake 工程
cmake/QMacVisualPlugin.cmake        插件构建辅助函数
QMainPro/QMacVisual/                主程序（CMakeLists.txt）
QPlugins/<分类>/<插件>/             52 个可构建插件（各自 CMakeLists.txt）
RelatedSDKs/                        相关相机 SDK 资料
```

## 由原工程转换时的调整

1. 移除原有的 `.sln`、`.vcxproj`、`.vcxproj.filters`、`.vcxproj.user` 及 `.props` 文件，改由 CMakeLists.txt 管理主程序和全部插件。
2. Qt 模块统一通过 `find_package(Qt6 6.10 REQUIRED COMPONENTS ...)` 引用本地 Qt 6.10.3；主程序额外链接 `Qt6::Core5Compat`（`QTextCodec`）。
3. 修正 `QMainPro/QMacVisual/FlowListWidget.h` 中错误的头文件引用：`<Qt3DInput\QMouseEvent>` → `<QMouseEvent>`。
4. 移除 `frmCameraSetUp.h`、`frmImageSource.h` 中依赖相对路径的 `#pragma comment(lib, "./CommTools/.../MVCAMSDK_X64.lib")`，改为在 CMake 中链接 `MVCAMSDK_X64.lib`。
5. 补充提交原本未纳入版本控制的 OpenCV 导入库：`QMainPro/QMacVisual/lib/debug/opencv_world460d.lib`、`QMainPro/QMacVisual/lib/release/opencv_world460.lib`。
6. `QPlugins/LogicalTools/ScriptEdit` 依赖 Qt Script（`QScriptEngine`），Qt 6 已移除该模块，因此默认不参与构建（源码保留，选项 `QMACVISUAL_BUILD_SCRIPTEDIT` 默认 OFF）。
7. `RelatedSDKs` 中超过 GitHub 单文件 100 MB 限制的 MindVision 安装包未纳入仓库。

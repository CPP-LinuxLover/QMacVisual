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

## 运行环境自动部署

构建 `QMacVisual` 后会自动执行 `cmake/QMacVisualDeploy.cmake` 完成运行环境部署，`build/bin/QMacVisual.exe` 可直接运行，无需手动拷贝 DLL 或数据目录。部署内容：

- 使用本地 Qt 6.10.3 的 `windeployqt` 部署 Qt 运行库和插件（platforms、sqldrivers、styles 等）
- 复制本地已有的 OpenCV 运行库：Release 使用 `opencv_world460.dll`，Debug 使用 `opencv_world460d.dll`
- 复制本地已有的相机 SDK：`MVCAMSDK_X64.dll`
- 复制本地已有的运行数据目录：`Camera`、`Database`、`Image`、`Log`、`Parameters`、`TestImg`（程序通过当前工作目录读取 `Parameters/` 和 `Database/`，所以直接双击 `build/bin/QMacVisual.exe` 即可）

默认优先使用本机已有环境：

```text
F:/Qt/6.10.3/msvc2022_64
D:/VS22Project/Vision/QSoftExe/Release    (opencv_world460.dll、MVCAMSDK_X64.dll、运行数据目录)
D:/VS22Project/Vision/QSoftExe/Debug      (opencv_world460d.dll)
```

如本机路径不同，可在配置时覆盖以下缓存变量：

```bat
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release ^
  -DQT610_ROOT=F:/Qt/6.10.3/msvc2022_64 ^
  -DQMACVISUAL_VISION_ROOT=D:/VS22Project/Vision
```

其他可覆盖项：`QMACVISUAL_RUNTIME_RELEASE_DIR`、`QMACVISUAL_RUNTIME_DEBUG_DIR`、`QMACVISUAL_OPENCV_DLL_RELEASE`、`QMACVISUAL_OPENCV_DLL_DEBUG`、`QMACVISUAL_MVCAM_DLL_RELEASE`、`QMACVISUAL_RUNTIME_DATA_DIR`。

可选开关：

- `-DQMACVISUAL_DEPLOY_RUNTIME=OFF`：关闭自动部署
- `-DQMACVISUAL_DEPLOY_TEST_IMAGES=OFF`：不复制较大的 `TestImg` 示例数据目录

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

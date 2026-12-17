# QMacVisual（CMake + Qt 6.10.3 + OpenCV 5.0）

QMacVisual 是一个视觉流程编辑与检测软件。本仓库为**单仓标准结构**（参考 AXStudio 的目录组织，但不拆分 Core / Extensions 两个仓库），由原来的 Visual Studio / Qt VS Tools 工程演进而来。

- 主程序：`src/app/` → `Bin/<Config>/QMacVisual.exe`
- 插件：`src/plugins/<分类>/<插件>/` → `Bin/<Config>/Plugins/*.dll`
- 第三方 SDK：`third_party/`
- 运行数据：`resources/data/`
- 文档：`docs/`
- 构建中间产物：`out/build/<preset>/`（不污染源码树）

## 目录结构

```text
QMacVisual/
├── CMakeLists.txt                   顶层构建入口
├── CMakePresets.json                windows-debug / windows-release / windows-relwithdebinfo
├── cmake/
│   ├── ProjectOptions.cmake         全局选项、C++ 标准、输出目录（Bin/<Config>）
│   ├── Dependencies.cmake           Qt 6.10 / OpenCV 5.0 / MindVision 集中查找
│   ├── QMacVisualPlugin.cmake       插件构建辅助函数
│   └── QMacVisualDeploy.cmake       运行环境部署（Qt/OpenCV5/MindVision/数据）
├── src/
│   ├── app/                         主程序（原 QMainPro/QMacVisual）
│   └── plugins/                     全部插件（原 QPlugins，按分类组织）
├── third_party/
│   ├── mindvision/                  MindVision 相机 SDK（include / lib / bin）
│   └── DAM-E3021N/                  相关采集卡 SDK 资料
├── resources/
│   └── data/                        运行数据（Camera/Database/Image/Log/Parameters/TestImg）
├── scripts/
│   └── build.ps1                    便捷构建脚本
├── docs/                            使用说明书等文档
├── out/build/<preset>/              构建中间产物（gitignore）
└── Bin/<Config>/                    自包含运行目录（gitignore）
```

## 环境要求

- CMake >= 3.21（推荐 3.25+）
- Visual Studio 2022 / 2026，MSVC x64
- Ninja（Visual Studio 自带）
- Qt 6.10.x `msvc2022_64`，默认：`F:/Qt/6.10.3/msvc2022_64`
- OpenCV 5.0.0 本地安装，默认：`D:/VS26Project/OpenCV50/install`
  - 包含模块：core、imgproc、imgcodecs、highgui、objdetect、calib、features、video、photo、dnn、ml、wechat_qrcode、xobjdetect、stitching 及其依赖模块
  - 也支持自动回退查找 `D:/VS26Project/AXStudio/extensions/third_party/opencv/install`
- MindVision SDK 头文件已随仓库放在 `third_party/mindvision/`；`MVCAMSDK_X64.dll` 为**可选**运行库，通过 `QLibrary` 动态加载，仅在连接 MindVision 相机时使用

## 配置与构建

### 使用 CMake Presets（推荐）

在 “Developer Command Prompt for VS” 或已执行 `vcvars64.bat` 的终端中：

```bat
cmake --preset windows-release
cmake --build --preset windows-release --parallel
```

Debug 构建：

```bat
cmake --preset windows-debug
cmake --build --preset windows-debug --parallel
```

也可以使用脚本（自动定位 vcvars64）：

```powershell
powershell -ExecutionPolicy Bypass -File scripts\build.ps1 -Config Release
powershell -ExecutionPolicy Bypass -File scripts\build.ps1 -Config Debug
```

### 手动指定依赖路径

```bat
cmake -S . -B out/build/custom -G Ninja -DCMAKE_BUILD_TYPE=Release ^
  -DQT610_ROOT=F:/Qt/6.10.3/msvc2022_64 ^
  -DOpenCV_DIR=D:/VS26Project/OpenCV50/install
cmake --build out/build/custom --parallel
```

常用缓存变量：

| 变量 | 默认值 | 说明 |
|---|---|---|
| `QT610_ROOT` | `F:/Qt/6.10.3/msvc2022_64` | Qt 6.10.x 安装前缀 |
| `QMACVISUAL_OPENCV5_DIR` / `OpenCV_DIR` | `D:/VS26Project/OpenCV50/install` | OpenCV 5.0 安装前缀 |
| `QMACVISUAL_OPENCV5_BIN_DIR` | `<OpenCV>/x64/vc18/bin` | OpenCV 5 运行库目录 |
| `QMACVISUAL_MINDVISION_ROOT` | `third_party/mindvision` | MindVision SDK 根目录 |
| `QMACVISUAL_RUNTIME_DATA_DIR` | `resources/data` | 运行数据目录 |
| `QMACVISUAL_DEPLOY_RUNTIME` | `ON` | 是否自动部署运行环境 |
| `QMACVISUAL_DEPLOY_TEST_IMAGES` | `ON` | 是否复制较大的 `TestImg` 示例数据 |
| `QMACVISUAL_BUILD_SCRIPTEDIT` | `OFF` | 旧 ScriptEdit 插件依赖 Qt Script，Qt 6 下默认不构建 |

## 构建产物与运行

构建完成后产物统一输出到 `Bin/<Config>/`，可直接双击或从 Visual Studio / 任意工作目录运行：

```text
Bin/Release/  （或 Bin/Debug/）
├── QMacVisual.exe
├── Plugins/*.dll
├── ExtLibrary/ExtLibraryCase.dll
├── lib/                         导入库
├── Qt6*.dll / platforms / sqldrivers / ...   windeployqt 部署
├── opencv_*500.dll（Debug 为 *500d.dll）     OpenCV 5.0 运行库
├── MVCAMSDK_X64.dll              MindVision 相机 SDK
└── Camera/ Database/ Image/ Log/ Parameters/ TestImg
```

主程序启动时会把工作目录切换到 exe 所在目录，并以相对路径解析 `Plugins/`、`Parameters/`、`Database/` 等目录。

### 运行环境自动部署

顶层 `qmv_deploy_runtime`（ALL 目标）在所有插件链接完成后执行 `cmake/QMacVisualDeploy.cmake`：

1. 使用本地 Qt 6.10.3 的 `windeployqt` 部署对应配置的 Qt 运行库和插件；
2. 清理目标目录中旧的 OpenCV DLL（包括历史遗留的 `opencv_world460*.dll`），再按 Debug/Release 复制匹配的 `opencv_*500*.dll` / `opencv_*500d.dll`，避免 Debug/Release 混用；
3. 如果 `third_party/mindvision/bin/MVCAMSDK_X64.dll` 存在，则复制到运行目录（可选）；
4. 从 `resources/data/` 复制运行数据目录。

若 OpenCV 5 必需文件缺失，配置/部署阶段会直接报错，不再产出缺少 DLL 的不可运行程序。`MVCAMSDK_X64.dll` 缺失不会影响程序启动，只会在使用 MindVision 相机功能时提示不可用。

### MindVision 相机 SDK 动态加载

主程序和 `A_ImageSource` 插件不再直接链接 `MVCAMSDK_X64.lib`，而是通过 `src/common/mindvision/MindVisionApi` 使用 `QLibrary` 动态加载 `MVCAMSDK_X64.dll`：

- 程序启动时不要求 DLL 存在，PE 导入表中没有 `MVCAMSDK_X64.dll`
- 首次调用相机接口时才尝试加载 DLL
- 查找顺序：环境变量 `QMACVISUAL_MVCAMSDK_PATH` → 程序所在目录 `MVCAMSDK_X64.dll` → 系统 `PATH`
- DLL 不存在时接口返回失败状态（`CAMERA_STATUS_NOT_INITIALIZED`），不会导致进程启动失败
- 可在 `Bin/<Config>/` 放置 `MVCAMSDK_X64.dll`，或通过环境变量指定其完整路径

## 从旧工程迁移的调整

1. 使用 CMake + Presets 替换原 `.sln` / `.vcxproj`，所有目标输出到 `Bin/<Config>`。
2. 源码目录标准化为 `src/app` 与 `src/plugins`，插件内部相对资源引用保持不变。
3. OpenCV 4.6 的内置头文件与 `opencv_world460(d).lib` 已移除，统一通过 `find_package(OpenCV 5.0 CONFIG REQUIRED)` 引用本地 OpenCV 5.0；适配了 OpenCV 5 的 API 变化（`geometry.hpp`、`cv::*` 常量、`BarcodeDetector` / `WeChatQRCode` / `HOGDescriptor` / `cv::SVD` 等）。
4. MindVision SDK 去重并集中到 `third_party/mindvision/`，主程序和 `A_ImageSource` 插件通过 `src/common/mindvision` 动态加载 `MVCAMSDK_X64.dll`，不再对 SDK DLL 产生启动强依赖。
5. Qt 6 不提供 Qt Script，`ScriptEdit` 插件源码保留在 `src/plugins/LogicalTools/ScriptEdit`，默认不参与构建。
6. 运行数据从原 `D:/VS22Project/Vision/QSoftExe/Release` 迁移到 `resources/data/`，不再依赖旧工程目录。

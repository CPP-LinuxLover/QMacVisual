# Dependencies.cmake - 第三方依赖集中查找（Qt 6.10 / OpenCV 5.0 / MindVision）
#
# 可用缓存变量覆盖（默认值自动探测本机已有安装）：
#   QT610_ROOT                 Qt 6.10.x msvc2022_64 安装前缀
#   QMACVISUAL_OPENCV5_DIR     OpenCV 5.0 安装前缀（含 OpenCVConfig.cmake）
#   QMACVISUAL_OPENCV5_BIN_DIR OpenCV 5.0 运行库目录（opencv_*500*.dll）
#   QMACVISUAL_MINDVISION_ROOT MindVision SDK 根目录（third_party/mindvision）
#   QMACVISUAL_RUNTIME_DATA_DIR 随包运行数据目录（Camera/Database/Image/Log/Parameters/TestImg）

# ---------------------------------------------------------------------------
# Qt 6.10.x
# ---------------------------------------------------------------------------
set(QT610_ROOT "F:/Qt/6.10.3/msvc2022_64" CACHE PATH
    "Path to local Qt 6.10.x (msvc2022_64) installation")

if(NOT EXISTS "${QT610_ROOT}/lib/cmake/Qt6/Qt6Config.cmake")
    set(_qmv_qt_candidates "")
    foreach(_qmv_qt_root "F:/Qt" "C:/Qt" "D:/Qt" "G:/Qt")
        if(IS_DIRECTORY "${_qmv_qt_root}")
            file(GLOB _qmv_qt_kits LIST_DIRECTORIES true "${_qmv_qt_root}/6.*/msvc*_64")
            list(APPEND _qmv_qt_candidates ${_qmv_qt_kits})
        endif()
    endforeach()
    if(_qmv_qt_candidates)
        list(SORT _qmv_qt_candidates COMPARE NATURAL)
        list(GET _qmv_qt_candidates -1 _qmv_qt_latest)
        if(EXISTS "${_qmv_qt_latest}/lib/cmake/Qt6/Qt6Config.cmake")
            set(QT610_ROOT "${_qmv_qt_latest}" CACHE PATH
                "Path to local Qt 6.10.x (msvc2022_64) installation" FORCE)
            message(STATUS "Dependencies: 自动探测 Qt6 前缀: ${QT610_ROOT}")
        endif()
    endif()
endif()

if(NOT EXISTS "${QT610_ROOT}/lib/cmake/Qt6/Qt6Config.cmake")
    message(FATAL_ERROR
        "Qt 6.10 not found at QT610_ROOT='${QT610_ROOT}'. "
        "Pass -DQT610_ROOT=<path-to-qt-6.10-msvc2022_64> to cmake.")
endif()

list(PREPEND CMAKE_PREFIX_PATH "${QT610_ROOT}")

find_package(Qt6 6.10 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Network
    Sql
    Xml
    SerialPort
    Core5Compat
)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
qt_standard_project_setup()

# ---------------------------------------------------------------------------
# OpenCV 5.0
# ---------------------------------------------------------------------------
set(QMACVISUAL_OPENCV5_DIR "D:/VS26Project/OpenCV50/install" CACHE PATH
    "Local OpenCV 5.0 install prefix")

if((NOT DEFINED OpenCV_DIR OR "${OpenCV_DIR}" STREQUAL "") AND
   NOT EXISTS "${QMACVISUAL_OPENCV5_DIR}/OpenCVConfig.cmake")
    foreach(_qmv_opencv_candidate
            "${QMACVISUAL_SOURCE_ROOT}/third_party/opencv/install"
            "D:/VS26Project/AXStudio/extensions/third_party/opencv/install")
        if(EXISTS "${_qmv_opencv_candidate}/OpenCVConfig.cmake")
            set(QMACVISUAL_OPENCV5_DIR "${_qmv_opencv_candidate}" CACHE PATH
                "Local OpenCV 5.0 install prefix" FORCE)
            break()
        endif()
    endforeach()
endif()

if(NOT DEFINED OpenCV_DIR OR "${OpenCV_DIR}" STREQUAL "")
    if(EXISTS "${QMACVISUAL_OPENCV5_DIR}/OpenCVConfig.cmake")
        set(OpenCV_DIR "${QMACVISUAL_OPENCV5_DIR}")
    endif()
endif()

if(NOT EXISTS "${OpenCV_DIR}/OpenCVConfig.cmake")
    message(FATAL_ERROR
        "OpenCV 5 not found at '${QMACVISUAL_OPENCV5_DIR}' (OpenCV_DIR='${OpenCV_DIR}'). "
        "Pass -DOpenCV_DIR=<opencv5-install-prefix> to cmake.")
endif()

find_package(OpenCV 5.0 CONFIG REQUIRED)

if(OpenCV_VERSION VERSION_LESS "5.0")
    message(FATAL_ERROR "QMacVisual requires OpenCV 5.0+, found ${OpenCV_VERSION} at ${OpenCV_DIR}")
endif()
message(STATUS "OpenCV ${OpenCV_VERSION} found: ${OpenCV_DIR}")

if(NOT DEFINED QMACVISUAL_OPENCV5_BIN_DIR OR "${QMACVISUAL_OPENCV5_BIN_DIR}" STREQUAL "")
    set(_qmv_opencv_bin "${OpenCV_DIR}/x64/vc18/bin")
    if(NOT IS_DIRECTORY "${_qmv_opencv_bin}")
        file(GLOB _qmv_opencv_bin_candidates LIST_DIRECTORIES true "${OpenCV_DIR}/x64/*/bin")
        if(_qmv_opencv_bin_candidates)
            list(GET _qmv_opencv_bin_candidates 0 _qmv_opencv_bin)
        endif()
    endif()
    set(QMACVISUAL_OPENCV5_BIN_DIR "${_qmv_opencv_bin}" CACHE PATH
        "Local OpenCV 5.0 runtime DLL directory")
endif()

# ---------------------------------------------------------------------------
# MindVision camera SDK (vendored under third_party/mindvision)
# ---------------------------------------------------------------------------
set(QMACVISUAL_MINDVISION_ROOT "${QMACVISUAL_SOURCE_ROOT}/third_party/mindvision" CACHE PATH
    "MindVision camera SDK root directory")
set(QMACVISUAL_MINDVISION_INCLUDE_DIR "${QMACVISUAL_MINDVISION_ROOT}/include")
set(QMACVISUAL_MINDVISION_LIB "${QMACVISUAL_MINDVISION_ROOT}/lib/MVCAMSDK_X64.lib")
set(QMACVISUAL_MVCAM_DLL_RELEASE "${QMACVISUAL_MINDVISION_ROOT}/bin/MVCAMSDK_X64.dll" CACHE FILEPATH
    "MindVision release runtime DLL")
set(QMACVISUAL_MVCAM_DLL_DEBUG "${QMACVISUAL_MINDVISION_ROOT}/bin/MVCAMSDK_X64.dll" CACHE FILEPATH
    "MindVision debug runtime DLL")

if(NOT EXISTS "${QMACVISUAL_MINDVISION_INCLUDE_DIR}/CameraDefine.h" OR
   NOT EXISTS "${QMACVISUAL_MINDVISION_INCLUDE_DIR}/CameraStatus.h")
    message(FATAL_ERROR
        "MindVision headers not found under '${QMACVISUAL_MINDVISION_INCLUDE_DIR}'. "
        "Override -DQMACVISUAL_MINDVISION_ROOT=<path>.")
endif()
# MVCAMSDK_X64.dll is loaded dynamically at runtime when the MindVision camera
# feature is used. It is optional at build/startup time; if present it is
# deployed next to QMacVisual.exe.
if(QMACVISUAL_DEPLOY_RUNTIME AND NOT EXISTS "${QMACVISUAL_MVCAM_DLL_RELEASE}")
    message(STATUS
        "MindVision runtime DLL not found (optional): '${QMACVISUAL_MVCAM_DLL_RELEASE}'")
endif()

# ---------------------------------------------------------------------------
# Runtime assets / data
# ---------------------------------------------------------------------------
if(QMACVISUAL_RUNTIME_DATA_DIR)
    # user-provided cache value, keep it
else()
    set(QMACVISUAL_RUNTIME_DATA_DIR "${QMACVISUAL_SOURCE_ROOT}/resources/data")
endif()
set(QMACVISUAL_RUNTIME_DATA_DIR "${QMACVISUAL_RUNTIME_DATA_DIR}" CACHE PATH
    "Directory containing Camera/Database/Image/Log/Parameters/TestImg")

if(QMACVISUAL_DEPLOY_RUNTIME)
    find_program(QMACVISUAL_WINDEPLOYQT
        NAMES windeployqt windeployqt6
        HINTS "${QT610_ROOT}/bin"
        NO_DEFAULT_PATH
    )
    if(NOT QMACVISUAL_WINDEPLOYQT)
        message(FATAL_ERROR
            "windeployqt not found under '${QT610_ROOT}/bin'. "
            "Set -DQMACVISUAL_WINDEPLOYQT=<path>.")
    endif()
    if(NOT IS_DIRECTORY "${QMACVISUAL_OPENCV5_BIN_DIR}")
        message(FATAL_ERROR
            "OpenCV runtime DLL directory not found: '${QMACVISUAL_OPENCV5_BIN_DIR}'. "
            "Set -DQMACVISUAL_OPENCV5_BIN_DIR=<path-to-opencv-bin>.")
    endif()
    message(STATUS "Runtime assets: OpenCV5 bin='${QMACVISUAL_OPENCV5_BIN_DIR}'")
    message(STATUS "Runtime assets: MindVision DLL (optional)='${QMACVISUAL_MVCAM_DLL_RELEASE}'")
    message(STATUS "Runtime assets: data='${QMACVISUAL_RUNTIME_DATA_DIR}'")
endif()

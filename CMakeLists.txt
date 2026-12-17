cmake_minimum_required(VERSION 3.21)

project(QMacVisual VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Local Qt 6.10.x dependency.
# Default points to the local Qt 6.10.3 msvc2022_64 installation.
# Override with -DQT610_ROOT=<path-to-qt> when Qt is installed elsewhere.
set(QT610_ROOT "F:/Qt/6.10.3/msvc2022_64" CACHE PATH "Path to local Qt 6.10.x (msvc2022_64) installation")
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

set(QMACVISUAL_SOURCE_ROOT "${CMAKE_SOURCE_DIR}")
set(QMACVISUAL_OUTPUT_DIR "${CMAKE_BINARY_DIR}/bin")
set(QMACVISUAL_OPENCV_LIB_DEBUG "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/lib/debug/opencv_world460d.lib")
set(QMACVISUAL_OPENCV_LIB_RELEASE "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/lib/release/opencv_world460.lib")

# ---------------------------------------------------------------------------
# Runtime deployment: use the local Qt 6.10.3 and the existing local runtime
# assets (OpenCV/MindVision DLLs and Parameters/Database/TestImg data).
# Override any of these cache variables if the assets are located elsewhere.
# ---------------------------------------------------------------------------
set(QMACVISUAL_VISION_ROOT "D:/VS22Project/Vision" CACHE PATH "Original local QMacVisual VS workspace (source of existing runtime assets)")
set(QMACVISUAL_RUNTIME_RELEASE_DIR "${QMACVISUAL_VISION_ROOT}/QSoftExe/Release" CACHE PATH "Existing Release runtime directory (DLLs + data)")
set(QMACVISUAL_RUNTIME_DEBUG_DIR "${QMACVISUAL_VISION_ROOT}/QSoftExe/Debug" CACHE PATH "Existing Debug runtime directory (debug DLLs)")
set(QMACVISUAL_OPENCV_DLL_RELEASE "${QMACVISUAL_RUNTIME_RELEASE_DIR}/opencv_world460.dll" CACHE FILEPATH "OpenCV release runtime DLL")
set(QMACVISUAL_OPENCV_DLL_DEBUG "${QMACVISUAL_RUNTIME_DEBUG_DIR}/opencv_world460d.dll" CACHE FILEPATH "OpenCV debug runtime DLL")
set(QMACVISUAL_MVCAM_DLL_RELEASE "${QMACVISUAL_RUNTIME_RELEASE_DIR}/MVCAMSDK_X64.dll" CACHE FILEPATH "MindVision release runtime DLL")
set(QMACVISUAL_MVCAM_DLL_DEBUG "${QMACVISUAL_RUNTIME_DEBUG_DIR}/MVCAMSDK_X64.dll" CACHE FILEPATH "MindVision debug runtime DLL")
set(QMACVISUAL_RUNTIME_DATA_DIR "${QMACVISUAL_RUNTIME_RELEASE_DIR}" CACHE PATH "Directory containing Camera/Database/Image/Log/Parameters/TestImg")

option(QMACVISUAL_DEPLOY_RUNTIME "Automatically deploy Qt/OpenCV/MindVision runtime and data after building QMacVisual" ON)
option(QMACVISUAL_DEPLOY_TEST_IMAGES "Also deploy the large TestImg sample data folder" ON)

if(QMACVISUAL_DEPLOY_RUNTIME)
    find_program(QMACVISUAL_WINDEPLOYQT
        NAMES windeployqt windeployqt6
        HINTS "${QT610_ROOT}/bin"
        NO_DEFAULT_PATH
    )
    if(NOT QMACVISUAL_WINDEPLOYQT)
        message(FATAL_ERROR "windeployqt not found under '${QT610_ROOT}/bin'. Set -DQMACVISUAL_WINDEPLOYQT=<path>.")
    endif()
    foreach(_runtime_file IN ITEMS
            "${QMACVISUAL_OPENCV_DLL_RELEASE}"
            "${QMACVISUAL_OPENCV_DLL_DEBUG}"
            "${QMACVISUAL_MVCAM_DLL_RELEASE}")
        if(NOT EXISTS "${_runtime_file}")
            message(WARNING "Runtime asset not found: ${_runtime_file}")
        endif()
    endforeach()
    if(NOT EXISTS "${QMACVISUAL_MVCAM_DLL_DEBUG}")
        set(QMACVISUAL_MVCAM_DLL_DEBUG "${QMACVISUAL_MVCAM_DLL_RELEASE}")
    endif()
    message(STATUS "QMacVisual runtime assets: Release dir='${QMACVISUAL_RUNTIME_RELEASE_DIR}', Debug dir='${QMACVISUAL_RUNTIME_DEBUG_DIR}'")
endif()

include("${CMAKE_SOURCE_DIR}/cmake/QMacVisualPlugin.cmake")

# ScriptEdit uses the Qt Script module (QScriptEngine), which was removed in Qt 6.
# The legacy sources are kept in the tree, but the plugin is not part of the Qt 6.10 build.
option(QMACVISUAL_BUILD_SCRIPTEDIT "Build the legacy ScriptEdit plugin (requires Qt Script / Qt 5; OFF for Qt 6.10)" OFF)

# ---------------------------------------------------------------------------
# Main application
# ---------------------------------------------------------------------------
add_subdirectory(QMainPro/QMacVisual)

# ---------------------------------------------------------------------------
# Plugins
# ---------------------------------------------------------------------------
add_subdirectory(QPlugins/CalibrationTools/DistortionCalibration)
add_subdirectory(QPlugins/CalibrationTools/ERTCalibration)
add_subdirectory(QPlugins/CalibrationTools/MeasureCalibration)

add_subdirectory(QPlugins/CommunicateTools/GeneralIo)
add_subdirectory(QPlugins/CommunicateTools/PlcCommunicate)
add_subdirectory(QPlugins/CommunicateTools/SerialPort)
add_subdirectory(QPlugins/CommunicateTools/SocketTcpClient)
add_subdirectory(QPlugins/CommunicateTools/SocketTcpServer)

add_subdirectory(QPlugins/DetectIdentify/BarcodeIdentify)
add_subdirectory(QPlugins/DetectIdentify/BlobDetector)
add_subdirectory(QPlugins/DetectIdentify/Brightness)
add_subdirectory(QPlugins/DetectIdentify/Classifier)
add_subdirectory(QPlugins/DetectIdentify/ColorIdentify)
add_subdirectory(QPlugins/DetectIdentify/ImageClarity)
add_subdirectory(QPlugins/DetectIdentify/QRcodeIdentify)
add_subdirectory(QPlugins/DetectIdentify/SelectShape)

add_subdirectory(QPlugins/ExtLibraryCases/ExtLibraryCase)

add_subdirectory(QPlugins/GeometryMeasure/EdgeWidthMeasure)
add_subdirectory(QPlugins/GeometryMeasure/LineCircle)
add_subdirectory(QPlugins/GeometryMeasure/LineLineI)
add_subdirectory(QPlugins/GeometryMeasure/PointLine)
add_subdirectory(QPlugins/GeometryMeasure/PointPoint)
add_subdirectory(QPlugins/GeometryMeasure/RoundedCorners)

add_subdirectory(QPlugins/GeometryTools/FindCircle)
add_subdirectory(QPlugins/GeometryTools/FindLine)
add_subdirectory(QPlugins/GeometryTools/FitCircle)
add_subdirectory(QPlugins/GeometryTools/FitEllipse)
add_subdirectory(QPlugins/GeometryTools/FitLine)
add_subdirectory(QPlugins/GeometryTools/GetContourPoints)

add_subdirectory(QPlugins/ImageProcess/CreateRoi)
add_subdirectory(QPlugins/ImageProcess/CropImage)
add_subdirectory(QPlugins/ImageProcess/ExportImage)
add_subdirectory(QPlugins/ImageProcess/ImageFlip)
add_subdirectory(QPlugins/ImageProcess/ImageMorphology)
add_subdirectory(QPlugins/ImageProcess/ImageRepair)
add_subdirectory(QPlugins/ImageProcess/ImageRotate)
add_subdirectory(QPlugins/ImageProcess/ImageSource)
add_subdirectory(QPlugins/ImageProcess/ImageSplice)
add_subdirectory(QPlugins/ImageProcess/ImageView)
add_subdirectory(QPlugins/ImageProcess/PerspectiveTransform)
add_subdirectory(QPlugins/ImageProcess/Skeleton)

add_subdirectory(QPlugins/LogicalTools/ExtensionLibrary)
add_subdirectory(QPlugins/LogicalTools/LogicGoto)
add_subdirectory(QPlugins/LogicalTools/LogicJudge)
add_subdirectory(QPlugins/LogicalTools/LogicJudgeEnd)
if(QMACVISUAL_BUILD_SCRIPTEDIT)
    add_subdirectory(QPlugins/LogicalTools/ScriptEdit)
endif()

add_subdirectory(QPlugins/ParaTools/CamShiftTrack)
add_subdirectory(QPlugins/ParaTools/LinearCalculation)
add_subdirectory(QPlugins/ParaTools/ShapeMatch)
add_subdirectory(QPlugins/ParaTools/TemplateMatch)

add_subdirectory(QPlugins/SystemTools/DelayTool)
add_subdirectory(QPlugins/SystemTools/ExportCsv)

add_subdirectory(QPlugins/ThreeDInspection/Flatness)

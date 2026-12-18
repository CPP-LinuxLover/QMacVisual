cmake_minimum_required(VERSION 3.21)

project(QMacVisual VERSION 1.0.0 LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(ProjectOptions)
include(Dependencies)
include(QMacVisualPlugin)

# ---------------------------------------------------------------------------
# Shared libraries
# ---------------------------------------------------------------------------
add_subdirectory(src/common/mindvision)

# ---------------------------------------------------------------------------
# Main application (src/app -> Bin/<Config>/QMacVisual.exe)
# ---------------------------------------------------------------------------
add_subdirectory(src/app)

# ---------------------------------------------------------------------------
# Runtime plugins (src/plugins/<分类>/<插件> -> Bin/<Config>/Plugins/*.dll)
# ---------------------------------------------------------------------------
if(QMACVISUAL_BUILD_PLUGINS)
    add_subdirectory(src/plugins)
endif()

# ---------------------------------------------------------------------------
# Runtime deployment (Qt / OpenCV 5 / MindVision / data -> Bin/<Config>)
# Declared after all runtime targets so it always runs last.
# ---------------------------------------------------------------------------
if(QMACVISUAL_DEPLOY_RUNTIME AND WIN32)
    add_custom_target(qmv_deploy_runtime ALL
        COMMAND "${CMAKE_COMMAND}"
            "-DTARGET_FILE=$<TARGET_FILE:QMacVisual>"
            "-DTARGET_DIR=$<TARGET_FILE_DIR:QMacVisual>"
            "-DCONFIG=$<CONFIG>"
            "-DWINDEPLOYQT=${QMACVISUAL_WINDEPLOYQT}"
            "-DOPENCV_BIN_DIR=${QMACVISUAL_OPENCV5_BIN_DIR}"
            "-DMVCAM_DLL_RELEASE=${QMACVISUAL_MVCAM_DLL_RELEASE}"
            "-DMVCAM_DLL_DEBUG=${QMACVISUAL_MVCAM_DLL_DEBUG}"
            "-DRUNTIME_DATA_DIR=${QMACVISUAL_RUNTIME_DATA_DIR}"
            "-DDEPLOY_TEST_IMAGES=${QMACVISUAL_DEPLOY_TEST_IMAGES}"
            -P "${QMACVISUAL_SOURCE_ROOT}/cmake/QMacVisualDeploy.cmake"
        COMMENT "Deploying QMacVisual runtime (Qt/OpenCV5/MindVision/data)"
        VERBATIM
    )
    add_dependencies(qmv_deploy_runtime QMacVisual)
    get_property(_qmv_runtime_targets GLOBAL PROPERTY QMACVISUAL_RUNTIME_TARGETS)
    if(_qmv_runtime_targets)
        add_dependencies(qmv_deploy_runtime ${_qmv_runtime_targets})
    endif()
elseif(QMACVISUAL_DEPLOY_RUNTIME AND UNIX AND NOT APPLE)
    add_custom_target(qmv_deploy_runtime ALL
        COMMAND "${CMAKE_COMMAND}"
            "-DTARGET_DIR=$<TARGET_FILE_DIR:QMacVisual>"
            "-DCONFIG=$<CONFIG>"
            "-DRUNTIME_DATA_DIR=${QMACVISUAL_RUNTIME_DATA_DIR}"
            "-DDEPLOY_TEST_IMAGES=${QMACVISUAL_DEPLOY_TEST_IMAGES}"
            -P "${QMACVISUAL_SOURCE_ROOT}/cmake/QMacVisualDeployLinux.cmake"
        COMMENT "Deploying QMacVisual runtime data (Linux)"
        VERBATIM
    )
    add_dependencies(qmv_deploy_runtime QMacVisual)
    get_property(_qmv_runtime_targets GLOBAL PROPERTY QMACVISUAL_RUNTIME_TARGETS)
    if(_qmv_runtime_targets)
        add_dependencies(qmv_deploy_runtime ${_qmv_runtime_targets})
    endif()
endif()

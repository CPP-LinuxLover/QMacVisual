# Runtime deployment for QMacVisual.
# Invoked as: cmake -D... -P QMacVisualDeploy.cmake
#
# Copies everything needed to run Bin/<Config>/QMacVisual.exe:
#   - Qt runtime DLLs and plugins (via windeployqt)
#   - OpenCV 5.0 runtime DLLs (opencv_*500.dll / opencv_*500d.dll)
#   - MindVision camera SDK (MVCAMSDK_X64.dll, optional; loaded dynamically)
#   - Runtime data folders (Camera, Database, Image, Log, Parameters, TestImg)

if(NOT DEFINED TARGET_FILE OR NOT EXISTS "${TARGET_FILE}")
    message(FATAL_ERROR "QMacVisualDeploy: TARGET_FILE not found: '${TARGET_FILE}'")
endif()

get_filename_component(_out_dir "${TARGET_DIR}" ABSOLUTE)
file(MAKE_DIRECTORY "${_out_dir}")

# 1. Qt runtime + plugins
if(WINDEPLOYQT AND EXISTS "${WINDEPLOYQT}")
    if(CONFIG STREQUAL "Debug")
        set(_qt_mode "--debug")
    else()
        set(_qt_mode "--release")
    endif()
    message(STATUS "QMacVisualDeploy: running windeployqt (${_qt_mode})")
    execute_process(
        COMMAND "${WINDEPLOYQT}" ${_qt_mode}
            --no-translations
            --no-compiler-runtime
            --dir "${_out_dir}"
            "${TARGET_FILE}"
        RESULT_VARIABLE _qt_rc
        OUTPUT_VARIABLE _qt_out
        ERROR_VARIABLE _qt_err
    )
    if(NOT _qt_rc EQUAL 0)
        message(WARNING "QMacVisualDeploy: windeployqt failed (${_qt_rc})\n${_qt_out}\n${_qt_err}")
    endif()
else()
    message(WARNING "QMacVisualDeploy: windeployqt not found at '${WINDEPLOYQT}'; Qt runtime was not deployed")
endif()

# 2. OpenCV + MindVision runtime DLLs
function(qmv_copy_dll _label _src)
    if(DEFINED _src AND NOT "${_src}" STREQUAL "" AND EXISTS "${_src}")
        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${_src}" "${_out_dir}"
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(FATAL_ERROR "QMacVisualDeploy: failed to copy ${_label}: ${_src}")
        endif()
        message(STATUS "QMacVisualDeploy: copied ${_label}")
    else()
        message(FATAL_ERROR "QMacVisualDeploy: ${_label} not found at '${_src}'")
    endif()
endfunction()

set(_opencv_is_debug FALSE)
if(CONFIG STREQUAL "Debug")
    set(_opencv_is_debug TRUE)
endif()

# Remove stale OpenCV DLLs (also cleans legacy opencv_world460*.dll) before
# copying the configuration-matched set so Debug/Release DLLs never mix.
file(GLOB _stale_opencv
    "${_out_dir}/opencv_*.dll"
    "${_out_dir}/opencv_world*.dll")
if(_stale_opencv)
    file(REMOVE ${_stale_opencv})
endif()

if(NOT OPENCV_BIN_DIR OR NOT IS_DIRECTORY "${OPENCV_BIN_DIR}")
    message(FATAL_ERROR "QMacVisualDeploy: OpenCV bin dir not found: '${OPENCV_BIN_DIR}'")
endif()

file(GLOB _opencv_all_dlls "${OPENCV_BIN_DIR}/opencv_*.dll")
set(_opencv_copied 0)
foreach(_dll IN LISTS _opencv_all_dlls)
    get_filename_component(_name "${_dll}" NAME)
    # Debug OpenCV DLLs end with "d.dll" (e.g. opencv_core500d.dll); release ones do not.
    if(_name MATCHES "d\\.dll$")
        set(_is_debug_dll TRUE)
    else()
        set(_is_debug_dll FALSE)
    endif()
    if((_opencv_is_debug AND _is_debug_dll) OR (NOT _opencv_is_debug AND NOT _is_debug_dll))
        qmv_copy_dll("${_name}" "${_dll}")
        math(EXPR _opencv_copied "${_opencv_copied} + 1")
    endif()
endforeach()
if(_opencv_copied EQUAL 0)
    message(FATAL_ERROR
        "QMacVisualDeploy: no OpenCV 5 DLLs matched '${OPENCV_BIN_DIR}/opencv_*.dll' "
        "for CONFIG='${CONFIG}'")
endif()

# MVCAMSDK_X64.dll is optional: it is dynamically loaded only when the
# MindVision camera feature is used. Copy it when available.
function(qmv_copy_optional_dll _label _src)
    if(DEFINED _src AND NOT "${_src}" STREQUAL "" AND EXISTS "${_src}")
        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${_src}" "${_out_dir}"
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(WARNING "QMacVisualDeploy: failed to copy ${_label}: ${_src}")
        else()
            message(STATUS "QMacVisualDeploy: copied ${_label}")
        endif()
    else()
        message(STATUS "QMacVisualDeploy: optional ${_label} not found at '${_src}' (skipped)")
    endif()
endfunction()

if(_opencv_is_debug AND EXISTS "${MVCAM_DLL_DEBUG}")
    qmv_copy_optional_dll("MVCAMSDK_X64.dll" "${MVCAM_DLL_DEBUG}")
else()
    qmv_copy_optional_dll("MVCAMSDK_X64.dll" "${MVCAM_DLL_RELEASE}")
endif()

# 3. Runtime data folders used through QDir::currentPath() by the application
set(_data_dirs Camera Database Image Log Parameters)
if(DEPLOY_TEST_IMAGES)
    list(APPEND _data_dirs TestImg)
endif()

foreach(_dir IN LISTS _data_dirs)
    file(MAKE_DIRECTORY "${_out_dir}/${_dir}")
    if(EXISTS "${RUNTIME_DATA_DIR}/${_dir}")
        if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.26")
            set(_copy_cmd -E copy_directory_if_different)
        else()
            set(_copy_cmd -E copy_directory)
        endif()
        execute_process(
            COMMAND "${CMAKE_COMMAND}" ${_copy_cmd}
                "${RUNTIME_DATA_DIR}/${_dir}" "${_out_dir}/${_dir}"
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(WARNING "QMacVisualDeploy: failed to copy data folder '${_dir}' from '${RUNTIME_DATA_DIR}'")
        endif()
    else()
        message(WARNING "QMacVisualDeploy: data folder '${_dir}' not found at '${RUNTIME_DATA_DIR}/${_dir}' (created empty)")
    endif()
endforeach()
message(STATUS "QMacVisualDeploy: runtime ready in '${_out_dir}'")

# Post-build runtime deployment for QMacVisual.
# Invoked as: cmake -D... -P QMacVisualDeploy.cmake
#
# Copies everything needed to run build/bin/QMacVisual.exe using the local
# Qt 6.10.3 installation and the existing local runtime assets:
#   - Qt runtime DLLs and plugins (via windeployqt)
#   - OpenCV runtime DLL (opencv_world460.dll / opencv_world460d.dll)
#   - MindVision camera SDK (MVCAMSDK_X64.dll)
#   - Runtime data folders (Database, Parameters, Camera, Image, Log, TestImg)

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
            message(WARNING "QMacVisualDeploy: failed to copy ${_label}: ${_src}")
        else()
            message(STATUS "QMacVisualDeploy: copied ${_label}")
        endif()
    else()
        message(WARNING "QMacVisualDeploy: ${_label} not found at '${_src}' (skipped)")
    endif()
endfunction()

if(CONFIG STREQUAL "Debug")
    qmv_copy_dll("opencv_world460d.dll" "${OPENCV_DLL_DEBUG}")
    qmv_copy_dll("MVCAMSDK_X64.dll" "${MVCAM_DLL_DEBUG}")
else()
    qmv_copy_dll("opencv_world460.dll" "${OPENCV_DLL_RELEASE}")
    qmv_copy_dll("MVCAMSDK_X64.dll" "${MVCAM_DLL_RELEASE}")
endif()

# 3. Runtime data folders used through QDir::currentPath() by the application
set(_data_dirs Camera Database Image Log Parameters)
if(DEPLOY_TEST_IMAGES)
    list(APPEND _data_dirs TestImg)
endif()

foreach(_dir IN LISTS _data_dirs)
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
        file(MAKE_DIRECTORY "${_out_dir}/${_dir}")
    endif()
endforeach()
message(STATUS "QMacVisualDeploy: runtime ready in '${_out_dir}'")

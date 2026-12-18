# Linux runtime data deployment for QMacVisual.
# Invoked as: cmake -DTARGET_DIR=... -DRUNTIME_DATA_DIR=... -P QMacVisualDeployLinux.cmake
if(NOT DEFINED TARGET_DIR OR "${TARGET_DIR}" STREQUAL "")
    message(FATAL_ERROR "QMacVisualDeployLinux: TARGET_DIR not set")
endif()
get_filename_component(_out_dir "${TARGET_DIR}" ABSOLUTE)
file(MAKE_DIRECTORY "${_out_dir}")

function(qmv_copy_dir_if_exists _src_name _dst_name)
    set(_src "${RUNTIME_DATA_DIR}/${_src_name}")
    set(_dst "${_out_dir}/${_dst_name}")
    file(MAKE_DIRECTORY "${_dst}")
    if(EXISTS "${_src}" AND IS_DIRECTORY "${_src}")
        if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.26")
            set(_copy_cmd -E copy_directory_if_different)
        else()
            set(_copy_cmd -E copy_directory)
        endif()
        execute_process(
            COMMAND "${CMAKE_COMMAND}" ${_copy_cmd} "${_src}" "${_dst}"
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(WARNING "QMacVisualDeployLinux: failed to copy '${_src}' -> '${_dst}'")
        endif()
    else()
        message(STATUS "QMacVisualDeployLinux: optional data folder '${_src}' not found (created empty)")
    endif()
endfunction()

# Runtime data folders are resolved through QDir::currentPath() (the binary dir).
qmv_copy_dir_if_exists("Database" "Database")
qmv_copy_dir_if_exists("Parameters" "Parameters")
qmv_copy_dir_if_exists("log" "Log")
file(MAKE_DIRECTORY "${_out_dir}/Log/AppLog" "${_out_dir}/Image" "${_out_dir}/Camera")
if(DEPLOY_TEST_IMAGES)
    qmv_copy_dir_if_exists("TestImg" "TestImg")
endif()
message(STATUS "QMacVisualDeployLinux: runtime data ready in '${_out_dir}'")

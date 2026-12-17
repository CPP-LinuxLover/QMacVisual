# Helper for declaring a QMacVisual plugin (a runtime-loaded DLL).
function(qmv_add_plugin TARGET)
    cmake_parse_arguments(ARG "" "OUTPUT_SUBDIR"
        "DEFINES;QT_MODULES;INCLUDES;SOURCES;HEADERS;UIS;QRC" ${ARGN})

    if(NOT ARG_OUTPUT_SUBDIR)
        set(ARG_OUTPUT_SUBDIR "Plugins")
    endif()

    qt_add_library(${TARGET} SHARED
        ${ARG_SOURCES}
        ${ARG_HEADERS}
        ${ARG_UIS}
        ${ARG_QRC}
    )

    if(ARG_DEFINES)
        target_compile_definitions(${TARGET} PRIVATE ${ARG_DEFINES})
    endif()

    target_include_directories(${TARGET} PRIVATE
        "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/include"
        ${ARG_INCLUDES}
    )

    target_link_libraries(${TARGET} PRIVATE
        ${ARG_QT_MODULES}
        "$<IF:$<CONFIG:Debug>,${QMACVISUAL_OPENCV_LIB_DEBUG},${QMACVISUAL_OPENCV_LIB_RELEASE}>"
    )

    set(_out_dir "${QMACVISUAL_OUTPUT_DIR}/${ARG_OUTPUT_SUBDIR}")
    foreach(_cfg Debug Release RelWithDebInfo MinSizeRel)
        string(TOUPPER "${_cfg}" _CFG)
        set_target_properties(${TARGET} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY_${_CFG} "${_out_dir}"
            LIBRARY_OUTPUT_DIRECTORY_${_CFG} "${_out_dir}"
            ARCHIVE_OUTPUT_DIRECTORY_${_CFG} "${QMACVISUAL_OUTPUT_DIR}/lib"
        )
    endforeach()
    set_target_properties(${TARGET} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${_out_dir}"
        LIBRARY_OUTPUT_DIRECTORY "${_out_dir}"
        ARCHIVE_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_DIR}/lib"
    )
endfunction()

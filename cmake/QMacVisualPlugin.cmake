# Helper for declaring a QMacVisual plugin (a runtime-loaded DLL).
#
# Output layout mirrors the main application:
#   Bin/<Config>/Plugins/<target>.dll       (OUTPUT_SUBDIR defaults to Plugins)
#   Bin/<Config>/ExtLibrary/<target>.dll    (when OUTPUT_SUBDIR=ExtLibrary)
#   Bin/<Config>/lib/<target>.lib           (import library)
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
        ${OpenCV_INCLUDE_DIRS}
        "${QMACVISUAL_MINDVISION_INCLUDE_DIR}"
        ${ARG_INCLUDES}
    )

    target_link_libraries(${TARGET} PRIVATE
        ${ARG_QT_MODULES}
        ${OpenCV_LIBS}
    )

    set_target_properties(${TARGET} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>/${ARG_OUTPUT_SUBDIR}"
        LIBRARY_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>/${ARG_OUTPUT_SUBDIR}"
        ARCHIVE_OUTPUT_DIRECTORY "${QMACVISUAL_OUTPUT_ROOT}/$<CONFIG>/lib"
    )
    if(UNIX AND NOT APPLE)
        # Match the loader in frmProItemTab.cpp: ./Plugins/<Target>.so
        set_target_properties(${TARGET} PROPERTIES PREFIX "")
    endif()

    set_property(GLOBAL APPEND PROPERTY QMACVISUAL_RUNTIME_TARGETS ${TARGET})
endfunction()

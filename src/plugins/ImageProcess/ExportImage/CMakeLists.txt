# CMake definition for plugin Z_ExportImage
qmv_add_plugin(Z_ExportImage
    OUTPUT_SUBDIR Plugins
    DEFINES
        Z_EXPORTIMAGE_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmExportImage.cpp
        mytitlebar.cpp
        Toolnterface.cpp
        ExportImage.cpp
    HEADERS
        gvariable.h
        maininterface.h
        exportimage_global.h
        Toolnterface.h
        QToolBase.h
        frmExportImage.h
        mytitlebar.h
        ExportImage.h
    UIS
        frmExportImage.ui
    QRC
        sub_res.qrc
)

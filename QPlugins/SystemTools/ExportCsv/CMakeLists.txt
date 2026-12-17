# CMake definition for plugin ExportCsv
qmv_add_plugin(ExportCsv
    OUTPUT_SUBDIR Plugins
    DEFINES
        EXPORTCSV_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmExportCsv.cpp
        mytitlebar.cpp
        Toolnterface.cpp
        ExportCsv.cpp
    HEADERS
        gvariable.h
        maininterface.h
        exportcsv_global.h
        Toolnterface.h
        QToolBase.h
        frmExportCsv.h
        mytitlebar.h
        ExportCsv.h
    UIS
        frmExportCsv.ui
    QRC
        sub_res.qrc
)

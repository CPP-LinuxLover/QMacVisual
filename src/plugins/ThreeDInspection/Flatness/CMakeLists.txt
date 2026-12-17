# CMake definition for plugin Flatness
qmv_add_plugin(Flatness
    OUTPUT_SUBDIR Plugins
    DEFINES
        FLATNESS_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmFlatness.cpp
        mytitlebar.cpp
        Toolnterface.cpp
        Flatness.cpp
    HEADERS
        gvariable.h
        maininterface.h
        flatness_global.h
        Toolnterface.h
        QToolBase.h
        frmFlatness.h
        mytitlebar.h
        Flatness.h
    UIS
        frmFlatness.ui
    QRC
        sub_res.qrc
)

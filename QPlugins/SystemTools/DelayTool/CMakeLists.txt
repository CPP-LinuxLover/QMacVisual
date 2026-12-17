# CMake definition for plugin DelayTool
qmv_add_plugin(DelayTool
    OUTPUT_SUBDIR Plugins
    DEFINES
        DELAYTOOL_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmDelayTool.cpp
        mytitlebar.cpp
        Toolnterface.cpp
        DelayTool.cpp
    HEADERS
        gvariable.h
        maininterface.h
        delaytool_global.h
        QToolBase.h
        Toolnterface.h
        frmDelayTool.h
        mytitlebar.h
        DelayTool.h
    UIS
        frmDelayTool.ui
    QRC
        sub_res.qrc
)

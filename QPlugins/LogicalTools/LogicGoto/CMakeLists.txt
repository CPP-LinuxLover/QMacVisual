# CMake definition for plugin LogicGoto
qmv_add_plugin(LogicGoto
    OUTPUT_SUBDIR Plugins
    DEFINES
        LOGICGOTO_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        mytitlebar.cpp
        Toolnterface.cpp
        frmLogicGoto.cpp
        LogicGoto.cpp
    HEADERS
        maininterface.h
        gvariable.h
        logicgoto_global.h
        Toolnterface.h
        QToolBase.h
        mytitlebar.h
        frmLogicGoto.h
        LogicGoto.h
    UIS
        frmLogicGoto.ui
    QRC
        sub_res.qrc
)

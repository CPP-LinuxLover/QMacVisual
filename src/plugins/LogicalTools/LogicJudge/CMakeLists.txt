# CMake definition for plugin LogicJudge
qmv_add_plugin(LogicJudge
    OUTPUT_SUBDIR Plugins
    DEFINES
        LOGICJUDGE_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmLogicJudge.cpp
        mytitlebar.cpp
        Toolnterface.cpp
        LogicJudge.cpp
    HEADERS
        gvariable.h
        maininterface.h
        logicjudge_global.h
        QToolBase.h
        Toolnterface.h
        frmLogicJudge.h
        mytitlebar.h
        LogicJudge.h
    UIS
        frmLogicJudge.ui
    QRC
        sub_res.qrc
)

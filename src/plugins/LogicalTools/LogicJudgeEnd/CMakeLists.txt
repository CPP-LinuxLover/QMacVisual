# CMake definition for plugin LogicJudgeEnd
qmv_add_plugin(LogicJudgeEnd
    OUTPUT_SUBDIR Plugins
    DEFINES
        LOGICJUDGEEND_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        mytitlebar.cpp
        Toolnterface.cpp
        frmLogicJudgeEnd.cpp
        LogicJudgeEnd.cpp
    HEADERS
        maininterface.h
        gvariable.h
        logicjudgeend_global.h
        Toolnterface.h
        QToolBase.h
        mytitlebar.h
        frmLogicJudgeEnd.h
        LogicJudgeEnd.h
    UIS
        frmLogicJudgeEnd.ui
    QRC
        sub_res.qrc
)

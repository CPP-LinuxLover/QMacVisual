# CMake definition for plugin LinearCalculation
qmv_add_plugin(LinearCalculation
    OUTPUT_SUBDIR Plugins
    DEFINES
        LINEARCALCULATION_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        mytitlebar.cpp
        Toolnterface.cpp
        frmLinearCalculation.cpp
        LinearCalculation.cpp
    HEADERS
        maininterface.h
        gvariable.h
        linearcalculation_global.h
        Toolnterface.h
        QToolBase.h
        mytitlebar.h
        frmLinearCalculation.h
        LinearCalculation.h
    UIS
        frmLinearCalculation.ui
    QRC
        sub_res.qrc
)

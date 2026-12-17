# CMake definition for plugin ExtensionLibrary
qmv_add_plugin(ExtensionLibrary
    OUTPUT_SUBDIR Plugins
    DEFINES
        EXTENSIONLIBRARY_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmExtensionLibrary.cpp
        mytitlebar.cpp
        Toolnterface.cpp
        ExtensionLibrary.cpp
    HEADERS
        gvariable.h
        maininterface.h
        extensionlibrary_global.h
        Toolnterface.h
        QToolBase.h
        frmExtensionLibrary.h
        mytitlebar.h
        ExtensionLibrary.h
    UIS
        frmExtensionLibrary.ui
    QRC
        sub_res.qrc
)

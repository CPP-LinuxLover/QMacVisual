# CMake definition for plugin A_ImageSource
qmv_add_plugin(A_ImageSource
    OUTPUT_SUBDIR Plugins
    DEFINES
        A_IMAGESOURCE_LIB
    QT_MODULES
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
    SOURCES
        frmImageSource.cpp
        ImageItem.cpp
        mytitlebar.cpp
        QGraphicsScenes.cpp
        QGraphicsViews.cpp
        Toolnterface.cpp
        BaseItem.cpp
        ControlItem.cpp
        ImageSource.cpp
    HEADERS
        gvariable.h
        imagesource_global.h
        maininterface.h
        QToolBase.h
        Toolnterface.h
        mytitlebar.h
        frmImageSource.h
        ImageItem.h
        QGraphicsViews.h
        QGraphicsScenes.h
        BaseItem.h
        ControlItem.h
        ImageSource.h
    UIS
        frmImageSource.ui
    QRC
        sub_res.qrc
)

# MindVision camera SDK (local copy shipped with this plugin)
target_link_libraries(A_ImageSource PRIVATE
    "${QMACVISUAL_SOURCE_ROOT}/QPlugins/ImageProcess/ImageSource/CommTools/Camera/MindVision/MVCAMSDK_X64.lib"
)

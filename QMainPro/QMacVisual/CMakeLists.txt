# QMacVisual main application (Qt 6.10.x / CMake)
qt_add_executable(QMacVisual WIN32
        autoThread.cpp
        basemainwindow.cpp
        clogmodel.cpp
        cmysplashscreen.cpp
        dockwidget.cpp
        FlowListWidget.cpp
        frmAbout.cpp
        frmCameraSetUp.cpp
        frmGlobalVariable.cpp
        frmImageLayout.cpp
        frmImageView.cpp
        frmInstrumentation.cpp
        frmLink.cpp
        frmLogin.cpp
        frmLog.cpp
        frmPermis.cpp
        frmProcessSetUp.cpp
        frmProItemTab.cpp
        frmQuit.cpp
        frmSystemSetUp.cpp
        frmToolsTree.cpp
        GlobalVariable.cpp
        gvariable.cpp
        ipaddress.cpp
        manualThread.cpp
        mytitlebar.cpp
        QGraphicsViews.cpp
        QRoundProgressBar.cpp
        QToolBase.cpp
        qttreewidget.cpp
        QtWidgetsSaveLoad.cpp
        QWorld/FolderOperation.cpp
        QWorld/SoftKey.cpp
        QWorld/SQLite.cpp
        QWorld/XML.cpp
        savelog.cpp
        showcpumemory.cpp
        Toolnterface.cpp
        datavar.cpp
        frmRegister.cpp
        frmVisualLogo.cpp
        headwidget.cpp
        mainwidget.cpp
        mainwindow.cpp
        main.cpp
        QMacVisual.rc
        datavar.h
        gvariable.h
        maininterface.h
        QtWidgetsSaveLoad.h
        QWorld/QWorld.h
        resource.h
        savelog.h
        Toolnterface.h
        showcpumemory.h
        frmLog.h
        clogmodel.h
        basemainwindow.h
        cmysplashscreen.h
        autoThread.h
        frmLogin.h
        dockwidget.h
        headwidget.h
        frmAbout.h
        frmImageView.h
        FlowListWidget.h
        GlobalVariable.h
        frmToolsTree.h
        frmProItemTab.h
        frmPermis.h
        mainwidget.h
        mainwindow.h
        mytitlebar.h
        frmProcessSetUp.h
        frmSystemSetUp.h
        frmImageLayout.h
        frmGlobalVariable.h
        frmCameraSetUp.h
        frmInstrumentation.h
        frmQuit.h
        frmLink.h
        ipaddress.h
        manualThread.h
        QGraphicsViews.h
        QToolBase.h
        qttreewidget.h
        QRoundProgressBar.h
        frmVisualLogo.h
        frmRegister.h
        frmAbout.ui
        frmCameraSetUp.ui
        frmGlobalVariable.ui
        frmImageLayout.ui
        frmImageView.ui
        frmInstrumentation.ui
        frmLink.ui
        frmLogin.ui
        frmPermis.ui
        frmProcessSetUp.ui
        frmProItemTab.ui
        frmQuit.ui
        frmRegister.ui
        frmSystemSetUp.ui
        frmToolsTree.ui
        frmLog.ui
        res.qrc
)

target_compile_definitions(QMacVisual PRIVATE BUILD_STATIC)

target_include_directories(QMacVisual PRIVATE
    "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual"
    "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/QWorld"
    "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/include"
    "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/CommTools/Camera/MindVision/Include"
)

target_link_libraries(QMacVisual PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Sql
    Qt6::Xml
    Qt6::SerialPort
    Qt6::Core5Compat
    "$<IF:$<CONFIG:Debug>,${QMACVISUAL_OPENCV_LIB_DEBUG},${QMACVISUAL_OPENCV_LIB_RELEASE}>"
    "${QMACVISUAL_SOURCE_ROOT}/QMainPro/QMacVisual/CommTools/Camera/MindVision/MVCAMSDK_X64.lib"
)

set(_out_dir "${QMACVISUAL_OUTPUT_DIR}")
foreach(_cfg Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER "${_cfg}" _CFG)
    set_target_properties(QMacVisual PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${_CFG} "${_out_dir}"
    )
endforeach()
set_target_properties(QMacVisual PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${_out_dir}"
    VS_DEBUGGER_WORKING_DIRECTORY "${_out_dir}"
)

# Automatically deploy Qt runtime, OpenCV/MindVision DLLs and runtime data so
# that build/bin/QMacVisual.exe is directly runnable after building.
if(QMACVISUAL_DEPLOY_RUNTIME)
    add_custom_command(TARGET QMacVisual POST_BUILD
        COMMAND "${CMAKE_COMMAND}"
            "-DTARGET_FILE=$<TARGET_FILE:QMacVisual>"
            "-DTARGET_DIR=$<TARGET_FILE_DIR:QMacVisual>"
            "-DCONFIG=$<CONFIG>"
            "-DWINDEPLOYQT=${QMACVISUAL_WINDEPLOYQT}"
            "-DOPENCV_DLL_RELEASE=${QMACVISUAL_OPENCV_DLL_RELEASE}"
            "-DOPENCV_DLL_DEBUG=${QMACVISUAL_OPENCV_DLL_DEBUG}"
            "-DMVCAM_DLL_RELEASE=${QMACVISUAL_MVCAM_DLL_RELEASE}"
            "-DMVCAM_DLL_DEBUG=${QMACVISUAL_MVCAM_DLL_DEBUG}"
            "-DRUNTIME_DATA_DIR=${QMACVISUAL_RUNTIME_DATA_DIR}"
            "-DDEPLOY_TEST_IMAGES=${QMACVISUAL_DEPLOY_TEST_IMAGES}"
            -P "${QMACVISUAL_SOURCE_ROOT}/cmake/QMacVisualDeploy.cmake"
        COMMENT "Deploying QMacVisual runtime (Qt/OpenCV/MindVision/data)"
        VERBATIM
    )
endif()

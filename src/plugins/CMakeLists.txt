# QMacVisual plugins are runtime-loaded DLLs placed in Bin/<Config>/Plugins.
# ExtLibraryCase is an external-library example placed in Bin/<Config>/ExtLibrary.

# 标定工具
add_subdirectory(CalibrationTools/DistortionCalibration)
add_subdirectory(CalibrationTools/ERTCalibration)
add_subdirectory(CalibrationTools/MeasureCalibration)

# 通讯工具
add_subdirectory(CommunicateTools/GeneralIo)
add_subdirectory(CommunicateTools/PlcCommunicate)
add_subdirectory(CommunicateTools/SerialPort)
add_subdirectory(CommunicateTools/SocketTcpClient)
add_subdirectory(CommunicateTools/SocketTcpServer)

# 检测识别
add_subdirectory(DetectIdentify/BarcodeIdentify)
add_subdirectory(DetectIdentify/BlobDetector)
add_subdirectory(DetectIdentify/Brightness)
add_subdirectory(DetectIdentify/Classifier)
add_subdirectory(DetectIdentify/ColorIdentify)
add_subdirectory(DetectIdentify/ImageClarity)
add_subdirectory(DetectIdentify/QRcodeIdentify)
add_subdirectory(DetectIdentify/SelectShape)

# 扩展库示例
add_subdirectory(ExtLibraryCases/ExtLibraryCase)

# 几何测量
add_subdirectory(GeometryMeasure/EdgeWidthMeasure)
add_subdirectory(GeometryMeasure/LineCircle)
add_subdirectory(GeometryMeasure/LineLineI)
add_subdirectory(GeometryMeasure/PointLine)
add_subdirectory(GeometryMeasure/PointPoint)
add_subdirectory(GeometryMeasure/RoundedCorners)

# 几何工具
add_subdirectory(GeometryTools/FindCircle)
add_subdirectory(GeometryTools/FindLine)
add_subdirectory(GeometryTools/FitCircle)
add_subdirectory(GeometryTools/FitEllipse)
add_subdirectory(GeometryTools/FitLine)
add_subdirectory(GeometryTools/GetContourPoints)

# 图像处理
add_subdirectory(ImageProcess/CreateRoi)
add_subdirectory(ImageProcess/CropImage)
add_subdirectory(ImageProcess/ExportImage)
add_subdirectory(ImageProcess/ImageFlip)
add_subdirectory(ImageProcess/ImageMorphology)
add_subdirectory(ImageProcess/ImageRepair)
add_subdirectory(ImageProcess/ImageRotate)
add_subdirectory(ImageProcess/ImageSource)
add_subdirectory(ImageProcess/ImageSplice)
add_subdirectory(ImageProcess/ImageView)
add_subdirectory(ImageProcess/PerspectiveTransform)
add_subdirectory(ImageProcess/Skeleton)

# 逻辑工具
add_subdirectory(LogicalTools/ExtensionLibrary)
add_subdirectory(LogicalTools/LogicGoto)
add_subdirectory(LogicalTools/LogicJudge)
add_subdirectory(LogicalTools/LogicJudgeEnd)
if(QMACVISUAL_BUILD_SCRIPTEDIT)
    add_subdirectory(LogicalTools/ScriptEdit)
endif()

# 参数工具
add_subdirectory(ParaTools/CamShiftTrack)
add_subdirectory(ParaTools/LinearCalculation)
add_subdirectory(ParaTools/ShapeMatch)
add_subdirectory(ParaTools/TemplateMatch)

# 系统工具
add_subdirectory(SystemTools/DelayTool)
add_subdirectory(SystemTools/ExportCsv)

# 三维检测
add_subdirectory(ThreeDInspection/Flatness)

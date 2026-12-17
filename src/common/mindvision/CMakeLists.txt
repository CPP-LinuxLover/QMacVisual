# MindVision camera SDK dynamically loaded facade (no direct MVCAMSDK_X64.lib link).
add_library(QMacVisualMindVision STATIC
    MindVisionApi.cpp
    MindVisionApi.h
)

target_include_directories(QMacVisualMindVision PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${QMACVISUAL_MINDVISION_INCLUDE_DIR}"
)
# Global /FIopencv2/geometry.hpp also applies to this target.
target_include_directories(QMacVisualMindVision PRIVATE ${OpenCV_INCLUDE_DIRS})

target_link_libraries(QMacVisualMindVision PUBLIC
    Qt6::Core
)

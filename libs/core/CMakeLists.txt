add_library(imagelite_core
    src/core.cpp
    src/image.cpp
    src/platform_info.cpp
)

target_include_directories(imagelite_core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${PROJECT_SOURCE_DIR}/external/stb
)
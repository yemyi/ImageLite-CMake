cmake_minimum_required(VERSION 3.15)
project(ImageLite
    VERSION 1.0.3
    DESCRIPTION "A lightweight C++ image processing library and CLI tool"
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(SAMPLE_IMAGE_DIR ${PROJECT_SOURCE_DIR}/sample_images)

function(add_imagelite_module name use_stb)
    add_library(${name} STATIC ${ARGN})

    target_include_directories(${name}
        PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    if(use_stb) 
        target_include_directories(${name}
            PRIVATE ${PROJECT_SOURCE_DIR}/external/stb
        )
    endif()
endfunction()

# macro(add_imagelite_module name use_stb)
#     add_library(${name} STATIC ${ARGN})

#     target_include_directories(${name}
#         PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
#     )

#     if(${use_stb}) 
#         target_include_directories(${name}
#             PRIVATE ${PROJECT_SOURCE_DIR}/external/stb
#         )
#     endif()
# endmacro()

add_subdirectory(libs/core)
add_subdirectory(libs/filters)

add_executable(imagelite 
    apps/cli/src/main.cpp
)

add_custom_command(
    OUTPUT "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMAND ${CMAKE_COMMAND} -E echo "ImageLite Build Information" > "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMAND ${CMAKE_COMMAND} -E echo "CMake Version: ${CMAKE_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMAND ${CMAKE_COMMAND} -E echo "C++ Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMAND ${CMAKE_COMMAND} -E echo "System: ${CMAKE_SYSTEM_NAME} ${CMAKE_SYSTEM_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMAND ${CMAKE_COMMAND} -E echo "Project Version: ${PROJECT_VERSION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMAND ${CMAKE_COMMAND} -E echo "Project Description: ${PROJECT_DESCRIPTION}" >> "${CMAKE_BINARY_DIR}/build_info.txt"
    COMMENT "Creating detailed build information file"
    DEPENDS "${CMAKE_CURRENT_LIST_FILE}"
    VERBATIM
)

add_custom_target(
    build_info ALL
    DEPENDS ${CMAKE_BINARY_DIR}/build_info.txt
)

add_custom_target(run
    COMMAND imagelite blur ${SAMPLE_IMAGE_DIR}/input.jpg ${SAMPLE_IMAGE_DIR}/output.jpg 5
    DEPENDS imagelite
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    COMMENT "Running the CLI tool with sample arguments"
)

# Pre-build command
add_custom_command(
    TARGET imagelite
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_SOURCE_DIR}/README.md"
        "${CMAKE_BINARY_DIR}/bin/README.md"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/temp"
    COMMENT "Setting up build environment"
)

# Post-build command
add_custom_command(
    TARGET imagelite
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rm -rf "${CMAKE_BINARY_DIR}/temp"
    COMMENT "Post-build cleanup"
)

target_link_libraries(imagelite
    PRIVATE
        imagelite_core
        imagelite_filters
)

target_include_directories(imagelite
    PRIVATE
        libs/core/include
        libs/filters/include
)
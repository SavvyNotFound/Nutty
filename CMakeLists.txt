cmake_minimum_required(VERSION 3.16)
project(nutty-test)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}/${PROJECT_NAME})

file(GLOB_RECURSE SOURCE_FILES "src/*.cpp")

# Platforms Defines
if (WIN32)
    add_compile_definitions(
        NUTTY_PLATFORM_WINDOWS
    )
elseif (LINUX)
    add_compile_definitions(
        NUTTY_PLATFORM_LINUX
    )
elseif (APPLE)
    add_compile_definitions(NUTTY_PLATFORM_MAC)
endif()

# vulkan
find_package(Vulkan REQUIRED)

# GLFW Builds
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/GLFW)

# imgui
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui)

# glm
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glm
)

# glslang
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS           OFF CACHE BOOL "" FORCE)
set(ENABLE_HLSL             OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT              OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/glslang)

# # ktx
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/KTX-Software)
#
# # VMA
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/VMA)
#
# # tinyobjloader
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/tinyobjloader)
#
# # volk
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/vendor/volk)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})
target_link_libraries(${PROJECT_NAME}
    Vulkan::Vulkan
    glfw
    imgui
    glm
    glslang
    glslang::glslang-default-resource-limits
    # ktx
    # tinyobjloader 
    # volk
    # GPUOpen::VulkanMemoryAllocator
)

# Compile defs
target_compile_definitions(${PROJECT_NAME} PUBLIC
    $<$<CONFIG:Debug>:${PROJECT_NAME}_DEBUG>
    $<$<CONFIG:Release>:${PROJECT_NAME}_RELEASE>
    $<$<CONFIG:Dist>:${PROJECT_NAME}_DIST>
)

# Include Dirs
target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/
)

# Post build

add_custom_target(${PROJECT_NAME}_COPY_SHADERS
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/Shaders/"
        "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Shaders/"
    COMMENT "Copying Shaders"
)
add_dependencies(${PROJECT_NAME} ${PROJECT_NAME}_COPY_SHADERS)

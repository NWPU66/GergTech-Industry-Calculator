cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_GENERATOR "Ninja")
# vcpkg toolchain
set(CMAKE_TOOLCHAIN_FILE "E:/vcpkg/scripts/buildsystems/vcpkg.cmake")
#set compiler
set(CMAKE_CXX_COMPILER "E:/Microsoft Visual Studio/2022/Community/VC/Tools/MSVC/14.42.34433/bin/Hostx64/x64/cl.exe")
set(CMAKE_C_COMPILER "E:/Microsoft Visual Studio/2022/Community/VC/Tools/MSVC/14.42.34433/bin/Hostx64/x64/cl.exe")

project(GTIC VERSION 0.1.0 LANGUAGES CXX)

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

# search source file in "Source"
file(GLOB_RECURSE SOURCE_FILES "Source/*.cpp")
add_executable(GTIC
    Source/main.cpp
    ${SOURCE_FILES}
)

target_include_directories(GTIC PRIVATE Source)
target_link_libraries(GTIC PRIVATE
    glfw
    Vulkan::Vulkan
    imgui::imgui
)

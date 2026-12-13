cmake_minimum_required(VERSION 4.3)
project(DOD_TowerDefense)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        6.0
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG        v1.92.7
)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(
        rlImGui
        GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
        GIT_TAG        Raylib_6_0
)
FetchContent_MakeAvailable(rlImGui)

file(GLOB IMGUI_SOURCES "${imgui_SOURCE_DIR}/*.cpp")

add_library(raylib_imgui STATIC ${IMGUI_SOURCES} "${rlimgui_SOURCE_DIR}/rlImGui.cpp")

target_include_directories(raylib_imgui PUBLIC
        "${imgui_SOURCE_DIR}"
        "${rlimgui_SOURCE_DIR}"
)
target_link_libraries(raylib_imgui PUBLIC raylib)

add_executable(DOD_TowerDefense main.cpp
        Systems/Physics.cpp
        Systems/Physics.h
        Data/TestCollisionData.h
        Data/PhysicsData.h
        Systems/Rendering.cpp
        Systems/Rendering.h
        Data/RenderData.h
)

if(MSVC)
    target_compile_options(DOD_TowerDefense PRIVATE /W4)
else()
    target_compile_options(DOD_TowerDefense PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(DOD_TowerDefense PRIVATE raylib raylib_imgui)

add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_SOURCE_DIR}/Assets"
        "$<TARGET_FILE_DIR:DOD_TowerDefense>/Assets"
        COMMENT "Copying assets to build output directory..."
)

add_dependencies(DOD_TowerDefense copy_assets)
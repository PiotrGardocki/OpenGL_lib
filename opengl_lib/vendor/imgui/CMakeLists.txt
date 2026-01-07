cmake_minimum_required(VERSION 3.29.1)
project(imgui CXX)

set(CMAKE_CXX_STANDARD 17)
set(CXX_STANDARD_REQUIRED 17)

set(SOURCES imgui_draw.cpp
            imgui_impl_glfw.cpp
            imgui_impl_opengl3.cpp
            imgui_tables.cpp
            imgui_widgets.cpp
            imgui.cpp)
add_library(imgui ${SOURCES})
target_link_libraries(imgui -lopengl32)
target_include_directories(imgui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

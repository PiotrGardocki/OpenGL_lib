cmake_minimum_required(VERSION 3.29.1)
project(final_proj CXX)

add_subdirectory(${CMAKE_SOURCE_DIR}/../opengl_lib opengl_lib)
add_subdirectory(${CMAKE_SOURCE_DIR}/../opengl_lib/vendor/imgui imgui)

add_executable(main main.cpp Application.cpp)
target_link_libraries(main -lopengl32 -lglu32 -lglew32 -lglfw3 -lgdi32 opengl_lib imgui)

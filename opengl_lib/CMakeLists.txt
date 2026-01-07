cmake_minimum_required(VERSION 3.29.1)
project(opengl_lib CXX)

set(CMAKE_CXX_STANDARD 17)
set(CXX_STANDARD_REQUIRED 17)

set(SOURCES BufferLayout.cpp
            Camera.cpp
            Cubemap.cpp
            DirectionalLight.cpp
            Framebuffer.cpp
            IndexBuffer.cpp
            InstancedMesh.cpp
            Material.cpp
            Mesh.cpp
            MeshSceneObject.cpp
            PointLight.cpp
            Renderbuffer.cpp
            SceneObject.cpp
            ShaderProgram.cpp
            SkyBox.cpp
            Texture.cpp
            Transformable.cpp
            Utilities.cpp
            VertexArray.cpp
            VertexBuffer.cpp)
add_library(opengl_lib ${SOURCES})
target_link_libraries(opengl_lib -lfreeglut -lopengl32 -lglu32 -lglew32)
target_include_directories(opengl_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
                                      PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/vendor)

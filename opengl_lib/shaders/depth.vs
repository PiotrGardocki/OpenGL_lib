#version 330 core

layout (location = 0) in vec4 inPosition;

uniform mat4 projection = mat4(1.f);
uniform mat4 view = mat4(1.f);
uniform mat4 model = mat4(1.f);

void main()
{
    mat4 mvp = projection * view * model;
    gl_Position = mvp * inPosition;
}

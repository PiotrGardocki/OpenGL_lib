#version 330 core

layout (location = 0) in vec4 inPosition;

uniform mat4 model = mat4(1.f);

void main()
{
    gl_Position = model * inPosition;
}

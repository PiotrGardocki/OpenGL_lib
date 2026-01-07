#version 330 core

layout (location = 0) in vec4 inPosition;

out vec3 FragPos;

uniform mat4 projection = mat4(1.f);
uniform mat4 view = mat4(1.f);
uniform mat4 model = mat4(1.f);

void main()
{
    mat4 mvp = projection * view * model;

    FragPos = vec3(inPosition);

    gl_Position = mvp * inPosition;
}

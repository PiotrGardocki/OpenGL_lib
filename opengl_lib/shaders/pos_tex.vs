#version 330 core

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexCoords;

out vec3 FragPos;
out vec2 TexCoords;

uniform mat4 projection = mat4(1.f);
uniform mat4 view = mat4(1.f);
uniform mat4 model = mat4(1.f);

void main()
{
    mat4 mvp = projection * view * model;

    FragPos = vec3(model * inPosition);
    TexCoords = inTexCoords;

    gl_Position = mvp * inPosition;
}

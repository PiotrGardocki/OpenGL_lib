#version 330 core

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 FragPosLight;

uniform mat4 projection = mat4(1.f);
uniform mat4 view = mat4(1.f);
uniform mat4 model = mat4(1.f);
uniform mat4 lightSpace = mat4(1.f);

void main()
{
    mat4 mvp = projection * view * model;

    FragPos = vec3(model * inPosition);
    Normal = mat3(transpose(inverse(model))) * inNormal;
    TexCoords = inTexCoords;
    FragPosLight = lightSpace * vec4(FragPos, 1);

    gl_Position = mvp * inPosition;
}

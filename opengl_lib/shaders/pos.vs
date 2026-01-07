#version 330 core

layout (location = 0) in vec4 inPosition;

out vec3 FragPos;
out vec4 FragPosLight;

uniform mat4 projection = mat4(1.f);
uniform mat4 view = mat4(1.f);
uniform mat4 model = mat4(1.f);
uniform mat4 lightSpace = mat4(1.f);

void main()
{
    mat4 mvp = projection * view * model;

    FragPos = vec3(model * inPosition);
    FragPosLight = lightSpace * vec4(FragPos, 1);

    gl_Position = mvp * inPosition;
}

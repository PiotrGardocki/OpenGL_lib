#version 330 core

uniform sampler2D tex;

out vec4 outColor;
in vec2 TexCoords;

void main()
{
    outColor = texture(tex, TexCoords);
}

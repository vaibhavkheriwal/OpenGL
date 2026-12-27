#version 410 core
in vec4 sendColor;
out vec4 fragColor;
void main()
{
    fragColor = sendColor;
}
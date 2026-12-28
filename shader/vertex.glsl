#version 410 core
uniform float angle;
uniform mat4 tetrahedronModel;
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 vCol;
out vec4 sendColor;
void main()
{
    float s = sin(angle), c = cos(angle);
    vec3 newPos;

    newPos.x = aPos.x * c + aPos.z * s;
    newPos.y = aPos.y;
    newPos.z = aPos.z * c - aPos.x * s;

    gl_Position = tetrahedronModel * vec4(newPos, 1.0);
    sendColor = vCol;
}
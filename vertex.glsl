#version 330 core
layout (location = 0) in vec3 aPos;       // 위치
layout (location = 1) in vec2 aTexCoord;  // 텍스처 좌표

out vec2 TexCoord;                        // 출력 텍스처 좌표
out vec3 FragPos;                         // 출력 프래그먼트 위치
out vec3 Normal;                          // 출력 법선 벡터

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform sampler2D diffuseMap;             // 기본 텍스처
uniform sampler2D bumpMap;                // 범프 맵

void main()
{
    TexCoord = aTexCoord;
    FragPos = vec3(model * vec4(aPos, 1.0));  // 월드 좌표계에서의 프래그먼트 위치
    Normal = normalize(mat3(transpose(inverse(model))) * aPos); // 월드 좌표계에서의 법선 벡터

    gl_Position = projection * view * vec4(FragPos, 1.0);
}
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;
out vec3 FragPos;
out vec3 Normal;
out mat3 TBN;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 worldPos = model * vec4(aPos, 1.0);
    mat3 normalMatrix = mat3(transpose(inverse(model)));
    vec3 tangent = normalize(normalMatrix * vec3(1.0, 0.0, 0.0));
    vec3 bitangent = normalize(normalMatrix * vec3(0.0, 1.0, 0.0));
    vec3 normal = normalize(normalMatrix * vec3(0.0, 0.0, 1.0));

    TexCoord = aTexCoord;
    FragPos = worldPos.xyz;
    Normal = normal;
    TBN = mat3(tangent, bitangent, normal);
    gl_Position = projection * view * worldPos;
}

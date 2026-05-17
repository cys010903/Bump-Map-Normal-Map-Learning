#version 330 core
out vec4 FragColor;

in vec2 TexCoord;  // 텍스처 좌표
in vec3 FragPos;   // 프래그먼트 위치
in vec3 Normal;    // 법선 벡터

uniform vec3 lightPos;    // 빛의 위치
uniform vec3 viewPos;     // 카메라 위치
uniform sampler2D diffuseMap;  // 기본 텍스처
uniform sampler2D bumpMap;     // 범프 맵 텍스처

void main()
{
    // 기본 텍스처
    vec3 diffuseColor = texture(diffuseMap, TexCoord).rgb;

    // 범프 맵에서 높이값을 샘플링
    float height = texture(bumpMap, TexCoord).r;
    
    // 범프 맵의 높이값을 이용해 법선을 수정
    vec3 bumpedNormal = normalize(Normal + vec3(height, height, height));

    // 빛의 방향과 법선 벡터를 이용한 조명 계산
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(bumpedNormal, lightDir), 0.0);  // 확산 반사광

    // 뷰 방향과 반사 벡터를 이용한 하이라이트 계산 (Blinn-Phong)
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, bumpedNormal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32); // 스펙큘러 반사광

    // 최종 색상 계산
    vec3 ambient = 0.1 * diffuseColor;  // 주변광
    vec3 diffuse = diff * diffuseColor; // 확산광
    vec3 specular = spec * vec3(1.0);  // 하이라이트

    // 결과 색상
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
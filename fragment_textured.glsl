#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 FragPos;
in vec3 Normal;
in mat3 TBN;

uniform sampler2D diffuseMap;
uniform sampler2D normalMap;
uniform sampler2D heightMap;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform bool lightingEnabled;
uniform bool useNormalMap;
uniform bool useBumpMap;
uniform float heightScale;

void main()
{
    vec3 diffuseColor = texture(diffuseMap, TexCoord).rgb;

    if (!lightingEnabled)
    {
        FragColor = vec4(diffuseColor, 1.0);
        return;
    }

    vec3 norm = normalize(Normal);
    if (useNormalMap)
    {
        vec3 sampledNormal = texture(normalMap, TexCoord).rgb;
        sampledNormal = normalize(sampledNormal * 2.0 - 1.0);
        norm = normalize(TBN * sampledNormal);
    }
    else if (useBumpMap)
    {
        vec2 texelSize = 1.0 / vec2(textureSize(heightMap, 0));
        float hL = texture(heightMap, TexCoord - vec2(texelSize.x, 0.0)).r;
        float hR = texture(heightMap, TexCoord + vec2(texelSize.x, 0.0)).r;
        float hD = texture(heightMap, TexCoord - vec2(0.0, texelSize.y)).r;
        float hU = texture(heightMap, TexCoord + vec2(0.0, texelSize.y)).r;

        vec3 bumpNormal = normalize(vec3((hL - hR) * heightScale, (hD - hU) * heightScale, 1.0));
        norm = normalize(TBN * bumpNormal);
    }
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);

    float ambientStrength = 0.2;
    vec3 ambient = ambientStrength * diffuseColor;

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * diffuseColor;

    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 16.0);
    vec3 specular = vec3(0.25) * spec;

    FragColor = vec4(ambient + diffuse + specular, 1.0);
}

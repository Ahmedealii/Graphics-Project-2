#version 330 core

struct DirLight
{
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float intensity;
};

struct PointLight
{
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
    float intensity;
};

struct SpotLight
{
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float cutOff;
    float outerCutOff;
    float constant;
    float linear;
    float quadratic;
    float intensity;
};

in vec3 fragPos;
in vec3 normal;
in vec2 texCoord;
in vec3 viewPos;

uniform sampler2D diffuseTexture;
uniform DirLight dirLight;
uniform PointLight pointLight;
uniform SpotLight spotLight;
uniform vec3 emissiveColor;
uniform vec4 clipPlane;

out vec4 fragColor;

vec3 calcDirLight(DirLight light, vec3 norm, vec3 viewDir, vec3 albedo)
{
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 32.0);

    vec3 ambient = light.ambient * albedo;
    vec3 diffuse = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec * 0.25;
    return (ambient + diffuse + specular) * light.intensity;
}

vec3 calcPointLight(PointLight light, vec3 norm, vec3 fragPosition, vec3 viewDir, vec3 albedo)
{
    vec3 toLight = light.position - fragPosition;
    float dist = length(toLight);
    vec3 lightDir = toLight / max(dist, 0.0001);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 32.0);

    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    vec3 ambient = light.ambient * albedo;
    vec3 diffuse = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec * 0.35;
    return (ambient + diffuse + specular) * attenuation * light.intensity;
}

vec3 calcSpotLight(SpotLight light, vec3 norm, vec3 fragPosition, vec3 viewDir, vec3 albedo)
{
    vec3 toLight = light.position - fragPosition;
    float dist = length(toLight);
    vec3 lightDir = toLight / max(dist, 0.0001);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), 32.0);

    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);

    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = max(light.cutOff - light.outerCutOff, 0.0001);
    float cone = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    vec3 ambient = light.ambient * albedo;
    vec3 diffuse = light.diffuse * diff * albedo;
    vec3 specular = light.specular * spec * 0.45;
    return (ambient + (diffuse + specular) * cone) * attenuation * light.intensity;
}

void main()
{
    if (dot(vec4(fragPos, 1.0), clipPlane) < 0.0)
        discard;
    vec4 texSample = texture(diffuseTexture, texCoord);
    vec3 albedo = texSample.rgb;
    vec3 norm = vec3(0.0, 1.0, 0.0);
    if (length(normal) > 0.0001)
        norm = normalize(normal);
    vec3 viewDir = normalize(viewPos - fragPos);

    vec3 lighting = calcDirLight(dirLight, norm, viewDir, albedo);
    lighting += calcPointLight(pointLight, norm, fragPos, viewDir, albedo);
    lighting += calcSpotLight(spotLight, norm, fragPos, viewDir, albedo);
    lighting += emissiveColor;

    fragColor = vec4(lighting, texSample.a);
}

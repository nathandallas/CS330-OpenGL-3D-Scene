#version 440 core

struct Material
{
    vec3 ambientColor;
    float ambientStrength;
    vec3 diffuseColor;
    vec3 specularColor;
    float shininess;
};

struct LightSource
{
    vec3 position;
    vec3 ambientColor;
    vec3 diffuseColor;
    vec3 specularColor;
    float specularIntensity;
    float range;                // allows the distance the light fades to be adjusted
};

#define MAX_LIGHTS 12            // increased number of lights

in vec3 fragmentPosition;
in vec3 fragmentVertexNormal;
in vec2 fragmentTextureCoordinate;

out vec4 outFragmentColor;

uniform bool bUseTexture = false;
uniform bool bUseLighting = false;
uniform vec4 objectColor = vec4(1.0f);
uniform sampler2D objectTexture;
uniform vec3 viewPosition;
uniform vec2 UVscale = vec2(1.0f, 1.0f);
uniform LightSource lightSources[MAX_LIGHTS];
uniform int numLights = 0;                       // number of active lights
uniform Material material;

vec3 CalcLightSource(LightSource light, vec3 normal, vec3 fragPos, vec3 viewDirection);

void main()
{
    // pick texture or solid color once. keeps the texture's alpha/transparency
    vec4 baseColor = bUseTexture
        ? texture(objectTexture, fragmentTextureCoordinate * UVscale)
        : objectColor;

    // skip fully transparent pixels so they don't block what's behind them for the sticker on the pc tower
    if (baseColor.a < 0.1)
        discard;

    if (bUseLighting)
    {
        vec3 normal = normalize(fragmentVertexNormal);
        vec3 viewDirection = normalize(viewPosition - fragmentPosition);

        // material ambient is the warm base light, added once (not once per light)
        vec3 phongResult = material.ambientColor * material.ambientStrength;

        // loop over lights in use, ignoring unused slots
        for (int i = 0; i < numLights && i < MAX_LIGHTS; i++)
            phongResult += CalcLightSource(lightSources[i], normal, fragmentPosition, viewDirection);

        outFragmentColor = vec4(phongResult * baseColor.rgb, baseColor.a);
    }
    else
    {
        outFragmentColor = baseColor;
    }
}

vec3 CalcLightSource(LightSource light, vec3 normal, vec3 fragPos, vec3 viewDirection)
{
    vec3 toLight = light.position - fragPos;
    vec3 lightDirection = normalize(toLight);

    // ambient
    vec3 ambient = light.ambientColor;

    // diffuse: brightness from angle between surface and light.
    // multiplied by light.diffuseColor so lights have the correct color
    float impact = max(dot(normal, lightDirection), 0.0);
    vec3 diffuse = impact * light.diffuseColor * material.diffuseColor;

    // specular: material.shininess sets the highlight size
    float spec = 0.0;
    if (impact > 0.0)
    {
        vec3 reflectDir = reflect(-lightDirection, normal);
        spec = pow(max(dot(viewDirection, reflectDir), 0.0), max(material.shininess, 1.0));
    }
    // multiplied by light.specularColor so highlights match the light's color
    vec3 specular = light.specularIntensity * spec * light.specularColor * material.specularColor;

    // falloff so the backlight and LED lights only glow nearby
    float attenuation = 1.0;
    if (light.range > 0.0)
    {
        float t = clamp(1.0 - length(toLight) / light.range, 0.0, 1.0);
        attenuation = t * t;
    }

    return ambient + (diffuse + specular) * attenuation;
}
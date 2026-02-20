#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 out_transformedNormal;
layout(location = 1) in vec3 out_lightDirection;
layout(location = 2) in vec3 out_viewerVector;
layout(location = 3) in vec2 out_texCoord;

layout(binding = 0) uniform myUniformData
{
    //Matrices-Related Uniforms
    mat4 modelMatrix;
    mat4 viewMatrix;
    mat4 projectionMatrix;

    //Lighting-Related Uniforms
    vec4 lightAmbient;
    vec4 lightDiffuse;
    vec4 lightSpecular;
    vec4 lightPosition;
    
    //Material-Related Uniforms
    vec4 materialAmbient;
    vec4 materialDiffuse;
    vec4 materialSpecular;
    float materialShininess;

    //Keypress-related uniform
    uint tKeyIsPressed;
    uint lKeyIsPressed;
} uMyUniformData;

layout(binding = 1) uniform sampler2D uTextureSampler;

layout(location=0) out vec4 FragColor;

void main(void)
{
    //code
    //Texture
    vec4 textureColor;
    if(uMyUniformData.tKeyIsPressed == 1)
    {
       textureColor = texture(uTextureSampler, out_texCoord);
    }
    else
    {
        textureColor = vec4(1.0, 1.0, 1.0, 1.0);
    }

    //Light
    vec3 phong_ads_light;
    if(uMyUniformData.lKeyIsPressed == 1)
    {
        vec3 normalizedTransformedNormal = normalize(out_transformedNormal);
        vec3 normalizedLightDirection = normalize(out_lightDirection);
        vec3 normalizedViewerVector = normalize(out_viewerVector);

        vec3 ambientLight = vec3(uMyUniformData.lightAmbient) * vec3 (uMyUniformData.materialAmbient);
        vec3 diffuseLight = vec3(uMyUniformData.lightDiffuse) * vec3 (uMyUniformData.materialDiffuse) * max(dot(normalizedLightDirection, normalizedTransformedNormal), 0.0); 
        vec3 reflectionVector = reflect(-normalizedLightDirection, normalizedTransformedNormal); 
        vec3 specularLight = vec3(uMyUniformData.lightSpecular) * vec3 (uMyUniformData.materialSpecular) * pow(max(dot(reflectionVector, normalizedViewerVector), 0.0), uMyUniformData.materialShininess);
    
        phong_ads_light = ambientLight + diffuseLight +  specularLight;
    }
    else
    {
         phong_ads_light = vec3(1.0, 1.0, 1.0);
    }

    vec4 lightColor = vec4(phong_ads_light, 1.0);

    FragColor = textureColor * lightColor;
}

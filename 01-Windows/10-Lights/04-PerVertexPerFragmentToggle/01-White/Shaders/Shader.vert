#version 450 core
#extension GL_ARB_separate_shader_objects : enable
layout(location = 0) in vec4 vPosition;
layout(location = 1) in vec3 vNormal;

layout(location = 0) out vec3  out_phong_ads_Light;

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
    uint lKeyIsPressed;
} uMyUniformData;


void main(void)
{
    //code
    if(uMyUniformData.lKeyIsPressed == 1)
    {
        vec4 eyeCoordinates = uMyUniformData.viewMatrix * uMyUniformData.modelMatrix * vPosition;
        mat3 normalMatrix = mat3(transpose(inverse(uMyUniformData.viewMatrix * uMyUniformData.modelMatrix)));
        vec3 transformedNormal = normalize(normalMatrix * vNormal);
        vec3 lightDirection = normalize(vec3(uMyUniformData.lightPosition - eyeCoordinates));

        vec3 ambientLight = vec3(uMyUniformData.lightAmbient) * vec3(uMyUniformData.materialAmbient);
        vec3 diffuseLight = vec3(uMyUniformData.lightDiffuse) * vec3(uMyUniformData.materialDiffuse) * max(dot(lightDirection, transformedNormal), 0.0); 
        vec3 reflectionVector = reflect(-lightDirection, transformedNormal);
        vec3 viewerVector = -normalize(eyeCoordinates.xyz);
        vec3 specularLight = vec3(uMyUniformData.lightSpecular) * vec3(uMyUniformData.materialSpecular) * pow(max(dot(reflectionVector, viewerVector), 0.0), uMyUniformData.materialShininess);
        out_phong_ads_Light = ambientLight + diffuseLight + specularLight;
    }
    else
    {
        out_phong_ads_Light = vec3(1.0, 1.0, 1.0);
    }
    gl_Position = uMyUniformData.projectionMatrix * uMyUniformData.viewMatrix * uMyUniformData.modelMatrix *  vPosition;
}


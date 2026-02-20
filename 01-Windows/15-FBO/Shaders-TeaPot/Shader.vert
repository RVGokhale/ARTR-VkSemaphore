#version 450 core
#extension GL_ARB_separate_shader_objects : enable
layout(location = 0) in vec4 vPosition;
layout(location = 1) in vec3 vNormal;
layout(location = 2) in vec2 vTexCoord;

layout(location = 0) out vec3 out_transformedNormal;
layout(location = 1) out vec3 out_lightDirection;
layout(location = 2) out vec3 out_viewerVector;
layout(location = 3) out vec2 out_texCoord;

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

void main(void)
{
    //code
    if(uMyUniformData.lKeyIsPressed == 1)
    {
        vec4 eyeCoordinates = uMyUniformData.viewMatrix * uMyUniformData.modelMatrix * vPosition;
        mat3 normalMatrix = mat3(transpose(inverse(uMyUniformData.viewMatrix * uMyUniformData.modelMatrix)));
        out_transformedNormal = normalMatrix * vNormal;
        out_lightDirection =vec3(uMyUniformData.lightPosition - eyeCoordinates);
        out_viewerVector = -(eyeCoordinates.xyz);
    }

    gl_Position = uMyUniformData.projectionMatrix * uMyUniformData.viewMatrix * uMyUniformData.modelMatrix *  vPosition;
    out_texCoord = vTexCoord;
}



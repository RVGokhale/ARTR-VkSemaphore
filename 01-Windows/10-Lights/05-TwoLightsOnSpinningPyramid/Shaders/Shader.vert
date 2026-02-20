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
    vec4 lightAmbient[2];
    vec4 lightDiffuse[2];
    vec4 lightSpecular[2];
    vec4 lightPosition[2];
    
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
        vec3 viewerVector = -normalize(eyeCoordinates.xyz);

        vec3 lightDirection[2];
        vec3 ambientLight[2];
        vec3 diffuseLight[2];
        vec3 reflectionVector[2];
        vec3 specularLight[2];
        out_phong_ads_Light = vec3(0.0, 0.0, 0.0);

        for(int i = 0; i < 2; i++)
        {
            lightDirection[i] = normalize(vec3(uMyUniformData.lightPosition[i] - eyeCoordinates));

            ambientLight[i] = vec3(uMyUniformData.lightAmbient[i]) * vec3(uMyUniformData.materialAmbient);
            diffuseLight[i] = vec3(uMyUniformData.lightDiffuse[i]) * vec3(uMyUniformData.materialDiffuse) * max(dot(lightDirection[i], transformedNormal), 0.0); 
            reflectionVector[i] = reflect(-lightDirection[i], transformedNormal);
            specularLight[i] = vec3(uMyUniformData.lightSpecular[i]) * vec3(uMyUniformData.materialSpecular) * pow(max(dot(reflectionVector[i], viewerVector), 0.0), uMyUniformData.materialShininess);
            out_phong_ads_Light = out_phong_ads_Light + (ambientLight[i] + diffuseLight[i] + specularLight[i]);
        }
    }
    else
    {
        out_phong_ads_Light = vec3(1.0, 1.0, 1.0);
    }
    gl_Position = uMyUniformData.projectionMatrix * uMyUniformData.viewMatrix * uMyUniformData.modelMatrix *  vPosition;
}


#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 out_transformedNormal;
layout(location = 1) in vec3 out_lightDirection;
layout(location = 2) in vec3 out_viewerVector;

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
    
    //Keypress-related uniform
    uint lKeyIsPressed;
} uMyUniformData;

layout(push_constant) uniform PushConstantData_Material
{
	//Material-related uniforms
	vec4 materialAmbient;
	vec4 materialDiffuse;
	vec4 materialSpecular;
	float materialShininess;
}pushConstantData_Material;


layout(location=0) out vec4 FragColor;

void main(void)
{
    //code
    vec3 phong_ads_light;
    if(uMyUniformData.lKeyIsPressed == 1)
    {
        vec3 normalizedTransformedNormal = normalize(out_transformedNormal);
        vec3 normalizedLightDirection = normalize(out_lightDirection);
        vec3 normalizedViewerVector = normalize(out_viewerVector);

        vec3 ambientLight = vec3(uMyUniformData.lightAmbient) * vec3 (pushConstantData_Material.materialAmbient);
        vec3 diffuseLight = vec3(uMyUniformData.lightDiffuse) * vec3 (pushConstantData_Material.materialDiffuse) * max(dot(normalizedLightDirection, normalizedTransformedNormal), 0.0); 
        vec3 reflectionVector = reflect(-normalizedLightDirection, normalizedTransformedNormal); 
        vec3 specularLight = vec3(uMyUniformData.lightSpecular) * vec3 (pushConstantData_Material.materialSpecular) * pow(max(dot(reflectionVector, normalizedViewerVector), 0.0), pushConstantData_Material.materialShininess);
    
        phong_ads_light = ambientLight + diffuseLight +  specularLight;
    }
    else
    {
         phong_ads_light = vec3(1.0, 1.0, 1.0);
    }

    FragColor = vec4(phong_ads_light, 1.0);
}

//vec3(uMyUniformData.lightDiffuse) * vec3(uMyUniformData.materialDiffuse) * max(dot(normalizedLightDirection, normalizedTransformedNormal), 0.0); 


    //Material-Related Uniforms
    vec4 materialAmbient;
    vec4 materialDiffuse;
    vec4 materialSpecular;
    float materialShininess;
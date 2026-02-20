#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec4 vPosition;
layout(location = 1) in vec4 vColor;

layout(binding = 0) uniform MyUniformData
{
    mat4 modelMatrix;
    mat4 viewMatrix;
    mat4 projectionMatrix;

    vec2 resolution;
    float outerRadius;
    float innerRadius;
} uMyUniformData;

layout(location = 0) out vec4 out_color;

void main(void)
{
    //code
    gl_Position = uMyUniformData.projectionMatrix * uMyUniformData.viewMatrix * uMyUniformData.modelMatrix *  vPosition;
    out_color = vColor;
}


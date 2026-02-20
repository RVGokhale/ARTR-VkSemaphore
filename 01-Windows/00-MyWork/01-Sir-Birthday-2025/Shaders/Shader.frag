#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec4 out_color;

layout(binding = 0) uniform MyUniformData
{
    mat4 modelMatrix;
    mat4 viewMatrix;
    mat4 projectionMatrix;

    vec2 resolution;
    float outerRadius;
    float innerRadius;
}uMyUniformData;

layout(location = 0) out vec4 FragColor;

float intensity;

void main(void)
{
    intensity = 1.0;

    vec4 color = out_color;
    vec2 relativePosition = gl_FragCoord.xy / uMyUniformData.resolution - 0.5;

    float len = length(relativePosition);
    
    float vignette = smoothstep(uMyUniformData.outerRadius, uMyUniformData.innerRadius, len);
    
    //color.rgb = mix(color.rgb, color.rgb * vignette, intensity);
    color.rgb = color.rgb * vignette;
		
    FragColor = color;
}




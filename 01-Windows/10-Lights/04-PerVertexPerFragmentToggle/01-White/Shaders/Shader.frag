#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 out_phong_ads_Light;

layout(location=0) out vec4 FragColor;

void main(void)
{
    //code
    FragColor = vec4(out_phong_ads_Light, 1.0);
}


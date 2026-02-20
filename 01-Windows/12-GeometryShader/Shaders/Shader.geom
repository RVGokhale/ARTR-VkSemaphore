#version 450 core
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 0) uniform MVPMatrix
{
    mat4 mvpMatrix;
} uMVP;

layout(triangles)in;
layout(triangle_strip, max_vertices = 9)out;

void main(void)
{
    for(int i = 0; i < 3; i++)
    {
        gl_Position =  uMVP.mvpMatrix * (gl_in[i].gl_Position + vec4(0.0, 1.0, 0.0, 1.0));
        EmitVertex();

        gl_Position =  uMVP.mvpMatrix * (gl_in[i].gl_Position + vec4(-1.0, -1.0, 0.0, 1.0));
        EmitVertex();

        gl_Position =  uMVP.mvpMatrix * (gl_in[i].gl_Position + vec4(1.0, -1.0, 0.0, 1.0));
        EmitVertex();

        EndPrimitive();
    }
}



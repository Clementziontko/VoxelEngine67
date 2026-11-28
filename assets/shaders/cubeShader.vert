#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNor;
layout(location = 2) in vec2 aTexCoords;


out VS_OUT {
    vec3 FragPos;
    vec3 Nor;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} vs_out;


layout (std140) uniform Matrices
{
    mat4 projection;
    mat4 view;
};

uniform mat4 model;
uniform mat4 lightSpaceMatrix;
uniform bool StencilTest;

void main(){


    vs_out.FragPos = aPos;
    vs_out.FragPosLightSpace = lightSpaceMatrix * vec4(vs_out.FragPos, 1.0);
    vs_out.Nor = mat3(transpose(inverse(model))) * aNor;
    vs_out.TexCoords = aTexCoords;
    gl_Position = projection * view * vec4(aPos, 1.0);
}
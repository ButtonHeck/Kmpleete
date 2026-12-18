#version 450

layout (location = 0) in vec2 inPos;
layout (location = 1) in vec2 inUV;
layout (location = 2) in vec4 inColor;

layout (location = 0) out vec2 outUV;
layout (location = 1) out vec4 outColor;

layout (push_constant) uniform UniformIndexPushConstant{
    int uniformIndex;
} uniformIndexPC;

layout (set = 1, binding = 0) uniform Transforms 
{
	mat4 transforms[64];
} transformBuffer;

void main()
{
    outUV = inUV;
    outColor = inColor;
    gl_Position = transformBuffer.transforms[uniformIndexPC.uniformIndex] * vec4(inPos, 0.0, 1.0);
}
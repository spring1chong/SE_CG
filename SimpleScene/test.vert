#version 450 core
layout (location = 0) in vec3 aPos;

out vec4 position;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float pointSize;

void main()

{
    vec4 position = vec4(aPos, 1.0);

    // 计算粒子在视图空间中的位置
    vec4 viewPos = view * model * position;

    // 根据视图空间中的 z 坐标调整粒子大小
    float distance = length(viewPos.xyz);
    float pointSize_ = pointSize / distance;

    gl_Position = projection * viewPos;
    gl_PointSize = pointSize_;
}

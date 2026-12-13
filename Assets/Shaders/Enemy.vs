#version 330

layout (location = 0) in vec2 vertexPosition;
layout (location = 1) in vec2 instancePos;
layout (location = 2) in float instanceRadius;
layout (location = 3) in vec4 instanceColor;
layout (location = 4) in float instanceActive;

uniform mat4 mvp;

out vec2 fragLocalPos;
out vec4 fragColor;

void main() {
    if (instanceActive == 0.0 || instanceRadius <= 0.0) {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        return;
    }

    fragLocalPos = vertexPosition;
    fragColor = instanceColor;

    vec2 worldPos = instancePos + vertexPosition * instanceRadius;
    gl_Position = mvp * vec4(worldPos, 0.0, 1.0);
}
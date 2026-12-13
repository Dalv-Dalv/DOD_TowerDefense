#version 330

in vec2 fragLocalPos;
in vec4 fragColor;

out vec4 finalColor;

void main() {
    float distSq = dot(fragLocalPos, fragLocalPos);
    if (distSq > 1.0) discard;

    float dist = sqrt(distSq);
    float aa = max(fwidth(dist), 0.0001);
    float alpha = 1.0 - smoothstep(1.0 - aa, 1.0, dist);

    finalColor = vec4(fragColor.rgb, fragColor.a * alpha);
}
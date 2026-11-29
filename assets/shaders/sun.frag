#version 330 core

in vec2 UV;

out vec4 FragColor;

uniform float uBloom;

void main() {
    float maxRadius = 1.0 + uBloom;
    float baseRadius = 1.0;
    float dst = length(UV) * maxRadius * 2.0;

    float intensity = 1.0;
    if (dst > baseRadius) {
        float angle = atan(UV.y, UV.x);
        float offset = pow(cos(angle * 5.0), 5.0) * 0.25;

        float t = clamp((dst - baseRadius) / (maxRadius - baseRadius), 0.0, 1.0);
        intensity = pow(mix(1.0, offset, t), 4.0);
        // intensity = max(mix(1.0, 0.0, t), 0.0);
        // intensity = pow(intensity, 2.0);
    }

    float alpha = clamp(intensity, 0.0, 1.0);
    FragColor = vec4(1.0, 1.0, 1.0, alpha);
}
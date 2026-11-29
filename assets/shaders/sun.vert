#version 330 core

out vec2 UV;

uniform mat4 uProj;
uniform mat4 uView;
uniform vec3 uViewPos;
uniform float uRadius;
uniform float uBloom;

// Hardcoded quad offsets and UVs for a GL_TRIANGLE_STRIP
const vec2 OFFSETS[4] = vec2[](
    vec2(-0.5, -0.5), // Bottom-Left
    vec2( 0.5, -0.5), // Bottom-Right
    vec2(-0.5,  0.5), // Top-Left
    vec2( 0.5,  0.5)  // Top-Right
);

const vec2 UVS[4] = vec2[](
    vec2(-1.0, -1.0),
    vec2(1.0, -1.0),
    vec2(-1.0, 1.0),
    vec2(1.0, 1.0)
);

void main() {
    vec2 offset = OFFSETS[gl_VertexID] * (uRadius * (1.0 + uBloom));
    UV = UVS[gl_VertexID];

    // Transform into view space
    vec4 viewCenter = uView * vec4(0.0, 0.0, 0.0, 1.0);
    viewCenter.xy += offset;

    // Project to Clip Space
    gl_Position = uProj * viewCenter;
}
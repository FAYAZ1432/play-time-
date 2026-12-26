layout(location = 0) in vec3 aPos;
layout(location = 2) in vec2 aUv;
uniform mat4 model, viewProj;
out vec2 uv;
void main() { uv = aUv; gl_Position = viewProj * model * vec4(aPos, 1.0); }

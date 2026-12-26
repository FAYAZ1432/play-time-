layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;   // x: الشدة، y: 1 مضيء 0 دخان، z: نعومة التلامس
layout(location = 2) in vec2 aUv;
layout(location = 3) in vec4 aColor;
uniform mat4 viewProj;
out vec2 uv;
out vec4 color;
out vec3 info;
out vec3 wPos;
void main() { uv = aUv; color = aColor; info = aNormal; wPos = aPos; gl_Position = viewProj * vec4(aPos, 1.0); }

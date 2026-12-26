layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUv;
layout(location = 3) in vec4 aColor;
uniform mat4 model, viewProj;
out vec3 wPos;
out vec3 wNormal;
out vec2 uv;
out vec4 color;
#ifdef FUR
uniform int shells;
uniform float furLength;
uniform vec3 furSway;      // انجراف أطراف الوبر عكس الحركة
out vec3 oPos;             // موضع الجذر، منه تتوزع الشعيرات
out float shell;
#endif
void main() {
    vec4 p = model * vec4(aPos, 1.0);
    wNormal = normalize(mat3(model) * aNormal);
#ifdef FUR
    shell = float(gl_InstanceID) / float(max(shells - 1, 1));
    float len = furLength * aColor.a;
    vec3 dir = normalize(wNormal + vec3(0.0, -0.55, 0.0) * shell + furSway * shell);
    p.xyz += dir * len * shell;
    oPos = aPos;
#endif
    wPos = p.xyz;
    uv = aUv;
    color = aColor;
    gl_Position = viewProj * p;
}

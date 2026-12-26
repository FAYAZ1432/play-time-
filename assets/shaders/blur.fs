// تنعيم يحترم حدود العمق
in vec2 uv;
out vec4 outColor;
uniform sampler2D tex, tDepth;   // tDepth.g هو العمق الخطي
uniform vec2 dir;
void main() {
    float z = texture(tDepth, uv).g, w = 0.0;
    vec4 s = vec4(0.0);
    for (int i = -3; i <= 3; i++) {
        vec2 u = uv + dir * float(i);
        float dz = abs(texture(tDepth, u).g - z), k = exp(-float(i * i) * 0.16) * exp(-dz * dz * 14.0 / (0.05 + z * 0.12)) + 1e-5;
        s += texture(tex, u) * k;
        w += k;
    }
    outColor = s / w;
}

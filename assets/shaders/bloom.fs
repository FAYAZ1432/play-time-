in vec2 uv;
out vec3 outColor;
uniform sampler2D tex;
uniform vec2 texel;
uniform bool down, first;
void main() {
    vec3 s = vec3(0.0);
    if (down) {
        vec3 c = texture(tex, uv).rgb;
        vec3 a = texture(tex, uv + texel * vec2(-1, -1)).rgb, b = texture(tex, uv + texel * vec2(1, -1)).rgb;
        vec3 d = texture(tex, uv + texel * vec2(-1, 1)).rgb, e = texture(tex, uv + texel * vec2(1, 1)).rgb;
        if (first) {  // يمنع وميض النقاط الساطعة المفردة
            a /= 1.0 + max(a.r, max(a.g, a.b)) * 0.25; b /= 1.0 + max(b.r, max(b.g, b.b)) * 0.25; c /= 1.0 + max(c.r, max(c.g, c.b)) * 0.25;
            d /= 1.0 + max(d.r, max(d.g, d.b)) * 0.25; e /= 1.0 + max(e.r, max(e.g, e.b)) * 0.25;
        }
        s = c * 0.36 + (a + b + d + e) * 0.16;
    } else {
        for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++)
            s += texture(tex, uv + texel * vec2(x, y)).rgb * (x == 0 ? 2.0 : 1.0) * (y == 0 ? 2.0 : 1.0) / 16.0;
    }
    outColor = s;
}

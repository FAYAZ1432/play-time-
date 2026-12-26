// تنعيم الحواف ثم حدّة خفيفة
in vec2 uv;
out vec4 outColor;
uniform sampler2D tex;
uniform vec2 texel;
uniform float sharpen;
float luma(vec2 o) { return texture(tex, uv + o * texel).a; }
void main() {
    float m = texture(tex, uv).a, nw = luma(vec2(-1, -1)), ne = luma(vec2(1, -1)), sw = luma(vec2(-1, 1)), se = luma(vec2(1, 1));
    float lo = min(m, min(min(nw, ne), min(sw, se))), hi = max(m, max(max(nw, ne), max(sw, se)));
    vec3 col = texture(tex, uv).rgb;
    if (hi - lo > max(0.035, hi * 0.10)) {
        vec2 d = vec2(-((nw + ne) - (sw + se)), (nw + sw) - (ne + se));
        float red = max((nw + ne + sw + se) * 0.03125, 0.0078125);
        d = clamp(d / (min(abs(d.x), abs(d.y)) + red), -8.0, 8.0) * texel;
        vec3 a = 0.5 * (texture(tex, uv - d / 6.0).rgb + texture(tex, uv + d / 6.0).rgb);
        vec3 b = a * 0.5 + 0.25 * (texture(tex, uv - d * 0.5).rgb + texture(tex, uv + d * 0.5).rgb);
        float lb = dot(b, vec3(0.299, 0.587, 0.114));
        col = lb < lo || lb > hi ? a : b;
    } else if (sharpen > 0.0) {
        vec3 avg = 0.25 * (texture(tex, uv + vec2(texel.x, 0)).rgb + texture(tex, uv - vec2(texel.x, 0)).rgb + texture(tex, uv + vec2(0, texel.y)).rgb + texture(tex, uv - vec2(0, texel.y)).rgb);
        col = clamp(col + (col - avg) * sharpen, 0.0, 1.0);
    }
    outColor = vec4(col, 1.0);
}

// انعكاسات الأرضيات المبللة والأسطح الملساء من الصورة نفسها
#include "common.glsl"
in vec2 uv;
out vec4 outColor;
uniform sampler2D g0, g1, g2, gDepth, hdr;
uniform mat4 invViewProj, viewProj;
uniform vec3 camPos;
uniform int steps;
vec3 worldPos(vec2 u, float d) { vec4 p = invViewProj * vec4(vec3(u, d) * 2.0 - 1.0, 1.0); return p.xyz / p.w; }
void main() {
    outColor = vec4(0.0);
    float depth = texture(gDepth, uv).r, rough = texture(g2, uv).r;
    if (depth >= 1.0 || rough > 0.42) return;
    vec3 p = worldPos(uv, depth), n = normalize(texture(g1, uv).xyz * 2.0 - 1.0), v = normalize(p - camPos);
    vec3 r = reflect(v, n);
    float nv = max(dot(n, -v), 0.0), rnd = ign(gl_FragCoord.xy);
    r = normalize(r + (vec3(hash13(vec3(gl_FragCoord.xy, 1.0)), hash13(vec3(gl_FragCoord.xy, 2.0)), hash13(vec3(gl_FragCoord.xy, 3.0))) - 0.5) * rough * rough * 0.9);
    float t = 0.06 + rnd * 0.08, dt = 0.11;
    p += n * 0.012;
    for (int i = 0; i < steps; i++) {
        vec3 q = p + r * t;
        vec4 c = viewProj * vec4(q, 1.0);
        if (c.w <= 0.0) return;
        vec2 u = c.xy / c.w * 0.5 + 0.5;
        if (u.x < 0.0 || u.y < 0.0 || u.x > 1.0 || u.y > 1.0) return;
        float sd = texture(gDepth, u).r;
        float behind = distance(q, camPos) - distance(worldPos(u, sd), camPos);
        if (behind > 0.0 && behind < dt * 1.6 + 0.12) {
            // تضييق موضع التلامس
            float lo = t - dt, hi = t;
            for (int k = 0; k < 4; k++) {
                float m = 0.5 * (lo + hi);
                vec3 z = p + r * m;
                c = viewProj * vec4(z, 1.0);
                u = c.xy / c.w * 0.5 + 0.5;
                if (distance(z, camPos) > distance(worldPos(u, texture(gDepth, u).r), camPos)) hi = m; else lo = m;
            }
            float metal = texture(g2, uv).g;
            vec3 f0 = mix(vec3(0.04), toLinear(texture(g0, uv).rgb), metal);
            vec3 F = f0 + (1.0 - f0) * pow(1.0 - nv, 5.0) * (1.0 - rough);
            vec2 e = smoothstep(vec2(0.0), vec2(0.10), u) * (1.0 - smoothstep(vec2(0.90), vec2(1.0), u));
            float fade = e.x * e.y * (1.0 - smoothstep(0.22, 0.42, rough)) * (1.0 - smoothstep(6.0, 11.0, t));
            outColor = vec4(min(texture(hdr, u).rgb, vec3(12.0)) * F * fade, 1.0);
            return;
        }
        dt *= 1.07;
        t += dt;
    }
}

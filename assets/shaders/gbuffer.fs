#include "common.glsl"
in vec3 wPos;
in vec3 wNormal;
in vec2 uv;
in vec4 color;
layout(location = 0) out vec4 o0;  // اللون، ظل التلامس
layout(location = 1) out vec4 o1;  // الاتجاه، نوع السطح
layout(location = 2) out vec4 o2;  // الخشونة، المعدنية، التوهج، اللمعة الحية
uniform sampler2D tAlbedo, tNormal, tArm;
uniform vec3 tint, emissive, camPos;
uniform float uvScale, roughMul, metalMul, normalScale, wet, grime, rim, time;
uniform bool alphaTest, emissiveMap;

// توهج 0..32 محفوظ في 8 بت
float packGlow(float e) { return sqrt(clamp(e / 32.0, 0.0, 1.0)); }

vec3 perturb(vec3 n, vec2 st, vec2 t) {
    vec3 dp1 = dFdx(wPos), dp2 = dFdy(wPos);
    vec2 du1 = dFdx(st), du2 = dFdy(st);
    vec3 a = cross(dp2, n), b = cross(n, dp1);
    vec3 T = a * du1.x + b * du2.x, B = a * du1.y + b * du2.y;
    float m = max(dot(T, T), dot(B, B));
    if (m < 1e-20) return n;
    float s = inversesqrt(m);
    return normalize(T * s * t.x - B * s * t.y + n * sqrt(max(0.05, 1.0 - dot(t, t))));
}

void main() {
    vec3 n = normalize(gl_FrontFacing ? wNormal : -wNormal);
#ifdef DECAL
    vec4 d = texture(tAlbedo, uv);
    o0 = vec4(d.rgb * tint, d.a * color.a);
    o1 = vec4(0.0);
    o2 = vec4(0.0);
#else
    vec2 st = uv * uvScale;
    vec4 base = texture(tAlbedo, st);
    if (alphaTest && base.a < 0.45) discard;
    vec3 arm = texture(tArm, st).rgb;
    vec2 t = (texture(tNormal, st).rg * 2.0 - 1.0) * normalScale;
    vec3 albedo = base.rgb * tint;
    float rough = clamp(arm.g * roughMul, 0.05, 1.0), metal = arm.b * metalMul, ao = arm.r * color.r;

    if (grime > 0.0) {
        // تنويع واسع يكسر تكرار الخامة، واتساخ يتجمع عند الأطراف
        float big = fbm3(wPos * 0.55), fine = fbm3(wPos * 2.9 + 11.0);
        float edge = color.g * (0.45 + fine);
        float dirt = clamp((smoothstep(0.42, 0.78, big) * 0.55 + edge * 0.9) * grime, 0.0, 0.92);
        float streak = smoothstep(0.55, 0.85, noise3(vec3(wPos.x * 5.0 + wPos.z * 5.0, wPos.y * 0.45, wPos.z - wPos.x)));
        dirt = max(dirt, streak * 0.35 * grime * (1.0 - abs(n.y)));
        albedo *= mix(vec3(1.0), vec3(0.30, 0.26, 0.20), dirt);
        albedo *= 0.86 + 0.28 * fine;
        rough = mix(rough, 0.92, dirt * 0.7);
        metal *= 1.0 - dirt * 0.6;
    }
    if (wet > 0.0 && n.y > 0.7) {
        float m = fbm3(vec3(wPos.x * 0.42, 0.3, wPos.z * 0.42)) + color.b * 0.6;
        float damp = smoothstep(0.62 - wet * 0.30, 0.74 - wet * 0.30, m), pool = smoothstep(0.70 - wet * 0.30, 0.735 - wet * 0.30, m - arm.r * 0.02);
        albedo *= mix(1.0, 0.52, damp);
        rough = mix(rough, rough * 0.45, damp);
        rough = mix(rough, 0.045, pool);
        metal *= 1.0 - pool;
        vec2 rip = vec2(noise3(vec3(wPos.xz * 7.0, time * 0.7)), noise3(vec3(wPos.zx * 7.0 + 9.0, time * 0.7))) - 0.5;
        t = mix(t, rip * 0.035, pool);
        ao = mix(ao, 1.0, pool);
    }
    n = perturb(n, st, t);
    float glow = max(emissive.r, max(emissive.g, emissive.b));
    if (glow > 0.0) {
        if (emissiveMap) glow *= dot(base.rgb, vec3(0.34));
        else albedo = mix(albedo, pow(emissive / glow, vec3(1.0 / 2.2)) * mix(vec3(1.0), base.rgb, 0.4), smoothstep(0.0, 0.6, glow));
    }
    if (rim > 0.0) {
        float f = pow(1.0 - clamp(dot(n, normalize(camPos - wPos)), 0.0, 1.0), 2.2);
        glow += rim * (0.10 + f);
    }
    o0 = vec4(albedo, ao);
    o1 = vec4(n * 0.5 + 0.5, 0.0);
    o2 = vec4(rough, clamp(metal, 0.0, 1.0), packGlow(glow), 0.0);
#endif
}

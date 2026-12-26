// إضاءة مؤجلة: كل بكسل يجمع المصابيح القريبة وإضاءة الغرفة المرتدة
#include "scene.glsl"
in vec2 uv;
out vec3 outColor;
uniform sampler2D g0, g1, g2, gDepth, tAo;
uniform int shadowTaps;

vec3 brdf(vec3 n, vec3 v, vec3 l, vec3 albedo, vec3 f0, float rough, float metal, float wrap) {
    float nl = dot(n, l);
    float diffuse = clamp((nl + wrap) / (1.0 + wrap), 0.0, 1.0);
    if (diffuse <= 0.0) return vec3(0.0);
    nl = max(nl, 0.0);
    vec3 h = normalize(v + l);
    float nv = max(dot(n, v), 1e-3), nh = max(dot(n, h), 0.0), vh = max(dot(v, h), 0.0);
    float a = rough * rough, a2 = a * a, d = nh * nh * (a2 - 1.0) + 1.0;
    float D = a2 / (PI * d * d);
    float V = 0.5 / max(mix(2.0 * nl * nv, nl + nv, a), 1e-4);
    vec3 F = f0 + (1.0 - f0) * pow(1.0 - vh, 5.0);
    return albedo * (1.0 - metal) * (1.0 - F) / PI * diffuse + F * min(D * V, 60.0) * nl;
}

void main() {
    float depth = texture(gDepth, uv).r;
    if (depth >= 1.0) { outColor = vec3(0.0); return; }
    vec4 a = texture(g0, uv), b = texture(g1, uv), c = texture(g2, uv);
    vec3 p = worldPos(uv, depth), n = normalize(b.xyz * 2.0 - 1.0), v = normalize(camPos - p);
    vec3 albedo = toLinear(a.rgb);
    float rough = c.r, metal = c.g, glow = c.b * c.b * 32.0, fur = b.a;
    vec3 f0 = mix(vec3(0.04), albedo, metal);
    float ao = min(a.a, texture(tAo, uv).r), wrap = fur * 0.45;
    float rnd = ign(gl_FragCoord.xy);

    vec3 sum = vec3(0.0);
    for (int i = 0; i < lightCount; i++) {
        int k = lightIdx[i];
        vec3 d = lightPos[k].xyz - p;
        float dist = length(d);
        if (dist > lightPos[k].w) continue;
        vec3 l = d / dist;
        float f = lightFall(k, l, dist);
        if (f <= 0.0) continue;
        float nl = dot(n, l);
        if (nl < -wrap) continue;
        // مصدر له حجم: لمعة أعرض عند القرب
        float r = clamp(sqrt(rough * rough + lightCol[k].w / (2.0 * dist + 0.2) * 0.5), rough, 1.0);
        f *= tileShadow(k, p + n * (0.015 + 0.02 * dist * (1.0 - max(nl, 0.0)) * 0.5), rnd, shadowTaps);
        if (f > 0.0) sum += lightCol[k].rgb * f * brdf(n, v, l, albedo, f0, r, metal, wrap);
    }
    if (flashDir.w > 0.0) {
        vec3 d = flashPos.xyz - p;
        float dist = length(d);
        vec3 l = d / dist;
        float f = flashCookie(-l) * window(dist, flashPos.w) / (dist * dist * 0.30 + 2.4) * flashDir.w;
        if (f > 0.0 && dot(n, l) > -wrap) {
            f *= flashShadow(p + n * (0.01 + 0.004 * dist), rnd, shadowTaps + 2);
            sum += flashCol * f * brdf(n, v, l, albedo, f0, max(rough, 0.09), metal, wrap);
        }
    }
    vec3 away = p + n * 0.55 + v * 0.1;
    vec3 diffuse = ambientSH(away, n) * albedo * (1.0 - metal);
    float nv = max(dot(n, v), 0.0);
    vec4 r = rough * vec4(-1.0, -0.0275, -0.572, 0.022) + vec4(1.0, 0.0425, 1.04, -0.04);
    float a004 = min(r.x * r.x, exp2(-9.28 * nv)) * r.x + r.y;
    vec2 env = vec2(-1.04, 1.04) * a004 + r.zw;
    vec3 spec = ambientSH(away, reflect(-v, n)) * (f0 * env.x + env.y) * mix(0.55, 1.0, rough);
    sum += (diffuse + spec) * ao;
    sum += albedo * glow;
    outColor = min(sum, vec3(400.0));
}

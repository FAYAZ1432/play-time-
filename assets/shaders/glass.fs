// زجاج: انعكاس عند الحواف، ولمعات المصابيح، وغبار خفيف
#include "scene.glsl"
in vec3 wPos;
in vec3 wNormal;
in vec2 uv;
in vec4 color;
out vec4 outColor;
uniform sampler2D gDepth;
uniform vec3 tint, glow;
uniform float opacity;
uniform vec2 texel;
void main() {
    float scene = texture(gDepth, gl_FragCoord.xy * texel).r;
    if (gl_FragCoord.z > scene) discard;
    vec3 v = normalize(camPos - wPos), n = normalize(wNormal);
    if (dot(n, v) < 0.0) n = -n;
    float nv = clamp(dot(n, v), 0.0, 1.0), F = 0.04 + 0.96 * pow(1.0 - nv, 5.0);
    float dirt = smoothstep(0.35, 0.9, fbm3(wPos * vec3(3.0, 1.4, 3.0))) * 0.35 + 0.04;
    vec3 col = ambientSH(wPos + n * 0.4, reflect(-v, n)) * (F * 1.4 + 0.02), lit = ambientFlat(wPos);
    for (int i = 0; i < lightCount; i++) {
        int k = lightIdx[i];
        vec3 d = lightPos[k].xyz - wPos;
        float dist = length(d);
        if (dist > lightPos[k].w) continue;
        vec3 l = d / dist;
        float f = lightFall(k, l, dist);
        lit += lightCol[k].rgb * f * 0.08;
        col += min(lightCol[k].rgb * f * pow(clamp(dot(n, normalize(l + v)), 0.0, 1.0), 2600.0) * 14.0, vec3(2.5));
    }
    if (flashDir.w > 0.0) {
        vec3 l = normalize(flashPos.xyz - wPos);
        float dist = distance(flashPos.xyz, wPos), f = flashCookie(-l) * flashDir.w / (dist * dist * 0.30 + 2.4);
        lit += flashCol * f * 0.12;
        col += min(flashCol * f * pow(clamp(dot(n, normalize(l + v)), 0.0, 1.0), 6000.0) * 5.0, vec3(2.5));
    }
    lit = min(lit, vec3(0.7));      // قرب المصباح لا يصير الزجاج حليبيًا
    float a = clamp(opacity + dirt * 0.55 + F * 0.5, 0.0, 1.0);
    outColor = vec4(col + (toLinear(tint) * opacity + vec3(0.32, 0.30, 0.26) * dirt * 0.5) * lit + glow * (0.35 + 0.65 * (1.0 - nv)), a);
}

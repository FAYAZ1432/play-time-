#include "scene.glsl"
in vec2 uv;
in vec4 color;
in vec3 info;
in vec3 wPos;
out vec4 outColor;
uniform sampler2D gDepth;
uniform vec2 texel;
void main() {
    vec2 su = gl_FragCoord.xy * texel;
    float scene = distance(worldPos(su, texture(gDepth, su).r), camPos), me = distance(wPos, camPos);
    float soft = clamp((scene - me) / max(info.z, 0.001), 0.0, 1.0);
    if (soft <= 0.0) discard;
    float d = length(uv * 2.0 - 1.0);
    float a = info.y > 0.5 ? exp(-d * d * 4.5) - 0.011 : smoothstep(1.0, 0.1, d);
    a *= soft * color.a;
    if (a <= 0.001) discard;
    vec3 c = toLinear(color.rgb) * info.x;
    if (info.y > 0.5) { outColor = vec4(c * a, 0.0); return; }
    vec3 light = ambientFlat(wPos);
    if (flashDir.w > 0.0) {
        vec3 to = wPos - flashPos.xyz;
        float dist = length(to);
        light += flashCol * flashCookie(to / dist) * flashDir.w / (dist * dist * 0.30 + 2.4) * 0.16 * flashShadow(wPos, 0.0, 1);
    }
    outColor = vec4(c * light * a, a);
}

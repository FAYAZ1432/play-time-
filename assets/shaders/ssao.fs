#include "common.glsl"
in vec2 uv;
out vec2 outAo;  // الظل، العمق الخطي للتنعيم
uniform sampler2D gDepth, g1;
uniform mat4 invViewProj;
uniform vec3 camPos;
uniform float projScale;  // نصف ارتفاع الشاشة عند مسافة متر
uniform int samples;
vec3 worldPos(vec2 u) { vec4 p = invViewProj * vec4(vec3(u, texture(gDepth, u).r) * 2.0 - 1.0, 1.0); return p.xyz / p.w; }
void main() {
    if (texture(gDepth, uv).r >= 1.0) { outAo = vec2(1.0, 200.0); return; }
    vec3 p = worldPos(uv), n = normalize(texture(g1, uv).xyz * 2.0 - 1.0);
    float dist = distance(p, camPos), radius = 0.55, screen = clamp(radius * projScale / dist, 0.004, 0.16);
    p += n * (0.004 + dist * 0.0022);
    float rnd = ign(gl_FragCoord.xy), sum = 0.0;
    vec2 px = vec2(textureSize(gDepth, 0));
    for (int i = 0; i < samples; i++) {
        float r = (float(i) + rnd) / float(samples), t = (float(i) * 2.399963) + rnd * 6.2831853;
        vec2 u = uv + vec2(cos(t) * px.y / px.x, sin(t)) * r * r * screen + vec2(0.0);
        vec3 d = worldPos(u) - p;
        float dd = dot(d, d);
        sum += max(dot(d, n) - 0.012, 0.0) / (dd + 0.012) * max(0.0, 1.0 - dd / (radius * radius)) ;
    }
    float ao = clamp(1.0 - sum * 1.15 / float(samples) * 0.62, 0.0, 1.0);
    outAo = vec2(ao * ao, dist);
}

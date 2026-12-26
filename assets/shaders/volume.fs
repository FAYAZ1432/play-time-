// ضباب حجمي: أشعة الكشاف والمصابيح داخل الهواء
#include "scene.glsl"
in vec2 uv;
out vec4 outColor;  // الضوء المتناثر، ونفاذية الهواء
uniform sampler2D gDepth;
uniform int steps;
uniform float density, time;
void main() {
    float depth = texture(gDepth, uv).r;
    vec3 end = worldPos(uv, min(depth, 0.99999)), dir = end - camPos;
    float len = min(length(dir), 26.0);
    dir = normalize(dir);
    float dt = len / float(steps), rnd = ign(gl_FragCoord.xy + 17.0);
    vec3 sum = vec3(0.0);
    float T = 1.0;
    for (int i = 0; i < steps; i++) {
        float t = (float(i) + rnd) * dt;
        vec3 p = camPos + dir * t;
        float n = noise3(p * 0.9 + vec3(time * 0.09, -time * 0.03, time * 0.06));
        float dens = density * (0.45 + 1.1 * n) * (1.0 + 1.6 * exp(-max(p.y, 0.0) * 1.9));
        vec3 light = ambientFlat(p) * 0.45;
        for (int j = 0; j < lightCount; j++) {
            int k = lightIdx[j];
            vec3 d = lightPos[k].xyz - p;
            float dist = length(d);
            if (dist > lightPos[k].w) continue;
            float f = lightFall(k, d / dist, max(dist, 0.35));
            if (f > 0.002) light += lightCol[k].rgb * f * tileShadow(k, p, rnd, 1) * 0.06;
        }
        if (flashDir.w > 0.0) {
            vec3 d = flashPos.xyz - p;
            float dist = length(d);
            vec3 l = d / dist;
            float f = flashCookie(-l) * window(dist, flashPos.w) / (dist * dist * 0.30 + 2.4) * flashDir.w;
            if (f > 0.0) {
                float mu = dot(dir, -l), g = 0.45, hg = (1.0 - g * g) / pow(1.0 + g * g - 2.0 * g * mu, 1.5);
                light += flashCol * f * flashShadow(p, rnd, 1) * hg * 0.017;
            }
        }
        float a = 1.0 - exp(-dens * dt);
        sum += T * a * light;
        T *= 1.0 - a;
    }
    outColor = vec4(sum, T);
}

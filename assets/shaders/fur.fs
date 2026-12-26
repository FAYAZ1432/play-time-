#include "common.glsl"
in vec3 wPos;
in vec3 wNormal;
in vec2 uv;
in vec4 color;
in vec3 oPos;
in float shell;
layout(location = 0) out vec4 o0;
layout(location = 1) out vec4 o1;
layout(location = 2) out vec4 o2;
uniform float furDensity, wound;   // wound: ومضة الصعق
uniform vec3 furRoot, furTip, furHighlight, furSkin;
void main() {
    vec3 n = normalize(wNormal);
    vec3 q = oPos * furDensity, cell = floor(q), f = fract(q) - 0.5;
    f -= n * dot(f, n);
    float h = hash13(cell + 3.0), clump = noise3(oPos * 9.0), patchy = noise3(oPos * 3.1 + 5.0);
    float tall = mix(0.45, 1.0, h) * mix(0.55, 1.0, clump);
    // الشعرة تستدق نحو طرفها، والقشرة الأولى مصمتة
    if (shell > 0.0 && (color.a < 0.03 || shell > tall || length(f) > 0.62 * (1.0 - shell / tall * 0.8))) discard;
    float t = shell;
    vec3 c = mix(furRoot, furTip, t * (0.55 + 0.6 * h));
    c = mix(c, furHighlight, smoothstep(0.55, 0.8, patchy) * t * 0.75);
    c *= 0.72 + 0.5 * hash13(cell + 17.0);
    c *= 1.0 - 0.45 * smoothstep(0.5, 0.75, noise3(oPos * 2.3 + 31.0));  // بقع متسخة
    vec3 lean = normalize(n + (vec3(hash13(cell), hash13(cell + 5.0), hash13(cell + 9.0)) - 0.5) * 0.9 * t);
    float bare = shell > 0.0 ? 0.0 : color.g * step(0.001, furSkin.r);
    if (bare > 0.0) {      // جلد رطب بعروق وثنيات
        float big = noise3(oPos * 11.0), fine = noise3(oPos * 42.0), pore = noise3(oPos * 135.0);
        float crease = 1.0 - smoothstep(0.0, 0.16, abs(noise3(oPos * vec3(58.0, 30.0, 58.0) + 21.0) - 0.5));
        float vein = 1.0 - smoothstep(0.0, 0.055, abs(noise3(oPos * 17.0 + 9.0) - 0.5));
        float h0 = big * 0.018 + fine * 0.0190 + pore * 0.0080 + vein * 0.0100 - crease * 0.0075;
        vec3 dx = dFdx(wPos), dy = dFdy(wPos), r1 = cross(dy, n), r2 = cross(n, dx);
        float det = dot(dx, r1);
        vec3 g = sign(det) * (dFdx(h0) * r1 + dFdy(h0) * r2);
        vec3 bn = normalize(abs(det) * n - clamp(g, -abs(det) * 1.6, abs(det) * 1.6));
        vec3 s = furSkin * mix(0.30, 1.25, smoothstep(0.25, 0.8, big)) * mix(0.55, 1.15, fine) * (1.0 - 0.55 * crease) * mix(0.75, 1.2, pore);
        s = mix(s, vec3(0.035, 0.026, 0.030), smoothstep(0.48, 0.70, noise3(oPos * 5.0 + 13.0) * 0.7 + fine * 0.3) * 0.75);
        s = mix(s, furSkin * vec3(0.45, 0.25, 0.45), vein * 0.5);
        o0 = vec4(mix(c, s, bare), color.r);
        o1 = vec4(normalize(mix(lean, bn, bare)) * 0.5 + 0.5, 1.0);
        o2 = vec4(mix(0.62, 0.40 + 0.35 * fine, bare), 0.0, sqrt(wound * 0.02), 0.0);
        return;
    }
    o0 = vec4(c, mix(0.22, 1.0, smoothstep(0.0, 0.75, t)) * color.r);
    o1 = vec4(lean * 0.5 + 0.5, 1.0);
    o2 = vec4(0.62, 0.0, sqrt(wound * t * 0.05), 0.0);
}

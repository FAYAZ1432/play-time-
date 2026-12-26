// الصورة النهائية: الضباب والتوهج وتدرج الألوان وعيوب العدسة
#include "common.glsl"
in vec2 uv;
out vec4 outColor;
uniform sampler2D hdr, tVolume, tBloom, tSsr;
uniform float exposure, aberration, vignette, grain, time, danger, fade, stun;
uniform vec2 shake;

vec3 scene(vec2 u) {
    vec4 v = texture(tVolume, u);
    return (texture(hdr, u).rgb + texture(tSsr, u).rgb) * v.a + v.rgb;
}
vec3 aces(vec3 x) {
    const mat3 I = mat3(0.59719, 0.07600, 0.02840, 0.35458, 0.90834, 0.13383, 0.04823, 0.01566, 0.83777);
    const mat3 O = mat3(1.60475, -0.10208, -0.00327, -0.53108, 1.10813, -0.07276, -0.07367, -0.00605, 1.07602);
    x = I * x;
    x = (x * (x + 0.0245786) - 0.000090537) / (x * (0.983729 * x + 0.4329510) + 0.238081);
    return clamp(O * x, 0.0, 1.0);
}
void main() {
    vec2 c = uv - 0.5, u = uv + shake;
    float r2 = dot(c, c);
    u += c * r2 * 0.015;
    vec2 off = c * (0.0016 + aberration * 0.014) * (0.25 + r2 * 3.0);
    vec3 col = vec3(scene(u + off).r, scene(u).g, scene(u - off).b);
    col += texture(tBloom, u).rgb * 0.075;
    col *= exposure;
    // ظلال مائلة للأزرق المخضر وإضاءات دافئة قليلًا
    float l = dot(col, vec3(0.2126, 0.7152, 0.0722));
    col = mix(col * vec3(0.90, 1.0, 1.06), col * vec3(1.04, 1.0, 0.95), smoothstep(0.02, 0.6, l));
    col = mix(col, vec3(l) * vec3(1.25, 0.62, 0.55), danger * 0.30);
    col += vec3(0.35, 0.6, 1.0) * stun;
    col = aces(col * 1.5);
    col *= 1.0 - (vignette + danger * 0.35) * smoothstep(0.12, 0.75, r2 * 1.7);
    col = pow(col, vec3(1.0 / 2.2));
    col = mix(col, col * col * (3.0 - 2.0 * col), 0.28);  // تباين خفيف
    col += (hash12(gl_FragCoord.xy + fract(time) * 517.0) - 0.5) * grain * (1.0 - 0.6 * l);
    col *= fade;
    outColor = vec4(col, dot(col, vec3(0.299, 0.587, 0.114)));
}

// بيانات المشهد: العمق، والمصابيح، وظلالها، والإضاءة غير المباشرة المخبوزة
#include "common.glsl"
const int MAX_LIGHTS = 24;
uniform vec4 lightPos[MAX_LIGHTS];   // xyz، المدى
uniform vec4 lightCol[MAX_LIGHTS];   // rgb، نصف قطر المصدر
uniform vec4 lightDir[MAX_LIGHTS];   // الاتجاه، جيب تمام الزاوية الخارجية (-1 لمصباح في كل الاتجاهات)
uniform vec4 lightAux[MAX_LIGHTS];   // جيب تمام الزاوية الداخلية، رقم بلاطة الظل (-1 بلا ظل)، زاوية دوران المنارة، -
uniform mat4 lightMat[MAX_LIGHTS];
uniform int lightIdx[MAX_LIGHTS];
uniform int lightCount;
uniform sampler2DShadow shadowAtlas;
uniform float atlasTiles;            // عدد البلاطات في الصف
uniform float atlasTexel;            // حجم التكسل داخل البلاطة

uniform vec4 flashPos;               // xyz، المدى
uniform vec4 flashDir;               // الاتجاه، الشدة (0 = مطفأ)
uniform vec3 flashCol;
uniform mat4 flashMat;
uniform sampler2DShadow flashMap;
uniform float flashTexel;

uniform sampler3D shR, shG, shB;
uniform vec3 probeOrigin, probeScale;  // uvw = (p - origin) * scale
uniform vec3 ambientFloor;

uniform mat4 invViewProj;
uniform vec3 camPos;

vec3 worldPos(vec2 uv, float depth) {
    vec4 p = invViewProj * vec4(vec3(uv, depth) * 2.0 - 1.0, 1.0);
    return p.xyz / p.w;
}
vec3 ambientSH(vec3 p, vec3 n) {
    vec3 u = (p - probeOrigin) * probeScale;
    vec4 r = texture(shR, u), g = texture(shG, u), b = texture(shB, u);
    vec3 e = vec3(r.x + dot(r.yzw, n), g.x + dot(g.yzw, n), b.x + dot(b.yzw, n));
    return max(e, vec3(r.x, g.x, b.x) * 0.12) + ambientFloor;
}
vec3 ambientFlat(vec3 p) {
    vec3 u = (p - probeOrigin) * probeScale;
    return vec3(texture(shR, u).x, texture(shG, u).x, texture(shB, u).x) + ambientFloor;
}

float tileShadow(int l, vec3 p, float rnd, int taps) {
    float tile = lightAux[l].y;
    if (tile < 0.0) return 1.0;
    vec4 c = lightMat[l] * vec4(p, 1.0);
    if (c.w <= 0.0) return 0.0;
    vec3 s = c.xyz / c.w * 0.5 + 0.5;
    vec2 cell = vec2(mod(tile, atlasTiles), floor(tile / atlasTiles));
    float sum = 0.0, a = rnd * 6.2831853;
    float spread = 1.7 * atlasTexel;
    for (int i = 0; i < taps; i++) {
        float r = sqrt((float(i) + 0.5) / float(taps)) * spread, t = a + float(i) * 2.399963;
        vec2 u = clamp(s.xy + vec2(cos(t), sin(t)) * r, atlasTexel, 1.0 - atlasTexel);
        sum += texture(shadowAtlas, vec3((cell + u) / atlasTiles, s.z));
    }
    return sum / float(taps);
}
float flashShadow(vec3 p, float rnd, int taps) {
    vec4 c = flashMat * vec4(p, 1.0);
    if (c.w <= 0.0) return 0.0;
    vec3 s = c.xyz / c.w * 0.5 + 0.5;
    float sum = 0.0, a = rnd * 6.2831853;
    for (int i = 0; i < taps; i++) {
        float r = sqrt((float(i) + 0.5) / float(taps)) * flashTexel * 2.0, t = a + float(i) * 2.399963;
        sum += texture(flashMap, vec3(s.xy + vec2(cos(t), sin(t)) * r, s.z));
    }
    return sum / float(taps);
}
// بقعة ساطعة في الوسط وحلقات خفيفة كعدسة كشاف حقيقي
float flashCookie(vec3 dir) {
    float c = dot(dir, flashDir.xyz);
    float ang = acos(clamp(c, -1.0, 1.0)) / 0.52;
    if (ang >= 1.0) return 0.0;
    float hot = exp(-ang * ang * 9.0), body = 1.0 - smoothstep(0.55, 1.0, ang);
    float ring = 0.12 * exp(-pow((ang - 0.62) * 11.0, 2.0)) - 0.07 * exp(-pow((ang - 0.4) * 9.0, 2.0));
    return hot * 1.1 + body * 0.34 + ring * body;
}
float window(float d, float range) { float x = d / range; x *= x; x = clamp(1.0 - x * x, 0.0, 1.0); return x * x; }
// شدة المصباح عند نقطة، بلا ظل
float lightFall(int l, vec3 toL, float d) {
    float f = window(d, lightPos[l].w) / (d * d + 0.08);
    float outer = lightDir[l].w;
    if (outer > -0.99) f *= smoothstep(outer, lightAux[l].x, dot(-toL, lightDir[l].xyz));
    if (lightAux[l].z > 0.0) {  // منارة إنذار تدور
        float az = atan(-toL.z, -toL.x) - lightAux[l].z;
        f *= 0.05 + pow(max(cos(az), 0.0), 6.0) + pow(max(-cos(az), 0.0), 6.0);
    }
    return f;
}

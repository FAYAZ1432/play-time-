// نماذج الجناح السادس: أجنة وإسفنج ولاسعات ومقاطع أجسام.
#include <functional>
#include "Sculptor.h"
#include "Specimens.h"

namespace {
Material3 lit(Vector3 c, float glow) { Material3 m = matte(c, 0.35f); m.emissive = c * glow; return m; }
Material3 sheet(Vector3 c, float glow) { Material3 m = jelly(c, glow); m.twoSided = true; return m; }
void foot(Sculptor& s, float h, float r = 0.08f) {
    Geo g;
    g.cylinder({0, 0, 0}, {0, h, 0}, 0.008f, 0.008f, 10);
    g.cylinder({0, 0, 0}, {0, 0.010f, 0}, r, r * 0.93f, 28);
    Material3 m = matte({0.35f, 0.33f, 0.30f}, 0.35f);
    m.metal = 0.9f;
    s.part(g, m);
}
// نقاط موزعة على كرة
std::vector<Vector4> skinBalls(Vector3 c, float r, int n, float q, const std::function<bool(Vector3)>& keep) {
    std::vector<Vector4> v;
    for (int k = 0; k < n; k++) { const float y = 1 - 2 * (k + 0.5f) / n, h = sqrtf(1 - y * y), a = k * 2.39996f; const Vector3 d = {cosf(a) * h, y, sinf(a) * h}; if (keep(d)) v.push_back({c.x + d.x * r, c.y + d.y * r, c.z + d.z * r, q}); }
    return v;
}
void tentacles(Geo& g, Vector3 c, float r0, float r1, int n, float len, float w, float up) {
    for (int k = 0; k < n; k++) {
        const float a = k * 2 * PI / n + 0.3f * sinf(k * 3.0f);
        std::vector<Vector3> p;
        for (int i = 0; i <= 10; i++) { const float t = i / 10.0f; const float r = r0 + (r1 - r0) * sinf(t * 1.7f); p.push_back(c + Vector3{cosf(a + 0.25f * sinf(t * 5 + k)) * r, up * len * t + 0.012f * sinf(t * 8 + k), sinf(a + 0.25f * sinf(t * 5 + k)) * r}); }
        g.tube(p, w, 7);
        g.sphere(p.back(), w * 1.25f, 8, 6);
    }
}
}  // namespace

void addAnimals(World& w) {
    Sculptor s{w, {}};
    // إسفنج أنبوبي
    {
        const Vector4 t[] = {{0, 0.30f, 0, 0.050f}, {0.09f, 0.21f, 0.02f, 0.042f}, {-0.09f, 0.24f, 0.01f, 0.044f}, {0.03f, 0.15f, 0.09f, 0.036f}, {-0.05f, 0.13f, -0.08f, 0.036f}, {0.13f, 0.11f, 0.07f, 0.030f}};
        auto f = [t](Vector3 p) {
            float d = ellipsoid(p, {0, 0, 0}, {0.16f, 0.03f, 0.13f});
            for (const Vector4& q : t) d = smin(d, capsule(p, {q.x * 0.6f, 0.02f, q.z * 0.6f}, {q.x, q.y, q.z}, q.w * 0.8f, q.w), 0.02f);
            for (const Vector4& q : t) d = smax(d, -capsule(p, {q.x, q.y - 0.03f, q.z}, {q.x, q.y + 0.10f, q.z}, q.w * 0.5f, q.w * 0.62f), 0.008f);
            return d + 0.0045f * smooth(0.3f, 0.9f, sinf(p.x * 170) * sinf(p.y * 170) * sinf(p.z * 170 + 1)) + noise(p * 60) * 0.002f;
        };
        s.part(sdf::mesh(f, {-0.2f, -0.01f, -0.18f}, {0.2f, 0.37f, 0.18f}, 0.0066f), matte({0.88f, 0.58f, 0.14f}, 0.85f, 0.3f));
        s.done("z_sponge");
    }
    // قنديل بحر
    {
        Geo bell, inner, t, arms;
        std::vector<Vector2> p;
        for (int i = 0; i <= 14; i++) { const float a = i / 14.0f * PI * 0.56f; p.push_back({0.125f * sinf(a) , 0.27f + 0.085f * cosf(a)}); }
        for (int i = 14; i >= 0; i--) { const float a = i / 14.0f * PI * 0.56f; p.push_back({0.112f * sinf(a), 0.255f + 0.072f * cosf(a)}); }
        std::reverse(p.begin(), p.end());
        bell.lathe(p, 48);
        for (Vertex& v : bell.v) { const float a = atan2f(v.pos.z, v.pos.x), k = sat((0.30f - v.pos.y) * 18); v.pos.x *= 1 + 0.05f * cosf(a * 16) * k; v.pos.z *= 1 + 0.05f * cosf(a * 16) * k; }
        s.part(bell, sheet({0.56f, 0.62f, 0.95f}, 0.35f));
        for (int k = 0; k < 4; k++) { Geo r; r.torus(0.026f, 0.0075f, 8, 22); inner.add(r, MatrixTranslate(cosf(k * PI / 2 + 0.4f) * 0.042f, 0.318f, sinf(k * PI / 2 + 0.4f) * 0.042f)); }
        s.part(inner, lit({1.0f, 0.46f, 0.66f}, 0.9f));
        for (int k = 0; k < 30; k++) { const float a = k * 2 * PI / 30; std::vector<Vector3> q; for (int i = 0; i <= 12; i++) { const float u = i / 12.0f; q.push_back({cosf(a) * (0.120f + 0.012f * sinf(u * 6 + k)), 0.255f - 0.25f * u * (0.7f + 0.3f * sinf(k * 1.9f)), sinf(a) * (0.120f + 0.012f * cosf(u * 7 + k))}); } t.tube(q, 0.0018f, 5); }
        s.part(t, lit({0.70f, 0.76f, 1.0f}, 0.4f));
        for (int k = 0; k < 4; k++) { const float a = k * PI / 2; std::vector<Vector3> q; for (int i = 0; i <= 16; i++) { const float u = i / 16.0f; q.push_back({cosf(a) * (0.02f + 0.03f * u) + 0.014f * sinf(u * 18 + k), 0.27f - 0.22f * u, sinf(a) * (0.02f + 0.03f * u) + 0.014f * cosf(u * 16)}); } arms.tube(q, 0.0085f, 7); }
        s.part(arms, lit({0.95f, 0.66f, 0.80f}, 0.3f));
        s.done("z_jelly");
    }
    // شقائق النعمان
    {
        Geo body, t, tips;
        body.lathe({{0.10f, 0}, {0.085f, 0.02f}, {0.072f, 0.08f}, {0.085f, 0.13f}, {0.095f, 0.145f}, {0.05f, 0.150f}, {0, 0.140f}}, 40);
        s.part(body, jelly({0.60f, 0.18f, 0.20f}));
        tentacles(t, {0, 0.142f, 0}, 0.075f, 0.150f, 30, 0.10f, 0.0082f, 1);
        tentacles(t, {0, 0.144f, 0}, 0.050f, 0.090f, 20, 0.14f, 0.0082f, 1);
        tentacles(t, {0, 0.144f, 0}, 0.025f, 0.040f, 10, 0.15f, 0.0082f, 1);
        s.part(t, sheet({0.92f, 0.46f, 0.40f}, 0.12f));
        s.done("z_anemone");
    }
    // الطوران: بوليب وميدوزي متجاوران
    {
        Geo a, t, b;
        a.lathe({{0.045f, 0}, {0.034f, 0.02f}, {0.030f, 0.12f}, {0.044f, 0.17f}, {0.02f, 0.180f}, {0, 0.17f}}, 28);
        Geo pa; pa.add(a, MatrixTranslate(-0.10f, 0, 0)); s.part(pa, jelly({0.36f, 0.66f, 0.60f}, 0.05f));
        tentacles(t, {-0.10f, 0.172f, 0}, 0.034f, 0.085f, 12, 0.10f, 0.0058f, 1);
        s.part(t, sheet({0.50f, 0.82f, 0.74f}, 0.15f));
        std::vector<Vector2> p = {{0, 0.012f}, {0.062f, 0.0f}, {0.074f, 0.004f}}; for (int i = 0; i <= 9; i++) { const float q = i / 9.0f * PI / 2; p.push_back({0.074f * cosf(q), 0.008f + 0.056f * sinf(q)}); }
        b.lathe(p, 36); Geo pb; pb.add(b, MatrixTranslate(0.10f, 0.22f, 0)); s.part(pb, sheet({0.62f, 0.56f, 0.95f}, 0.3f));
        Geo u; tentacles(u, {0.10f, 0.222f, 0}, 0.066f, 0.078f, 14, 0.13f, 0.0042f, -1); s.part(u, lit({0.80f, 0.74f, 1.0f}, 0.3f));
        Geo f; f.cylinder({0.10f, 0, 0}, {0.10f, 0.22f, 0}, 0.004f, 0.004f, 8); f.cylinder({0.10f, 0, 0}, {0.10f, 0.008f, 0}, 0.04f, 0.036f, 20); s.part(f, matte({0.4f, 0.38f, 0.34f}, 0.4f));
        s.done("z_forms");
    }
    // هيدرا مقطوعة تظهر تجويفها
    {
        auto f = [](Vector3 p) { float d = capsule(p, {0, 0.03f, 0}, {0, 0.22f, 0}, 0.045f, 0.060f); const float in = capsule(p, {0, 0.05f, 0}, {0, 0.30f, 0}, 0.026f, 0.038f); d = smax(d, -in, 0.004f); d = smin(d, ellipsoid(p, {0, 0.008f, 0}, {0.07f, 0.014f, 0.07f}), 0.02f); return smax(d, p.z - 0.004f - (p.y < 0.03f ? 1.0f : 0.0f), 0.002f); };
        s.part(sdf::mesh(f, {-0.09f, 0, -0.08f}, {0.09f, 0.30f, 0.08f}, 0.0058f), matte({0.22f, 0.56f, 0.44f}, 0.3f, 0.5f));
        auto g = [](Vector3 p) { return smax(fabsf(capsule(p, {0, 0.05f, 0}, {0, 0.24f, 0}, 0.029f, 0.041f)) - 0.004f, smax(p.z - 0.006f, p.y - 0.25f, 0.002f), 0.002f); };
        s.part(sdf::mesh(g, {-0.07f, 0, -0.07f}, {0.07f, 0.29f, 0.07f}, 0.0052f), matte({0.92f, 0.62f, 0.24f}, 0.3f, 0.4f));
        Geo t; tentacles(t, {0, 0.262f, -0.005f}, 0.046f, 0.130f, 9, 0.10f, 0.0085f, 1); s.part(t, sheet({0.34f, 0.72f, 0.56f}, 0.08f));
        s.done("z_hydra");
    }
    // خلية لاسعة: واحدة مشحونة وأخرى انطلقت
    {
        for (float x : {-0.085f, 0.085f}) { auto f = [x](Vector3 p) { const Vector3 c = {x, 0.11f, 0}; const float o = ellipsoid(p, c, {0.066f, 0.095f, 0.06f}); return smax(smax(o, -(o + 0.009f), 0.003f), p.z - 0.012f, 0.004f); }; s.part(sdf::mesh(f, {x - 0.08f, 0, -0.07f}, {x + 0.08f, 0.22f, 0.07f}, 0.0058f), matte({0.72f, 0.46f, 0.62f}, 0.35f, 0.4f)); }
        Geo coil, line, barb; std::vector<Vector3> q; for (int i = 0; i <= 90; i++) { const float t = i / 90.0f; q.push_back({-0.085f + 0.034f * cosf(t * 38) * (0.6f + 0.4f * sinf(t * PI)), 0.05f + 0.11f * t, 0.026f * sinf(t * 38) - 0.012f}); } coil.tube(q, 0.0052f, 7); s.part(coil, lit({0.95f, 0.85f, 0.30f}, 0.35f));
        q.clear(); for (int i = 0; i <= 50; i++) { const float t = i / 50.0f; q.push_back({0.085f + 0.05f * sinf(t * 7) * t, 0.18f + 0.17f * t, 0.03f * sinf(t * 9) * t}); } line.tube(q, 0.0042f, 7); for (int i = 2; i < 18; i += 3) for (float sd : {-1.0f, 1.0f}) barb.cylinder(q[i], q[i] + Vector3{sd * 0.016f, -0.014f, 0}, 0.0028f, 0.0004f, 5);
        s.part(line, lit({0.95f, 0.85f, 0.30f}, 0.35f)); s.part(barb, matte({0.92f, 0.88f, 0.80f}, 0.2f)); s.part(balls({{-0.085f, 0.035f, 0.0f, 0.017f}, {0.085f, 0.06f, 0.0f, 0.017f}}), matte({0.42f, 0.16f, 0.40f}));
        Geo tr; tr.cylinder({-0.125f, 0.20f, 0.01f}, {-0.135f, 0.25f, 0.02f}, 0.0035f, 0.001f, 6); s.part(tr, matte({0.9f, 0.8f, 0.8f}));
        s.done("z_sting");
    }
    // مراحل التكوين: لاقحة وخليتان وكرة وبلاستيولا مقطوعة
    {
        s.part(balls({{-0.15f, 0.055f, 0, 0.050f}, {-0.040f, 0.055f, 0, 0.036f}, {0.004f, 0.055f, 0, 0.036f}}), jelly({0.86f, 0.62f, 0.46f}, 0.05f));
        s.part(balls({{-0.15f, 0.06f, 0.036f, 0.018f}, {-0.040f, 0.058f, 0.026f, 0.013f}, {0.004f, 0.058f, 0.026f, 0.013f}}), matte({0.50f, 0.14f, 0.20f}));
        s.part(balls(skinBalls({0.115f, 0.058f, 0}, 0.032f, 16, 0.0205f, [](Vector3) { return true; })), jelly({0.86f, 0.62f, 0.46f}, 0.05f));
        s.done("z_stages");
        s.part(balls(skinBalls({-0.09f, 0.10f, 0}, 0.072f, 190, 0.0105f, [](Vector3 d) { return d.z < 0.25f; })), jelly({0.30f, 0.52f, 0.86f}, 0.06f));
        s.part(balls(skinBalls({0.09f, 0.10f, 0}, 0.074f, 190, 0.0105f, [](Vector3 d) { return d.z < 0.25f && d.y > -0.86f; })), jelly({0.30f, 0.52f, 0.86f}, 0.06f));
        s.part(balls(skinBalls({0.09f, 0.085f, 0}, 0.038f, 70, 0.0090f, [](Vector3 d) { return d.z < 0.3f && d.y > -0.7f; })), jelly({0.92f, 0.66f, 0.24f}, 0.06f));
        s.part(balls({{0.142f, 0.10f, 0.005f, 0.010f}, {0.143f, 0.085f, 0.005f, 0.010f}, {0.038f, 0.10f, 0.005f, 0.010f}, {0.037f, 0.085f, 0.005f, 0.010f}}), jelly({0.86f, 0.22f, 0.26f}, 0.1f));
        s.done("z_gast");
    }
    // ثلاثة مقاطع: حقيقي وكاذب وعديم التجويف
    {
        const Vector3 blue = {0.26f, 0.48f, 0.84f}, rd = {0.80f, 0.22f, 0.24f}, yl = {0.92f, 0.68f, 0.24f};
        auto disc = [&](Vector3 o, float r0, float r1, float fl, Vector3 c, float z) { Geo g, q; g.lathe({{r0, -0.012f}, {r1, -0.012f}, {r1, 0.012f}, {r0, 0.012f}, {r0, -0.012f}}, 40); for (Vertex& v : g.v) v.pos.z *= fl; q.add(g, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(o.x, o.y, o.z + z))); s.part(q, matte(c, 0.4f, 0.3f)); };
        const Vector3 A = {-0.11f, 0.08f, 0}, B = {0.11f, 0.08f, 0}, C = {0, 0.225f, 0};
        disc(A, 0.062f, 0.075f, 1, blue, 0); disc(A, 0.050f, 0.062f, 1, rd, 0); disc(A, 0.024f, 0.032f, 1, rd, 0); disc(A, 0.012f, 0.024f, 1, yl, 0);
        disc(B, 0.062f, 0.075f, 1, blue, 0); disc(B, 0.048f, 0.062f, 1, rd, 0); disc(B, 0.012f, 0.026f, 1, yl, 0);
        disc(C, 0.085f, 0.100f, 0.62f, blue, 0); disc(C, 0.026f, 0.085f, 0.62f, rd, 0); disc(C, 0.012f, 0.026f, 0.62f, yl, 0.002f);
        Geo st; for (const Vector3& o : {A, B}) st.cylinder({o.x, 0, 0}, {o.x, 0.01f, 0}, 0.05f, 0.05f, 20); st.cylinder({0, 0, -0.01f}, {0, 0.17f, -0.01f}, 0.004f, 0.004f, 8); s.part(st, matte({0.4f, 0.38f, 0.34f}, 0.4f));
        s.done("z_cavity");
    }
    // عقرب
    {
        auto f = [](Vector3 p) {
            float d = ellipsoid(p, {0, 0.045f, 0.03f}, {0.034f, 0.020f, 0.042f});
            for (int k = 0; k < 6; k++) d = smin(d, ellipsoid(p, {0, 0.045f, -0.015f - k * 0.017f}, {0.033f - k * 0.002f, 0.019f, 0.0115f}), 0.004f);
            Vector3 a = {0, 0.047f, -0.115f};
            const Vector3 t[] = {{0, 0.060f, -0.150f}, {0, 0.092f, -0.172f}, {0, 0.128f, -0.170f}, {0, 0.156f, -0.146f}, {0, 0.166f, -0.112f}};
            for (int k = 0; k < 5; k++) { d = smin(d, capsule(p, Vector3Lerp(a, t[k], 0.12f), Vector3Lerp(a, t[k], 0.88f), 0.0135f, 0.0145f), 0.005f); a = t[k]; }
            d = smin(d, Vector3Distance(p, {0, 0.166f, -0.098f}) - 0.016f, 0.006f); d = smin(d, capsule(p, {0, 0.164f, -0.088f}, {0, 0.142f, -0.066f}, 0.008f, 0.0012f), 0.004f);
            const Vector3 q = {fabsf(p.x), p.y, p.z};
            d = smin(d, capsule(q, {0.026f, 0.045f, 0.055f}, {0.082f, 0.052f, 0.082f}, 0.0085f, 0.0095f), 0.006f); d = smin(d, capsule(q, {0.082f, 0.052f, 0.082f}, {0.070f, 0.052f, 0.128f}, 0.010f, 0.012f), 0.006f); d = smin(d, ellipsoid(q, {0.062f, 0.052f, 0.150f}, {0.018f, 0.015f, 0.026f}), 0.006f);
            d = smin(d, capsule(q, {0.052f, 0.052f, 0.165f}, {0.036f, 0.052f, 0.200f}, 0.008f, 0.002f), 0.005f); d = smin(d, capsule(q, {0.072f, 0.052f, 0.165f}, {0.050f, 0.052f, 0.206f}, 0.007f, 0.002f), 0.005f);
            for (int k = 0; k < 4; k++) { const float z = 0.045f - k * 0.024f, o = 0.03f - k * 0.030f; d = smin(d, capsule(q, {0.028f, 0.042f, z}, {0.075f, 0.066f, z + o * 0.6f}, 0.0058f, 0.005f), 0.004f); d = smin(d, capsule(q, {0.075f, 0.066f, z + o * 0.6f}, {0.115f, 0.004f, z + o * 1.5f}, 0.005f, 0.0022f), 0.003f); }
            return d;
        };
        s.part(sdf::mesh(f, {-0.14f, -0.005f, -0.20f}, {0.14f, 0.20f, 0.23f}, 0.0052f), matte({0.58f, 0.38f, 0.10f}, 0.28f, 0.4f));
        s.part(balls({{0.008f, 0.064f, 0.050f, 0.0036f}, {-0.008f, 0.064f, 0.050f, 0.0036f}}), matte({0.01f, 0.01f, 0.01f}, 0.05f)); s.done("z_scorp");
    }
    // طائر الطنان
    {
        auto f = [](Vector3 p) { p.y -= 0.17f; float d = capsule(p, {0, -0.025f, -0.02f}, {0, 0.022f, 0.02f}, 0.027f, 0.030f); d = smin(d, Vector3Distance(p, {0, 0.060f, 0.040f}) - 0.024f, 0.02f); d = smin(d, sdf::box(p, {0, -0.085f, -0.055f}, {0.020f, 0.045f, 0.0035f}, 0.003f), 0.02f); return d + noise(p * 90) * 0.0016f; };
        s.part(sdf::mesh(f, {-0.05f, 0.02f, -0.09f}, {0.05f, 0.29f, 0.09f}, 0.0050f), matte({0.08f, 0.50f, 0.30f}, 0.22f, 0.8f));
        Geo beak; beak.cylinder({0, 0.232f, 0.060f}, {0, 0.240f, 0.150f}, 0.0040f, 0.0010f, 8); beak.sphere({0.0205f, 0.238f, 0.050f}, 0.0050f, 10, 8); beak.sphere({-0.0205f, 0.238f, 0.050f}, 0.0050f, 10, 8); s.part(beak, matte({0.02f, 0.02f, 0.025f}, 0.15f));
        Geo wg; for (float sd : {-1.0f, 1.0f}) for (int k = 0; k < 9; k++) { const float a = 0.10f + k * 0.13f, l = 0.17f - k * 0.011f; const Vector3 o = {sd * 0.022f, 0.195f, 0.0f}, e = o + Vector3{sd * cosf(a) * l, sinf(a) * l * 0.4f + 0.05f, -sinf(a) * l * 0.85f}, wv = {0, 0.002f, 0.013f}; wg.quad(o - wv, o + wv, e + wv * 0.5f, e - wv * 0.5f, {1, 1}); }
        Material3 m = matte({0.20f, 0.30f, 0.36f}, 0.3f, 0.6f); m.twoSided = true; s.part(wg, m); foot(s, 0.13f, 0.06f); s.done("z_bird");
    }
    // يعسوب بجانب هيكله القديم
    {
        for (int k = 0; k < 2; k++) {
            const float x = k ? 0.085f : -0.075f;
            auto f = [x](Vector3 p) { p.x -= x; p.y -= 0.12f; float d = ellipsoid(p, {0, 0, 0.02f}, {0.017f, 0.019f, 0.027f}); d = smin(d, ellipsoid(p, {0, 0.004f, 0.058f}, {0.017f, 0.013f, 0.012f}), 0.006f); for (int j = 0; j < 9; j++) d = smin(d, capsule(p, {0, 0.004f, -0.014f - j * 0.018f}, {0, 0.004f, -0.026f - j * 0.018f}, 0.0075f, 0.0070f), 0.002f); return d; };
            s.part(sdf::mesh(f, {x - 0.03f, 0.08f, -0.21f}, {x + 0.03f, 0.16f, 0.09f}, 0.0040f), k ? sheet({0.80f, 0.72f, 0.54f}, 0.05f) : matte({0.10f, 0.36f, 0.62f}, 0.18f, 0.7f));
            if (!k) { Geo wg; for (float sd : {-1.0f, 1.0f}) for (float z : {0.03f, 0.0f}) for (int i = 0; i < 8; i++) { auto at = [&](float t, float u) { return Vector3{x + sd * (0.012f + 0.13f * t), 0.142f + 0.012f * t, z + u * 0.020f * powf(sinf(PI * (0.08f + 0.88f * t)), 0.5f) - 0.02f * t}; }; wg.quad(at(i / 8.0f, -1), at(i / 8.0f, 1), at((i + 1) / 8.0f, 1), at((i + 1) / 8.0f, -1), {1, 1}); } s.part(wg, sheet({0.62f, 0.76f, 0.80f}, 0.08f)); }
            Geo st; st.cylinder({x, 0, 0}, {x, 0.108f, 0.01f}, 0.004f, 0.004f, 8); st.cylinder({x, 0, 0}, {x, 0.008f, 0}, 0.045f, 0.042f, 20); s.part(st, matte({0.4f, 0.38f, 0.34f}, 0.4f));
        }
        s.done("z_molt");
    }
    // خلية حيوانية مقطوعة
    {
        auto f = [](Vector3 p) { const float o = ellipsoid(p, {0, 0.12f, 0}, {0.15f, 0.11f, 0.12f}) + noise(p * 14) * 0.012f; return smax(smax(o, -(o + 0.012f), 0.003f), p.z - 0.02f, 0.005f); };
        s.part(sdf::mesh(f, {-0.18f, 0, -0.15f}, {0.18f, 0.26f, 0.15f}, 0.0078f), jelly({0.80f, 0.52f, 0.48f}, 0.04f));
        s.part(balls({{0.02f, 0.13f, 0.0f, 0.044f}}), jelly({0.44f, 0.24f, 0.60f}, 0.08f));
        std::vector<Vector4> v; for (int k = 0; k < 14; k++) { const float a = k * 2.4f, r = 0.062f + 0.004f * k; v.push_back({cosf(a) * r, 0.12f + sinf(a) * r * 0.68f, 0.0f, 0.0085f + 0.004f * (k % 3)}); } s.part(balls(v), matte({0.90f, 0.62f, 0.20f}, 0.3f, 0.4f));
        s.done("z_cell");
    }
    // جنينان بثماني خلايا: لولبي ومنتظم
    {
        std::vector<Vector4> a, b; for (int k = 0; k < 4; k++) { const float t = k * PI / 2; for (int l = 0; l < 2; l++) { a.push_back({-0.09f + 0.034f * cosf(t + l * PI / 4), 0.05f + 0.052f * l, 0.034f * sinf(t + l * PI / 4), 0.032f}); b.push_back({0.09f + 0.034f * cosf(t + PI / 4), 0.05f + 0.058f * l, 0.034f * sinf(t + PI / 4), 0.032f}); } }
        s.part(balls(a), jelly({0.90f, 0.58f, 0.24f}, 0.05f)); s.part(balls(b), jelly({0.34f, 0.58f, 0.86f}, 0.05f)); s.done("z_eight");
    }
}

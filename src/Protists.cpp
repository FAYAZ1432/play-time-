// نماذج الجناح الرابع: طلائعيات مكبّرة.
#include "Sculptor.h"
#include "Specimens.h"

namespace {
Material3 lit(Vector3 c, float glow) { Material3 m = matte(c, 0.35f); m.emissive = c * glow; return m; }
void foot(Sculptor& s, float h, float r = 0.08f) {
    Geo g;
    g.cylinder({0, 0, 0}, {0, h, 0}, 0.009f, 0.009f, 10);
    g.cylinder({0, 0, 0}, {0, 0.010f, 0}, r, r * 0.93f, 28);
    Material3 m = matte({0.35f, 0.33f, 0.30f}, 0.35f);
    m.metal = 0.9f;
    s.part(g, m);
}
Geo leaf(const std::vector<Vector3>& mid, float width, float wave, float phase) {
    Geo g;
    const int n = (int)mid.size();
    for (int side = 0; side < 2; side++) for (int i = 0; i + 1 < n; i++) {
        auto at = [&](int k, float s) {
            const float t = k / (float)(n - 1), wd = width * powf(sinf(PI * (0.06f + 0.90f * t)), 0.6f);
            return mid[k] + Vector3{s * wd, 0, wave * sinf(t * 16 + phase + s * 1.5f)};
        };
        const Vector3 a = at(i, -1), b = at(i, 1), c = at(i + 1, 1), d = at(i + 1, -1);
        if (side) g.quad(a, b, c, d, {1, 1}); else g.quad(b, a, d, c, {1, 1});
    }
    return g;
}
}  // namespace

void addProtists(World& w) {
    Sculptor s{w, {}};
    // دياتوم: علبة من السيليكا بغطاء مثقب
    {
        Geo a, b, c;
        a.lathe({{0, 0.0f}, {0.095f, 0.0f}, {0.108f, 0.012f}, {0.108f, 0.085f}}, 48);
        b.lathe({{0.116f, 0.070f}, {0.116f, 0.150f}, {0.104f, 0.165f}, {0.0f, 0.172f}}, 48);
        for (int k = 0; k < 9; k++) { Geo t; t.torus(0.117f, 0.0024f, 6, 48); (k < 4 ? c : c).add(t, MatrixTranslate(0, 0.078f + k * 0.008f, 0)); }
        for (int r = 1; r < 8; r++) for (int k = 0; k < r * 6; k++) { const float an = k * 2 * PI / (r * 6) + r * 0.2f; c.sphere({cosf(an) * r * 0.0135f, 0.1715f - r * 0.0006f, sinf(an) * r * 0.0135f}, 0.0046f, 7, 5); }
        for (int k = 0; k < 26; k++) { const float an = k * 2 * PI / 26; c.cylinder({cosf(an) * 0.106f, 0.160f, sinf(an) * 0.106f}, {cosf(an) * 0.120f, 0.182f, sinf(an) * 0.120f}, 0.0032f, 0.0012f, 5); }
        s.part(a, jelly({0.46f, 0.40f, 0.14f}));
        s.part(b, jelly({0.56f, 0.50f, 0.22f}));
        s.part(c, matte({0.82f, 0.78f, 0.56f}, 0.25f, 0.4f));
        s.done("t_diatom");
    }
    // فطر غروي: شبكة صفراء زاحفة وأكياس أبواغ
    {
        Geo g;
        for (int k = 0; k < 13; k++) { const float a = k * 2 * PI / 13; std::vector<Vector3> p; for (int i = 0; i <= 8; i++) { const float t = i / 8.0f, b = a + 0.35f * sinf(t * 4 + k); p.push_back({cosf(b) * 0.17f * t, 0.012f + 0.012f * sinf(t * 9 + k), sinf(b) * 0.15f * t}); } g.tube(p, 0.0085f, 7); for (int i = 3; i < 8; i += 2) g.tube({p[i], p[i] + Vector3{cosf(a + 1.4f) * 0.05f, 0, sinf(a + 1.4f) * 0.05f}}, 0.005f, 6); }
        s.part(g, matte({0.80f, 0.60f, 0.06f}, 0.25f, 0.5f));
        Geo st; std::vector<Vector4> v;
        for (int k = 0; k < 15; k++) { const float a = k * 2.4f, r = 0.028f * sqrtf((float)k); const Vector3 o = {cosf(a) * r, 0.0f, sinf(a) * r}, t = o + Vector3{0, 0.075f + 0.03f * sinf(k * 1.7f), 0}; st.cylinder(o, t, 0.004f, 0.003f, 6); v.push_back({t.x, t.y + 0.012f, t.z, 0.017f}); }
        s.part(st, matte({0.35f, 0.26f, 0.12f}));
        s.part(balls(v), jelly({0.76f, 0.34f, 0.10f}));
        s.done("t_slime");
    }
    // عشب البحر: مثبت وسويقة ومثانات وشفرات
    {
        Geo hold, st, bl; std::vector<Vector4> v;
        for (int k = 0; k < 9; k++) { const float a = k * 0.7f; hold.tube({{0, 0.05f, 0}, {cosf(a) * 0.035f, 0.03f, sinf(a) * 0.035f}, {cosf(a) * 0.06f, 0.004f, sinf(a) * 0.06f}}, 0.006f, 6); }
        std::vector<Vector3> m; for (int i = 0; i <= 14; i++) { const float t = i / 14.0f; m.push_back({0.02f * sinf(t * 5), 0.04f + 0.36f * t, 0.012f * cosf(t * 6)}); }
        st.tube(m, 0.0085f, 8);
        for (int i = 2; i < 14; i++) { const float d = i % 2 ? 1.0f : -1.0f; const Vector3 o = m[i], e = o + Vector3{d * 0.028f, 0.012f, 0}; v.push_back({e.x, e.y, e.z, 0.0135f}); std::vector<Vector3> q; for (int j = 0; j <= 8; j++) { const float t = j / 8.0f; q.push_back(e + Vector3{d * 0.10f * t, 0.11f * t - 0.05f * t * t, 0.02f * sinf(t * 4 + i)}); } bl.add(leaf(q, 0.017f, 0.004f, (float)i), MatrixIdentity()); }
        s.part(hold, matte({0.24f, 0.16f, 0.06f}));
        s.part(st, matte({0.34f, 0.26f, 0.08f}, 0.35f));
        Material3 lm = matte({0.40f, 0.32f, 0.08f}, 0.3f, 0.6f); lm.twoSided = true;
        s.part(bl, lm);
        s.part(balls(v), jelly({0.52f, 0.42f, 0.14f}));
        s.done("t_kelp");
    }
    // تريبانوسوما بين خلايا الدم
    {
        std::vector<Vector3> p; Geo b, fin, tail;
        for (int i = 0; i <= 40; i++) { const float t = i / 40.0f; p.push_back({(t - 0.5f) * 0.34f, 0.085f + 0.022f * sinf(t * 9), 0.03f * sinf(t * 7 + 1)}); }
        auto body = [&](Vector3 q) { float d = 1e9f; for (int i = 4; i + 1 < 34; i++) { const float t = i / 40.0f; d = std::min(d, capsule(q, p[i], p[i + 1], 0.030f * sinf(PI * (0.08f + t)), 0.030f * sinf(PI * (0.10f + t)))); } return d; };
        s.part(sdf::mesh(body, {-0.18f, 0.02f, -0.08f}, {0.18f, 0.15f, 0.08f}, 0.0065f), jelly({0.40f, 0.18f, 0.50f}));
        std::vector<Vector3> f; for (int i = 3; i <= 40; i++) f.push_back(p[i] + Vector3{0, 0.045f + 0.012f * sinf(i * 0.9f), 0}); f.push_back(f.back() + Vector3{0.05f, 0.03f, 0.01f}); f.push_back(f.back() + Vector3{0.04f, -0.03f, 0});
        tail.tube(f, 0.0042f, 7); s.part(tail, matte({0.74f, 0.48f, 0.62f}));
        Geo rb; for (Vector3 o : {Vector3{-0.12f, 0.018f, 0.09f}, {0.05f, 0.018f, 0.10f}, {0.13f, 0.018f, -0.07f}, {-0.05f, 0.018f, -0.09f}}) { Geo r; r.lathe({{0, 0.006f}, {0.018f, 0.007f}, {0.036f, 0.016f}, {0.046f, 0.010f}, {0.048f, 0}, {0.046f, -0.010f}, {0.036f, -0.016f}, {0.018f, -0.007f}, {0, -0.006f}}, 28); rb.add(r, MatrixTranslate(o.x, o.y, o.z)); }
        s.part(rb, jelly({0.52f, 0.06f, 0.05f}));
        s.done("t_tryp");
    }
    // فطر مائي على حشرة ميتة: كتلة خيوط بيضاء
    {
        s.part(sdf::mesh([](Vector3 p) { return smin(ellipsoid(p, {0.03f, 0.06f, 0}, {0.075f, 0.030f, 0.030f}), Vector3Distance(p, {-0.062f, 0.062f, 0}) - 0.026f, 0.01f) + noise(p * 60) * 0.002f; }, {-0.12f, 0, -0.06f}, {0.13f, 0.12f, 0.06f}, 0.007f), matte({0.16f, 0.11f, 0.07f}, 0.4f, 0.3f));
        Geo h; for (int k = 0; k < 150; k++) { const float y = 1 - 2 * (k + 0.5f) / 150, r = sqrtf(1 - y * y), a = k * 2.39996f; const Vector3 n = {cosf(a) * r, y, sinf(a) * r}; if (n.y < -0.35f) continue; const Vector3 o = {n.x * 0.085f, 0.06f + n.y * 0.028f, n.z * 0.028f}; const float l = 0.055f + 0.035f * sinf(k * 3.1f); h.tube({o, o + n * l * 0.6f + Vector3{0, 0.008f, 0}, o + n * l + Vector3{0.01f * sinf(k * 1.0f), -0.008f, 0}}, 0.0013f, 4); }
        s.part(h, lit({0.80f, 0.82f, 0.80f}, 0.05f));
        s.done("t_mold");
    }
    // فولفكس: مستعمرة كروية وفيها مستعمرات صغيرة
    {
        std::vector<Vector4> v; for (int k = 0; k < 260; k++) { const float y = 1 - 2 * (k + 0.5f) / 260, r = sqrtf(1 - y * y), a = k * 2.39996f; v.push_back({cosf(a) * r * 0.12f, 0.17f + y * 0.12f, sinf(a) * r * 0.12f, 0.0056f}); }
        s.part(balls(v), lit({0.26f, 0.62f, 0.14f}, 0.5f));
        s.part(balls({{0.03f, 0.18f, 0.02f, 0.034f}, {-0.045f, 0.14f, 0.03f, 0.028f}, {0.0f, 0.21f, -0.045f, 0.026f}, {0.05f, 0.13f, -0.03f, 0.024f}}), jelly({0.12f, 0.44f, 0.10f}, 0.1f));
        foot(s, 0.055f); s.done("t_volvox");
    }
    // دسميد: نصفان متماثلان
    {
        auto f = [](Vector3 p) { p.y -= 0.16f; const float r = hypotf(p.x, p.y), a = atan2f(fabsf(p.y), fabsf(p.x)); float d = r - 0.125f + 0.024f * powf(fabsf(sinf(a * 5.0f)), 0.35f) * smooth(0.04f, 0.10f, r) - 0.02f; d = std::max(d, fabsf(p.z) - 0.020f * (1.2f - r * 5)); return smax(d, 0.010f - fabsf(p.y) - 0.05f * smooth(0.05f, 0.0f, fabsf(p.x)), 0.004f); };
        s.part(sdf::mesh(f, {-0.17f, 0, -0.04f}, {0.17f, 0.33f, 0.04f}, 0.0065f), jelly({0.16f, 0.50f, 0.12f}, 0.05f));
        foot(s, 0.04f); s.done("t_desmid");
    }
    // مثقبة: قشرة حلزونية مثقبة
    {
        std::vector<Vector4> v, holes; for (int k = 0; k < 34; k++) { const float t = k / 34.0f, a = t * 2 * PI * 2.3f, r = 0.016f + 0.10f * t; v.push_back({cosf(a) * r, 0.15f + sinf(a) * r, 0, 0.014f + 0.026f * t}); for (int j = -1; j <= 1; j++) holes.push_back({cosf(a) * r, 0.15f + sinf(a) * r + j * 0.010f, 0.010f + 0.024f * t, 0.0036f}); }
        s.part(balls(v), matte({0.74f, 0.66f, 0.50f}, 0.55f, 0.3f)); s.part(balls(holes), matte({0.10f, 0.08f, 0.06f}));
        foot(s, 0.05f); s.done("t_foram");
    }
    // خلايا دم حمراء، واحدة منفجرة تخرج منها الطفيليات
    {
        Geo rb; const float ang[3] = {0.3f, -0.5f, 0.9f}; const Vector3 o[3] = {{-0.10f, 0.09f, 0.02f}, {0.09f, 0.20f, -0.02f}, {0.02f, 0.06f, -0.08f}};
        for (int k = 0; k < 3; k++) { Geo r; r.lathe({{0, 0.012f}, {0.030f, 0.014f}, {0.062f, 0.030f}, {0.080f, 0.018f}, {0.084f, 0}, {0.080f, -0.018f}, {0.062f, -0.030f}, {0.030f, -0.014f}, {0, -0.012f}}, 34); rb.add(r, MatrixMultiply(MatrixMultiply(MatrixRotateX(1.2f), MatrixRotateZ(ang[k])), MatrixTranslate(o[k].x, o[k].y, o[k].z))); }
        s.part(rb, jelly({0.58f, 0.06f, 0.05f}));
        auto f = [](Vector3 p) { const Vector3 c = {0.10f, 0.08f, 0.07f}; return smax(fabsf(Vector3Distance(p, c) - 0.062f) - 0.004f, -(Vector3Distance(p, c + Vector3{0, 0.05f, 0.04f}) - 0.05f), 0.006f); };
        s.part(sdf::mesh(f, {0.02f, 0, -0.01f}, {0.18f, 0.16f, 0.15f}, 0.006f), jelly({0.50f, 0.05f, 0.05f}));
        std::vector<Vector4> v; for (int k = 0; k < 16; k++) { const float a = k * 2.4f, r = 0.012f * sqrtf((float)k); v.push_back({0.10f + cosf(a) * r, 0.10f + 0.007f * k, 0.09f + sinf(a) * r, 0.0095f}); }
        s.part(balls(v), lit({0.34f, 0.20f, 0.70f}, 0.5f)); s.done("t_rbc");
    }
    // سوطي دوار: درعان وأخدودان وسوطان
    {
        auto f = [](Vector3 p) { p.y -= 0.17f; float d = ellipsoid(p, {0, 0, 0}, {0.095f, 0.105f, 0.085f}); d = smin(d, capsule(p, {0, 0.07f, 0}, {0, 0.17f, 0}, 0.030f, 0.007f), 0.03f); d = smin(d, capsule(p, {0.045f, -0.07f, 0}, {0.065f, -0.15f, 0}, 0.020f, 0.006f), 0.02f); d = smin(d, capsule(p, {-0.045f, -0.07f, 0}, {-0.065f, -0.14f, 0}, 0.020f, 0.006f), 0.02f); d = smax(d, 0.013f - hypotf(p.y + 0.01f * sinf(atan2f(p.z, p.x)), std::max(0.0f, hypotf(p.x, p.z) - 0.5f) + (0.092f - hypotf(p.x, p.z)) * 0.5f), 0.006f); return d + noise(p * 45) * 0.0030f; };
        s.part(sdf::mesh(f, {-0.12f, 0, -0.11f}, {0.12f, 0.36f, 0.11f}, 0.0072f), lit({0.60f, 0.14f, 0.07f}, 0.35f));
        Geo g; std::vector<Vector3> p; for (int i = 0; i <= 60; i++) { const float a = i / 60.0f * 5.6f; p.push_back({cosf(a) * 0.098f, 0.168f + 0.006f * sinf(a * 9), sinf(a) * 0.090f}); } g.tube(p, 0.0036f, 6);
        p.clear(); for (int i = 0; i <= 20; i++) { const float t = i / 20.0f; p.push_back({0.02f * sinf(t * 9), 0.13f - 0.10f * t, 0.085f + 0.08f * t}); } g.tube(p, 0.0036f, 6);
        s.part(g, matte({0.86f, 0.66f, 0.44f})); foot(s, 0.075f); s.done("t_dino");
    }
    // يوجلينا: مغزل أخضر ببقعة حمراء وسوط
    {
        auto f = [](Vector3 p) { p.y -= 0.18f; const float t = sat((p.y + 0.15f) / 0.30f), r = 0.062f * powf(sinf(PI * (0.05f + 0.86f * t)), 0.8f); return (hypotf(p.x, p.z) - r) * 0.8f + (fabsf(p.y) > 0.15f ? (fabsf(p.y) - 0.15f) : 0) + 0.0018f * sinf((p.y * 1.6f + atan2f(p.z, p.x) * 0.02f) * 260); };
        s.part(sdf::mesh(f, {-0.09f, 0.01f, -0.09f}, {0.09f, 0.35f, 0.09f}, 0.0062f), jelly({0.16f, 0.46f, 0.14f}, 0.05f));
        s.part(balls({{0.022f, 0.285f, 0.036f, 0.0125f}}), lit({0.95f, 0.10f, 0.05f}, 1.4f));
        std::vector<Vector4> v; for (int k = 0; k < 11; k++) { const float a = k * 2.2f, y = 0.09f + k * 0.015f; v.push_back({cosf(a) * 0.048f, y, sinf(a) * 0.048f, 0.0145f}); } s.part(balls(v), matte({0.07f, 0.34f, 0.07f}, 0.3f));
        Geo g; std::vector<Vector3> p; for (int i = 0; i <= 30; i++) { const float t = i / 30.0f; p.push_back({0.05f * sinf(t * 8) * t, 0.325f + 0.13f * t, 0.05f * t}); } g.tube(p, 0.0040f, 7); s.part(g, matte({0.62f, 0.70f, 0.46f})); foot(s, 0.05f); s.done("t_euglena");
    }
    // خس البحر: ورقة ولاقحة وأبواغ
    {
        Geo g; for (int k = 0; k < 6; k++) { const float a = -1.0f + k * 0.4f; std::vector<Vector3> q; for (int i = 0; i <= 12; i++) { const float t = i / 12.0f; q.push_back({sinf(a) * 0.17f * t, 0.02f + cosf(a) * 0.27f * t, 0.03f * sinf(t * 3 + k)}); } g.add(leaf(q, 0.050f, 0.016f, k * 1.3f), MatrixIdentity()); }
        Material3 lm = matte({0.20f, 0.52f, 0.10f}, 0.28f, 0.6f); lm.twoSided = true; s.part(g, lm);
        s.part(balls({{0.15f, 0.03f, 0.08f, 0.018f}, {0.11f, 0.02f, 0.11f, 0.012f}, {-0.13f, 0.02f, 0.09f, 0.012f}, {-0.16f, 0.02f, 0.05f, 0.012f}}), jelly({0.60f, 0.70f, 0.20f})); s.done("t_ulva");
    }
}

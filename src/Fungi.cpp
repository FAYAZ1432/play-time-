// نماذج الجناح الخامس: فطريات مكبّرة.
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
const Vector3 kCream = {0.78f, 0.70f, 0.54f};
}  // namespace

void addFungi(World& w) {
    Sculptor s{w, {}};
    auto wall = [](Vector3 p, float d) { return d + noise(p * 40) * 0.002f; };
    // خميرة تتبرعم
    s.part(sdf::mesh([&](Vector3 p) { float d = ellipsoid(p, {0, 0.15f, 0}, {0.085f, 0.10f, 0.085f}); d = smin(d, ellipsoid(p, {-0.12f, 0.13f, 0.01f}, {0.06f, 0.066f, 0.06f}), 0.02f); d = smin(d, ellipsoid(p, {0.06f, 0.045f, 0.05f}, {0.032f, 0.042f, 0.032f}), 0.018f); return wall(p, smin(d, ellipsoid(p, {0.09f, 0.22f, -0.02f}, {0.03f, 0.034f, 0.03f}), 0.018f)); }, {-0.2f, 0, -0.1f}, {0.15f, 0.28f, 0.12f}, 0.007f), jelly({0.72f, 0.60f, 0.38f}));
    { Geo g; for (float a : {0.4f, 1.7f}) { Geo t; t.torus(0.016f, 0.0035f, 6, 18); g.add(t, MatrixTranslate(cosf(a) * 0.03f, 0.235f + 0.004f * a, 0.02f)); } s.part(g, matte({0.45f, 0.34f, 0.20f})); }
    s.done("u_yeast");
    // خيط فطري مجزأ: خلايا ونوى وحواجز، مقطوع
    {
        Geo cut, sep, nu;
        auto branch = [&](Vector3 a, Vector3 b, int n) {
            const Vector3 d = Vector3Normalize(b - a);
            for (int i = 0; i < n; i++) { const Vector3 p = Vector3Lerp(a, b, (i + 0.08f) / n), q = Vector3Lerp(a, b, (i + 0.92f) / n); cut.cylinder(p, q, 0.030f, 0.030f, 18, false); sep.cylinder(q, q + d * 0.008f, 0.034f, 0.034f, 18); cut.sphere(i + 1 == n ? q : p, 0.0295f, 16, 10); for (int k = 0; k < 2; k++) { const Vector3 c = Vector3Lerp(p, q, 0.3f + 0.4f * k); nu.sphere(c + Vector3{0, 0.012f, 0.026f}, 0.0105f, 10, 8); } }
        };
        branch({-0.17f, 0.10f, 0}, {0.17f, 0.16f, 0}, 5);
        branch({-0.03f, 0.13f, 0}, {0.09f, 0.28f, 0.01f}, 3);
        branch({0.03f, 0.13f, 0}, {-0.06f, 0.03f, 0.05f}, 2);
        s.part(cut, jelly({0.66f, 0.62f, 0.44f}));
        s.part(sep, matte({0.40f, 0.26f, 0.12f}, 0.4f));
        s.part(nu, lit({0.80f, 0.24f, 0.30f}, 0.4f));
        foot(s, 0.10f);
        s.done("u_hypha");
    }
    // فطر يصيد دودة أسطوانية بحلقات من خيوطه
    {
        std::vector<Vector3> p;
        for (int i = 0; i <= 44; i++) { const float t = i / 44.0f; p.push_back({(t - 0.5f) * 0.34f, 0.075f + 0.035f * sinf(t * 8), 0.035f * cosf(t * 7)}); }
        Geo worm;
        for (int i = 0; i < 44; i++) { auto r = [](float t) { return 0.022f * powf(sinf(PI * (0.05f + 0.9f * t)), 0.4f); }; worm.cylinder(p[i], p[i + 1], r(i / 44.0f), r((i + 1) / 44.0f), 14, i == 0 || i == 43); }
        s.part(worm, jelly({0.80f, 0.60f, 0.52f}));
        Geo h;
        for (int i : {8, 20, 33}) { const Vector3 d = Vector3Normalize(p[i + 1] - p[i - 1]); std::vector<Vector3> q; const Vector3 u = Vector3Normalize(Vector3CrossProduct(d, {0, 1, 0})), v = Vector3CrossProduct(u, d); for (int k = 0; k <= 24; k++) { const float a = k * 2 * PI / 24; q.push_back(p[i] + (u * cosf(a) + v * sinf(a)) * 0.031f); } h.tube(q, 0.0085f, 8); h.tube({p[i] - Vector3{0, 0.03f, 0}, {p[i].x + 0.02f, 0.02f, p[i].z + 0.03f}, {p[i].x * 0.6f, 0.004f, 0.10f}, {p[i].x * 0.2f, 0.003f, 0.13f}}, 0.006f, 7); }
        for (int k = 0; k < 12; k++) { const float a = k * 0.55f; h.tube({{0, 0.004f, 0.12f}, {cosf(a) * 0.08f, 0.008f, sinf(a) * 0.09f + 0.03f}, {cosf(a) * 0.17f, 0.004f, sinf(a) * 0.13f}}, 0.0045f, 6); }
        s.part(h, matte(kCream, 0.5f, 0.4f));
        s.done("u_trap");
    }
    // الفطر النفاث وسحابة أبواغه
    {
        s.part(sdf::mesh([](Vector3 p) { float d = ellipsoid(p, {0, 0.085f, 0}, {0.115f, 0.088f, 0.11f}); d = smin(d, ellipsoid(p, {0.12f, 0.05f, 0.05f}, {0.055f, 0.050f, 0.055f}), 0.012f); d = smax(d, 0.022f - Vector3Distance(p, {0, 0.176f, 0}), 0.012f); return d + noise(p * 34) * 0.006f; }, {-0.14f, 0, -0.13f}, {0.20f, 0.20f, 0.13f}, 0.0075f), matte({0.62f, 0.46f, 0.28f}, 0.7f, 0.3f));
        std::vector<Vector4> v;
        for (int k = 0; k < 130; k++) { const float t = k / 130.0f, a = k * 2.4f, r = 0.015f + 0.085f * t * (0.4f + 0.6f * fabsf(sinf(k * 1.3f))); v.push_back({cosf(a) * r, 0.18f + 0.20f * t, sinf(a) * r, 0.0035f + 0.002f * sinf(k * 1.0f)}); }
        s.part(balls(v), lit({0.80f, 0.55f, 0.24f}, 0.25f));
        s.done("u_puff");
    }
    // رغيف عفن بحوافظ أبواغ
    {
        s.part(sdf::mesh([](Vector3 p) { const Vector3 q = {fabsf(p.x) - 0.11f, fabsf(p.y - 0.045f) - 0.022f, fabsf(p.z) - 0.07f}; const float d = Vector3Length({std::max(q.x, 0.0f), std::max(q.y, 0.0f), std::max(q.z, 0.0f)}) + std::min(std::max(q.x, std::max(q.y, q.z)), 0.0f) - 0.020f; return d + noise(p * 42) * 0.008f; }, {-0.16f, 0, -0.12f}, {0.16f, 0.12f, 0.12f}, 0.0075f), matte({0.66f, 0.42f, 0.18f}, 0.85f));
        Geo st, w2; std::vector<Vector4> b;
        for (int k = 0; k < 34; k++) { const float a = k * 2.4f, r = 0.017f * sqrtf((float)k); const Vector3 o = {cosf(a) * r, 0.085f, sinf(a) * r * 0.72f}, t = o + Vector3{0.01f * sinf(k * 1.0f), 0.05f + 0.035f * fabsf(sinf(k * 2.1f)), 0}; st.cylinder(o, t, 0.0024f, 0.0020f, 5); b.push_back({t.x, t.y, t.z, 0.0095f}); if (k % 3 == 0) w2.tube({o, o + Vector3{0.03f, 0.018f, 0.02f}, o + Vector3{0.06f, 0.0f, 0.03f}}, 0.0022f, 5); }
        s.part(st, matte({0.76f, 0.74f, 0.66f})); s.part(w2, matte({0.76f, 0.74f, 0.66f})); s.part(balls(b), matte({0.05f, 0.05f, 0.055f}, 0.5f, 0.4f));
        s.done("u_bread");
    }
    // عفن الماء: بوغ سوطي مكبّر وأكياس
    {
        std::vector<Vector4> v; Geo f, st;
        for (int k = 0; k < 5; k++) { const float a = k * 1.256f; const Vector3 o = {cosf(a) * 0.10f, 0.17f + 0.05f * sinf(k * 2.0f), sinf(a) * 0.08f}; v.push_back({o.x, o.y, o.z, 0.030f}); std::vector<Vector3> q; for (int i = 0; i <= 14; i++) { const float t = i / 14.0f; q.push_back(o + Vector3{0.012f * sinf(t * 12 + k), -0.03f - 0.10f * t, 0.012f * cosf(t * 10)}); } f.tube(q, 0.0030f, 6); }
        s.part(balls(v), jelly({0.44f, 0.62f, 0.60f}, 0.08f)); s.part(f, matte({0.70f, 0.74f, 0.66f}));
        std::vector<Vector4> n; for (const Vector4& q : v) n.push_back({q.x, q.y + 0.010f, q.z + 0.022f, 0.012f}); s.part(balls(n), matte({0.62f, 0.30f, 0.16f}));
        for (int k = 0; k < 9; k++) { const float a = k * 0.7f; st.tube({{0, 0.004f, 0}, {cosf(a) * 0.05f, 0.02f, sinf(a) * 0.05f}, {cosf(a) * 0.12f, 0.006f, sinf(a) * 0.11f}}, 0.0055f, 6); }
        s.part(st, matte(kCream)); s.done("u_chytrid");
    }
    // فطر قشور البرتقال: كؤوس
    {
        Geo g; Material3 m = matte({0.86f, 0.30f, 0.05f}, 0.35f, 0.5f); m.twoSided = true;
        const Vector4 at[] = {{0, 0, 0, 0.11f}, {0.13f, 0, 0.05f, 0.06f}, {-0.11f, 0, 0.09f, 0.07f}, {0.03f, 0, 0.14f, 0.045f}};
        for (const Vector4& q : at) { Geo c; c.lathe({{q.w * 0.12f, 0}, {q.w * 0.5f, q.w * 0.12f}, {q.w * 0.9f, q.w * 0.5f}, {q.w, q.w * 0.9f}, {q.w * 0.93f, q.w * 0.92f}, {q.w * 0.8f, q.w * 0.5f}, {q.w * 0.42f, q.w * 0.18f}, {0, q.w * 0.12f}}, 30); for (Vertex& v : c.v) { const float a = atan2f(v.pos.z, v.pos.x), k = sat(v.pos.y / q.w); v.pos.y += 0.13f * q.w * sinf(a * 3 + q.x * 20) * k; v.pos.x *= 1 + 0.12f * sinf(a * 4) * k; } g.add(c, MatrixTranslate(q.x, 0.005f, q.z)); }
        s.part(g, m); s.done("u_cup");
    }
    // الفطر الدعامي الأصفر: أصابع
    {
        Geo g; std::vector<Vector4> t;
        for (int k = 0; k < 15; k++) { const float a = k * 2.4f, r = 0.018f * sqrtf((float)k), h = 0.12f + 0.09f * fabsf(sinf(k * 1.9f)); std::vector<Vector3> p; for (int i = 0; i <= 8; i++) { const float q = i / 8.0f; p.push_back({cosf(a) * (r + 0.03f * q * q), h * q, sinf(a) * (r + 0.03f * q * q)}); } for (int i = 0; i < 8; i++) g.cylinder(p[i], p[i + 1], 0.008f + 0.009f * i / 8, 0.008f + 0.009f * (i + 1) / 8, 12, false); t.push_back({p[8].x, p[8].y, p[8].z, 0.0168f}); }
        s.part(g, matte({0.88f, 0.62f, 0.08f}, 0.3f, 0.5f)); s.part(balls(t), matte({0.92f, 0.70f, 0.14f}, 0.3f, 0.5f)); s.done("u_club");
    }
    // بنسيليوم: فرشاة تحمل سلاسل أبواغ
    {
        Geo st; std::vector<Vector4> v; st.cylinder({0, 0, 0}, {0, 0.13f, 0}, 0.010f, 0.009f, 12);
        for (int k = 0; k < 7; k++) { const float a = k * 2 * PI / 7, q = k ? 0.05f : 0; const Vector3 e = {cosf(a) * q, 0.19f, sinf(a) * q}; st.cylinder({0, 0.13f, 0}, e, 0.007f, 0.006f, 8); for (int j = 0; j < 3; j++) { const float b = a + (j - 1) * 0.6f; const Vector3 f = e + Vector3{cosf(b) * 0.018f, 0.03f, sinf(b) * 0.018f}; st.cylinder(e, f, 0.005f, 0.003f, 7); for (int i = 0; i < 7; i++) v.push_back({f.x + cosf(b) * 0.006f * i, f.y + 0.006f + 0.0165f * i, f.z + sinf(b) * 0.006f * i, 0.0092f}); } }
        s.part(st, matte(kCream)); s.part(balls(v), lit({0.24f, 0.56f, 0.46f}, 0.25f)); foot(s, 0.01f, 0.09f); s.done("u_pen");
    }
    // أشنة على حجر
    {
        s.part(sdf::mesh([](Vector3 p) { return ellipsoid(p, {0, 0.05f, 0}, {0.15f, 0.07f, 0.11f}) + noise(p * 16) * 0.02f; }, {-0.18f, 0, -0.14f}, {0.18f, 0.15f, 0.14f}, 0.009f), matte({0.26f, 0.26f, 0.27f}, 0.9f));
        Geo a, b; Material3 m1 = matte({0.52f, 0.62f, 0.38f}, 0.6f, 0.4f), m2 = matte({0.86f, 0.54f, 0.10f}, 0.5f); m1.twoSided = true; m2.twoSided = true;
        for (int k = 0; k < 60; k++) { const float an = k * 2.4f, r = 0.0155f * sqrtf((float)k); const Vector3 o = {cosf(an) * r * 1.05f, 0.118f - 1.9f * r * r, sinf(an) * r * 0.8f}; Geo c; const float q = 0.010f + 0.010f * fabsf(sinf(k * 1.7f)); c.lathe({{q * 0.2f, 0}, {q * 0.5f, q * 0.8f}, {q, q * 1.4f}, {q * 0.8f, q * 1.3f}, {0, q * 0.7f}}, 12); (k % 4 ? a : b).add(c, MatrixTranslate(o.x, o.y, o.z)); }
        s.part(a, m1); s.part(b, m2); s.done("u_lichen");
    }
    // جذر نبتة يلفه غزل فطري
    {
        Geo r, h, l; r.tube({{0, 0.30f, 0}, {0.01f, 0.20f, 0}, {-0.015f, 0.10f, 0.01f}, {0.01f, 0.01f, 0}}, 0.017f, 12);
        for (int k = 0; k < 9; k++) { const float a = k * 2.2f, y = 0.05f + k * 0.018f; r.tube({{0, y, 0}, {cosf(a) * 0.06f, y - 0.02f, sinf(a) * 0.05f}, {cosf(a) * 0.12f, y - 0.05f, sinf(a) * 0.10f}}, 0.0075f, 8); for (int j = 0; j < 9; j++) { const float t = 0.3f + j * 0.08f, b = a + (j % 2 ? 0.7f : -0.7f); const Vector3 o = {cosf(a) * 0.12f * t, y - 0.05f * t, sinf(a) * 0.10f * t}; h.tube({o, o + Vector3{cosf(b) * 0.025f, 0.012f, sinf(b) * 0.025f}, o + Vector3{cosf(b) * 0.05f, -0.012f, sinf(b) * 0.05f}}, 0.0016f, 4); } }
        for (int k = 0; k < 5; k++) { const float a = k * 1.256f; std::vector<Vector3> q; Vector3 o = {0, 0.30f, 0}; const Vector3 d = {cosf(a), 0, sinf(a)}, sd = {-sinf(a), 0, cosf(a)}; for (int i = 0; i < 6; i++) { auto at = [&](float t, float u) { return o + d * (0.12f * t) + Vector3{0, 0.09f * t - 0.10f * t * t, 0} + sd * (u * 0.024f * sinf(PI * (0.05f + 0.93f * t))); }; const float t0 = i / 6.0f, t1 = (i + 1) / 6.0f; l.quad(at(t0, -1), at(t0, 1), at(t1, 1), at(t1, -1), {1, 1}); } }
        Material3 lm = matte({0.20f, 0.46f, 0.12f}, 0.4f, 0.4f); lm.twoSided = true;
        s.part(r, matte({0.42f, 0.28f, 0.16f}, 0.8f)); s.part(h, matte({0.88f, 0.84f, 0.74f}, 0.5f, 0.5f)); s.part(l, lm); s.done("u_root");
    }
    // سنبلة قمح مصابة بالصدأ
    {
        Geo st; std::vector<Vector4> g, r; st.tube({{0, 0, 0}, {0.01f, 0.15f, 0}, {0.03f, 0.34f, 0}}, 0.005f, 8);
        for (int k = 0; k < 14; k++) { const float t = k / 14.0f, d = k % 2 ? 1.0f : -1.0f; const Vector3 o = {0.012f + 0.02f * t + d * 0.013f, 0.18f + 0.16f * t, 0}; g.push_back({o.x, o.y, o.z, 0.0135f}); st.cylinder(o, o + Vector3{d * 0.02f, 0.09f, 0}, 0.0016f, 0.0006f, 4); if (k % 3) r.push_back({o.x + d * 0.007f, o.y + 0.004f, o.z + 0.008f, 0.0075f}); }
        for (int k = 0; k < 12; k++) r.push_back({0.004f + 0.0012f * k, 0.03f + 0.012f * k, 0.005f, 0.0048f});
        s.part(st, matte({0.60f, 0.52f, 0.20f})); s.part(balls(g), matte({0.76f, 0.60f, 0.26f}, 0.6f)); s.part(balls(r), matte({0.66f, 0.18f, 0.04f}, 0.7f)); foot(s, 0.005f, 0.07f); s.done("u_wheat");
    }
}

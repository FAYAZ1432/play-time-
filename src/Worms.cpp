// نماذج الجناح السابع: ديدان مفلطحة وأسطوانية وحلقية ورخويات.
#include <functional>
#include "Sculptor.h"
#include "Specimens.h"

namespace {
Material3 sheer(Vector3 c, float glow) { Material3 m = jelly(c, glow); m.twoSided = true; return m; }
void stand(Sculptor& s, float h, float r = 0.08f) {
    Geo g;
    g.cylinder({0, 0, 0}, {0, h, 0}, 0.007f, 0.007f, 10);
    g.cylinder({0, 0, 0}, {0, 0.010f, 0}, r, r * 0.93f, 28);
    Material3 m = matte({0.35f, 0.33f, 0.30f}, 0.35f);
    m.metal = 0.9f;
    s.part(g, m);
}
// جسم يتبع منحنى بنصف قطر متغير، وحلقات اختيارية
Geo body(const std::vector<Vector3>& p, const std::function<float(float)>& r, int sides = 14) {
    Geo g;
    const int n = (int)p.size();
    for (int i = 0; i + 1 < n; i++) {
        const float a = r(i / (float)(n - 1)), b = r((i + 1) / (float)(n - 1));
        g.cylinder(p[i], p[i + 1], a, b, sides);
        g.sphere(p[i + 1], b, sides, 8);
    }
    g.sphere(p[0], r(0), sides, 8);
    return g;
}
}  // namespace

void addWorms(World& w) {
    Sculptor s{w, {}};
    // بلاناريا
    {
        auto wide = [](float z) { const float t = sat((0.17f - z) / 0.34f); float v = 0.050f * sqrtf(sat(1 - powf(fabsf(t - 0.42f) / 0.60f, 2.4f))); v += 0.030f * expf(-powf((t - 0.14f) / 0.045f, 2)); return t <= 0.001f || t >= 0.999f ? 0.0f : v; };
        auto f = [wide](Vector3 p) {
            p.x -= 0.022f * sinf(p.z * 16);
            const float y0 = 0.018f + 0.010f * sinf(p.z * 22), ww = std::max(0.004f, wide(p.z)), h = 0.015f * sqrtf(sat(1 - p.x * p.x / (ww * ww))) + 0.002f;
            float d = std::max(fabsf(p.x) - ww, fabsf(p.y - y0) - h) * 0.6f;
            return smax(d, fabsf(p.z) - 0.168f, 0.004f) + noise(p * 90) * 0.0014f;
        };
        s.part(sdf::mesh(f, {-0.12f, -0.01f, -0.18f}, {0.12f, 0.06f, 0.18f}, 0.0052f), matte({0.42f, 0.24f, 0.14f}, 0.22f, 0.5f));
        s.part(balls({{0.022f, 0.037f, 0.126f, 0.0085f}, {-0.004f, 0.037f, 0.126f, 0.0085f}}), matte({0.92f, 0.90f, 0.84f}, 0.2f));
        s.part(balls({{0.020f, 0.043f, 0.129f, 0.0052f}, {-0.002f, 0.043f, 0.129f, 0.0052f}}), matte({0.01f, 0.01f, 0.01f}, 0.05f));
        s.done("w_plan");
    }
    // تجديد: نصفان ينمو لكل منهما ما فقده
    {
        for (int k = 0; k < 2; k++) {
            const float x = k ? 0.075f : -0.075f;
            for (int part = 0; part < 2; part++) {
                auto f = [x, part, k](Vector3 p) {
                    p.x -= x;
                    const float t = sat((0.14f - p.z) / 0.28f), ww = std::max(0.003f, 0.036f * sqrtf(sat(1 - powf(fabsf(t - 0.42f) / 0.60f, 2.4f))) + 0.020f * expf(-powf((t - 0.14f) / 0.045f, 2)));
                    float d = smax(std::max(fabsf(p.x) - ww, fabsf(p.y - 0.016f) - 0.012f * sqrtf(sat(1 - p.x * p.x / (ww * ww))) - 0.002f) * 0.6f, fabsf(p.z) - 0.138f, 0.003f);
                    const bool fresh = part == 1;                // الجزء الجديد أفتح لونًا
                    const float cut = k ? p.z : -p.z;
                    return smax(d, fresh ? -cut : cut, 0.001f);
                };
                s.part(sdf::mesh(f, {x - 0.075f, -0.004f, -0.15f}, {x + 0.075f, 0.040f, 0.15f}, 0.0046f), part ? jelly({0.92f, 0.66f, 0.52f}, 0.10f) : matte({0.42f, 0.24f, 0.14f}, 0.22f, 0.5f));
            }
            s.part(balls({{x + 0.010f, 0.030f, 0.103f, 0.0052f}, {x - 0.010f, 0.030f, 0.103f, 0.0052f}}), matte({0.02f, 0.01f, 0.01f}, 0.1f));
        }
        s.done("w_regen");
    }
    // خلية لهبية مقطوعة
    {
        auto f = [](Vector3 p) { float d = ellipsoid(p, {0, 0.20f, 0}, {0.062f, 0.070f, 0.055f}); d = smin(d, capsule(p, {0, 0.17f, 0}, {0, 0.06f, 0}, 0.040f, 0.030f), 0.03f); d = smin(d, capsule(p, {-0.13f, 0.02f, 0}, {0.13f, 0.02f, 0}, 0.024f, 0.024f), 0.04f); const float in = smin(capsule(p, {0, 0.19f, 0}, {0, 0.02f, 0}, 0.026f, 0.018f), capsule(p, {-0.2f, 0.02f, 0}, {0.2f, 0.02f, 0}, 0.014f, 0.014f), 0.012f); return smax(smax(d, -in, 0.004f), p.z - 0.004f, 0.002f); };
        s.part(sdf::mesh(f, {-0.15f, -0.01f, -0.07f}, {0.15f, 0.29f, 0.07f}, 0.0060f), matte({0.70f, 0.42f, 0.40f}, 0.3f, 0.4f));
        Geo fl;
        for (int k = 0; k < 13; k++) { std::vector<Vector3> q; for (int i = 0; i <= 10; i++) { const float t = i / 10.0f; q.push_back({(k - 6) * 0.0030f * (1 - 0.3f * t) + 0.006f * sinf(t * 7 + k * 0.5f), 0.195f - 0.14f * t, -0.004f + 0.004f * (k % 3)}); } fl.tube(q, 0.0021f, 6); }
        s.part(fl, [] { Material3 m = matte({1.0f, 0.62f, 0.16f}, 0.3f); m.emissive = {0.9f, 0.45f, 0.08f}; return m; }());
        s.part(balls({{0.020f, 0.236f, 0.002f, 0.017f}}), matte({0.40f, 0.12f, 0.24f}));
        s.done("w_flame");
    }
    // بلهارسيا وقوقعها
    {
        auto f = [](Vector3 p) { const float w = 0.050f * powf(sat(1 - powf(p.z / 0.13f, 2)), 0.6f) + 0.002f; return smax(std::max(fabsf(p.x) - w, fabsf(p.y - 0.10f - 0.02f * sinf(p.z * 14)) - 0.010f * sqrtf(sat(1 - p.x * p.x / (w * w))) - 0.002f) * 0.6f, fabsf(p.z) - 0.128f, 0.003f) + noise(p * 100) * 0.001f; };
        s.part(sdf::mesh(f, {-0.06f, 0.05f, -0.14f}, {0.06f, 0.15f, 0.14f}, 0.0050f), matte({0.66f, 0.40f, 0.26f}, 0.2f, 0.5f));
        Geo cup; for (float z : {0.105f, 0.045f}) { Geo r; r.torus(z > 0.1f ? 0.010f : 0.015f, 0.0042f, 8, 20); cup.add(r, MatrixTranslate(0, 0.116f + 0.02f * sinf(z * 14), z)); } s.part(cup, matte({0.86f, 0.62f, 0.50f}, 0.25f));
        stand(s, 0.092f, 0.055f); s.done("w_fluke");
    }
    // شريطية برأس ذي خطاطيف
    {
        std::vector<Vector3> p; Geo seg; for (int i = 0; i < 34; i++) { const float t = i / 33.0f; p.push_back({0.115f * sinf(t * 11) * (0.35f + 0.65f * t), 0.215f - 0.20f * t, 0.09f * cosf(t * 8) * t}); }
        for (int i = 1; i < 34; i++) { const Vector3 d = Vector3Normalize(p[i] - p[i - 1]), sd = Vector3Normalize(Vector3CrossProduct(d, {0, 0.3f, 1})); const float ww = 0.006f + 0.020f * i / 33.0f, l = Vector3Distance(p[i], p[i - 1]) * 0.90f; const Vector3 a = p[i - 1], b = a + d * l, nn = Vector3Normalize(Vector3CrossProduct(sd, d)) * 0.0030f; for (float q : {-1.0f, 1.0f}) seg.quad(a - sd * ww * 0.8f + nn * q, a + sd * ww * 0.8f + nn * q, b + sd * ww + nn * q, b - sd * ww + nn * q, {1, 1}); }
        s.part(seg, sheer({0.94f, 0.88f, 0.74f}, 0.06f));
        s.part(balls({{0, 0.245f, 0, 0.030f}, {0.024f, 0.245f, 0.014f, 0.012f}, {-0.024f, 0.245f, 0.014f, 0.012f}, {0.012f, 0.245f, -0.026f, 0.012f}, {-0.012f, 0.245f, -0.026f, 0.012f}}), matte({0.94f, 0.86f, 0.72f}, 0.3f, 0.4f));
        Geo hk; for (int k = 0; k < 14; k++) { const float a = k * 2 * PI / 14; hk.cylinder({cosf(a) * 0.012f, 0.272f, sinf(a) * 0.012f}, {cosf(a) * 0.026f, 0.292f, sinf(a) * 0.026f}, 0.0030f, 0.0018f, 6); hk.cylinder({cosf(a) * 0.026f, 0.292f, sinf(a) * 0.026f}, {cosf(a) * 0.036f, 0.280f, sinf(a) * 0.036f}, 0.0018f, 0.0004f, 6); } s.part(hk, matte({0.36f, 0.20f, 0.10f}, 0.2f));
        s.done("w_tape");
    }
    // إسكارس
    {
        std::vector<Vector3> p; for (int i = 0; i <= 70; i++) { const float t = i / 70.0f; p.push_back({0.10f * sinf(t * 6.0f), 0.018f + 0.022f * std::max(0.0f, sinf(t * 9 + 1)), 0.15f * cosf(t * 4.2f) * (0.5f + 0.5f * t)}); }
        s.part(body(p, [](float t) { return 0.0155f * powf(sat(sinf(PI * (0.03f + 0.94f * t))), 0.5f) + 0.001f; }), matte({0.90f, 0.70f, 0.60f}, 0.16f, 0.7f));
        s.done("w_asc");
    }
    // دوارة
    {
        Geo b; b.lathe({{0, 0}, {0.006f, 0.0f}, {0.008f, 0.07f}, {0.030f, 0.10f}, {0.052f, 0.16f}, {0.048f, 0.215f}, {0.036f, 0.24f}, {0.044f, 0.262f}, {0, 0.258f}}, 30); s.part(b, sheer({0.52f, 0.72f, 0.66f}, 0.12f));
        Geo c, in; for (float x : {-0.030f, 0.030f}) { Geo r; r.torus(0.024f, 0.0055f, 8, 26); c.add(r, MatrixTranslate(x, 0.272f, 0)); for (int k = 0; k < 22; k++) { const float a = k * 2 * PI / 22; c.cylinder({x + cosf(a) * 0.024f, 0.274f, sinf(a) * 0.024f}, {x + cosf(a + 0.4f) * 0.040f, 0.300f, sinf(a + 0.4f) * 0.040f}, 0.0018f, 0.0004f, 5); } }
        s.part(c, matte({0.92f, 0.94f, 0.86f}, 0.3f)); s.part(balls({{0, 0.19f, 0.030f, 0.018f}, {0.012f, 0.150f, 0.026f, 0.016f}, {-0.012f, 0.12f, 0.012f, 0.013f}}), matte({0.84f, 0.48f, 0.20f}, 0.3f)); s.part(balls({{0, 0.246f, 0.036f, 0.0055f}}), matte({0.7f, 0.05f, 0.05f}, 0.1f));
        s.done("w_rot");
    }
    // حلزون
    {
        std::vector<Vector4> t; for (int i = 0; i < 52; i++) { const float q = i / 51.0f, a = q * 5.6f * PI, r = 0.070f * expf(-1.9f * q); t.push_back({0.052f * q * (1 - 0.25f * q), 0.128f - cosf(a) * r * 0.95f, -0.018f - sinf(a) * r, 0.044f * expf(-1.75f * q)}); }
        auto f = [t](Vector3 p) { float d = 9; for (size_t i = 0; i < t.size(); i++) d = smin(d, Vector3Distance(p, {t[i].x, t[i].y, t[i].z}) - t[i].w * (1 + 0.035f * sinf(i * 2.6f)), 0.0025f); return d; };
        s.part(sdf::mesh(f, {-0.06f, 0.0f, -0.15f}, {0.11f, 0.26f, 0.12f}, 0.0052f), matte({0.60f, 0.34f, 0.14f}, 0.16f, 0.4f));
        auto g = [](Vector3 p) { float d = smin(ellipsoid(p, {0, 0.012f, 0.0f}, {0.034f, 0.016f, 0.165f}), capsule(p, {0, 0.018f, 0.06f}, {0, 0.055f, 0.150f}, 0.026f, 0.021f), 0.03f); const Vector3 q = {fabsf(p.x), p.y, p.z}; d = smin(d, capsule(q, {0.010f, 0.066f, 0.155f}, {0.026f, 0.125f, 0.185f}, 0.0052f, 0.0038f), 0.006f); d = smin(d, Vector3Distance(q, {0.027f, 0.128f, 0.186f}) - 0.0075f, 0.003f); d = smin(d, capsule(q, {0.010f, 0.048f, 0.168f}, {0.018f, 0.040f, 0.194f}, 0.0045f, 0.0032f), 0.005f); return smax(d, -p.y, 0.003f) + noise(p * 120) * 0.0014f; };
        s.part(sdf::mesh(g, {-0.05f, -0.005f, -0.17f}, {0.05f, 0.14f, 0.205f}, 0.0050f), matte({0.56f, 0.46f, 0.36f}, 0.14f, 0.6f));
        s.done("w_snail");
    }
    // صدفة عملاقة لوسط القاعة، بحجمها الحقيقي
    {
        std::vector<Vector4> t; for (int i = 0; i < 64; i++) { const float q = i / 63.0f, a = q * 6.4f * PI + 0.6f, r = 1.62f * expf(-1.75f * q); t.push_back({1.1f * q * (1 - 0.3f * q) - 0.3f, 2.0f - cosf(a) * r * 0.95f, -sinf(a) * r, 0.72f * expf(-1.5f * q)}); }
        auto f = [t](Vector3 p) { float d = 99; for (size_t i = 0; i < t.size(); i++) d = smin(d, Vector3Distance(p, {t[i].x, t[i].y, t[i].z}) - t[i].w * (1 + 0.035f * sinf(i * 2.6f)), 0.03f); const Vector4 m = t[0]; d = smax(d, -(Vector3Distance(p, {m.x, m.y - 0.1f, m.z - 0.55f}) - m.w * 0.80f), 0.05f); return smax(d, -p.y, 0.02f) + noise(p * 6) * 0.02f; };
        Material3 m = matte({0.80f, 0.52f, 0.50f}, 0.14f, 0.5f);
        s.part(sdf::mesh(f, {-1.6f, -0.05f, -2.4f}, {1.8f, 4.6f, 2.4f}, 0.060f), m);
        s.done("w_shell");
    }
    // طاحنة: لسان بصفوف أسنان
    {
        auto f = [](Vector3 p) { const float bend = 0.10f + 0.07f * cosf((p.z) * 13); return std::max(std::max(fabsf(p.x) - 0.062f, fabsf(p.y - bend) - 0.012f) * 0.6f, fabsf(p.z) - 0.145f); };
        s.part(sdf::mesh(f, {-0.075f, 0, -0.155f}, {0.075f, 0.20f, 0.155f}, 0.0062f), jelly({0.82f, 0.36f, 0.38f}, 0.05f));
        Geo t; for (int r = 0; r < 17; r++) for (int k = -4; k <= 4; k++) { const float z = -0.13f + r * 0.0160f, x = k * 0.0128f + 0.002f * (r % 2), y = 0.110f + 0.07f * cosf(z * 13); t.cylinder({x, y, z}, {x * 1.06f, y + 0.019f - 0.001f * abs(k), z + 0.010f}, 0.0050f, 0.0006f, 6); } s.part(t, matte({0.96f, 0.92f, 0.80f}, 0.15f, 0.3f));
        stand(s, 0.16f, 0.07f); s.done("w_radula");
    }
    // محار مفتوح بلؤلؤة
    {
        for (int k = 0; k < 2; k++) {
            auto f = [k](Vector3 p) { Vector3 q = p - Vector3{0, 0.035f, -0.09f}; if (k) { const float a = 0.95f; q = {q.x, q.y * cosf(a) - q.z * sinf(a), q.y * sinf(a) + q.z * cosf(a)}; q.y = -q.y; } const Vector3 c = q - Vector3{0, 0, 0.095f}; const float rib = 0.0030f * cosf(atan2f(q.x, q.z + 0.02f) * 34); const float o = ellipsoid(c, {0, 0, 0}, {0.125f + rib, 0.040f + rib, 0.100f + rib}), i = ellipsoid(c, {0, 0.006f, 0}, {0.113f, 0.036f, 0.088f}); return smax(smax(o, -i, 0.003f), c.y, 0.003f); };
            s.part(sdf::mesh(f, {-0.14f, -0.02f, -0.13f}, {0.14f, 0.24f, 0.13f}, 0.0060f), matte({0.66f, 0.60f, 0.62f}, 0.14f, 0.7f));
        }
        auto g = [](Vector3 p) { return smax(ellipsoid(p, {0, 0.018f, 0.005f}, {0.098f, 0.020f, 0.076f}), p.y - 0.030f - 0.005f * sinf(p.x * 60), 0.004f); };
        s.part(sdf::mesh(g, {-0.11f, -0.01f, -0.09f}, {0.11f, 0.05f, 0.10f}, 0.0060f), jelly({0.92f, 0.62f, 0.58f}, 0.08f));
        Material3 m = matte({0.96f, 0.93f, 0.95f}, 0.05f, 1.0f); m.emissive = {0.35f, 0.32f, 0.36f}; s.part(balls({{0.01f, 0.050f, 0.012f, 0.022f}}), m);
        s.done("w_clam");
    }
    // أخطبوط
    {
        auto f = [](Vector3 p) {
            float d = ellipsoid(p, {0, 0.185f, -0.050f}, {0.066f, 0.080f, 0.075f}); d = smin(d, ellipsoid(p, {0, 0.115f, 0.010f}, {0.050f, 0.042f, 0.046f}), 0.03f);
            for (int k = 0; k < 8; k++) { const float a = (k + 0.5f) * PI / 4; Vector3 prev = {cosf(a) * 0.030f, 0.090f, 0.01f + sinf(a) * 0.030f}; for (int i = 1; i <= 7; i++) { const float t = i / 7.0f, b = a + 0.55f * sinf(t * 4 + k * 1.7f) * t, r = 0.03f + 0.155f * t; const Vector3 q = {cosf(b) * r, 0.090f * (1 - t) * (1 - t) + 0.012f + 0.026f * std::max(0.0f, sinf(t * 6 + k)) * t, 0.01f + sinf(b) * r}; d = smin(d, capsule(p, prev, q, 0.0190f * (1 - 0.8f * (t - 0.14f)), 0.0190f * (1 - 0.8f * t)), 0.008f); prev = q; } }
            return smax(d, -p.y, 0.002f) + noise(p * 70) * 0.0028f;
        };
        s.part(sdf::mesh(f, {-0.22f, -0.005f, -0.22f}, {0.22f, 0.28f, 0.23f}, 0.0064f), matte({0.62f, 0.22f, 0.14f}, 0.2f, 0.6f));
        s.part(balls({{0.036f, 0.134f, 0.030f, 0.0135f}, {-0.036f, 0.134f, 0.030f, 0.0135f}}), matte({0.92f, 0.78f, 0.36f}, 0.08f)); Geo e; for (float x : {-0.040f, 0.040f}) e.box({x, 0.135f, 0.0418f}, {0.014f, 0.0045f, 0.004f}, 0.001f); s.part(e, matte({0.01f, 0.01f, 0.01f}, 0.05f));
        s.done("w_octo");
    }
    // حبار مقطوع يظهر قلبه وأوعيته
    {
        auto f = [](Vector3 p) { p.y -= 0.12f; float d = capsule(p, {0, 0, -0.14f}, {0, 0, 0.04f}, 0.010f, 0.046f); d = smin(d, ellipsoid(p, {0, 0, 0.085f}, {0.034f, 0.030f, 0.036f}), 0.014f); d = smin(d, sdf::box(p, {0, 0, -0.115f}, {0.060f * sat((p.z + 0.17f) * 14), 0.0035f, 0.040f}, 0.003f), 0.012f); for (int k = 0; k < 8; k++) { const float a = k * PI / 4; d = smin(d, capsule(p, {cosf(a) * 0.018f, sinf(a) * 0.016f, 0.105f}, {cosf(a) * 0.042f, sinf(a) * 0.036f, 0.185f}, 0.0085f, 0.0018f), 0.005f); } const float cut = ellipsoid(p, {0, 0.055f, -0.02f}, {0.034f, 0.052f, 0.070f}); return smax(d, -cut, 0.003f); };
        s.part(sdf::mesh(f, {-0.08f, 0.06f, -0.18f}, {0.08f, 0.18f, 0.20f}, 0.0052f), matte({0.86f, 0.58f, 0.56f}, 0.16f, 0.7f));
        Geo v; v.tube({{0, 0.128f, -0.08f}, {0.004f, 0.130f, -0.05f}, {0, 0.130f, -0.02f}, {-0.004f, 0.130f, 0.02f}, {0, 0.126f, 0.045f}}, 0.0042f, 8); v.tube({{0, 0.130f, -0.02f}, {0.018f, 0.128f, -0.034f}, {0.022f, 0.126f, -0.06f}}, 0.0032f, 8); v.tube({{0, 0.130f, -0.02f}, {-0.018f, 0.128f, -0.034f}, {-0.022f, 0.126f, -0.06f}}, 0.0032f, 8); s.part(v, matte({0.20f, 0.34f, 0.82f}, 0.2f)); s.part(balls({{0, 0.133f, -0.02f, 0.013f}, {0.018f, 0.130f, -0.034f, 0.008f}, {-0.018f, 0.130f, -0.034f, 0.008f}}), jelly({0.80f, 0.10f, 0.14f}, 0.15f)); s.part(balls({{0.032f, 0.126f, 0.088f, 0.011f}, {-0.032f, 0.126f, 0.088f, 0.011f}}), matte({0.02f, 0.02f, 0.03f}, 0.05f));
        stand(s, 0.085f, 0.06f); s.done("w_squid");
    }
    // حبار ينفث حبرًا
    {
        std::vector<Vector4> ink; for (int k = 0; k < 34; k++) { const float t = k / 33.0f, a = k * 2.4f, r = 0.02f + 0.055f * t; ink.push_back({cosf(a) * r, 0.12f + sinf(a) * r * 0.8f, 0.05f + 0.12f * t, 0.018f + 0.024f * t}); }
        s.part(balls(ink), matte({0.02f, 0.02f, 0.05f}, 0.8f, 0.2f));
        auto f = [](Vector3 p) { p.y -= 0.14f; float d = capsule(p, {0, 0.01f, -0.16f}, {0, 0, -0.04f}, 0.012f, 0.040f); d = smin(d, sdf::box(p, {0, 0.008f, -0.135f}, {0.052f, 0.003f, 0.030f}, 0.003f), 0.012f); for (int k = 0; k < 8; k++) { const float a = k * PI / 4; d = smin(d, capsule(p, {cosf(a) * 0.02f, sinf(a) * 0.018f, -0.01f}, {cosf(a) * 0.044f, sinf(a) * 0.040f, 0.075f}, 0.009f, 0.002f), 0.006f); } return d; };
        s.part(sdf::mesh(f, {-0.07f, 0.08f, -0.19f}, {0.07f, 0.20f, 0.09f}, 0.0056f), matte({0.92f, 0.46f, 0.34f}, 0.16f, 0.8f)); stand(s, 0.11f, 0.06f); s.done("w_ink");
    }
    // مقطع دودة أرض بهلبها
    {
        auto disc = [&](float r0, float r1, Vector3 c, float z) { Geo g, q; g.lathe({{r0, -0.014f}, {r1, -0.014f}, {r1, 0.014f}, {r0, 0.014f}, {r0, -0.014f}}, 44); q.add(g, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, 0.135f, z))); s.part(q, matte(c, 0.35f, 0.3f)); };
        disc(0.098f, 0.108f, {0.62f, 0.30f, 0.26f}, 0); disc(0.088f, 0.098f, {0.84f, 0.48f, 0.40f}, 0); disc(0.070f, 0.088f, {0.72f, 0.26f, 0.24f}, 0); disc(0.026f, 0.042f, {0.90f, 0.66f, 0.30f}, 0);
        Geo h; for (float a : {0.55f, 0.75f, 2.39f, 2.59f, 3.75f, 3.95f, 5.47f, 5.67f}) { const Vector3 d = {cosf(a), sinf(a), 0}; h.cylinder(Vector3{0, 0.135f, 0} + d * 0.085f, Vector3{0, 0.135f, 0} + d * 0.140f, 0.0035f, 0.0008f, 6); } s.part(h, matte({0.16f, 0.10f, 0.06f}, 0.3f)); s.part(balls({{0, 0.192f, 0, 0.012f}, {0, 0.080f, 0, 0.009f}}), matte({0.80f, 0.06f, 0.08f}, 0.15f)); stand(s, 0.030f, 0.07f); s.done("w_cut");
    }
    // دودة شوكية
    {
        std::vector<Vector3> p; for (int i = 0; i <= 44; i++) { const float t = i / 44.0f; p.push_back({0.050f * sinf(t * 6.4f), 0.028f, 0.17f - 0.34f * t}); }
        Geo g, h; for (int i = 0; i <= 44; i++) { const float t = i / 44.0f, r = 0.026f * powf(sinf(PI * (0.10f + 0.86f * t)), 0.6f); g.sphere(p[i], r, 14, 8); for (float sd : {-1.0f, 1.0f}) for (int k = 0; k < 4; k++) h.cylinder(p[i] + Vector3{sd * r * 0.8f, 0, 0}, p[i] + Vector3{sd * (r + 0.034f), 0.012f * (k - 1.2f), 0.004f * (k - 2)}, 0.0014f, 0.0003f, 4); } s.part(g, matte({0.70f, 0.24f, 0.10f}, 0.18f, 0.8f)); s.part(h, matte({0.96f, 0.86f, 0.62f}, 0.3f)); s.part(balls({{0.012f, 0.044f, 0.176f, 0.004f}, {-0.008f, 0.044f, 0.176f, 0.004f}}), matte({0.01f, 0.01f, 0.01f}, 0.05f)); s.done("w_poly");
    }
    // علقة
    {
        std::vector<Vector3> p; for (int i = 0; i <= 40; i++) { const float t = i / 40.0f; p.push_back({0.02f * sinf(t * 5), 0.022f + 0.075f * sinf(t * PI) , 0.115f - 0.23f * t}); }
        s.part(body(p, [](float t) { return (0.014f + 0.019f * t) * (1 + 0.05f * sinf(t * 150)); }), matte({0.10f, 0.12f, 0.07f}, 0.12f, 0.7f)); Geo c; c.cylinder({0, 0, 0.115f}, {0, 0.012f, 0.115f}, 0.022f, 0.016f, 20); c.cylinder({-0.019f, 0, -0.115f}, {-0.019f, 0.014f, -0.115f}, 0.040f, 0.030f, 22); s.part(c, matte({0.22f, 0.20f, 0.12f}, 0.2f, 0.5f)); s.done("w_leech");
    }
}

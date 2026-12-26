// نماذج الجناح الثامن: قشريات وعنكبيات وحشرات وذوات أرجل كثيرة، وشخصية الأستاذ عبدالرحمن.
#include <functional>
#include "Sculptor.h"
#include "Specimens.h"

namespace {
// قشرة كايتين لامعة
Material3 shell(Vector3 c, float rough = 0.22f) { return matte(c, rough, 0.6f); }
Material3 lit(Vector3 c, float k) { Material3 m = matte(c, 0.25f); m.emissive = c * k; return m; }
void stand(Sculptor& s, float h, float r = 0.08f) {
    Geo g;
    g.cylinder({0, 0, 0}, {0, h, 0}, 0.007f, 0.007f, 10);
    g.cylinder({0, 0, 0}, {0, 0.010f, 0}, r, r * 0.93f, 28);
    Material3 m = matte({0.35f, 0.33f, 0.30f}, 0.35f);
    m.metal = 0.9f;
    s.part(g, m);
}
// ساق بمفاصل: كل قطعة تضيق نحو طرفها، وعند كل مفصل كرة
void limb(Geo& g, const std::vector<Vector3>& p, float r0, float r1, bool spines = false) {
    const int n = (int)p.size();
    for (int i = 0; i + 1 < n; i++) {
        const float a = mixf(r0, r1, i / (float)(n - 1)), b = mixf(r0, r1, (i + 1) / (float)(n - 1));
        g.cylinder(p[i], p[i + 1], a, b * 0.86f, 12);
        g.sphere(p[i], a * 1.12f, 12, 8);
        if (spines && i > 0) for (int k = 1; k < 5; k++) { const Vector3 q = Vector3Lerp(p[i], p[i + 1], k / 5.0f); g.cylinder(q, q + Vector3{0, -a * 1.1f, a * 1.4f}, a * 0.28f, 0.0002f, 5); }
    }
    g.sphere(p[n - 1], r1 * 0.9f, 10, 6);
}
void legs(Geo& g, int pairs, float z0, float dz, float y, float in, float out, float knee, float r, float fan = 0.5f, bool spines = false) {
    for (int k = 0; k < pairs; k++) for (float s : {-1.0f, 1.0f}) {
        const float t = pairs > 1 ? k / (float)(pairs - 1) - 0.5f : 0, z = z0 - k * dz, f = -t * fan * out;
        limb(g, {{s * in, y, z}, {s * (in + (out - in) * 0.42f), y + knee, z + f * 0.45f}, {s * (in + (out - in) * 0.80f), y * 0.45f, z + f * 0.9f}, {s * out, 0.003f, z + f * 1.15f}}, r, r * 0.35f, spines);
    }
}
void feelers(Geo& g, Vector3 from, float side, float up, float fwd, float r) {
    for (float s : {-1.0f, 1.0f}) {
        std::vector<Vector3> p;
        for (int i = 0; i <= 18; i++) { const float t = i / 18.0f; p.push_back({s * (from.x + side * t), from.y + up * sinf(t * 1.9f), from.z + fwd * t}); }
        g.tube(p, r, 6);
    }
}
// كلاب: كف منتفخ وإصبعان
Geo pincer(Vector3 at, float yaw, float k, float open = 0.35f) {
    auto f = [open](Vector3 p) {
        float d = ellipsoid(p, {0, 0, 0.030f}, {0.022f, 0.016f, 0.036f});
        const float a = open * 0.055f;
        d = smin(d, capsule(p, {-0.012f, 0, 0.055f}, {-0.012f - a * 0.4f, 0, 0.110f}, 0.0105f, 0.0030f), 0.010f);
        d = smin(d, capsule(p, {0.012f, 0, 0.055f}, {0.022f + a, 0, 0.088f}, 0.0085f, 0.0055f), 0.008f);
        d = smin(d, capsule(p, {0.022f + a, 0, 0.088f}, {0.008f + a * 0.3f, 0, 0.114f}, 0.0055f, 0.0022f), 0.004f);
        return d + 0.0012f * sinf(p.z * 700) * (p.z > 0.06f ? 1 : 0);
    };
    Geo g;
    g.add(sdf::mesh(f, {-0.05f, -0.022f, -0.012f}, {0.055f, 0.022f, 0.122f}, 0.0040f), trs(at, yaw, {k, k, k}));
    return g;
}
Geo carve(const sdf::Field& f, Vector3 lo, Vector3 hi, float cell) { return sdf::mesh(f, lo, hi, cell); }
const Vector3 kRed8 = {0.56f, 0.13f, 0.06f}, kTan = {0.62f, 0.42f, 0.16f}, kDark = {0.10f, 0.055f, 0.035f}, kGreen8 = {0.30f, 0.38f, 0.10f};

Geo scorpion() {
    Geo g;
    for (int k = 0; k < 7; k++) { Geo b; b.sphere({0, 0, 0}, 1, 22, 12); g.add(b, MatrixMultiply(MatrixScale(0.040f - 0.0016f * abs(k - 3), 0.017f, 0.0165f), MatrixTranslate(0, 0.045f, 0.035f - k * 0.020f))); }
    { Geo b; b.sphere({0, 0, 0}, 1, 24, 14); g.add(b, MatrixMultiply(MatrixScale(0.036f, 0.019f, 0.036f), MatrixTranslate(0, 0.045f, 0.066f))); }
    for (int k = 0; k < 6; k++) { const float a = -0.35f + k * 0.52f; Geo b; b.sphere({0, 0, 0}, 1, 16, 10); g.add(b, MatrixMultiply(MatrixMultiply(MatrixScale(0.014f - 0.0006f * k, 0.014f - 0.0006f * k, 0.022f), MatrixRotateX(a)), MatrixTranslate(0, 0.050f + 0.075f * (1 - cosf(a + 0.35f)), -0.112f - 0.072f * sinf(std::min(PI, a + 0.35f))))); }
    g.sphere({0, 0.196f, -0.098f}, 0.0165f, 16, 10);
    g.tube({{0, 0.200f, -0.088f}, {0, 0.206f, -0.066f}, {0, 0.196f, -0.050f}, {0, 0.184f, -0.046f}}, 0.0044f, 8);
    legs(g, 4, 0.060f, 0.021f, 0.044f, 0.030f, 0.115f, 0.028f, 0.0062f, 0.9f);
    for (float s : {-1.0f, 1.0f}) { limb(g, {{s * 0.026f, 0.046f, 0.088f}, {s * 0.080f, 0.060f, 0.100f}, {s * 0.092f, 0.056f, 0.140f}}, 0.0105f, 0.0105f); g.add(pincer({s * 0.092f, 0.056f, 0.140f}, -s * 0.30f, 0.74f), MatrixIdentity()); }
    return g;
}
}  // namespace

void addArthropods(World& w) {
    Sculptor s{w, {}};
    // سرطان البحر
    {
        auto f = [](Vector3 p) { float d = ellipsoid(p, {0, 0.062f, 0}, {0.092f, 0.032f, 0.066f}); for (int k = 0; k < 6; k++) for (float q : {-1.0f, 1.0f}) { const float a = 0.25f + k * 0.20f; d = smin(d, capsule(p, {q * cosf(a) * 0.082f, 0.066f, sinf(a) * 0.060f}, {q * cosf(a) * 0.098f, 0.068f, sinf(a) * 0.074f}, 0.005f, 0.001f), 0.004f); } return d + noise(p * 60) * 0.0028f + noise(p * 170) * 0.0010f; };
        s.part(carve(f, {-0.115f, 0.02f, -0.075f}, {0.115f, 0.105f, 0.090f}, 0.0048f), shell({0.60f, 0.20f, 0.08f}, 0.3f));
        Geo g; legs(g, 4, 0.030f, 0.024f, 0.054f, 0.070f, 0.165f, 0.040f, 0.0085f, 0.7f);
        for (float q : {-1.0f, 1.0f}) { limb(g, {{q * 0.066f, 0.056f, 0.044f}, {q * 0.120f, 0.062f, 0.078f}, {q * 0.098f, 0.060f, 0.112f}}, 0.013f, 0.013f); g.add(pincer({q * 0.098f, 0.060f, 0.108f}, q * -0.75f, q > 0 ? 0.92f : 0.74f), MatrixIdentity()); }
        s.part(g, shell({0.66f, 0.26f, 0.10f}));
        Geo e; for (float q : {-1.0f, 1.0f}) e.cylinder({q * 0.022f, 0.075f, 0.062f}, {q * 0.026f, 0.100f, 0.074f}, 0.0035f, 0.0035f, 8); s.part(e, shell(kTan));
        s.part(balls({{0.026f, 0.104f, 0.075f, 0.0075f}, {-0.026f, 0.104f, 0.075f, 0.0075f}}), matte({0.01f, 0.01f, 0.012f}, 0.05f));
        s.done("x_crab");
    }
    // جراد البحر
    {
        Geo g;
        for (int k = 0; k < 6; k++) { Geo b; b.sphere({0, 0, 0}, 1, 22, 12); g.add(b, MatrixMultiply(MatrixMultiply(MatrixScale(0.034f - 0.0024f * k, 0.030f - 0.0022f * k, 0.020f), MatrixRotateX(k * 0.10f)), MatrixTranslate(0, 0.058f - 0.0012f * k * k, -0.022f - k * 0.024f))); }
        for (int k = -2; k <= 2; k++) { Geo b; b.sphere({0, 0, 0.028f}, 0.02f, 12, 8); g.add(b, MatrixMultiply(MatrixMultiply(MatrixScale(0.8f, 0.22f, 1.5f), MatrixRotateY(PI + k * 0.46f)), MatrixTranslate(0, 0.024f, -0.138f))); }
        s.part(g, shell(kRed8));
        auto f = [](Vector3 p) { float d = smin(ellipsoid(p, {0, 0.062f, 0.036f}, {0.036f, 0.034f, 0.066f}), capsule(p, {0, 0.080f, 0.085f}, {0, 0.082f, 0.128f}, 0.011f, 0.001f), 0.014f); d = smax(d, -(fabsf(p.z - 0.030f - fabsf(p.x) * 0.5f) - 0.0012f), 0.003f); return d + noise(p * 110) * 0.0016f; };
        s.part(carve(f, {-0.045f, 0.02f, -0.035f}, {0.045f, 0.105f, 0.135f}, 0.0040f), shell({0.60f, 0.15f, 0.07f}, 0.3f));
        Geo l; legs(l, 4, 0.062f, 0.022f, 0.050f, 0.026f, 0.100f, 0.026f, 0.0055f, 0.6f);
        for (float q : {-1.0f, 1.0f}) { limb(l, {{q * 0.026f, 0.052f, 0.084f}, {q * 0.066f, 0.058f, 0.104f}, {q * 0.074f, 0.052f, 0.136f}}, 0.0095f, 0.011f); l.add(pincer({q * 0.074f, 0.052f, 0.132f}, q * -0.24f, q > 0 ? 0.98f : 0.80f), MatrixIdentity()); for (int k = 0; k < 4; k++) limb(l, {{q * 0.014f, 0.034f, -0.030f - k * 0.024f}, {q * 0.020f, 0.016f, -0.036f - k * 0.024f}}, 0.0040f, 0.0028f); }
        feelers(l, {0.012f, 0.076f, 0.108f}, 0.110f, 0.10f, 0.02f, 0.0019f); feelers(l, {0.006f, 0.080f, 0.110f}, 0.024f, 0.045f, 0.055f, 0.0012f);
        s.part(l, shell({0.66f, 0.22f, 0.10f}));
        s.part(balls({{0.019f, 0.084f, 0.092f, 0.0062f}, {-0.019f, 0.084f, 0.092f, 0.0062f}}), matte({0.01f, 0.01f, 0.012f}, 0.05f));
        s.done("x_lobster");
    }
    // عنكبوت بفرو
    {
        auto f = [](Vector3 p) { return smin(ellipsoid(p, {0, 0.062f, 0.034f}, {0.030f, 0.020f, 0.036f}), smin(ellipsoid(p, {0, 0.070f, -0.052f}, {0.042f, 0.038f, 0.052f}), capsule(p, {0, 0.062f, 0}, {0, 0.064f, -0.012f}, 0.009f, 0.009f), 0.008f), 0.006f); };
        s.fur(hairy(carve(f, {-0.05f, 0.02f, -0.11f}, {0.05f, 0.115f, 0.08f}, 0.0046f), [](Vector3) { return 1.0f; }), 0.013f, 130, {0.10f, 0.05f, 0.03f}, {0.46f, 0.28f, 0.14f}, {0.7f, 0.5f, 0.3f});
        Geo g; for (int k = 0; k < 4; k++) for (float q : {-1.0f, 1.0f}) { const float a = (0.85f - k * 0.52f), dx = cosf(a), dz = sinf(a); limb(g, {{q * 0.024f, 0.060f, 0.052f - k * 0.013f}, {q * (0.024f + dx * 0.062f), 0.118f, 0.044f + dz * 0.052f - k * 0.012f}, {q * (0.024f + dx * 0.120f), 0.060f, 0.040f + dz * 0.110f - k * 0.012f}, {q * (0.024f + dx * 0.146f), 0.003f, 0.038f + dz * 0.146f - k * 0.012f}}, 0.0082f, 0.0030f, true); }
        for (float q : {-1.0f, 1.0f}) { limb(g, {{q * 0.012f, 0.056f, 0.064f}, {q * 0.018f, 0.052f, 0.092f}, {q * 0.014f, 0.036f, 0.106f}}, 0.0062f, 0.0050f); g.cylinder({q * 0.008f, 0.052f, 0.066f}, {q * 0.007f, 0.026f, 0.076f}, 0.0066f, 0.0010f, 8); g.cylinder({q * 0.006f, 0.056f, -0.100f}, {q * 0.008f, 0.050f, -0.118f}, 0.0040f, 0.0016f, 8); }
        s.part(g, shell(kDark, 0.4f));
        s.part(balls({{0.006f, 0.076f, 0.064f, 0.0042f}, {-0.006f, 0.076f, 0.064f, 0.0042f}, {0.015f, 0.074f, 0.058f, 0.0032f}, {-0.015f, 0.074f, 0.058f, 0.0032f}, {0.007f, 0.068f, 0.069f, 0.0026f}, {-0.007f, 0.068f, 0.069f, 0.0026f}, {0.017f, 0.067f, 0.062f, 0.0024f}, {-0.017f, 0.067f, 0.062f, 0.0024f}}), matte({0.02f, 0.01f, 0.01f}, 0.03f));
        s.done("x_spider");
    }
    { s.part(scorpion(), shell({0.70f, 0.48f, 0.14f})); s.part(balls({{0.006f, 0.064f, 0.070f, 0.0032f}, {-0.006f, 0.064f, 0.070f, 0.0032f}}), matte({0.01f, 0.01f, 0.01f}, 0.04f)); s.done("x_scorp"); }
    // هيكل منسلخ: قشرة عقرب شاحبة نصف شفافة
    { Material3 m = lit({0.92f, 0.84f, 0.64f}, 0.10f); m.rim = 0.9f; m.twoSided = true; s.part(scorpion(), m); Geo c; c.tube({{0, 0.066f, 0.095f}, {0.003f, 0.067f, 0.06f}, {-0.002f, 0.064f, 0.02f}, {0.002f, 0.064f, -0.04f}, {0, 0.062f, -0.08f}}, 0.0034f, 6); s.part(c, matte({0.05f, 0.03f, 0.02f})); s.done("x_molt"); }
    // جرادة
    {
        Geo g;
        for (int k = 0; k < 8; k++) { Geo b; b.sphere({0, 0, 0}, 1, 18, 10); g.add(b, MatrixMultiply(MatrixScale(0.020f - 0.0014f * k, 0.023f - 0.0017f * k, 0.0155f), MatrixTranslate(0, 0.072f - 0.0022f * k, -0.004f - k * 0.0185f))); }
        { Geo b; b.sphere({0, 0, 0}, 1, 22, 14); g.add(b, MatrixMultiply(MatrixScale(0.024f, 0.030f, 0.036f), MatrixTranslate(0, 0.078f, 0.034f))); }
        { Geo b; b.sphere({0, 0, 0}, 1, 20, 14); g.add(b, MatrixMultiply(MatrixMultiply(MatrixScale(0.019f, 0.031f, 0.019f), MatrixRotateX(0.25f)), MatrixTranslate(0, 0.080f, 0.080f))); }
        s.part(g, shell(kGreen8, 0.35f));
        Geo l; legs(l, 2, 0.052f, 0.026f, 0.060f, 0.016f, 0.070f, 0.012f, 0.0046f, 0.9f);
        for (float q : {-1.0f, 1.0f}) { limb(l, {{q * 0.020f, 0.066f, 0.006f}, {q * 0.044f, 0.138f, -0.066f}}, 0.0125f, 0.0050f); limb(l, {{q * 0.044f, 0.138f, -0.066f}, {q * 0.056f, 0.006f, -0.104f}, {q * 0.060f, 0.003f, -0.080f}}, 0.0046f, 0.0026f, true); }
        feelers(l, {0.007f, 0.102f, 0.092f}, 0.050f, 0.040f, 0.065f, 0.0015f);
        for (float q : {-1.0f, 1.0f}) l.cylinder({q * 0.007f, 0.056f, 0.094f}, {q * 0.004f, 0.046f, 0.092f}, 0.0040f, 0.0020f, 8);
        s.part(l, shell({0.40f, 0.34f, 0.10f}, 0.35f));
        Geo v; for (float q : {-1.0f, 1.0f}) { v.quad({q * 0.004f, 0.105f, 0.034f}, {q * 0.024f, 0.092f, 0.030f}, {q * 0.022f, 0.074f, -0.168f}, {q * 0.003f, 0.088f, -0.172f}, {1, 1}); }
        Material3 vm = matte({0.50f, 0.42f, 0.20f}, 0.4f, 0.4f); vm.twoSided = true; s.part(v, vm);
        s.part(balls({{0.017f, 0.092f, 0.086f, 0.0092f}, {-0.017f, 0.092f, 0.086f, 0.0092f}}), matte({0.22f, 0.07f, 0.03f}, 0.12f));
        s.done("x_locust");
    }
    // ذات أرجل مئة، ثم ذات أرجل ألف ملتفة
    for (int kind = 0; kind < 2; kind++) {
        Geo g, l;
        const int n = kind ? 46 : 20;
        for (int k = 0; k < n; k++) {
            const float t = k / (float)(n - 1), a = kind ? t * 4.4f * PI : 0, r = kind ? 0.112f - 0.075f * t : 0;
            const Vector3 p = kind ? Vector3{cosf(a) * r, 0.026f, sinf(a) * r} : Vector3{0.042f * sinf(t * 7.4f), 0.026f, 0.150f - 0.300f * t}, dir = kind ? Vector3{-sinf(a), 0, cosf(a)} : Vector3Normalize(Vector3{0.042f * 7.4f * cosf(t * 7.4f), 0, -0.300f}), sd = {dir.z, 0, -dir.x};
            Geo b; b.sphere({0, 0, 0}, 1, 16, 10);
            const float wd = kind ? 0.0155f : 0.0185f - 0.006f * powf(fabsf(t - 0.4f) * 1.5f, 2);
            g.add(b, MatrixMultiply(MatrixMultiply(MatrixScale(wd, kind ? 0.0155f : 0.0085f, kind ? 0.0092f : 0.0105f), MatrixRotateY(atan2f(dir.x, dir.z))), MatrixTranslate(p.x, p.y, p.z)));
            for (float q : {-1.0f, 1.0f}) for (int j = 0; j < (kind ? 2 : 1); j++) { const Vector3 o = p + sd * (q * wd * 0.8f) + dir * (j * 0.004f); limb(l, {o, o + sd * (q * (kind ? 0.007f : 0.022f)) + Vector3{0, kind ? 0.0f : 0.012f, 0}, o + sd * (q * (kind ? 0.009f : 0.040f)) - dir * (kind ? 0.0f : 0.010f) - Vector3{0, 0.023f, 0}}, kind ? 0.0014f : 0.0030f, kind ? 0.0008f : 0.0010f); }
        }
        if (!kind) { feelers(l, {0.006f, 0.030f, 0.158f}, 0.045f, 0.022f, 0.045f, 0.0018f); for (float q : {-1.0f, 1.0f}) l.tube({{q * 0.012f, 0.024f, 0.148f}, {q * 0.022f, 0.022f, 0.160f}, {q * 0.014f, 0.020f, 0.172f}, {q * 0.004f, 0.020f, 0.174f}}, 0.0034f, 7); }
        s.part(g, shell(kind ? Vector3{0.16f, 0.09f, 0.06f} : Vector3{0.46f, 0.12f, 0.05f}));
        s.part(l, shell(kind ? Vector3{0.42f, 0.20f, 0.10f} : Vector3{0.78f, 0.46f, 0.10f}));
        s.done(kind ? "x_mill" : "x_cent");
    }
    // سرعوف: رأس وصدر وبطن بألوان مختلفة
    {
        Geo h, t, a, l;
        { Geo b; b.sphere({0, 0, 0}, 1, 20, 12); h.add(b, MatrixMultiply(MatrixScale(0.024f, 0.017f, 0.013f), MatrixTranslate(0, 0.222f, 0.078f))); }
        s.part(h, shell({0.86f, 0.62f, 0.14f}));
        t.cylinder({0, 0.120f, 0.006f}, {0, 0.212f, 0.070f}, 0.014f, 0.0085f, 16); t.sphere({0, 0.120f, 0.006f}, 0.0145f, 14, 10); t.sphere({0, 0.210f, 0.068f}, 0.010f, 14, 10); s.part(t, shell({0.34f, 0.52f, 0.14f}, 0.35f));
        for (int k = 0; k < 7; k++) { Geo b; b.sphere({0, 0, 0}, 1, 18, 10); a.add(b, MatrixMultiply(MatrixScale(0.021f - 0.0018f * abs(k - 2), 0.017f - 0.0012f * k, 0.018f), MatrixTranslate(0, 0.112f - k * 0.005f, -0.016f - k * 0.021f))); } s.part(a, shell({0.52f, 0.30f, 0.12f}, 0.35f));
        legs(l, 2, 0.002f, 0.016f, 0.112f, 0.010f, 0.105f, 0.034f, 0.0040f, 1.3f);
        for (float q : {-1.0f, 1.0f}) { limb(l, {{q * 0.010f, 0.196f, 0.060f}, {q * 0.026f, 0.134f, 0.094f}}, 0.0062f, 0.0062f); limb(l, {{q * 0.026f, 0.134f, 0.094f}, {q * 0.028f, 0.206f, 0.134f}}, 0.0098f, 0.0060f, true); limb(l, {{q * 0.028f, 0.206f, 0.134f}, {q * 0.022f, 0.146f, 0.146f}, {q * 0.018f, 0.130f, 0.136f}}, 0.0060f, 0.0018f, true); }
        feelers(l, {0.006f, 0.236f, 0.086f}, 0.045f, 0.030f, 0.040f, 0.0013f); s.part(l, shell({0.40f, 0.56f, 0.18f}, 0.35f));
        s.part(balls({{0.024f, 0.228f, 0.080f, 0.0095f}, {-0.024f, 0.228f, 0.080f, 0.0095f}}), matte({0.10f, 0.14f, 0.05f}, 0.08f));
        s.done("x_mantis");
    }
    // مفصل مقطوع: درع خارجي وعضلتان من الداخل
    {
        for (int k = 0; k < 2; k++) {
            const Vector3 a = k ? Vector3{0, 0.150f, 0} : Vector3{0, 0.020f, -0.050f}, b = k ? Vector3{0, 0.225f, 0.120f} : Vector3{0, 0.142f, -0.006f};
            auto f = [a, b, k](Vector3 p) { float d = capsule(p, a, b, k ? 0.032f : 0.042f, k ? 0.026f : 0.034f); d = std::max(d, -capsule(p, a, b, k ? 0.024f : 0.034f, k ? 0.018f : 0.026f)); return smax(d, p.x - 0.004f, 0.002f); };
            s.part(carve(f, {-0.05f, -0.03f, -0.10f}, {0.01f, 0.265f, 0.155f}, 0.0048f), shell({0.46f, 0.22f, 0.08f}));
        }
        for (float q : {-1.0f, 1.0f}) { auto f = [q](Vector3 p) { return smin(ellipsoid(p, {-0.004f, 0.080f + q * 0.004f, -0.028f + q * 0.016f}, {0.012f, 0.050f, 0.012f}), capsule(p, {-0.004f, 0.120f, -0.014f + q * 0.014f}, {-0.004f, 0.166f + (q > 0 ? 0 : 0.016f), 0.018f + q * 0.010f}, 0.0050f, 0.0036f), 0.012f) + 0.0012f * sinf(p.y * 900 + p.z * 500); }; s.part(carve(f, {-0.03f, 0.01f, -0.08f}, {0.02f, 0.20f, 0.05f}, 0.0042f), matte({0.62f, 0.12f, 0.10f}, 0.3f, 0.5f)); }
        s.done("x_joint");
    }
    // رأس بفقيم وعيون مركبة سداسية السطوح
    {
        auto f = [](Vector3 p) { float d = ellipsoid(p, {0, 0.125f, 0}, {0.068f, 0.082f, 0.056f}); return smin(d, ellipsoid(p, {0, 0.062f, 0.028f}, {0.034f, 0.024f, 0.028f}), 0.02f) + noise(p * 40) * 0.003f; };
        s.fur(hairy(carve(f, {-0.09f, 0.03f, -0.07f}, {0.09f, 0.22f, 0.07f}, 0.0058f), [](Vector3 p) { return p.z < 0.02f ? 1.0f : 0.3f; }), 0.010f, 120, {0.10f, 0.06f, 0.03f}, {0.42f, 0.28f, 0.12f}, {0.7f, 0.5f, 0.3f});
        Geo e, hx;
        for (float q : {-1.0f, 1.0f}) {
            Geo b; b.sphere({0, 0, 0}, 1, 26, 18); e.add(b, MatrixMultiply(MatrixScale(0.030f, 0.046f, 0.036f), MatrixTranslate(q * 0.054f, 0.146f, 0.020f)));
            for (int i = 0; i < 260; i++) { const float y = 1 - 2 * (i + 0.5f) / 260, r = sqrtf(1 - y * y), a = i * 2.39996f; const Vector3 n = {cosf(a) * r, y, sinf(a) * r}; if (n.z < -0.3f || n.x * q < -0.35f) continue; const Vector3 c = {q * 0.054f + n.x * 0.030f, 0.146f + n.y * 0.046f, 0.020f + n.z * 0.036f}; hx.cylinder(c, c + n * 0.0016f, 0.0036f, 0.0026f, 6); }
        }
        s.part(e, matte({0.12f, 0.02f, 0.02f}, 0.1f)); s.part(hx, matte({0.62f, 0.10f, 0.06f}, 0.08f, 0.6f));
        Geo j; for (float q : {-1.0f, 1.0f}) { j.tube({{q * 0.030f, 0.060f, 0.040f}, {q * 0.044f, 0.040f, 0.058f}, {q * 0.030f, 0.018f, 0.068f}, {q * 0.006f, 0.010f, 0.068f}}, 0.0085f, 10); for (int k = 0; k < 4; k++) j.cylinder({q * (0.036f - k * 0.009f), 0.030f - k * 0.005f, 0.066f}, {q * (0.026f - k * 0.009f), 0.036f - k * 0.005f, 0.068f}, 0.0036f, 0.0005f, 6); }
        feelers(j, {0.014f, 0.180f, 0.044f}, 0.095f, 0.080f, 0.050f, 0.0034f); s.part(j, shell(kDark));
        s.done("x_head");
    }
    // رئة كتبية وقصبة هوائية
    {
        Geo p, c, t;
        for (int k = 0; k < 9; k++) { Geo b; b.sphere({0, 0, 0}, 1, 22, 8); p.add(b, MatrixMultiply(MatrixScale(0.052f, 0.0036f, 0.040f), MatrixTranslate(-0.070f, 0.060f + k * 0.017f, 0))); }
        s.part(p, lit({0.86f, 0.36f, 0.34f}, 0.06f));
        auto f = [](Vector3 q) { float d = ellipsoid(q, {-0.070f, 0.128f, 0}, {0.068f, 0.100f, 0.056f}); d = std::max(d, -ellipsoid(q, {-0.070f, 0.128f, 0}, {0.060f, 0.092f, 0.048f})); return smax(d, q.z - 0.006f, 0.002f); };
        s.part(carve(f, {-0.15f, 0.02f, -0.065f}, {0.01f, 0.24f, 0.012f}, 0.0052f), shell({0.50f, 0.30f, 0.14f}));
        std::function<void(Vector3, Vector3, float, float, int)> grow = [&](Vector3 a, Vector3 d, float len, float r, int depth) { const Vector3 b = a + d * len; t.cylinder(a, b, r, r * 0.72f, 10); t.sphere(b, r * 0.74f, 10, 6); if (depth == 0) return; for (int k = 0; k < 3; k++) { const float x = k * 2.1f + depth; grow(b, Vector3Normalize(d + Vector3{cosf(x) * 0.75f, 0.10f, sinf(x) * 0.75f}), len * 0.66f, r * 0.62f, depth - 1); } };
        grow({0.090f, 0.012f, 0}, {0, 1, 0}, 0.078f, 0.0125f, 3); s.part(t, lit({0.66f, 0.84f, 0.92f}, 0.07f));
        c.torus(0.020f, 0.0060f, 8, 26); Geo c2; c2.add(c, MatrixTranslate(0.090f, 0.012f, 0)); s.part(c2, shell(kDark));
        s.done("x_lung");
    }
    // قراد، وسرطان حذاء الفرس
    {
        auto f = [](Vector3 p) { return smin(ellipsoid(p, {0, 0.040f, -0.016f}, {0.062f, 0.026f, 0.076f}), ellipsoid(p, {0, 0.034f, 0.068f}, {0.014f, 0.010f, 0.022f}), 0.012f) + noise(p * 50) * 0.002f; };
        s.part(carve(f, {-0.075f, 0.005f, -0.10f}, {0.075f, 0.08f, 0.10f}, 0.0048f), shell({0.36f, 0.12f, 0.07f}, 0.18f)); Geo l; legs(l, 4, 0.052f, 0.026f, 0.032f, 0.044f, 0.112f, 0.018f, 0.0060f, 0.9f); s.part(l, shell(kDark, 0.35f)); s.done("x_tick");
    }
    {
        auto f = [](Vector3 p) { float d = ellipsoid(p, {0, 0.004f, 0.045f}, {0.100f, 0.066f, 0.092f}); d = smin(d, ellipsoid(p, {0, 0.006f, -0.062f}, {0.066f, 0.044f, 0.062f}), 0.006f); d = smin(d, ellipsoid({fabsf(p.x), p.y, p.z}, {0.046f, 0.054f, 0.052f}, {0.007f, 0.006f, 0.016f}), 0.012f); d = smax(d, -(ellipsoid(p, {0, -0.008f, 0.045f}, {0.090f, 0.060f, 0.082f})), 0.004f); d = smin(d, capsule(p, {0, 0.018f, -0.110f}, {0, 0.012f, -0.230f}, 0.0085f, 0.0014f), 0.006f); for (int k = 0; k < 5; k++) d = smin(d, capsule({fabsf(p.x), p.y, p.z}, {0.052f, 0.014f, -0.050f - k * 0.015f}, {0.076f - k * 0.006f, 0.010f, -0.070f - k * 0.015f}, 0.0034f, 0.0008f), 0.003f); return smax(d, -p.y, 0.002f) + noise(p * 34) * 0.0018f; };
        s.part(carve(f, {-0.11f, -0.004f, -0.24f}, {0.11f, 0.08f, 0.145f}, 0.0052f), shell({0.34f, 0.24f, 0.12f}, 0.2f)); s.done("x_horse");
    }
    // فراشة، ودورة التحول
    auto butterfly = [&](Vector3 o, float k, float lift) {
        Geo b, up, dot; b.cylinder(o + Vector3{0, 0, -0.050f} * k, o + Vector3{0, 0, 0.040f} * k, 0.0050f * k, 0.0080f * k, 10); b.sphere(o + Vector3{0, 0, 0.046f} * k, 0.0085f * k, 12, 8);
        for (float q : {-1.0f, 1.0f}) for (int pt = 0; pt < 2; pt++) {
            std::vector<Vector3> rim; const float len = pt ? 0.080f : 0.125f, dirA = pt ? -0.75f : 0.45f, wide = pt ? 0.9f : 0.62f;
            for (int i = 0; i <= 16; i++) { const float a = dirA + (i / 16.0f - 0.5f) * 2 * wide, r = len * (0.55f + 0.45f * powf(sinf(PI * (0.12f + 0.76f * i / 16.0f)), 0.7f)); rim.push_back(o + Vector3{q * cosf(a) * r, cosf(a) * r * lift, sinf(a) * r} * k); }
            for (int i = 0; i < 16; i++) up.quad(o, rim[i], rim[i + 1], o, {1, 1});
            for (int i = 0; i <= 16; i++) { if (i % 2 == 0) b.cylinder(o, rim[i], 0.0016f * k, 0.0010f * k, 5); if (i < 16) b.cylinder(rim[i], rim[i + 1], 0.0036f * k, 0.0036f * k, 6); }
            for (int i = 2; i < 15; i += 2) dot.sphere(Vector3Lerp(o, rim[i], 0.90f) + Vector3{0, 0.002f, 0}, 0.0032f * k, 8, 6);
        }
        for (float q : {-1.0f, 1.0f}) b.tube({o + Vector3{q * 0.004f, 0.004f, 0.050f} * k, o + Vector3{q * 0.016f, 0.016f, 0.076f} * k, o + Vector3{q * 0.028f, 0.020f, 0.098f} * k}, 0.0011f * k, 6);
        Material3 wing = lit({0.95f, 0.42f, 0.05f}, 0.05f); wing.twoSided = true;
        s.part(up, wing); s.part(b, matte({0.02f, 0.015f, 0.012f}, 0.5f)); s.part(dot, matte({0.95f, 0.92f, 0.84f}, 0.5f));
    };
    butterfly({0, 0.135f, 0}, 1.05f, 0.42f); stand(s, 0.13f, 0.055f); s.done("x_wing");
    {
        Geo twig; twig.tube({{-0.16f, 0.150f, 0}, {-0.05f, 0.162f, 0.006f}, {0.06f, 0.156f, -0.004f}, {0.17f, 0.166f, 0}}, 0.0062f, 9); s.part(twig, matte({0.26f, 0.16f, 0.09f}, 0.8f));
        s.part(balls({{-0.145f, 0.160f, 0.004f, 0.0060f}, {-0.136f, 0.162f, 0.004f, 0.0058f}, {-0.140f, 0.168f, -0.001f, 0.0058f}}), matte({0.92f, 0.90f, 0.74f}, 0.3f));
        Geo c, c2; for (int k = 0; k < 11; k++) (k % 2 ? c : c2).sphere({-0.100f + k * 0.0090f, 0.176f + 0.012f * powf(sinf(k * 0.62f), 2), 0.003f}, 0.0098f, 14, 10); s.part(c, matte({0.20f, 0.22f, 0.05f}, 0.4f)); s.part(c2, matte({0.86f, 0.72f, 0.12f}, 0.4f));
        auto f = [](Vector3 p) { return ellipsoid(p, {0.045f, 0.112f, 0}, {0.017f, 0.040f, 0.017f}) + 0.0014f * sinf(p.y * 420); }; s.part(carve(f, {0.02f, 0.065f, -0.025f}, {0.07f, 0.16f, 0.025f}, 0.0036f), lit({0.40f, 0.66f, 0.30f}, 0.05f));
        butterfly({0.130f, 0.205f, 0}, 0.56f, 0.55f); stand(s, 0.155f, 0.07f); s.done("x_meta");
    }
    // نحلة على قرص شمع
    {
        Geo hx; for (int i = -3; i <= 3; i++) for (int j = -3; j <= 3; j++) { const float x = i * 0.036f + (j & 1) * 0.018f, z = j * 0.0312f; if (hypotf(x, z) > 0.112f) continue; for (int k = 0; k < 6; k++) { const float a = (k + 0.5f) * PI / 3, b = a + PI / 3; hx.cylinder({x + cosf(a) * 0.0205f, 0.014f, z + sinf(a) * 0.0205f}, {x + cosf(b) * 0.0205f, 0.014f, z + sinf(b) * 0.0205f}, 0.0036f, 0.0036f, 6); } } hx.cylinder({0, 0, 0}, {0, 0.008f, 0}, 0.125f, 0.125f, 30); s.part(hx, lit({0.86f, 0.50f, 0.08f}, 0.05f));
        auto f = [](Vector3 p) { return smin(ellipsoid(p, {0, 0.062f, 0.020f}, {0.026f, 0.025f, 0.027f}), ellipsoid(p, {0, 0.060f, 0.056f}, {0.020f, 0.018f, 0.014f}), 0.006f); }; s.fur(hairy(carve(f, {-0.035f, 0.03f, -0.015f}, {0.035f, 0.095f, 0.08f}, 0.0042f), [](Vector3) { return 1.0f; }), 0.011f, 140, {0.22f, 0.12f, 0.03f}, {0.86f, 0.60f, 0.18f}, {1, 0.8f, 0.4f});
        Geo a, b; for (int k = 0; k < 6; k++) { Geo q; q.sphere({0, 0, 0}, 1, 18, 10); (k % 2 ? a : b).add(q, MatrixMultiply(MatrixScale(0.024f - 0.0011f * k * k * 0.55f, 0.023f - 0.0011f * k * k * 0.5f, 0.0105f), MatrixTranslate(0, 0.060f - 0.0022f * k, -0.010f - k * 0.0135f))); } b.cylinder({0, 0.049f, -0.088f}, {0, 0.045f, -0.106f}, 0.0026f, 0.0003f, 6); legs(b, 3, 0.034f, 0.016f, 0.046f, 0.014f, 0.056f, 0.012f, 0.0036f, 1.0f); feelers(b, {0.007f, 0.070f, 0.068f}, 0.018f, 0.012f, 0.026f, 0.0017f); s.part(a, shell({0.86f, 0.52f, 0.06f}, 0.3f)); s.part(b, shell(kDark, 0.3f));
        Geo v; for (float q : {-1.0f, 1.0f}) { v.quad({q * 0.008f, 0.084f, 0.026f}, {q * 0.060f, 0.108f, 0.010f}, {q * 0.082f, 0.106f, -0.050f}, {q * 0.022f, 0.086f, -0.026f}, {1, 1}); } Material3 m = lit({0.70f, 0.74f, 0.70f}, 0.08f); m.twoSided = true; m.rough = 0.1f; s.part(v, m); s.done("x_bee");
    }
    // قشرة الوحش القديمة: نصف برميل من صفائح متراكبة، مشقوقة من الظهر
    {
        Geo g, sp;
        for (int k = 0; k < 8; k++) {
            const float z = 1.7f - k * 0.48f, r = 0.98f - 0.055f * powf((float)abs(k - 3), 1.35f);
            for (float q : {-1.0f, 1.0f}) {
                for (int i = 0; i < 12; i++) { auto at = [&](float u, float v, float rr) { const float a = 0.10f + u * 1.42f; return Vector3{q * sinf(a) * rr * 1.05f, cosf(a) * rr * 0.98f + 0.15f, z + (v - 0.5f) * 0.60f}; }; const float u0 = i / 12.0f, u1 = (i + 1) / 12.0f; g.quad(at(u0, 0, r * 0.95f), at(u1, 0, r * 0.95f), at(u1, 1, r * 1.03f), at(u0, 1, r * 1.03f), {1, 1}); }
                std::vector<Vector3> rim; for (int i = 0; i <= 12; i++) { const float a = 0.10f + i / 12.0f * 1.42f; rim.push_back({q * sinf(a) * r * 1.08f, cosf(a) * r * 1.01f + 0.15f, z + 0.30f}); } sp.tube(rim, 0.026f, 8);
                for (int i = 1; i < 12; i += 3) sp.cylinder(rim[i], rim[i] + Vector3Normalize(Vector3{rim[i].x, rim[i].y - 0.1f, 0.4f}) * 0.20f, 0.030f, 0.002f, 8);
                if (k < 5) limb(sp, {{q * r, 0.42f, z}, {q * 1.75f, 1.02f, z + 0.1f}, {q * 2.15f, 0.34f, z + 0.25f}, {q * 2.40f, 0.02f, z + 0.3f}}, 0.085f, 0.022f, true);
            }
        }
        Material3 m = matte({0.50f, 0.30f, 0.10f}, 0.25f, 0.8f); m.twoSided = true; m.emissive = {0.012f, 0.006f, 0.001f}; s.part(g, m); s.part(sp, shell({0.26f, 0.13f, 0.05f})); s.done("x_husk");
    }

    // ---------------- الأستاذ عبدالرحمن: ثوب باهت، ومعطف مختبر، ورأس يلتفت وحده. يواجه +Z
    {
        const Vector3 cloth = {0.50f, 0.48f, 0.43f}, coat = {0.36f, 0.37f, 0.36f}, skinC = {0.40f, 0.235f, 0.155f};
        auto fold = [](Vector3 p, float a) { return 0.010f * smooth(1.0f, 0.2f, p.y) * sinf(a * 11 + sinf(p.y * 4) * 1.4f) + 0.005f * noise(p * 11) + 0.0022f * noise(p * 34); };
        auto thobe = [fold](Vector3 p) {
            const Vector3 q = {p.x, p.y, p.z / 0.70f}; float d = capsule(q, {0, 0.10f, 0}, {0, 0.92f, 0}, 0.235f, 0.165f);
            d = smin(d, capsule(q, {0, 0.95f, 0}, {0, 1.26f, 0}, 0.165f, 0.180f), 0.08f); d = smin(d, capsule(q, {-0.13f, 1.33f, 0}, {0.13f, 1.33f, 0}, 0.085f, 0.085f), 0.09f); d = smin(d, capsule(q, {0, 1.38f, 0}, {0, 1.47f, 0.01f}, 0.066f, 0.060f), 0.03f);
            return smax((d + fold(p, atan2f(q.z, q.x))) * 0.72f, -(p.y - 0.045f), 0.01f);
        };
        s.part(carve(thobe, {-0.30f, 0.02f, -0.24f}, {0.30f, 1.52f, 0.24f}, 0.0150f), matte(cloth, 0.86f, 0.15f));
        auto lab = [thobe, fold](Vector3 p) { float d = fabsf(thobe(p) - 0.013f) - 0.009f; d = smax(d, -(p.y - 0.42f - 0.01f * sinf(p.x * 30)), 0.008f); d = smax(d, p.y - 1.40f, 0.02f); const float open = 0.050f + 0.10f * smooth(1.25f, 0.45f, p.y) + 0.035f * smooth(1.22f, 1.40f, p.y); return smax(d, -(std::max(fabsf(p.x) - open, -p.z)), 0.008f); };
        s.part(carve(lab, {-0.32f, 0.38f, -0.26f}, {0.32f, 1.46f, 0.26f}, 0.0125f), matte(coat, 0.80f, 0.15f));
        Geo shoe; for (float q : {-1.0f, 1.0f}) { Geo b; b.sphere({0, 0, 0}, 1, 16, 10); shoe.add(b, MatrixMultiply(MatrixScale(0.048f, 0.036f, 0.115f), MatrixTranslate(q * 0.085f, 0.030f, 0.085f))); } s.part(shoe, matte({0.05f, 0.035f, 0.025f}, 0.5f));
        for (float q : {-1.0f, 1.0f}) {
            auto arm = [q](Vector3 p) { float d = smin(capsule(p, {q * 0.200f, 1.32f, 0}, {q * 0.255f, 1.04f, -0.020f}, 0.066f, 0.055f), capsule(p, {q * 0.255f, 1.04f, -0.020f}, {q * 0.115f, 0.965f, 0.185f}, 0.055f, 0.047f), 0.030f); return d + 0.006f * noise(p * 15) + 0.003f * noise(p * 38); };
            s.part(carve(arm, {std::min(q * 0.04f, q * 0.34f), 0.88f, -0.10f}, {std::max(q * 0.04f, q * 0.34f), 1.42f, 0.25f}, 0.0125f), matte(coat, 0.80f, 0.15f));
            auto hand = [q](Vector3 p) { float d = ellipsoid(p, {q * 0.074f, 0.958f, 0.232f}, {0.040f, 0.026f, 0.034f}); d = smin(d, capsule(p, {q * 0.115f, 0.965f, 0.185f}, {q * 0.085f, 0.960f, 0.220f}, 0.028f, 0.026f), 0.02f); for (int k = 0; k < 4; k++) d = smin(d, capsule(p, {q * 0.050f, 0.975f - k * 0.015f, 0.250f - k * 0.003f}, {q * 0.004f, 0.965f - k * 0.015f + q * 0.006f, 0.252f - k * 0.003f}, 0.0105f, 0.0088f), 0.006f); return d; };
            s.part(carve(hand, {std::min(q * -0.02f, q * 0.16f), 0.90f, 0.15f}, {std::max(q * -0.02f, q * 0.16f), 1.01f, 0.28f}, 0.0060f), matte(skinC, 0.55f, 0.3f));
        }
        s.done("x_teacher");
        // الرأس: الأصل عند قاعدة الرقبة
        auto face = [](Vector3 p) {
            float d = ellipsoid(p, {0, 0.130f, -0.004f}, {0.078f, 0.112f, 0.096f}); const Vector3 q = {fabsf(p.x), p.y, p.z};
            d = smin(d, ellipsoid(p, {0, 0.060f, 0.040f}, {0.050f, 0.040f, 0.046f}), 0.035f); d = smin(d, ellipsoid(q, {0.044f, 0.108f, 0.056f}, {0.022f, 0.018f, 0.020f}), 0.022f);
            d = smin(d, capsule(q, {0.012f, 0.163f, 0.084f}, {0.048f, 0.160f, 0.070f}, 0.0095f, 0.0085f), 0.014f);
            d = smin(d, capsule(p, {0, 0.152f, 0.090f}, {0, 0.114f, 0.114f}, 0.0095f, 0.0125f), 0.014f); d = smin(d, Vector3Distance(q, {0.012f, 0.107f, 0.103f}) - 0.0085f, 0.008f);
            d = smax(d, -(ellipsoid(q, {0.032f, 0.142f, 0.090f}, {0.018f, 0.012f, 0.014f})), 0.010f); d = smax(d, -ellipsoid(p, {0, 0.076f, 0.094f}, {0.026f, 0.0024f, 0.018f}), 0.004f);
            d = smin(d, capsule(p, {-0.018f, 0.069f, 0.082f}, {0.018f, 0.069f, 0.082f}, 0.0062f, 0.0062f), 0.006f); d = smax(d, -(capsule(q, {0.030f, 0.092f, 0.094f}, {0.036f, 0.070f, 0.084f}, 0.0022f, 0.0020f)), 0.008f);
            d = smin(d, ellipsoid(q, {0.080f, 0.128f, -0.006f}, {0.009f, 0.028f, 0.018f}), 0.008f);
            return smin(d, capsule(p, {0, 0.06f, -0.012f}, {0, -0.06f, -0.01f}, 0.052f, 0.056f), 0.03f) + 0.0010f * noise(p * 70);
        };
        s.part(carve(face, {-0.105f, -0.08f, -0.115f}, {0.105f, 0.26f, 0.140f}, 0.0046f), matte(skinC, 0.50f, 0.35f));
        s.part(balls({{0.031f, 0.142f, 0.0765f, 0.0122f}, {-0.031f, 0.142f, 0.0765f, 0.0122f}}), matte({0.74f, 0.70f, 0.66f}, 0.12f)); s.part(balls({{0.031f, 0.1415f, 0.0850f, 0.0052f}, {-0.031f, 0.1415f, 0.0850f, 0.0052f}}), matte({0.035f, 0.018f, 0.010f}, 0.04f));
        // جفون ثقيلة، وحاجبان، ولحية شائبة قصيرة
        auto lid = [](Vector3 p) { const Vector3 q = {fabsf(p.x), p.y, p.z}; float d = Vector3Distance(q, {0.031f, 0.142f, 0.0765f}) - 0.0138f; d = std::max(d, -(Vector3Distance(q, {0.031f, 0.142f, 0.0765f}) - 0.0124f)); return smax(d, 0.0025f - fabsf(p.y - 0.1412f) + (p.y < 0.1412f ? 0.003f : 0.0f), 0.001f); };
        s.part(carve(lid, {-0.05f, 0.122f, 0.055f}, {0.05f, 0.160f, 0.096f}, 0.0022f), matte(skinC * 0.86f, 0.5f, 0.3f));
        auto beard = [face](Vector3 p) { const float edge = 0.085f + 0.040f * smooth(0.02f, 0.066f, fabsf(p.x)); float d = face(p) - 0.0045f; d = smax(d, p.y - edge, 0.006f); d = smax(d, 0.028f - p.y, 0.006f); d = smax(d, -(p.z - 0.004f), 0.004f); return smax(d, -ellipsoid(p, {0, 0.073f, 0.105f}, {0.021f, 0.0085f, 0.040f}), 0.003f); };
        s.fur(hairy(carve(beard, {-0.10f, 0.01f, -0.01f}, {0.10f, 0.14f, 0.13f}, 0.0046f), [](Vector3) { return 1.0f; }), 0.012f, 260, {0.13f, 0.12f, 0.11f}, {0.52f, 0.50f, 0.47f}, {0.8f, 0.8f, 0.8f});
        Geo brow; for (float q : {-1.0f, 1.0f}) brow.tube({{q * 0.013f, 0.168f, 0.094f}, {q * 0.030f, 0.172f, 0.090f}, {q * 0.050f, 0.164f, 0.075f}}, 0.0042f, 7); s.part(brow, matte({0.24f, 0.22f, 0.20f}, 0.9f));
        // غترة وعقال
        auto scarf = [](Vector3 p) { const Vector3 q = {fabsf(p.x), p.y, p.z}; float d = ellipsoid(p, {0, 0.150f, -0.012f}, {0.100f, 0.122f, 0.116f}); d = smin(d, capsule(q, {0.090f, 0.130f, 0.000f}, {0.120f, -0.060f, 0.020f}, 0.026f, 0.040f), 0.05f); d = smin(d, sdf::box(p, {0, -0.030f, -0.095f}, {0.115f, 0.130f, 0.022f}, 0.02f), 0.06f); d = smax(d, -ellipsoid(p, {0, 0.105f, 0.100f}, {0.074f, 0.100f, 0.140f}), 0.012f); d = smax(d, -ellipsoid(p, {0, 0.120f, -0.004f}, {0.086f, 0.112f, 0.102f}), 0.006f); d = smax(d, -capsule(p, {0, 0.05f, 0}, {0, -0.20f, 0.02f}, 0.066f, 0.092f), 0.01f); return d + 0.005f * sinf(p.x * 60 + p.y * 24) * smooth(0.14f, -0.05f, p.y) + 0.003f * noise(p * 26); };
        s.part(carve(scarf, {-0.18f, -0.18f, -0.15f}, {0.18f, 0.29f, 0.13f}, 0.0066f), matte({0.58f, 0.55f, 0.50f}, 0.88f, 0.2f));
        Geo ag; for (int k = 0; k < 2; k++) { Geo r; r.torus(1, 0.085f, 8, 40); ag.add(r, MatrixMultiply(MatrixMultiply(MatrixScale(0.099f, 0.09f, 0.114f), MatrixRotateX(-0.20f)), MatrixTranslate(0, 0.200f + k * 0.015f, -0.012f))); } s.part(ag, matte({0.012f, 0.012f, 0.014f}, 0.6f));
        // نظارة
        Geo gl; for (float q : {-1.0f, 1.0f}) { Geo r; r.torus(0.0205f, 0.0016f, 6, 24); gl.add(r, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(q * 0.031f, 0.138f, 0.104f))); gl.cylinder({q * 0.051f, 0.142f, 0.102f}, {q * 0.082f, 0.146f, 0.010f}, 0.0014f, 0.0014f, 6); } gl.cylinder({-0.011f, 0.142f, 0.106f}, {0.011f, 0.142f, 0.106f}, 0.0014f, 0.0014f, 6); Material3 gm = matte({0.30f, 0.26f, 0.18f}, 0.25f); gm.metal = 1; s.part(gl, gm);
        s.done("x_face");
    }
}

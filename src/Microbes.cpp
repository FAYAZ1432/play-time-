// نماذج الجناح الثالث: فيروسات وبكتيريا مكبّرة، كل نموذج على حامل معدني.
#include "Sculptor.h"
#include "Specimens.h"

namespace {
const Material3 metal() { Material3 m = matte({0.35f, 0.33f, 0.30f}, 0.35f); m.metal = 0.9f; return m; }
void stand(Sculptor& s, float h, float r = 0.075f) {
    Geo g;
    g.cylinder({0, 0, 0}, {0, h, 0}, 0.009f, 0.009f, 10);
    g.cylinder({0, 0, 0}, {0, 0.010f, 0}, r, r * 0.93f, 28);
    s.part(g, metal());
}
Material3 lit(Vector3 c, float glow) { Material3 m = matte(c, 0.35f); m.emissive = c * glow; return m; }
Geo helix(Vector3 c, float r, float h, float turns, float thick) {
    Geo g;
    for (int j = 0; j < 2; j++) {
        std::vector<Vector3> p;
        for (int i = 0; i <= 60; i++) { const float t = i / 60.0f, a = t * 2 * PI * turns + j * PI; p.push_back(c + Vector3{cosf(a) * r, (t - 0.5f) * h, sinf(a) * r}); }
        g.tube(p, thick, 7);
    }
    for (int i = 1; i < 30; i++) { const float t = i / 30.0f, a = t * 2 * PI * turns; const Vector3 o = {cosf(a) * r, 0, sinf(a) * r}, m = c + Vector3{0, (t - 0.5f) * h, 0}; g.cylinder(m - o, m + o, thick * 0.5f, thick * 0.5f, 5); }
    return g;
}
Geo ringDna(Vector3 c, float r, float thick, int wobble = 5) {
    std::vector<Vector3> p;
    for (int i = 0; i <= 90; i++) { const float a = i / 90.0f * 2 * PI; const float k = r * (1 + 0.28f * sinf(a * wobble)); p.push_back(c + Vector3{cosf(a) * k, 0.012f * sinf(a * 7), sinf(a) * k * 0.7f}); }
    Geo g;
    g.tube(p, thick, 7);
    return g;
}
// رأس عشريني الوجوه من كريات بروتين، قد يُقطع نصفه
Geo capsid(Vector3 c, float r, float bead, bool cut, float squash = 1) {
    const float phi = 1.618f, k = r / sqrtf(1 + phi * phi);
    std::vector<Vector3> v;
    for (float a : {-1.0f, 1.0f}) for (float b : {-phi, phi}) { v.push_back(Vector3{0, a, b} * k); v.push_back(Vector3{a, b, 0} * k); v.push_back(Vector3{b, 0, a} * k); }
    Geo g;
    const float edge = 2 * k;
    for (size_t a = 0; a < v.size(); a++) for (size_t b = a + 1; b < v.size(); b++) for (size_t d = b + 1; d < v.size(); d++) {
        if (fabsf(Vector3Distance(v[a], v[b]) - edge) > 0.01f || fabsf(Vector3Distance(v[b], v[d]) - edge) > 0.01f || fabsf(Vector3Distance(v[a], v[d]) - edge) > 0.01f) continue;
        const Vector3 m = (v[a] + v[b] + v[d]) / 3.0f;
        if (cut && m.z > 0.2f * r && m.x > -0.3f * r) continue;
        for (int i = 0; i <= 4; i++) for (int j = 0; i + j <= 4; j++) { Vector3 p = (v[a] * (float)i + v[b] * (float)j + v[d] * (float)(4 - i - j)) / 4.0f; p.y *= squash; g.sphere(c + p, bead, 9, 7); }
    }
    return g;
}
Geo legs(Vector3 hub, float reach, float drop, float thick) {
    Geo g;
    for (int k = 0; k < 6; k++) { const float a = k * PI / 3 + 0.3f; const Vector3 d = {cosf(a), 0, sinf(a)}; g.tube({hub + d * 0.02f, hub + d * reach * 0.62f + Vector3{0, drop * 0.45f, 0}, hub + d * reach - Vector3{0, drop, 0}}, thick, 7); }
    return g;
}
void phageAt(Geo& head, Geo& tail, Geo& leg, Vector3 foot, float k, bool full) {
    head.add(capsid({0, 0, 0}, 0.062f * k, 0.0125f * k, false, 1.25f), MatrixTranslate(foot.x, foot.y + 0.235f * k, foot.z));
    for (int j = 0; j < 8; j++) { Geo t; t.torus(0.017f * k, 0.0085f * k, 8, 18); tail.add(t, MatrixTranslate(foot.x, foot.y + (0.055f + j * 0.0145f) * k, foot.z)); }
    if (full) leg.add(legs({0, 0, 0}, 0.115f * k, 0.048f * k, 0.0042f * k), MatrixTranslate(foot.x, foot.y + 0.048f * k, foot.z));
}
void viruses(Sculptor& s) {
    // الفيروس الآكل للبكتيريا، ورأسه مقطوع ليظهر ما فيه
    s.part(capsid({0, 0.30f, 0}, 0.085f, 0.0165f, true, 1.25f), matte({0.22f, 0.46f, 0.62f}, 0.35f, 0.5f));
    s.part(helix({0, 0.30f, 0}, 0.030f, 0.13f, 2.4f, 0.006f), lit({0.80f, 0.42f, 0.10f}, 0.7f));
    Geo tail;
    for (int j = 0; j < 9; j++) { Geo t; t.torus(0.023f, 0.0105f, 8, 24); tail.add(t, MatrixTranslate(0, 0.055f + j * 0.0178f, 0)); }
    tail.cylinder({0, 0.03f, 0}, {0, 0.22f, 0}, 0.012f, 0.012f, 12);
    tail.cylinder({0, 0.034f, 0}, {0, 0.044f, 0}, 0.040f, 0.040f, 6);
    s.part(tail, matte({0.30f, 0.56f, 0.60f}, 0.35f, 0.4f));
    s.part(legs({0, 0.045f, 0}, 0.155f, 0.040f, 0.0055f), matte({0.80f, 0.62f, 0.24f}, 0.35f, 0.3f));
    s.done("phage");
    // دورة التحلل: خلية منشقة تخرج منها فيروسات
    auto shell = [](Vector3 p) {
        float d = fabsf(ellipsoid(p, {0, 0.10f, 0}, {0.19f, 0.095f, 0.11f})) - 0.010f;
        d = smax(d, -ellipsoid(p, {0.10f, 0.19f, 0.05f}, {0.12f, 0.085f, 0.09f}), 0.01f);
        return d + noise(p * 34) * 0.0035f;
    };
    s.part(sdf::mesh(shell, {-0.23f, -0.02f, -0.15f}, {0.23f, 0.23f, 0.15f}, 0.0078f), jelly({0.16f, 0.46f, 0.30f}));
    Geo h, t, l;
    for (const Vector4 q : {Vector4{0.07f, 0.09f, 0.02f, 0.42f}, {0.12f, 0.13f, -0.01f, 0.40f}, {0.0f, 0.06f, 0.0f, 0.40f}, {-0.07f, 0.06f, 0.01f, 0.38f}, {0.18f, 0.17f, 0.05f, 0.42f}, {0.06f, 0.20f, 0.05f, 0.42f}}) phageAt(h, t, l, {q.x, q.y, q.z}, q.w, true);
    phageAt(h, t, l, {-0.10f, 0.185f, 0}, 0.5f, true);
    s.part(h, lit({0.75f, 0.30f, 0.16f}, 0.25f));
    s.part(t, matte({0.45f, 0.50f, 0.56f}));
    s.part(l, matte({0.80f, 0.62f, 0.24f}));
    s.done("lysis");
    // طليعة الفيروس: قطعة برتقالية داخل الكروموسوم
    auto rod = [](Vector3 p) { return smax(fabsf(capsule(p, {-0.12f, 0.10f, 0}, {0.12f, 0.10f, 0}, 0.075f, 0.075f)) - 0.006f, p.y - 0.115f, 0.006f); };
    s.part(sdf::mesh(rod, {-0.21f, 0.01f, -0.09f}, {0.21f, 0.14f, 0.09f}, 0.0075f), jelly({0.14f, 0.40f, 0.52f}));
    Geo chrom, pro;
    std::vector<Vector3> p;
    for (int i = 0; i <= 120; i++) { const float a = i / 120.0f * 2 * PI; const float k = 1 + 0.22f * sinf(a * 9); p.push_back({cosf(a) * 0.125f * k, 0.105f + 0.008f * sinf(a * 5), sinf(a) * 0.045f * k}); }
    chrom.tube({p.begin() + 22, p.end()}, 0.0062f, 7);
    pro.tube({p.begin(), p.begin() + 23}, 0.0095f, 8);
    s.part(chrom, lit({0.30f, 0.55f, 0.85f}, 0.35f));
    s.part(pro, lit({0.95f, 0.40f, 0.08f}, 1.1f));
    stand(s, 0.03f, 0.10f);
    s.done("provirus");
    // فيروس ارتجاعي: غلاف بأشواك، ومحفظة مخروطية فيها RNA
    auto env = [](Vector3 q) { return smax(fabsf(Vector3Distance(q, {0, 0.19f, 0}) - 0.105f) - 0.006f, -ellipsoid(q, {0.05f, 0.21f, 0.09f}, {0.085f, 0.085f, 0.075f}), 0.008f); };
    s.part(sdf::mesh(env, {-0.13f, 0.06f, -0.13f}, {0.13f, 0.32f, 0.13f}, 0.0078f), jelly({0.24f, 0.42f, 0.56f}));
    Geo knob;
    for (int k = 0; k < 56; k++) { const float y = 1 - 2 * (k + 0.5f) / 56, r = sqrtf(1 - y * y), a = k * 2.39996f; const Vector3 n = {cosf(a) * r, y, sinf(a) * r}; if (n.z > 0.25f && n.x > -0.4f && fabsf(n.y) < 0.75f) continue; knob.cylinder(Vector3{0, 0.19f, 0} + n * 0.108f, Vector3{0, 0.19f, 0} + n * 0.128f, 0.004f, 0.004f, 6); knob.sphere(Vector3{0, 0.19f, 0} + n * 0.131f, 0.0095f, 9, 7); }
    s.part(knob, matte({0.70f, 0.26f, 0.22f}, 0.4f, 0.4f));
    Geo cone;
    cone.lathe({{0.0f, 0.12f}, {0.030f, 0.126f}, {0.038f, 0.15f}, {0.030f, 0.21f}, {0.017f, 0.255f}, {0, 0.262f}}, 18);
    s.part(cone, matte({0.36f, 0.30f, 0.50f}, 0.35f, 0.5f));
    Geo rna;
    for (int j = 0; j < 2; j++) { std::vector<Vector3> q; for (int i = 0; i <= 40; i++) { const float t = i / 40.0f, a = t * 14 + j * PI; q.push_back({cosf(a) * (0.042f - 0.02f * t), 0.135f + t * 0.11f, sinf(a) * (0.042f - 0.02f * t)}); } rna.tube(q, 0.0040f, 6); }
    s.part(rna, lit({0.30f, 0.90f, 0.45f}, 0.7f));
    stand(s, 0.085f);
    s.done("retro");
    // بريون: شريط بروتين سليم أزرق، وآخر منطوٍ خطأً أحمر
    for (int j = 0; j < 2; j++) {
        std::vector<Vector3> q;
        for (int i = 0; i <= 110; i++) {
            const float t = i / 110.0f;
            if (j == 0) { const float a = t * 26; q.push_back({-0.085f + 0.032f * cosf(a) + 0.02f * sinf(t * 6), 0.10f + 0.18f * t, 0.032f * sinf(a)}); }
            else { const int r = (int)(t * 6); const float u = t * 6 - r; q.push_back({0.085f + (r % 2 ? 1 - 2 * u : 2 * u - 1) * 0.055f, 0.11f + 0.030f * r + 0.012f * sinf(u * 18), 0.02f * sinf(r * 2.1f + u * 3)}); }
        }
        Geo g;
        g.tube(q, j ? 0.0125f : 0.0095f, 9);
        s.part(g, j ? lit({0.75f, 0.12f, 0.08f}, 0.35f) : jelly({0.14f, 0.38f, 0.72f}));
    }
    Geo b;
    for (float x : {-0.085f, 0.085f}) { b.cylinder({x, 0, 0}, {x, 0.11f, 0}, 0.006f, 0.006f, 8); }
    b.box({0, 0.006f, 0}, {0.28f, 0.012f, 0.13f}, 0.004f);
    s.part(b, metal());
    s.done("prion");
}
Geo spiral(float len, float turns, float r, float thick) {
    std::vector<Vector3> p;
    for (int i = 0; i <= 80; i++) { const float t = i / 80.0f, a = t * 2 * PI * turns; p.push_back({cosf(a) * r, 0.085f + sinf(a) * r, (t - 0.5f) * len}); }
    Geo g;
    g.tube(p, thick, 12);
    g.sphere(p.front(), thick, 12, 9);
    g.sphere(p.back(), thick, 12, 9);
    return g;
}
void bacteria(Sculptor& s) {
    const Vector3 violet = {0.30f, 0.12f, 0.56f}, pink = {0.78f, 0.30f, 0.44f}, green = {0.18f, 0.50f, 0.30f};
    // عينات الفرز
    Geo g;
    const Vector4 cl[] = {{0, 0.055f, 0, 0.05f}, {0.08f, 0.055f, 0.03f, 0.048f}, {-0.07f, 0.055f, 0.045f, 0.05f}, {0.01f, 0.055f, 0.09f, 0.047f}, {-0.03f, 0.055f, -0.08f, 0.05f}, {0.065f, 0.055f, -0.055f, 0.046f}, {0.0f, 0.125f, 0.03f, 0.05f}, {0.045f, 0.128f, -0.02f, 0.045f}, {-0.05f, 0.125f, -0.02f, 0.047f}};
    s.part(balls(std::vector<Vector4>(std::begin(cl), std::end(cl))), jelly(violet)); s.done("b_cocci");
    { std::vector<Vector4> v; for (int k = 0; k < 7; k++) v.push_back({0.035f * sinf(k * 1.1f), 0.045f, (k - 3) * 0.066f, 0.041f}); s.part(balls(v), jelly(violet)); s.done("b_chain"); }
    auto rod = [](Vector3 p) { return capsule(p, {0, 0.06f, -0.09f}, {0, 0.06f, 0.09f}, 0.052f, 0.052f) + noise(p * 40) * 0.0015f; };
    s.part(sdf::mesh(rod, {-0.07f, 0, -0.16f}, {0.07f, 0.13f, 0.16f}, 0.008f), jelly(pink));
    s.part(flagella({0, 0.06f, -0.135f}, {0, 0, -1}, 4, 0.14f, 0.0028f, 0.034f), jelly({0.8f, 0.5f, 0.5f})); s.done("b_rod");
    s.part(spiral(0.34f, 4.5f, 0.034f, 0.021f), jelly(pink)); s.done("b_spiral");
    s.part(spiral(0.20f, 2.2f, 0.046f, 0.029f), jelly(violet)); s.done("b_spiral2");
    auto coat = [](Vector3 p) { return smax(fabsf(capsule(p, {0, 0.075f, -0.07f}, {0, 0.075f, 0.07f}, 0.076f, 0.076f)) - 0.006f, -(0.02f - p.x), 0.01f); };
    s.part(sdf::mesh(rod, {-0.07f, 0, -0.16f}, {0.07f, 0.13f, 0.16f}, 0.008f), jelly(green));
    s.part(sdf::mesh(coat, {-0.10f, -0.01f, -0.17f}, {0.10f, 0.17f, 0.17f}, 0.008f), jelly({0.55f, 0.60f, 0.30f}, 0.05f)); s.done("b_capsule");
    // خلية مقطوعة: محفظة وجدار وغشاء، وكروموسوم وبلازميد وهديبات وسوط
    const Vector3 a = {-0.13f, 0.11f, 0}, b = {0.13f, 0.11f, 0};
    for (int k = 0; k < 3; k++) {
        const float r = 0.098f - k * 0.013f;
        auto f = [=](Vector3 p) { return smax(fabsf(capsule(p, a, b, r, r)) - 0.0062f, p.y - (0.10f + 0.012f * (2 - k)) + (p.x > 0.02f ? 0 : -0.2f), 0.004f); };
        s.part(sdf::mesh(f, {-0.25f, 0, -0.12f}, {0.25f, 0.23f, 0.12f}, 0.0075f), k == 0 ? jelly({0.60f, 0.56f, 0.22f}) : k == 1 ? jelly({0.20f, 0.46f, 0.26f}) : jelly({0.60f, 0.32f, 0.20f}));
    }
    s.part(ringDna({0.09f, 0.10f, 0}, 0.055f, 0.0060f, 7), lit({0.30f, 0.55f, 0.95f}, 0.8f));
    s.part(ringDna({0.175f, 0.10f, 0.02f}, 0.018f, 0.0045f, 0), lit({0.95f, 0.35f, 0.15f}, 1.0f));
    { std::vector<Vector4> v; for (int k = 0; k < 26; k++) v.push_back({0.02f + 0.18f * fmodf(k * 0.618f, 1), 0.075f + 0.02f * fmodf(k * 0.37f, 1), -0.05f + 0.10f * fmodf(k * 0.77f, 1), 0.0058f}); s.part(balls(v), matte({0.75f, 0.72f, 0.45f})); }
    { Geo h; for (int k = 0; k < 40; k++) { const float t = fmodf(k * 0.618f, 1), an = k * 2.4f; const Vector3 n = {0, cosf(an), sinf(an)}, c = Vector3Lerp(a, b, t); if (t > 0.5f && n.y > 0) continue; h.cylinder(c + n * 0.10f, c + n * 0.135f, 0.0026f, 0.0018f, 5); } s.part(h, matte({0.66f, 0.62f, 0.44f})); }
    s.part(flagella({-0.225f, 0.11f, 0}, {-1, 0, 0}, 1, 0.16f, 0.0052f, 0.012f), matte({0.70f, 0.60f, 0.40f}));
    stand(s, 0.02f, 0.10f); s.done("b_cell");
    // ثلاثة أشكال بلوني صبغة جرام
    s.part(balls({{-0.15f, 0.05f, 0, 0.044f}, {-0.09f, 0.05f, 0.05f, 0.042f}, {-0.12f, 0.115f, 0.02f, 0.042f}}), jelly(violet));
    { Geo r; r.add(sdf::mesh(rod, {-0.07f, 0, -0.16f}, {0.07f, 0.13f, 0.16f}, 0.009f), MatrixMultiply(MatrixScale(0.75f, 0.75f, 0.75f), MatrixTranslate(0.02f, 0, 0))); s.part(r, jelly(pink)); }
    { Geo r; r.add(spiral(0.26f, 3.5f, 0.030f, 0.018f), MatrixTranslate(0.15f, -0.02f, 0)); s.part(r, jelly(violet)); }
    s.done("b_gram");
    // خلية في منتصف الانقسام وبداخل كل نصف كروموسوم
    auto split = [](Vector3 p) { const float d = smin(ellipsoid(p, {-0.095f, 0.09f, 0}, {0.10f, 0.072f, 0.072f}), ellipsoid(p, {0.095f, 0.09f, 0}, {0.10f, 0.072f, 0.072f}), 0.02f); return smax(fabsf(d) - 0.006f, p.y - 0.105f, 0.005f); };
    s.part(sdf::mesh(split, {-0.22f, 0, -0.09f}, {0.22f, 0.18f, 0.09f}, 0.0075f), jelly(green));
    s.part(ringDna({-0.10f, 0.095f, 0}, 0.045f, 0.0058f, 6), lit({0.30f, 0.55f, 0.95f}, 0.8f));
    s.part(ringDna({0.10f, 0.095f, 0}, 0.045f, 0.0058f, 6), lit({0.30f, 0.55f, 0.95f}, 0.8f));
    stand(s, 0.02f, 0.10f); s.done("b_split");
    // بوغ داخلي: كرة مدرعة داخل خلية ذابلة
    auto husk = [](Vector3 p) { return smax(fabsf(capsule(p, {-0.09f, 0.10f, 0}, {0.10f, 0.10f, 0}, 0.060f, 0.088f) + noise(p * 22) * 0.008f) - 0.005f, -ellipsoid(p, {0.08f, 0.16f, 0.06f}, {0.10f, 0.08f, 0.09f}), 0.008f); };
    s.part(sdf::mesh(husk, {-0.17f, 0, -0.11f}, {0.21f, 0.21f, 0.11f}, 0.0075f), jelly({0.36f, 0.34f, 0.20f}));
    { Geo c; for (int k = 0; k < 90; k++) { const float y = 1 - 2 * (k + 0.5f) / 90, r = sqrtf(1 - y * y), an = k * 2.39996f; c.sphere(Vector3{0.10f, 0.10f, 0} + Vector3{cosf(an) * r, y, sinf(an) * r} * 0.052f, 0.0098f, 8, 6); } s.part(c, lit({0.70f, 0.50f, 0.18f}, 0.3f)); }
    stand(s, 0.02f, 0.09f); s.done("b_spore");
    // عقد جذرية على جذر نبات بقولي
    { Geo r; for (int k = 0; k < 7; k++) { const float an = k * 0.9f; r.tube({{0, 0.30f, 0}, {cosf(an) * 0.04f, 0.20f, sinf(an) * 0.04f}, {cosf(an) * 0.10f, 0.10f, sinf(an) * 0.10f}, {cosf(an) * 0.13f, 0.012f, sinf(an) * 0.13f}}, 0.0065f, 7); } r.tube({{0, 0.28f, 0}, {0.005f, 0.38f, 0}, {0, 0.44f, 0.01f}}, 0.011f, 9); s.part(r, matte({0.42f, 0.32f, 0.20f}, 0.8f));
      std::vector<Vector4> v; for (int k = 0; k < 20; k++) { const float an = (k % 7) * 0.9f + 0.1f, t = 0.25f + 0.65f * fmodf(k * 0.618f, 1); v.push_back({cosf(an) * 0.13f * t, 0.27f * (1 - t) + 0.02f, sinf(an) * 0.13f * t, 0.013f + 0.008f * fmodf(k * 0.37f, 1)}); } s.part(balls(v), matte({0.70f, 0.42f, 0.36f}, 0.7f, 0.3f)); s.done("b_node"); }
}
}  // namespace

void addMicrobes(World& w) {
    Sculptor s{w, {}};
    viruses(s);
    bacteria(s);
}

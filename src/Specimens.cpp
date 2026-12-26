#include "Specimens.h"
#include <algorithm>
#include <array>
#include <cmath>
#include "Sculptor.h"

namespace {

// ---------------------------------------------------------------- محنطات

// دب أمريكي أسود واقف على أربع، ينظر نحو +Z. الطول نحو متر وثمانين
void bear(Sculptor& s) {
    auto body = [](Vector3 p) {
        const float ax = fabsf(p.x);
        const Vector3 q = {ax, p.y, p.z};
        float d = ellipsoid(p, {0, 0.70f, -0.28f}, {0.30f, 0.31f, 0.46f});
        d = smin(d, ellipsoid(p, {0, 0.74f, 0.24f}, {0.27f, 0.30f, 0.36f}), 0.14f);
        d = smin(d, ellipsoid(p, {0, 0.93f, 0.22f}, {0.17f, 0.15f, 0.24f}), 0.12f);            // سنام الكتفين
        d = smin(d, capsule(p, {0, 0.84f, 0.42f}, {0, 0.98f, 0.72f}, 0.21f, 0.155f), 0.12f);    // الرقبة
        d = smin(d, ellipsoid(p, {0, 1.02f, 0.82f}, {0.165f, 0.150f, 0.170f}), 0.06f);          // الرأس
        d = smin(d, capsule(p, {0, 0.985f, 0.90f}, {0, 0.955f, 1.10f}, 0.088f, 0.060f), 0.05f);
        d = smin(d, capsule(q, {0.115f, 1.13f, 0.76f}, {0.145f, 1.185f, 0.75f}, 0.044f, 0.036f), 0.02f);
        // الأرجل، ويسير الدب على باطن قدمه
        const struct { float z, x, top, r; } leg[2] = {{0.34f, 0.17f, 0.62f, 0.125f}, {-0.46f, 0.18f, 0.60f, 0.150f}};
        for (int k = 0; k < 2; k++) {
            const float stride = (p.x > 0 ? 1.0f : -1.0f) * (k ? -0.07f : 0.07f);
            d = smin(d, capsule(q, {leg[k].x, leg[k].top, leg[k].z}, {leg[k].x + 0.01f, 0.30f, leg[k].z + stride * 0.6f + (k ? -0.03f : 0.02f)}, leg[k].r, 0.088f), 0.09f);
            d = smin(d, capsule(q, {leg[k].x + 0.01f, 0.30f, leg[k].z + stride * 0.6f}, {leg[k].x + 0.01f, 0.09f, leg[k].z + stride}, 0.088f, 0.070f), 0.05f);
            d = smin(d, ellipsoid(q, {leg[k].x + 0.012f, 0.055f, leg[k].z + stride + 0.055f}, {0.080f, 0.052f, 0.125f}), 0.03f);
        }
        d = smin(d, ellipsoid(p, {0, 0.80f, -0.74f}, {0.05f, 0.06f, 0.05f}), 0.04f);
        return d + noise(p * 7) * 0.008f;
    };
    const Vector3 lo = {-0.42f, -0.02f, -0.88f}, hi = {0.42f, 1.28f, 1.24f};
    Geo g = sdf::mesh(body, lo, hi, 0.024f);
    for (Vertex& v : g.v) v.pos.y = std::max(0.0f, v.pos.y);
    s.fur(hairy(g, [](Vector3 p) { return (0.45f + 0.55f * smooth(1.10f, 0.86f, p.z)) * smooth(0.02f, 0.12f, p.y); }), 0.075f, 150, {0.010f, 0.008f, 0.007f}, {0.085f, 0.058f, 0.042f}, {0.16f, 0.095f, 0.055f});
    // خطم بني، وأنف، وعينان زجاجيتان، ومخالب
    s.part(balls({{0, 0.985f, 1.150f, 0.036f}}), matte({0.012f, 0.010f, 0.010f}, 0.25f));
    Material3 glass = matte({0.05f, 0.022f, 0.008f}, 0.06f);
    glass.emissive = {0.010f, 0.005f, 0.001f};
    s.part(balls({{0.078f, 1.062f, 0.944f, 0.019f}, {-0.078f, 1.062f, 0.944f, 0.019f}}), glass);
    Geo claws;
    for (int side : {-1, 1}) for (int k = 0; k < 2; k++) for (int c = -2; c <= 2; c++) {
        const float z = (k ? -0.46f : 0.34f) + side * (k ? -0.07f : 0.07f) + 0.165f, x = side * 0.182f + c * 0.030f;
        claws.cylinder({x, 0.040f, z}, {x, 0.010f, z + 0.055f}, 0.009f, 0.002f, 8);
    }
    s.part(claws, matte({0.10f, 0.085f, 0.065f}, 0.35f));
    s.done("bear");
}

// بوم على جذع: "البوم ذو القرون" ليس له قرون، بل خصلتان من الريش
void owl(Sculptor& s) {
    auto body = [](Vector3 p) {
        const Vector3 q = {fabsf(p.x), p.y, p.z};
        float d = ellipsoid(p, {0, 0.36f, 0}, {0.125f, 0.205f, 0.115f});
        d = smin(d, ellipsoid(p, {0, 0.585f, 0.015f}, {0.115f, 0.100f, 0.100f}), 0.05f);
        d = smin(d, capsule(q, {0.060f, 0.655f, 0.01f}, {0.098f, 0.745f, -0.005f}, 0.026f, 0.007f), 0.02f);
        d = smin(d, ellipsoid(q, {0.120f, 0.345f, -0.025f}, {0.038f, 0.190f, 0.085f}), 0.018f);    // جناحان مطويان
        d = smin(d, ellipsoid(p, {0, 0.155f, -0.085f}, {0.065f, 0.140f, 0.028f}), 0.03f);          // الذيل
        d = smax(d, -(Vector3Distance(q, {0.047f, 0.600f, 0.128f}) - 0.040f), 0.012f);
        return d + noise(p * 26) * 0.003f;
    };
    Geo g = sdf::mesh(body, {-0.2f, -0.02f, -0.18f}, {0.2f, 0.78f, 0.16f}, 0.0115f);
    s.fur(hairy(g, [](Vector3 p) { return p.y < 0.70f ? 0.8f : 1.0f; }), 0.017f, 210, {0.055f, 0.036f, 0.022f}, {0.42f, 0.31f, 0.20f}, {0.16f, 0.10f, 0.06f});
    Geo ring, pupil, beak;
    for (float e : {-1.0f, 1.0f}) { ring.sphere({e * 0.047f, 0.600f, 0.088f}, 0.032f, 18, 14); pupil.sphere({e * 0.047f, 0.600f, 0.106f}, 0.0165f, 14, 10); }
    Material3 amber = matte({0.62f, 0.30f, 0.03f}, 0.08f);
    s.part(ring, amber);
    s.part(pupil, matte({0.006f, 0.005f, 0.005f}, 0.05f));
    beak.cylinder({0, 0.565f, 0.108f}, {0, 0.530f, 0.132f}, 0.014f, 0.003f, 10);
    for (float e : {-1.0f, 1.0f}) for (int c = -1; c <= 1; c++) beak.cylinder({e * 0.048f + c * 0.015f, 0.172f, 0.055f}, {e * 0.048f + c * 0.017f, 0.140f, 0.098f}, 0.009f, 0.003f, 8);
    s.part(beak, matte({0.05f, 0.045f, 0.04f}, 0.35f));
    auto log = [](Vector3 p) { return capsule(p, {-0.24f, 0.10f, 0.03f}, {0.25f, 0.105f, 0.0f}, 0.052f, 0.044f) + noise(p * Vector3{9, 34, 34}) * 0.006f; };
    s.part(sdf::mesh(log, {-0.33f, 0.0f, -0.10f}, {0.33f, 0.2f, 0.12f}, 0.012f), matte({0.12f, 0.075f, 0.045f}, 0.9f));
    Geo post;
    post.cylinder({0, 0, 0.01f}, {0, 0.09f, 0.01f}, 0.018f, 0.018f, 10);
    post.cylinder({0, 0, 0.01f}, {0, 0.018f, 0.01f}, 0.11f, 0.10f, 26);
    s.part(post, matte({0.09f, 0.055f, 0.035f}, 0.4f));
    s.done("owl");
}

// جمجمة دب: الجنس يشترك في جماجم ضخمة وأسنان متشابهة. small للدب الكسلان: أصغر ونابان صغيران
void skull(Sculptor& s, const char* name, float k, float canine) {
    auto f = [](Vector3 p) {
        const Vector3 q = {fabsf(p.x), p.y, p.z};
        float d = ellipsoid(p, {0, 0.125f, -0.06f}, {0.080f, 0.070f, 0.105f});
        d = smin(d, capsule(p, {0, 0.112f, 0.03f}, {0, 0.092f, 0.160f}, 0.052f, 0.036f), 0.03f);
        d = smin(d, capsule(q, {0.068f, 0.085f, -0.04f}, {0.075f, 0.078f, 0.055f}, 0.014f, 0.013f), 0.02f);   // القوس الوجني
        d = smin(d, ellipsoid(p, {0, 0.190f, -0.09f}, {0.010f, 0.020f, 0.085f}), 0.02f);                      // عرف الجمجمة
        d = smax(d, -ellipsoid(q, {0.056f, 0.122f, 0.062f}, {0.028f, 0.026f, 0.030f}), 0.010f);
        d = smax(d, -ellipsoid(p, {0, 0.108f, 0.200f}, {0.024f, 0.024f, 0.036f}), 0.008f);
        const float jaw = smin(capsule(q, {0.058f, 0.050f, -0.065f}, {0.026f, 0.026f, 0.140f}, 0.017f, 0.014f), capsule(q, {0.060f, 0.052f, -0.07f}, {0.062f, 0.095f, -0.072f}, 0.014f, 0.010f), 0.015f);
        return std::min(d, jaw) + noise(p * 45) * 0.0012f;
    };
    Geo g = sdf::mesh(f, {-0.11f, -0.01f, -0.19f}, {0.11f, 0.23f, 0.22f}, 0.0065f), t;
    for (float e : {-1.0f, 1.0f}) {
        t.cylinder({e * 0.028f, 0.078f, 0.158f}, {e * 0.030f, 0.078f - 0.042f * canine, 0.170f}, 0.0075f, 0.002f, 10);
        t.cylinder({e * 0.024f, 0.034f, 0.146f}, {e * 0.026f, 0.034f + 0.032f * canine, 0.156f}, 0.0065f, 0.002f, 10);
        for (int j = 0; j < 5; j++) { t.sphere({e * (0.032f + j * 0.004f), 0.066f, 0.120f - j * 0.022f}, 0.0095f, 10, 8); t.sphere({e * (0.030f + j * 0.006f), 0.043f, 0.112f - j * 0.022f}, 0.0085f, 10, 8); }
        for (int j = 0; j < 3; j++) t.sphere({e * (0.005f + j * 0.008f), 0.070f, 0.186f - j * 0.004f}, 0.0055f, 8, 6);
    }
    for (Geo* o : {&g, &t}) for (Vertex& v : o->v) v.pos = v.pos * k;
    Material3 bone = matte({0.62f, 0.53f, 0.36f}, 0.55f, 0.1f);
    bone.grime = 0.4f;
    s.part(g, bone);
    s.part(t, matte({0.70f, 0.60f, 0.40f}, 0.3f));
    s.done(name);
}

// سمكة الشعري
void fish(Sculptor& s) {
    auto f = [](Vector3 p) {
        const float t = sat((p.z + 0.26f) / 0.48f);
        float d = ellipsoid(p, {0, 0, 0.0f}, {0.042f, 0.105f, 0.22f});
        d = smin(d, ellipsoid(p, {0, 0.004f, -0.205f}, {0.014f, 0.040f, 0.06f}), 0.03f);
        // الذيل والزعانف صفائح رقيقة
        const float fork = fabsf(p.y) * 0.8f;
        d = smin(d, sdf::box(p, {0, 0, -0.285f - fork * 0.45f}, {0.004f, 0.105f * smooth(-0.22f, -0.31f, p.z) + 0.02f, 0.040f}, 0.003f), 0.012f);
        d = smin(d, sdf::box(p, {0, 0.115f - 0.10f * fabsf(p.z + 0.01f), -0.01f}, {0.0035f, 0.034f, 0.125f}, 0.003f), 0.010f);
        d = smin(d, sdf::box(p, {0, -0.105f, -0.09f}, {0.0035f, 0.028f, 0.045f}, 0.003f), 0.010f);
        const Vector3 q = {fabsf(p.x), p.y, p.z};
        d = smin(d, ellipsoid(q, {0.052f, -0.028f, 0.055f}, {0.010f, 0.022f, 0.060f}), 0.008f);
        d = smax(d, -ellipsoid(p, {0, -0.022f, 0.225f}, {0.03f, 0.006f, 0.030f}), 0.004f);
        return d + sinf(p.y * 260) * sinf(p.z * 230) * 0.0007f * smooth(0.15f, 0.3f, t) * smooth(0.95f, 0.8f, t);
    };
    Material3 skin = matte({0.42f, 0.40f, 0.30f}, 0.32f, 0.15f);
    s.part(sdf::mesh(f, {-0.09f, -0.17f, -0.37f}, {0.09f, 0.18f, 0.25f}, 0.0075f), skin);
    s.part(balls({{0.031f, 0.026f, 0.150f, 0.0155f}, {-0.031f, 0.026f, 0.150f, 0.0155f}}), matte({0.70f, 0.52f, 0.12f}, 0.1f));
    s.part(balls({{0.040f, 0.027f, 0.153f, 0.0082f}, {-0.040f, 0.027f, 0.153f, 0.0082f}}), matte({0.01f, 0.01f, 0.01f}, 0.05f));
    s.done("fish");
}

void starfish(Sculptor& s) {
    auto f = [](Vector3 p) {
        const float a = atan2f(p.x, p.z), step = 2 * PI / 5, b = a - step * roundf(a / step), r = hypotf(p.x, p.z);
        const Vector3 q = {sinf(b) * r, p.y, cosf(b) * r};
        float d = capsule(q, {0, 0.014f, 0}, {0.012f, 0.012f, 0.150f}, 0.036f, 0.013f);
        d = smin(d, ellipsoid(p, {0, 0.012f, 0}, {0.055f, 0.030f, 0.055f}), 0.02f);
        d += -0.0024f * std::max(0.0f, sinf(q.z * 210) * cosf(q.x * 230));
        return smax(d, -p.y, 0.004f);
    };
    s.part(sdf::mesh(f, {-0.18f, -0.01f, -0.18f}, {0.18f, 0.06f, 0.18f}, 0.0058f), matte({0.60f, 0.20f, 0.06f}, 0.7f, 0.2f));
    s.done("starfish");
}

void coral(Sculptor& s) {
    std::vector<std::array<Vector4, 2>> arms;
    std::function<void(Vector3, Vector3, float, float, int)> grow = [&](Vector3 a, Vector3 d, float len, float r, int depth) {
        const Vector3 b = a + d * len;
        arms.push_back({Vector4{a.x, a.y, a.z, r}, Vector4{b.x, b.y, b.z, r * 0.78f}});
        if (!depth) return;
        const int n = depth == 3 ? 4 : 2;
        for (int k = 0; k < n; k++) {
            const float t = 2 * PI * k / n + depth * 1.3f + a.x * 40;
            grow(b, Vector3Normalize(d + Vector3{cosf(t) * 0.75f, 0.28f, sinf(t) * 0.75f}), len * 0.78f, r * 0.80f, depth - 1);
        }
    };
    grow({0, 0, 0}, {0, 1, 0}, 0.055f, 0.030f, 3);
    auto f = [arms](Vector3 p) {
        float d = ellipsoid(p, {0, 0, 0}, {0.09f, 0.025f, 0.08f});
        for (const auto& a : arms) d = smin(d, capsule(p, {a[0].x, a[0].y, a[0].z}, {a[1].x, a[1].y, a[1].z}, a[0].w, a[1].w), 0.014f);
        return d + noise(p * 120) * 0.0016f;
    };
    s.part(sdf::mesh(f, {-0.2f, -0.01f, -0.2f}, {0.2f, 0.27f, 0.2f}, 0.0072f), matte({0.72f, 0.24f, 0.17f}, 0.75f, 0.35f));
    s.done("coral");
}

void earthworm(Sculptor& s) {
    std::vector<Vector3> path;
    for (int k = 0; k <= 60; k++) { const float t = k / 60.0f; path.push_back({sinf(t * 7.4f) * (0.075f - 0.02f * t), 0.017f + 0.010f * std::max(0.0f, sinf(t * 9)), (t - 0.5f) * 0.36f}); }
    auto f = [path](Vector3 p) {
        float d = 1e9f, at = 0;
        for (size_t k = 0; k + 1 < path.size(); k++) { const float e = capsule(p, path[k], path[k + 1], 0, 0); if (e < d) { d = e; at = k / 60.0f; } }
        const float taper = std::min(smooth(0, 0.10f, at + 0.02f), smooth(1, 0.86f, at - 0.02f));
        return d - (0.0055f + 0.0085f * taper) - (at > 0.24f && at < 0.36f ? 0.0025f : 0) - 0.0009f * sinf(at * 520);
    };
    s.part(sdf::mesh(f, {-0.11f, -0.002f, -0.21f}, {0.11f, 0.06f, 0.21f}, 0.0042f), matte({0.46f, 0.18f, 0.14f}, 0.28f, 0.45f));
    s.done("earthworm");
}

// ---------------------------------------------------------------- فطريات ونباتات

Geo cap(float r, float h, float droop) {
    Geo g;
    std::vector<Vector2> p = {{r * 0.10f, -h * 0.06f}, {r * 0.55f, -h * 0.02f - droop * 0.4f}, {r * 0.94f, -h * 0.03f - droop}, {r, h * 0.06f - droop}};
    for (int k = 1; k <= 10; k++) { const float a = k / 10.0f * PI / 2; p.push_back({r * cosf(a), h * sinf(a) - droop * cosf(a)}); }
    g.lathe(p, 34);
    g.recomputeNormals();
    return g;
}
Geo gills(float r, float h) {
    Geo g;
    for (int k = 0; k < 44; k++) {
        const float a = 2 * PI * k / 44;
        const Vector3 o = {cosf(a), 0, sinf(a)};
        g.quad(o * (r * 0.16f) + Vector3{0, -h * 0.02f, 0}, o * (r * 0.9f) + Vector3{0, -h * 0.05f, 0}, o * (r * 0.86f) + Vector3{0, -h * 0.20f, 0}, o * (r * 0.16f) + Vector3{0, -h * 0.24f, 0}, {1, 1});
    }
    return g;
}
void mushroom(Sculptor& s) {
    Geo caps, under, stems;
    const struct { float x, z, h, r, lean; } a[] = {{0, 0, 0.19f, 0.085f, 0.08f}, {0.085f, 0.035f, 0.13f, 0.058f, -0.22f}, {-0.075f, 0.050f, 0.10f, 0.046f, 0.30f}, {0.03f, -0.075f, 0.075f, 0.034f, 0.12f}, {-0.05f, -0.045f, 0.055f, 0.024f, -0.1f}};
    for (const auto& q : a) {
        const Matrix m = MatrixMultiply(MatrixRotateZ(q.lean), MatrixTranslate(q.x + sinf(-q.lean) * q.h, q.h * cosf(q.lean), q.z));
        caps.add(cap(q.r, q.r * 0.72f, q.r * 0.10f), m);
        under.add(gills(q.r, q.r), m);
        stems.tube({{q.x * 0.6f, 0, q.z * 0.6f}, {q.x * 0.85f, q.h * 0.45f, q.z * 0.9f}, {q.x + sinf(-q.lean) * q.h, q.h, q.z}}, q.r * 0.20f, 14);
    }
    Material3 skin = matte({0.50f, 0.26f, 0.12f}, 0.42f, 0.25f), pale = matte({0.72f, 0.62f, 0.46f}, 0.7f, 0.4f);
    pale.twoSided = true;
    s.part(caps, skin);
    s.part(under, pale);
    s.part(stems, pale);
    auto soil = [](Vector3 p) { return smax(ellipsoid(p, {0, -0.01f, 0}, {0.145f, 0.028f, 0.125f}) + noise(p * 60) * 0.006f, -p.y, 0.003f); };
    s.part(sdf::mesh(soil, {-0.17f, -0.01f, -0.15f}, {0.17f, 0.04f, 0.15f}, 0.008f), matte({0.055f, 0.036f, 0.024f}, 0.95f));
    s.done("mushroom");
}
void moss(Sculptor& s) {
    auto f = [](Vector3 p) {
        float d = ellipsoid(p, {0, 0.0f, 0}, {0.150f, 0.052f, 0.120f});
        d = smin(d, ellipsoid(p, {0.06f, 0.03f, 0.02f}, {0.070f, 0.045f, 0.060f}), 0.03f);
        d = smin(d, ellipsoid(p, {-0.07f, 0.02f, -0.02f}, {0.060f, 0.045f, 0.055f}), 0.03f);
        return smax(d + noise(p * 30) * 0.007f, -p.y, 0.004f);
    };
    s.fur(hairy(sdf::mesh(f, {-0.19f, -0.01f, -0.15f}, {0.19f, 0.10f, 0.15f}, 0.010f), [](Vector3) { return 1.0f; }), 0.026f, 230, {0.012f, 0.030f, 0.008f}, {0.16f, 0.34f, 0.06f}, {0.32f, 0.40f, 0.08f});
    Geo st, tip;
    for (int k = 0; k < 26; k++) {
        const float a = k * 2.4f, r = 0.022f * sqrtf((float)k), x = cosf(a) * r, z = sinf(a) * r * 0.8f, h = 0.095f + 0.02f * sinf(k * 1.9f);
        st.tube({{x, 0.03f, z}, {x, h * 0.7f, z}, {x + 0.008f * cosf(a), h, z + 0.008f * sinf(a)}}, 0.0013f, 5);
        tip.sphere({x + 0.010f * cosf(a), h + 0.002f, z + 0.010f * sinf(a)}, 0.0046f, 8, 6);
    }
    s.part(st, matte({0.32f, 0.17f, 0.06f}, 0.6f));
    s.part(tip, matte({0.40f, 0.26f, 0.08f}, 0.5f));
    s.done("moss");
}

// ---------------------------------------------------------------- مجهريات مكبّرة

void rods(Sculptor& s) {
    // بكتيريا Pseudomonas: عصا بسوط في طرفها
    auto rod = [](Vector3 p) { return capsule(p, {0, 0.075f, -0.085f}, {0, 0.080f, 0.085f}, 0.050f, 0.050f) + noise(p * 40) * 0.0016f; };
    Geo g = sdf::mesh(rod, {-0.07f, 0.0f, -0.16f}, {0.07f, 0.15f, 0.16f}, 0.008f);
    s.part(g, jelly({0.10f, 0.50f, 0.42f}));
    s.part(flagella({0, 0.078f, -0.130f}, {0, 0, -1}, 3, 0.17f, 0.0028f, 0.030f), jelly({0.20f, 0.60f, 0.50f}));
    Geo stand;
    stand.cylinder({0, 0, 0}, {0, 0.03f, 0}, 0.012f, 0.012f, 10);
    stand.cylinder({0, 0, 0}, {0, 0.008f, 0}, 0.07f, 0.065f, 24);
    const Material3 metal = [] { Material3 m = matte({0.35f, 0.33f, 0.30f}, 0.35f); m.metal = 0.9f; return m; }();
    s.part(stand, metal);
    s.done("pseudomonas");
    // بدائيات Methanopyrus: عصيّ برتقالية متلاصقة فوق صخرة فوهة حرارية
    auto pyrus = [](Vector3 p) {
        float d = capsule(p, {-0.055f, 0.115f, -0.05f}, {-0.030f, 0.150f, 0.07f}, 0.026f, 0.026f);
        d = std::min(d, capsule(p, {0.020f, 0.110f, -0.07f}, {0.045f, 0.128f, 0.05f}, 0.026f, 0.026f));
        d = std::min(d, capsule(p, {-0.010f, 0.170f, -0.02f}, {0.050f, 0.178f, 0.06f}, 0.024f, 0.024f));
        return d + noise(p * 50) * 0.0012f;
    };
    s.part(sdf::mesh(pyrus, {-0.10f, 0.07f, -0.11f}, {0.10f, 0.22f, 0.11f}, 0.007f), jelly({0.75f, 0.30f, 0.05f}, 0.05f));
    s.part(flagella({-0.030f, 0.150f, 0.09f}, {0, 0, 1}, 5, 0.07f, 0.0020f, 0.024f), jelly({0.80f, 0.45f, 0.12f}));
    auto vent = [](Vector3 p) { return smax(smin(ellipsoid(p, {0, 0, 0}, {0.13f, 0.080f, 0.12f}), capsule(p, {0.02f, 0.03f, 0}, {0.01f, 0.085f, 0}, 0.07f, 0.05f), 0.04f) + noise(p * 32) * 0.014f, -p.y, 0.004f); };
    s.part(sdf::mesh(vent, {-0.16f, -0.01f, -0.15f}, {0.16f, 0.15f, 0.15f}, 0.009f), matte({0.075f, 0.062f, 0.055f}, 0.9f));
    s.done("methanopyrus");
}
void paramecium(Sculptor& s) {
    auto f = [](Vector3 p) {
        const float bend = 0.02f * sinf(p.z * 12);
        float d = ellipsoid(p, {bend, 0.085f, 0}, {0.055f, 0.045f, 0.155f});
        d = smin(d, ellipsoid(p, {bend, 0.085f, -0.06f}, {0.062f, 0.050f, 0.085f}), 0.03f);
        return smax(d, -capsule(p, {0.030f, 0.128f, 0.08f}, {0.0f, 0.120f, -0.03f}, 0.020f, 0.010f), 0.02f);    // الميزاب الفمي
    };
    // الأهداب وبر قصير جدًا
    s.fur(hairy(sdf::mesh(f, {-0.10f, 0.02f, -0.18f}, {0.10f, 0.15f, 0.18f}, 0.0078f), [](Vector3) { return 1.0f; }), 0.013f, 300, {0.10f, 0.22f, 0.30f}, {0.50f, 0.72f, 0.80f}, {0.35f, 0.60f, 0.72f});
    s.part(balls({{0.0f, 0.120f, -0.045f, 0.022f}, {0.022f, 0.121f, -0.012f, 0.010f}, {-0.01f, 0.122f, -0.100f, 0.013f}, {0.015f, 0.108f, 0.112f, 0.013f}}), jelly({0.45f, 0.10f, 0.40f}, 0.06f));
    Geo stand;
    stand.cylinder({0, 0, 0}, {0, 0.045f, 0}, 0.012f, 0.012f, 10);
    stand.cylinder({0, 0, 0}, {0, 0.008f, 0}, 0.07f, 0.065f, 24);
    s.part(stand, matte({0.20f, 0.19f, 0.18f}, 0.4f));
    s.done("paramecium");
}
void amoeba(Sculptor& s) {
    auto f = [](Vector3 p) {
        float d = ellipsoid(p, {0, 0.03f, 0}, {0.095f, 0.038f, 0.080f});
        const Vector3 tips[6] = {{0.19f, 0.018f, 0.05f}, {0.10f, 0.018f, 0.16f}, {-0.06f, 0.018f, 0.15f}, {-0.18f, 0.018f, 0.02f}, {-0.09f, 0.018f, -0.14f}, {0.11f, 0.018f, -0.13f}};
        for (const Vector3& t : tips) d = smin(d, capsule(p, {t.x * 0.2f, 0.026f, t.z * 0.2f}, t, 0.034f, 0.015f), 0.030f);
        return smax(d + noise(p * 24) * 0.005f, -p.y, 0.004f);
    };
    s.part(sdf::mesh(f, {-0.22f, -0.01f, -0.18f}, {0.23f, 0.09f, 0.19f}, 0.0085f), jelly({0.34f, 0.44f, 0.24f}));
    s.part(balls({{0.015f, 0.052f, 0.01f, 0.022f}, {-0.05f, 0.048f, 0.02f, 0.012f}, {0.05f, 0.046f, -0.035f, 0.011f}}), jelly({0.42f, 0.16f, 0.10f}, 0.05f));
    s.done("amoeba");
}
// فيروس: حمض نووي داخل غلاف من البروتين، والغلاف مقطوع ليظهر ما فيه
void virus(Sculptor& s) {
    const float phi = 1.618f, r = 0.115f, k = r / sqrtf(1 + phi * phi);
    std::vector<Vector3> v;
    for (float a : {-1.0f, 1.0f}) for (float b : {-phi, phi}) { v.push_back(Vector3{0, a, b} * k); v.push_back(Vector3{a, b, 0} * k); v.push_back(Vector3{b, 0, a} * k); }
    Geo shell, spikes, dna;
    const Vector3 c = {0, 0.19f, 0};
    const float edge = 2 * k;
    for (size_t a = 0; a < v.size(); a++) for (size_t b = a + 1; b < v.size(); b++) for (size_t d = b + 1; d < v.size(); d++) {
        if (fabsf(Vector3Distance(v[a], v[b]) - edge) > 0.01f || fabsf(Vector3Distance(v[b], v[d]) - edge) > 0.01f || fabsf(Vector3Distance(v[a], v[d]) - edge) > 0.01f) continue;
        const Vector3 m = (v[a] + v[b] + v[d]) / 3.0f;
        if (m.z > 0.03f && m.x > -0.045f) continue;          // الجزء المقطوع
        // كل وجه وحدات بروتينية صغيرة
        const int n = 5;
        for (int i = 0; i <= n; i++) for (int j = 0; i + j <= n; j++) {
            const Vector3 p = Vector3Normalize((v[a] * (float)i + v[b] * (float)j + v[d] * (float)(n - i - j)) / (float)n) * mixf(r, r * 0.95f, 0.5f);
            shell.sphere(c + p, 0.0155f, 10, 8);
        }
    }
    for (const Vector3& p : v) if (!(p.z > 0.03f && p.x > -0.05f)) { const Vector3 n = Vector3Normalize(p); spikes.cylinder(c + n * r, c + n * (r + 0.045f), 0.004f, 0.004f, 8); spikes.sphere(c + n * (r + 0.05f), 0.011f, 12, 8); }
    for (int j = 0; j < 2; j++) {
        std::vector<Vector3> p;
        for (int i = 0; i <= 80; i++) { const float t = i / 80.0f, a = t * 2 * PI * 3.2f + j * PI; p.push_back(c + Vector3{cosf(a) * 0.036f, (t - 0.5f) * 0.140f, sinf(a) * 0.036f}); }
        dna.tube(p, 0.0060f, 8);
    }
    for (int i = 2; i < 80; i += 4) { const float t = i / 80.0f, a = t * 2 * PI * 3.2f; const Vector3 o = {cosf(a) * 0.036f, 0, sinf(a) * 0.036f}, m = c + Vector3{0, (t - 0.5f) * 0.140f, 0}; dna.cylinder(m + o, m - o, 0.0032f, 0.0032f, 6); }
    s.part(shell, matte({0.34f, 0.30f, 0.52f}, 0.4f, 0.5f));
    s.part(spikes, matte({0.62f, 0.20f, 0.18f}, 0.4f, 0.4f));
    Material3 core = matte({0.80f, 0.52f, 0.12f}, 0.35f);
    core.emissive = {0.45f, 0.22f, 0.03f};
    s.part(dna, core);
    Geo stand;
    stand.cylinder({0, 0, 0}, {0, 0.08f, 0}, 0.008f, 0.008f, 10);
    stand.cylinder({0, 0, 0}, {0, 0.010f, 0}, 0.075f, 0.070f, 26);
    s.part(stand, matte({0.20f, 0.19f, 0.18f}, 0.4f));
    s.done("virus");
}
}  // namespace

Mesh3 fungusCap() { Mesh3 m; m.upload(cap(1, 0.72f, 0.12f)); return m; }
Mesh3 fungusStem() {
    Geo g;
    g.lathe({{0.24f, 0}, {0.17f, 0.35f}, {0.15f, 0.7f}, {0.19f, 1.0f}}, 14);
    Mesh3 m;
    m.upload(g);
    return m;
}

void addSpecimens(World& w) {
    Sculptor s{w, {}};
    bear(s);
    owl(s);
    skull(s, "skull_bear", 1.75f, 1.0f);
    skull(s, "skull_sloth", 1.25f, 0.45f);
    fish(s);
    starfish(s);
    coral(s);
    earthworm(s);
    mushroom(s);
    moss(s);
    rods(s);
    paramecium(s);
    amoeba(s);
    virus(s);
}

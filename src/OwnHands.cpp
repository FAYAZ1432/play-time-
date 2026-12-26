#include "OwnHands.h"
#include <algorithm>
#include <cmath>
#include "Sdf.h"

// اليد اليمنى حول محور الكشاف (-Z إلى الأمام)، واليسرى خلف الهاتف (الشاشة نحو +Z)
namespace {
// لوح بزوايا مستديرة: حلقات متتالية من الظهر إلى الوجه، لكل حلقة انكماشها وارتفاعها
void slab(Geo& g, float w, float h, float r, const std::vector<Vector2>& rings, bool caps) {
    const int seg = 14, n = seg * 4;
    auto rim = [&](int k, float inset, Vector3& nrm) {
        const int c = k / seg;
        const float a = (c + (float)(k % seg) / (seg - 1)) * PI / 2, q = std::max(0.0002f, r - inset);
        const float cx = (c == 0 || c == 3 ? 1 : -1) * (w / 2 - r), cy = (c < 2 ? 1 : -1) * (h / 2 - r);
        nrm = {cosf(a), sinf(a), 0};
        return Vector3{cx + cosf(a) * q, cy + sinf(a) * q, 0};
    };
    auto put = [&](Vector3 p, Vector3 nrm) {
        Vertex v;
        v.pos = p;
        v.normal = nrm;
        v.uv = {p.x / w + 0.5f, p.y / h + 0.5f};
        v.color = {255, 0, 0, 0};
        g.v.push_back(v);
    };
    for (size_t j = 0; j + 1 < rings.size(); j++) {
        const unsigned base = (unsigned)g.v.size();
        const Vector2 d = Vector2Normalize(rings[j + 1] - rings[j]);      // الميل بين الحلقتين
        for (int e = 0; e < 2; e++) for (int k = 0; k < n; k++) {
            Vector3 nrm, q = rim(k, rings[j + e].x, nrm);
            q.z = rings[j + e].y;
            put(q, Vector3Normalize(nrm * d.y + Vector3{0, 0, d.x}));
        }
        for (int k = 0; k < n; k++) {
            const unsigned a = base + k, b = base + (k + 1) % n;
            for (unsigned i : {a, b, b + n, a, b + n, a + n}) g.i.push_back(i);
        }
    }
    if (!caps) return;
    for (int side = 0; side < 2; side++) {
        const Vector2 o = side ? rings.back() : rings.front();
        const unsigned base = (unsigned)g.v.size();
        const Vector3 nrm = {0, 0, side ? 1.0f : -1.0f};
        put({0, 0, o.y}, nrm);
        for (int k = 0; k < n; k++) { Vector3 x, q = rim(k, o.x, x); q.z = o.y; put(q, nrm); }
        for (int k = 0; k < n; k++) {
            const unsigned a = base + 1 + k, b = base + 1 + (k + 1) % n;
            for (unsigned i : {base, side ? a : b, side ? b : a}) g.i.push_back(i);
        }
    }
}

// يد يسرى كاملة: المعصم عند الأصل، والأصابع نحو -Z، والكف إلى أسفل، والإبهام إلى +X.
// c من 0 (مبسوطة) إلى 1 (قبضة)
struct Digit { Vector3 j[4]; Vector3 back; };
struct HandPose {
    Digit d[5];
    explicit HandPose(float c) {
        static const Vector3 root[4] = {{0.0290f, 0.002f, -0.0840f}, {0.0095f, 0.0045f, -0.0885f}, {-0.0100f, 0.0025f, -0.0845f}, {-0.0275f, -0.002f, -0.0760f}};
        static const float len[4][3] = {{0.0430f, 0.0255f, 0.0195f}, {0.0475f, 0.0290f, 0.0205f}, {0.0440f, 0.0270f, 0.0200f}, {0.0340f, 0.0200f, 0.0175f}};
        static const float fan[4] = {0.13f, 0.02f, -0.10f, -0.24f}, lazy[4] = {0.0f, 0.05f, 0.09f, 0.12f};
        for (int k = 0; k < 4; k++) {
            const float q = sat(c + lazy[k] * (1 - c)), s = fan[k] * (1 - 0.8f * q), a[3] = {0.06f + 1.28f * q, 0.16f + 1.62f * q, 0.10f + 0.98f * q};
            float bend = 0;
            Vector3 p = root[k];
            d[k].j[0] = p;
            for (int j = 0; j < 3; j++) {
                bend += a[j];
                const Vector3 dir = {sinf(s) * cosf(bend), -sinf(bend), -cosf(s) * cosf(bend)};
                p = p + dir * len[k][j];
                d[k].j[j + 1] = p;
                d[k].back = {sinf(s) * sinf(bend), cosf(bend), -cosf(s) * sinf(bend)};
            }
        }
        const Vector3 open[4] = {{0.0200f, -0.006f, -0.0150f}, {0.0440f, -0.011f, -0.0450f}, {0.0590f, -0.015f, -0.0730f}, {0.0660f, -0.018f, -0.0960f}},
                      shut[4] = {{0.0200f, -0.008f, -0.0170f}, {0.0420f, -0.024f, -0.0460f}, {0.0350f, -0.050f, -0.0690f}, {0.0140f, -0.0600f, -0.0800f}};
        for (int j = 0; j < 4; j++) d[4].j[j] = Vector3Lerp(open[j], shut[j], c);
        d[4].back = Vector3Normalize(Vector3Lerp({0.55f, 0.80f, 0.2f}, {0.25f, -0.92f, -0.30f}, c));
        const Vector3 along = Vector3Normalize(d[4].j[3] - d[4].j[2]);
        d[4].back = Vector3Normalize(d[4].back - along * Vector3DotProduct(d[4].back, along));
    }
};
constexpr float kThick[5][4] = {{0.0102f, 0.0091f, 0.0083f, 0.0069f}, {0.0104f, 0.0093f, 0.0085f, 0.0070f}, {0.0099f, 0.0088f, 0.0080f, 0.0066f}, {0.0088f, 0.0077f, 0.0070f, 0.0058f}, {0.0150f, 0.0122f, 0.0108f, 0.0086f}};

float handShape(Vector3 p, const HandPose& h) {
    using namespace sdf;
    // الكف والمعصم
    float d = ellipsoid(p, {0.000f, -0.003f, -0.048f}, {0.0400f, 0.0150f, 0.0480f});
    d = smin(d, ellipsoid(p, {-0.024f, -0.010f, -0.036f}, {0.0170f, 0.0145f, 0.0370f}), 0.012f);
    d = smin(d, ellipsoid(p, {0.025f, -0.011f, -0.030f}, {0.0180f, 0.0165f, 0.0330f}), 0.012f);
    d = smin(d, capsule({p.x * 0.80f, p.y * 1.12f, p.z}, {0, -0.001f, 0.075f}, {0, -0.001f, -0.012f}, 0.0265f, 0.0245f), 0.020f);
    // أوتار ظهر اليد تصل إلى العقد
    for (int k = 0; k < 4; k++) d = smin(d, capsule(p, {h.d[k].j[0].x * 0.42f, 0.0060f, -0.020f}, h.d[k].j[0] + Vector3{0, 0.0015f, 0}, 0.0052f, 0.0095f), 0.0095f);
    d += 0.0007f * noise({p.x * 90, p.y * 20, p.z * 34}) * smooth(0.0f, 0.012f, p.y);                                   // عروق خفيفة
    for (int k = 0; k < 5; k++) {
        const Digit& g = h.d[k];
        const float* r = kThick[k];
        float f = capsule(p, g.j[0], g.j[1], r[0], r[1]);
        f = smin(f, capsule(p, g.j[1], g.j[2], r[1], r[2]), 0.0035f);
        f = smin(f, capsule(p, g.j[2], g.j[3], r[2], r[3]), 0.0030f);
        for (int j = 1; j < 3; j++) {
            const Vector3 q = p - g.j[j], along = Vector3Normalize(g.j[j + 1] - g.j[j - 1]);
            const Vector3 seg = Vector3Normalize(g.j[j] - g.j[j - 1]), n = Vector3Normalize(Vector3CrossProduct(Vector3CrossProduct(along, g.back), along));
            const float t = Vector3DotProduct(q, along), over = Vector3DotProduct(q, n);
            f = smin(f, Vector3Length(q) - r[j] * 1.05f, 0.004f);                                                       // عقدة المفصل
            f += 0.00055f * sinf(t * 2500) * smooth(0.0068f, 0.0015f, fabsf(t)) * smooth(0.001f, 0.006f, over);         // تجاعيده من فوق
            f += 0.0010f * smooth(0.0016f, 0.0f, fabsf(Vector3DotProduct(q, seg))) * smooth(-0.002f, -0.006f, over);     // وثنيته من تحت
        }
        // وسادة الأنملة، ومجلس الظفر
        const Vector3 along = Vector3Normalize(g.j[3] - g.j[2]);
        f = smin(f, Vector3Distance(p, g.j[3] - g.back * (r[3] * 0.20f) - along * 0.002f) - r[3] * 0.98f, 0.003f);
        d = smin(d, f, k == 4 ? 0.013f : 0.0055f);
    }
    return (d + 0.00020f * noise(p * 170) + 0.00012f * noise(p * 430)) * 0.8f;
}
float nailShape(Vector3 p, const HandPose& h) {
    float d = 1;
    for (int k = 0; k < 5; k++) {
        const Digit& g = h.d[k];
        const float r = kThick[k][3];
        const Vector3 along = Vector3Normalize(g.j[3] - g.j[2]), side = Vector3CrossProduct(along, g.back), q = p - (g.j[3] - along * 0.0008f + g.back * (r * 0.80f));
        const Vector3 l = {Vector3DotProduct(q, side), Vector3DotProduct(q, g.back), Vector3DotProduct(q, along)};
        d = std::min(d, sdf::ellipsoid({l.x, l.y + l.x * l.x * 42, l.z}, {0, 0, 0}, {r * 0.80f, 0.0019f, r * 1.02f}));
    }
    return d * 0.7f;
}
}  // namespace

void OwnHands::load(const std::string& assets) {
    using namespace sdf;
    skin_.tint = {0.40f, 0.255f, 0.180f}; skin_.rough = 0.50f; skin_.metal = 0; skin_.rim = 0.05f;
    const unsigned grain = requestTexture(assets + "/textures/concrete_floor_worn_001/normal.jpg", TexKind::Normal);
    skin_.normal = grain; skin_.uvScale = 11; skin_.normalScale = 0.16f;
    nail_.tint = {0.60f, 0.42f, 0.34f}; nail_.rough = 0.26f; nail_.metal = 0; nail_.rim = 0.04f;
    frame_.tint = {0.34f, 0.35f, 0.37f}; frame_.rough = 0.27f; frame_.metal = 1;
    metal_.tint = {0.10f, 0.10f, 0.11f}; metal_.rough = 0.36f; metal_.metal = 1;
    black_.tint = {0.012f, 0.012f, 0.014f}; black_.rough = 0.12f; black_.metal = 0;
    lens_.metal = 0; lens_.emissive = {26, 23, 19};
    coat_.tint = {0.36f, 0.235f, 0.045f}; coat_.rough = 0.94f; coat_.metal = 0;
    auto creases = [](Vector3 p) { return 0.00022f * noise(p * 170) + 0.00012f * noise(p * 430); };
    // سلاميات الأصابع تلتف على مقطع الكشاف من اليمين تحته إلى اليسار
    grip_.upload(mesh([&](Vector3 p) {
        float d = ellipsoid(p, {0.031f, -0.010f, 0.004f}, {0.016f, 0.027f, 0.046f});
        d = smin(d, ellipsoid(p, {0.030f, 0.010f, 0.030f}, {0.017f, 0.021f, 0.026f}), 0.018f);
        for (int k = 0; k < 4; k++) {
            const float z = -0.034f + k * 0.0208f, r = 0.0098f - 0.0009f * (k == 3) , R = 0.0265f;
            float f = 1;
            Vector3 last{};
            const float a[5] = {0.10f, -0.75f, -1.60f, -2.45f, -3.25f};
            for (int j = 0; j < 5; j++) {
                const float out = R + 0.0035f * (j == 1 || j == 2 || j == 3);
                const Vector3 q = {cosf(a[j]) * out, sinf(a[j]) * out, z + 0.003f * j};
                if (j) f = smin(f, capsule(p, last, q, r * (1.05f - 0.05f * j), r * (1.02f - 0.05f * j)), 0.0035f);
                last = q;
            }
            f = smax(f, -(Vector3Distance(p, {last.x - 0.0085f, last.y + 0.004f, last.z}) - 0.0065f), 0.0015f) ;   // ظفر
            d = smin(d, f, 0.0045f);
        }
        float t = capsule(p, {0.030f, 0.014f, 0.034f}, {0.014f, 0.0295f, 0.006f}, 0.0150f, 0.0118f);
        t = smin(t, capsule(p, {0.014f, 0.0295f, 0.006f}, {0.004f, 0.0315f, -0.030f}, 0.0118f, 0.0098f), 0.004f);
        t = smax(t, -(ellipsoid(p, {0.003f, 0.0425f, -0.032f}, {0.0062f, 0.0022f, 0.0085f})), 0.001f);
        d = smin(d, t, 0.010f);
        d = smin(d, capsule(p, {0.030f, -0.004f, 0.034f}, {0.034f, -0.016f, 0.105f}, 0.0255f, 0.0250f), 0.022f);
        return (d + creases(p)) * 0.85f;
    }, {-0.050f, -0.060f, -0.062f}, {0.075f, 0.058f, 0.110f}, 0.0017f));
    hold_.upload(mesh([&](Vector3 p) {
        float d = ellipsoid(p, {-0.012f, -0.052f, -0.030f}, {0.040f, 0.046f, 0.017f});
        for (int k = 0; k < 4; k++) {
            const float y = -0.050f + k * 0.0225f, r = 0.0094f - 0.0008f * (k == 0);
            float f = capsule(p, {-0.010f, y - 0.006f, -0.026f}, {0.030f, y, -0.0215f}, r * 1.08f, r);
            f = smin(f, capsule(p, {0.030f, y, -0.0215f}, {0.0455f, y + 0.001f, -0.0045f}, r, r * 0.93f), 0.005f);
            f = smin(f, capsule(p, {0.0455f, y + 0.001f, -0.0045f}, {0.0425f, y + 0.0015f, 0.0070f}, r * 0.92f, r * 0.84f), 0.005f);
            f = smin(f, capsule(p, {0.0425f, y + 0.0015f, 0.0070f}, {0.0335f, y + 0.0032f, 0.0105f}, r * 0.84f, r * 0.68f), 0.004f);
            // ثنيات عند المفصل الأخير
            f += 0.00045f * smooth(0.0032f, 0.0f, fabsf(p.z - 0.0045f)) * (0.5f + 0.5f * sinf(p.z * 4200)) * smooth(0.040f, 0.050f, p.x);
            d = smin(d, f, 0.006f);
        }
        float t = capsule(p, {-0.030f, -0.070f, -0.022f}, {-0.0475f, -0.034f, -0.004f}, 0.0175f, 0.0125f);
        t = smin(t, capsule(p, {-0.0475f, -0.034f, -0.004f}, {-0.0350f, 0.004f, 0.0135f}, 0.0122f, 0.0098f), 0.005f);
        d = smin(d, t, 0.012f);
        d = smin(d, capsule(p, {-0.018f, -0.085f, -0.030f}, {-0.030f, -0.165f, -0.046f}, 0.0260f, 0.0250f), 0.024f);
        d = smax(d, -box(p, {0, 0, 0}, {0.0378f, 0.0790f, 0.0050f}, 0.004f), 0.0015f);
        return (d + creases(p)) * 0.85f;
    }, {-0.075f, -0.170f, -0.075f}, {0.068f, 0.050f, 0.034f}, 0.0014f));
    nails_.upload(mesh([](Vector3 p) {
        float d = ellipsoid(p, {-0.0338f, 0.0068f, 0.0216f}, {0.0068f, 0.0088f, 0.0022f});
        for (int k = 0; k < 4; k++) d = std::min(d, ellipsoid(p, {0.0350f, -0.050f + k * 0.0225f + 0.0032f, 0.0160f}, {0.0064f, 0.0050f, 0.0018f}));
        return d * 0.85f;
    }, {-0.045f, -0.056f, 0.010f}, {0.045f, 0.030f, 0.028f}, 0.0007f));
    for (int k = 0; k < kPoses; k++) {
        const HandPose h(k / (kPoses - 1.0f));
        hand_[k].upload(mesh([&](Vector3 p) { return handShape(p, h); }, {-0.062f, -0.098f, -0.200f}, {0.086f, 0.026f, 0.078f}, 0.0017f));
        handNail_[k].upload(mesh([&](Vector3 p) { return nailShape(p, h); }, {-0.062f, -0.098f, -0.200f}, {0.086f, 0.026f, -0.030f}, 0.0011f));
    }
    // كم المعطف: الأصل عند المعصم ويمتد نحو +Z
    sleeve_.upload(mesh([](Vector3 p) {
        float d = capsule(p, {0, 0, 0.012f}, {0, 0, 0.66f}, 0.0440f, 0.078f);
        const float a = atan2f(p.y, p.x);
        d += 0.0030f * sinf(a * 3 + p.z * 47) * smooth(0.02f, 0.10f, p.z) + 0.0042f * noise({p.x * 24, p.y * 24, p.z * 38}) + 0.0012f * noise(p * 95);
        d = smax(d, -(p.z - 0.004f - 0.0015f * sinf(a * 5)), 0.003f);
        return smax(d, -capsule(p, {0, 0, -0.05f}, {0, 0, 0.05f}, 0.0375f, 0.030f), 0.003f) * 0.8f;
    }, {-0.100f, -0.100f, -0.012f}, {0.100f, 0.100f, 0.66f}, 0.0038f));
    cuff_.upload(mesh([](Vector3 p) {
        const float r = sqrtf(p.x * p.x + p.y * p.y), q = Vector2Length({r - 0.0445f, (p.z - 0.020f) * 0.42f}) - 0.0058f;
        return q + 0.0010f * noise(p * 70);
    }, {-0.062f, -0.062f, -0.006f}, {0.062f, 0.062f, 0.046f}, 0.0026f));

    Geo t, l, r;
    t.lathe({{0, -0.105f}, {0.0170f, -0.105f}, {0.0185f, -0.101f}, {0.0185f, -0.080f}, {0.0172f, -0.078f}, {0.0172f, 0.040f}, {0.0190f, 0.044f}, {0.0275f, 0.066f}, {0.0300f, 0.072f}, {0.0300f, 0.104f}, {0.0275f, 0.107f}, {0.0262f, 0.104f}, {0.0245f, 0.088f}}, 36);
    for (int k = 0; k < 9; k++) { Geo o; o.torus(0.0176f, 0.0011f, 6, 30); t.add(o, MatrixTranslate(0, -0.060f + k * 0.0105f, 0)); }
    for (int k = 0; k < 12; k++) t.box({cosf(k * PI / 6) * 0.0300f, 0.088f, sinf(k * PI / 6) * 0.0300f}, {0.004f, 0.024f, 0.004f}, 0.001f);
    l.cylinder({0, 0.0885f, 0}, {0, 0.0925f, 0}, 0.0246f, 0.0246f, 30);
    // جسم الهاتف: إطار معدني بحواف مشطوفة، وزجاج أسود، وأزرار جانبية
    slab(r, 0.0752f, 0.1572f, 0.0105f, {{0.0020f, -0.0044f}, {0.0007f, -0.0040f}, {0, -0.0030f}, {0, 0.0030f}, {0.0006f, 0.0039f}, {0.0011f, 0.0042f}}, true);
    for (auto [y, len] : {std::pair{0.026f, 0.011f}, {0.043f, 0.018f}}) r.box({0.0378f, y, 0}, {0.0010f, len, 0.0026f}, 0.0004f);
    Geo front;
    slab(front, 0.0730f, 0.1550f, 0.0096f, {{0, 0.0040f}, {0, 0.0043f}, {0.0004f, 0.0046f}}, true);
    glass_.upload(front);
    Geo a, b;
    a.add(t, MatrixRotateX(-PI / 2));
    b.add(l, MatrixRotateX(-PI / 2));
    torchM_.upload(a);
    ring_.upload(b);
    body_.upload(r);
    Geo q;
    slab(q, 0.0706f, 0.1526f, 0.0084f, {{0.0001f, 0.00470f}, {0, 0.00472f}}, true);
    display_.upload(q);
    rt_ = LoadRenderTexture(1080, 2334);
    screen_.albedo = rt_.texture.id;
    screen_.rough = 0.6f;
    screen_.metal = 0;
    screen_.emissiveMap = true;
}
void OwnHands::unload() {
    for (Mesh3* m : {&grip_, &hold_, &nails_, &torchM_, &ring_, &glass_, &body_, &display_, &sleeve_, &cuff_}) m->unload();
    for (int k = 0; k < kPoses; k++) { hand_[k].unload(); handNail_[k].unload(); }
    if (rt_.id) UnloadRenderTexture(rt_);
    rt_ = {};
}

void OwnHands::screen(ArabicText& text, int stage, bool lit) {
    const int key = lit ? stage : -2;
    if (key == stage_) return;
    stage_ = key;
    const float W = 1080, H = 2334;
    const Color ink = {238, 242, 240, 255}, dim = {150, 168, 172, 255}, his = {44, 66, 74, 255}, mine = {18, 104, 80, 255}, warn = {244, 112, 84, 255}, live = {96, 224, 156, 255};
    const bool lost = stage == 4;
    BeginTextureMode(rt_);
    ClearBackground(BLACK);
    if (lit) {
        DrawRectangleGradientV(0, 0, (int)W, (int)H, {14, 24, 30, 255}, {20, 36, 42, 255});
        for (int k = 0; k < 90; k++) DrawCircleV({fmodf(k * 397.0f, W), 330 + fmodf(k * 211.0f, H - 330)}, 5.0f + k % 4 * 4, {30, 50, 57, 255});
        DrawRectangle(0, 0, (int)W, 330, {20, 34, 41, 255});
        DrawRectangle(0, 328, (int)W, 3, {40, 60, 68, 255});
        // شريط الحالة: الساعة والشبكة والبطارية، وعدسة الكاميرا
        text.draw(stage < 3 ? "10:47" : stage == 3 ? "11:52" : "11:53", W - 74, 18, 58, ink, Align::Right, true);
        DrawCircleV({W / 2, 58}, 25, BLACK);
        DrawRectangleRoundedLinesEx({70, 42, 76, 36}, 0.35f, 8, 4, ink);
        DrawRectangleRounded({76, 48, stage < 3 ? 46.0f : 34.0f, 24}, 0.3f, 6, ink);
        DrawRectangleRounded({150, 52, 7, 16}, 0.5f, 4, ink);
        if (lost) text.draw("لا توجد شبكة", 186, 26, 46, warn, Align::Left, true);
        else for (int k = 0; k < 4; k++) DrawRectangleRounded({188.0f + k * 17, 68.0f - k * 9, 11, 12.0f + k * 9}, 0.4f, 4, k < 2 ? ink : Fade(ink, 0.28f));
        // رأس المحادثة
        DrawCircleV({W - 122, 220}, 74, {74, 108, 114, 255});
        DrawCircleV({W - 122, 196}, 29, {206, 222, 220, 255});
        DrawCircleSector({W - 122, 272}, 50, 180, 360, 40, {206, 222, 220, 255});
        if (stage > 0 && !lost) { DrawCircleV({W - 176, 270}, 20, {20, 34, 41, 255}); DrawCircleV({W - 176, 270}, 14, live); }
        text.draw("أبي", W - 226, 108, 92, ink, Align::Right, true);
        text.draw(stage == 0 ? "آخر ظهور قبل عامين" : lost ? "غير متصل" : "متصل الآن", W - 226, 224, 54, stage == 0 || lost ? dim : live, Align::Right, true);
        DrawLineEx({84, 190}, {56, 220}, 9, ink);
        DrawLineEx({56, 220}, {84, 250}, 9, ink);
        auto chip = [&](float y, const std::string& s) {
            DrawRectangleRounded({W / 2 - 150, y, 300, 70}, 1, 16, {34, 54, 62, 255});
            text.draw(s, W / 2, y - 2, 46, dim, Align::Center, true);
            return y + 94;
        };
        auto bubble = [&](float y, bool me, const std::string& s, const std::string& when, bool fresh) {
            const float size = 86, most = 850, line = ArabicText::lineHeight(size);
            const std::vector<std::string> lines = text.wrap(s, size, most - 90, true);
            float wide = 330;
            for (const std::string& l : lines) wide = std::max(wide, text.width(l, size, true) + 90);
            const float h = lines.size() * line + 72, x = me ? 40 : W - 150 - wide;    // بعيدًا عن أطراف الأصابع
            const Color c = me ? mine : fresh ? Color{58, 92, 102, 255} : his;
            DrawRectangleRounded({x, y, wide, h}, std::min(1.0f, 88 / h), 14, c);
            if (me) DrawTriangle({x - 18, y + h}, {x + 50, y + h}, {x + 12, y + h - 50}, c);
            else DrawTriangle({x + wide - 50, y + h}, {x + wide + 18, y + h}, {x + wide - 12, y + h - 50}, c);
            float at = y + 6;
            for (const std::string& l : lines) { text.draw(l, x + wide - 45, at, size, ink, Align::Right, true); at += line; }
            const Color soft = {176, 206, 200, 255};
            text.draw(when, x + (me ? 118 : 40), y + h - 72, 44, soft, Align::Left, true);
            if (me) for (float o : {0.0f, 22.0f}) { DrawLineEx({x + 40 + o, y + h - 38}, {x + 52 + o, y + h - 26}, 5, soft); DrawLineEx({x + 52 + o, y + h - 26}, {x + 76 + o, y + h - 54}, 5, soft); }
            return y + h + 24;
        };
        float y = chip(356, "قبل عامين");
        y = bubble(y, true, "أبي، لم يرجع أحد من المصنع. أين أنت؟", "4:12", false);
        y = bubble(y, true, "أرجوك، رد علي.", "4:40", false);
        if (stage >= 1) y = chip(y, "اليوم");
        if (stage >= 1) y = bubble(y, false, "أنا في المصنع.", "10:47", stage == 1);
        if (stage >= 2) y = bubble(y, false, "تعال.", "10:47", stage == 2);
        if (stage >= 3) y = bubble(y, false, "الباب مفتوح. ادخل.", "11:52", stage == 3);
        // خانة الكتابة
        DrawRectangleRounded({190, H - 226, W - 230, 124}, 1, 24, {34, 54, 62, 255});
        text.draw(lost ? "لم تُرسل رسالتك" : "اكتب رسالة", W - 96, H - 212, 62, lost ? warn : dim, Align::Right, true);
        DrawCircleV({110, H - 164}, 62, {26, 140, 106, 255});
        DrawTriangle({78, H - 164}, {134, H - 134}, {134, H - 194}, ink);
        DrawRectangleRounded({W / 2 - 170, H - 48, 340, 12}, 1, 8, Fade(ink, 0.75f));
    }
    EndTextureMode();
    GenTextureMipmaps(&rt_.texture);
    SetTextureFilter(rt_.texture, TEXTURE_FILTER_TRILINEAR);
    SetTextureFilter(rt_.texture, TEXTURE_FILTER_ANISOTROPIC_8X);
}

void OwnHands::draw(Frame& f, Vector3 eye, Vector3 dir, float) {
    const Vector3 r = Vector3Normalize(Vector3CrossProduct(dir, {0, 1, 0})), u = Vector3CrossProduct(r, dir);
    // اليدان تتأخران قليلًا عن التفات الرأس
    lag_ = Vector3Lerp(lag_, dir - last_, 0.25f);
    last_ = dir;
    const float lx = std::clamp(-Vector3DotProduct(lag_, r) * 1.1f, -0.05f, 0.05f), ly = std::clamp(-Vector3DotProduct(lag_, u) * 1.1f, -0.05f, 0.05f), t = f.time;
    const float sx = sinf(bob) * 0.016f * bobAmp, sy = -fabsf(cosf(bob)) * 0.022f * bobAmp;
    const Vector3 fear = Vector3{sinf(t * 43), sinf(t * 53 + 1), sinf(t * 47 + 2)} * (0.0016f * shake);
    auto at = [&](Vector3 o) { return eye + r * o.x + u * o.y + dir * o.z; };
    auto arm = [&](Vector3 wrist, Vector3 elbow) {
        const Vector3 z = Vector3Normalize(elbow - wrist), x = Vector3Normalize(Vector3CrossProduct(u, z));
        const Matrix m = basis(x, Vector3CrossProduct(z, x), z, wrist);
        f.opaque.push_back({&sleeve_, &coat_, m});
        f.opaque.push_back({&cuff_, &coat_, m});
    };
    {   // الكشاف
        const float k = smooth(0, 1, torch), pump = sinf(bob) * 0.05f * std::max(0.0f, bobAmp - 1);
        const Vector3 p = at(Vector3Lerp({0.25f, -0.44f, 0.30f}, {0.205f, -0.185f, 0.43f}, k) + Vector3{sx + lx, sy + ly, pump} + fear);
        beam = Vector3Normalize(beam);
        const Vector3 z = Vector3Normalize(beam * -1.0f), x = Vector3Normalize(Vector3CrossProduct({0, 1, 0}, z)), y = Vector3CrossProduct(z, x);
        const Matrix m = basis(x, y, z, p);
        f.opaque.push_back({&grip_, &skin_, m});
        f.opaque.push_back({&torchM_, &metal_, m});
        f.opaque.push_back({&ring_, &lens_, m});
        arm(Vector3Transform({0.034f, -0.014f, 0.088f}, m), at({0.36f, -0.52f, 0.02f}));
        lens = Vector3Transform({0, 0, -0.125f}, m);
    }
    if (gloves > 0 || reachK > 0) {   // اليسرى تمتد مبسوطة، ثم تنقبض على ما تأخذه وتعود به
        const Vector3 grip = {0.004f, -0.031f, -0.082f};                      // وسط القبضة
        const float pump = -sinf(bob) * 0.06f * std::max(0.0f, bobAmp - 1);
        const Vector3 sway = Vector3{sx + lx, sy + ly, pump} + fear, elbowLow = at({-0.34f, -0.50f, -0.02f});
        // وضع الحمل: الإبهام إلى أعلى والقبضة أمام الصدر
        const Vector3 held = at(Vector3Lerp({-0.25f, -0.30f, 0.44f}, {-0.060f, -0.055f, 0.42f}, show) + sway);
        const Vector3 hz = Vector3Normalize(elbowLow - held), hx = Vector3Normalize(u + r * 0.22f - dir * 0.10f - hz * Vector3DotProduct(u + r * 0.22f - dir * 0.10f, hz)), hy = Vector3CrossProduct(hz, hx);
        // وضع الأخذ: الكف إلى أسفل فوق الشيء، والساعد خلفها
        const Vector3 shoulder = eye + r * -0.24f - Vector3{0, 0.34f, 0};
        Vector3 rz = Vector3Normalize(shoulder - reach);
        rz = Vector3Normalize(rz + Vector3{0, 0.10f, 0});
        const Vector3 rx = Vector3Normalize(Vector3CrossProduct({0, 1, 0}, rz)), ry = Vector3CrossProduct(rz, rx);
        const float k = reachK;
        const Vector3 rest = gloves > 0 ? held : at(Vector3{-0.26f, -0.40f, 0.30f} + sway);
        const Quaternion q = QuaternionSlerp(QuaternionFromMatrix(basis(hx, hy, hz, {0, 0, 0})), QuaternionFromMatrix(basis(rx, ry, rz, {0, 0, 0})), gloves > 0 ? smooth(0.15f, 0.95f, k) : 1);
        const Vector3 lift = {0, 0.030f * sinf(PI * k) , 0};                  // تهبط على الشيء من فوقه
        const Vector3 middle = Vector3Lerp(rest, reach, k) + lift;
        Matrix m = QuaternionToMatrix(q);
        const Vector3 wrist = middle - Vector3Transform(grip, m);
        m.m12 = wrist.x; m.m13 = wrist.y; m.m14 = wrist.z;
        const int pose = std::clamp((int)roundf(curl * (kPoses - 1)), 0, kPoses - 1);
        f.opaque.push_back({&hand_[pose], &skin_, m});
        f.opaque.push_back({&handNail_[pose], &nail_, m});
        const Vector3 cuff = Vector3Transform({0, 0, 0.046f}, m);
        arm(cuff, Vector3Lerp(elbowLow, shoulder - Vector3{0, 0.10f, 0}, k * 0.7f));
        carry = MatrixMultiply(basis({0, 0, 1}, {1, 0, 0}, {0, 1, 0}, grip), m);
        return;
    }
    {   // الهاتف
        const float k = smooth(0, 1, phone), pump = -sinf(bob) * 0.06f * std::max(0.0f, bobAmp - 1);
        Vector3 p = at(Vector3Lerp({-0.27f, -0.46f, 0.28f}, {-0.030f, -0.029f, 0.190f}, k) + Vector3{sx + lx, sy + ly, pump} + fear);
        // الشاشة تواجه العين، بميل بسيط
        const Vector3 back = Vector3Normalize(Vector3Lerp(dir * -1.0f + u * 0.9f, eye - p + u * 0.03f, k));
        Vector3 x = Vector3Normalize(Vector3CrossProduct(u, back)), y = Vector3CrossProduct(back, x);
        const float a = mixf(-0.5f, -0.055f, k);
        const Vector3 x2 = x * cosf(a) + y * sinf(a), y2 = y * cosf(a) - x * sinf(a);
        const Matrix m = basis(x2, y2, back, p);
        f.opaque.push_back({&hold_, &skin_, m});
        f.opaque.push_back({&nails_, &nail_, m});
        arm(Vector3Transform({-0.028f, -0.146f, -0.042f}, m), at({-0.30f, -0.55f, 0.06f}));
        f.opaque.push_back({&body_, &frame_, m});
        f.opaque.push_back({&glass_, &black_, m});
        screen_.emissive = Vector3{1.5f, 1.5f, 1.5f} * glow;
        f.opaque.push_back({&display_, &screen_, m});
        if (glow > 0.02f) {
            Lamp l;
            l.pos = p + back * 0.10f;
            l.color = {0.62f, 0.84f, 0.88f};
            l.power = 0.20f * glow;
            l.range = 1.6f;
            l.radius = 0.05f;
            f.extra.push_back(l);
        }
    }
}

void OwnHands::drawTorch(Frame& f, Vector3 at, Vector3 way) const {
    const Vector3 z = Vector3Normalize(way * -1.0f), x = Vector3Normalize(Vector3CrossProduct({0, 1, 0}, z));
    f.opaque.push_back({&torchM_, &metal_, basis(x, Vector3CrossProduct(z, x), z, at)});
}

#include "Gadgets.h"
#include <algorithm>
#include <cmath>
#include "Sdf.h"

void Gadgets::load(const std::string& assets, const World& w) {
    yellow_ = w.mats[M_YELLOW]; dark_ = w.mats[M_METAL2]; red_ = w.mats[M_RED]; steel_ = w.mats[M_CHROME]; copper_ = w.mats[M_BRASS]; rubber_ = w.mats[M_RUBBER];
    for (Material3* m : {&yellow_, &dark_, &red_, &steel_, &copper_, &rubber_}) m->wet = 0;
    auto glow = [](Vector3 c) { Material3 m; m.tint = c * 0.1f; m.metal = 0; m.rough = 0.4f; m.emissive = c; return m; };
    blueGlow_ = glow({1.2f, 4.0f, 9.0f}); greenGlow_ = glow({0.6f, 6.0f, 1.4f}); redGlow_ = glow({7.0f, 0.7f, 0.4f}); coreMat_ = glow({2.0f, 6.5f, 17.0f});
    (void)assets;
    // كل الأشكال تخرج نحو +Z
    Geo g;
    g.box({0, 0, 0.02f}, {0.26f, 0.46f, 0.04f}, 0.01f);
    g.box({0, 0, 0.05f}, {0.10f, 0.30f, 0.05f}, 0.01f);
    for (float x : {-0.10f, 0.10f}) for (float y : {-0.19f, 0.19f}) g.cylinder({x, y, 0.03f}, {x, y, 0.052f}, 0.012f, 0.011f, 8);
    plate_.upload(g);
    g = {};
    g.cylinder({0, 0, 0}, {0, 0.30f, 0}, 0.016f, 0.013f, 14);
    g.cylinder({-0.05f, 0, 0}, {0.05f, 0, 0}, 0.030f, 0.030f, 16);
    arm_.upload(g);
    g = {};
    g.sphere({0, 0.32f, 0}, 0.042f, 20, 14);
    knob_.upload(g);
    // صندوق الكهرباء مع ملف نحاسي بارز وكرة في طرفه
    g = {};
    g.box({0, 0, 0.05f}, {0.36f, 0.44f, 0.10f}, 0.015f);
    g.box({0, 0, 0.11f}, {0.24f, 0.24f, 0.04f}, 0.012f);
    for (float x : {-0.145f, 0.145f}) for (float y : {-0.185f, 0.185f}) g.cylinder({x, y, 0.10f}, {x, y, 0.112f}, 0.014f, 0.012f, 8);
    for (int k = 0; k < 3; k++) g.tube({{-0.10f + k * 0.10f, 0.21f, 0.05f}, {-0.10f + k * 0.10f, 0.45f, 0.05f}, {-0.08f + k * 0.08f, 0.9f, 0.03f}}, 0.014f, 8);
    box_.upload(g);
    g = {};
    for (int k = 0; k < 6; k++) { Geo t; t.torus(0.062f - k * 0.004f, 0.009f, 8, 28); g.add(t, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, 0, 0.145f + k * 0.021f))); }
    g.cylinder({0, 0, 0.12f}, {0, 0, 0.27f}, 0.022f, 0.018f, 14);
    coil_.upload(g);
    g = {};
    g.sphere({0, 0, 0.29f}, 0.040f, 22, 16);
    tip_.upload(g);
    g = {};
    { Geo t; t.torus(0.098f, 0.010f, 8, 36); g.add(t, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, 0, 0.132f))); }
    ringOff_.upload(g);
    // قفاز ممدود على الطاولة، أصابعه نحو -Z
    Geo glove = sdf::mesh([](Vector3 p) {
        float d = sdf::ellipsoid(p, {0, 0, 0}, {0.050f, 0.021f, 0.058f});
        d = sdf::smin(d, sdf::capsule(p, {0, 0, 0.03f}, {0, 0, 0.10f}, 0.030f, 0.036f), 0.03f);
        for (int k = 0; k < 4; k++) {
            const float x = -0.034f + k * 0.0225f, l = k == 3 ? 0.055f : k == 1 ? 0.082f : 0.074f;
            d = sdf::smin(d, sdf::capsule(p, {x, 0, -0.045f}, {x * 1.25f, 0.004f - 0.012f * (k % 2), -0.05f - l}, 0.0125f, 0.0100f), 0.010f);
        }
        return sdf::smin(d, sdf::capsule(p, {0.036f, 0, 0.0f}, {0.082f, 0.004f, -0.042f}, 0.0145f, 0.0110f), 0.014f);
    }, {-0.08f, -0.05f, -0.17f}, {0.11f, 0.05f, 0.15f}, 0.0045f);
    glove_[0].upload(glove);
    for (Vertex& v : glove.v) { v.pos.x *= -1; v.normal.x *= -1; }
    for (size_t k = 0; k + 2 < glove.i.size(); k += 3) std::swap(glove.i[k + 1], glove.i[k + 2]);
    glove_[1].upload(glove);
    // القفازان في القبضة: مطاط رخو مضغوط عند المعصم، فمه مفتوح فوق الإبهام وأصابعه متدلية تحت الخنصر
    for (int s = 0; s < 2; s++) {
        const float k = s ? 1.0f : -1.0f;
        held_[s].upload(sdf::mesh([k, s](Vector3 p) {
            using namespace sdf;
            p.x -= k * 0.020f * smooth(0.02f, 0.10f, fabsf(p.y));                       // يفترقان خارج القبضة
            p.z -= k * 0.0085f + k * 0.007f * smooth(0.03f, 0.09f, fabsf(p.y));
            const Vector3 flat = {p.x, p.y, p.z * 1.7f};
            float d = capsule({p.x, p.y, p.z * 1.25f}, {0, -0.050f, 0}, {0, 0.036f, 0}, 0.0150f, 0.0150f);
            float cuff = capsule(flat, {0, 0.034f, 0}, {0, 0.098f - 0.01f * s, 0}, 0.0165f, 0.0370f);
            cuff = smax(cuff, p.y - (0.086f - 0.012f * s) - 0.10f * p.x * k - 0.004f * sinf(p.x * 90), 0.003f);
            cuff = smax(cuff, -capsule(flat, {0, 0.052f, 0}, {0, 0.104f - 0.01f * s, 0}, 0.0120f, 0.0355f), 0.002f);
            d = smin(d, cuff, 0.008f);
            d = smin(d, ellipsoid(p, {0, -0.092f, 0}, {0.0360f, 0.0420f, 0.0125f}), 0.020f);
            for (int j = 0; j < 4; j++) {
                const float x = -0.027f + 0.018f * j, l = j == 0 || j == 3 ? 0.052f : 0.068f, z = 0.006f * sinf(j * 2.1f + s);
                const Vector3 a = {x, -0.112f, 0}, m = {x * 1.18f, -0.118f - l * 0.55f, z}, e = {x * 1.10f + 0.005f * sinf(j * 1.7f + 2 * s), -0.118f - l, z * 2.2f + 0.006f};
                d = smin(d, smin(capsule(p, a, m, 0.0098f, 0.0092f), capsule(p, m, e, 0.0092f, 0.0082f), 0.004f), 0.007f);
            }
            d = smin(d, capsule(p, {k * 0.026f, -0.078f, 0}, {k * 0.050f, -0.122f, 0.008f}, 0.0115f, 0.0090f), 0.010f);
            // طيات طولية تتجمع عند القبضة، وتجاعيد رخوة في غيرها
            const float near = smooth(0.105f, 0.030f, fabsf(p.y + 0.005f));
            d += 0.0016f * near * sinf(p.x * 420 + 5 * noise(p * 22)) + 0.0016f * noise(p * 48) + 0.0005f * noise(p * 130);
            return d * 0.55f;
        }, {-0.100f, -0.205f, -0.048f}, {0.100f, 0.105f, 0.048f}, 0.0024f));
    }
    g = {};
    { Geo t; t.lathe({{0.040f, 0}, {0.047f, 0}, {0.050f, 0.012f}, {0.047f, 0.030f}, {0.040f, 0.030f}}, 28); g.add(t, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, 0, 0.085f))); }
    cuff_.upload(g);
    blueSkin_.tint = {0.045f, 0.17f, 0.50f}; redSkin_.tint = {0.50f, 0.045f, 0.035f};
    for (Material3* m : {&blueSkin_, &redSkin_}) { m->rough = 0.42f; m->metal = 0; m->rim = 0.25f; }
    g = {};
    g.box({0, 0.002f, 0}, {0.086f, 0.004f, 0.054f}, 0.0015f);
    card_.upload(g);
    g = {};
    g.box({0, 0.0045f, -0.014f}, {0.080f, 0.001f, 0.012f});
    g.box({-0.024f, 0.0045f, 0.010f}, {0.022f, 0.001f, 0.026f});
    cardFace_.upload(g);
    cardMat_.tint = {0.75f, 0.78f, 0.74f}; cardMat_.metal = 0; cardMat_.rough = 0.35f;
    cardFaceMat_ = glow({0.3f, 1.8f, 0.8f});
    // السيف واقف على قاعدته
    g = {};
    g.cylinder({0, 0.02f, 0}, {0, 0.17f, 0}, 0.019f, 0.017f, 18);
    g.box({0, 0.185f, 0}, {0.13f, 0.028f, 0.042f}, 0.008f);
    g.sphere({0, 0.01f, 0}, 0.026f, 16, 12);
    hilt_.upload(g);
    g = {};
    g.box({0, 0.53f, 0}, {0.040f, 0.66f, 0.010f}, 0.004f);
    g.cylinder({0, 0.86f, 0}, {0, 0.93f, 0}, 0.018f, 0.002f, 4);
    blade_.upload(g);
    g = {};
    g.box({0, 0.53f, 0}, {0.012f, 0.62f, 0.016f}, 0.003f);
    core_.upload(g);
    // ماسح الكف: لوح زجاجي عليه أثر كف مضيء
    g = {};
    g.box({0, 0, 0.02f}, {0.34f, 0.46f, 0.05f}, 0.014f);
    g.box({0, 0.262f, 0.03f}, {0.38f, 0.05f, 0.10f}, 0.012f);
    for (float x : {-0.10f, 0.10f}) g.tube({{x, 0.22f, 0.02f}, {x, 0.6f, 0.02f}, {x * 0.8f, 1.2f, 0.01f}}, 0.016f, 8);
    scan_.upload(g);
    g = {};
    g.box({0, -0.01f, 0.046f}, {0.27f, 0.37f, 0.012f}, 0.006f);
    scanGlass_.upload(g);
    g = {};
    g.sphere({0, 0, 0}, 1, 24, 14);
    Geo hand;
    auto blob = [&](Vector3 c, Vector3 s) { Geo q = g; for (Vertex& v : q.v) v.pos = v.pos * s; hand.add(q, MatrixTranslate(c.x, c.y, c.z)); };
    blob({0, -0.075f, 0.052f}, {0.052f, 0.060f, 0.003f});
    const Vector2 tips[5] = {{-0.052f, 0.052f}, {-0.019f, 0.082f}, {0.016f, 0.078f}, {0.048f, 0.046f}, {0.088f, -0.030f}};
    const Vector2 roots[5] = {{-0.038f, -0.03f}, {-0.013f, -0.02f}, {0.012f, -0.02f}, {0.035f, -0.03f}, {0.040f, -0.085f}};
    for (int k = 0; k < 5; k++) for (int j = 0; j <= 5; j++) { const Vector2 p = Vector2Lerp(roots[k], tips[k], j / 5.0f); blob({p.x, p.y, 0.052f}, {0.0125f, 0.0165f, 0.003f}); }
    palm_.upload(hand);
    // قاطع المصعد: أسطوانة خزفية بطرفين نحاسيين في مشبك أصفر
    g = {};
    g.cylinder({0, -0.055f, 0.06f}, {0, 0.055f, 0.06f}, 0.030f, 0.030f, 22);
    fuse_.upload(g);
    g = {};
    for (float s : {-1.0f, 1.0f}) { g.cylinder({0, s * 0.052f, 0.06f}, {0, s * 0.092f, 0.06f}, 0.034f, 0.034f, 22); g.box({0, s * 0.082f, 0.02f}, {0.03f, 0.02f, 0.06f}, 0.004f); }
    fuseCaps_.upload(g);
    // ميدالية نحاسية بحلقة مفتوحة
    g = {};
    g.cylinder({0, 0, 0}, {0, 0.005f, 0}, 0.034f, 0.034f, 30);
    { Geo t; t.torus(0.020f, 0.0022f, 8, 26); g.add(t, MatrixTranslate(0, 0.004f, -0.050f)); }
    tag_.upload(g);
    glassMat_.tint = {0.01f, 0.03f, 0.025f}; glassMat_.rough = 0.08f; glassMat_.metal = 0;
    ceramic_.tint = {0.80f, 0.78f, 0.70f}; ceramic_.rough = 0.3f; ceramic_.metal = 0;
}

void Gadgets::unload() {
    for (Mesh3* m : {&plate_, &arm_, &knob_, &box_, &coil_, &tip_, &ringOff_, &glove_[0], &glove_[1], &cuff_, &held_[0], &held_[1], &card_, &cardFace_, &blade_, &core_, &hilt_, &scan_, &scanGlass_, &palm_, &fuse_, &fuseCaps_, &tag_}) m->unload();
}

void Gadgets::add(Gadget::Type t, int id, Vector3 pos, float yawDeg, const World& w) {
    Gadget g;
    g.type = t;
    g.id = id;
    g.pos = pos;
    g.yaw = yawDeg * DEG2RAD;
    g.room = std::max(0, w.roomAt(pos + Vector3{sinf(g.yaw), 0, cosf(g.yaw)} * 0.2f));
    all.push_back(g);
}
Gadget* Gadgets::find(int id) {
    for (Gadget& g : all) if (g.id == id) return &g;
    return nullptr;
}
void Gadgets::update(float dt) {
    for (Gadget& g : all) if (g.type == Gadget::Lever) g.t = g.t < g.target ? std::min(g.target, g.t + dt * 2.8f) : std::max(g.target, g.t - dt * 2.8f);
}

void Gadgets::emit(const Gadget& g, float time, const std::function<void(const Mesh3&, const Material3&, const Matrix&)>& out) const {
    const Matrix m = trs(g.pos, g.yaw);
    switch (g.type) {
        case Gadget::Lever: {
            out(plate_, g.on ? yellow_ : dark_, m);
            const Matrix a = MatrixMultiply(MatrixMultiply(MatrixRotateX(0.62f + g.t * 1.75f), MatrixTranslate(0, 0, 0.075f)), m);
            out(arm_, steel_, a);
            out(knob_, red_, a);
            break;
        }
        case Gadget::Source: case Gadget::Sink: {
            const bool src = g.type == Gadget::Source;
            out(box_, src ? yellow_ : dark_, m);
            out(coil_, copper_, m);
            out(tip_, g.t >= 1 ? greenGlow_ : g.on ? (src ? blueGlow_ : redGlow_) : steel_, m);
            out(ringOff_, g.t >= 1 ? greenGlow_ : g.on && fmodf(time, 1.0f) < 0.6f ? (src ? blueGlow_ : redGlow_) : dark_, m);
            break;
        }
        case Gadget::Gloves:
            for (int s = 0; s < 2; s++) {
                const float k = s ? 1.0f : -1.0f;
                const Matrix p = MatrixMultiply(MatrixMultiply(MatrixScale(1.35f, 1.35f, 1.35f), MatrixRotateY(-k * 0.35f)), MatrixMultiply(MatrixTranslate(k * 0.15f, 0.035f, 0), m));
                out(glove_[s], s ? redSkin_ : blueSkin_, p);
                out(cuff_, s ? redGlow_ : blueGlow_, p);
            }
            break;
        case Gadget::Card:
            out(card_, cardMat_, m);
            out(cardFace_, cardFaceMat_, m);
            break;
        case Gadget::Sword: {
            const Matrix p = MatrixMultiply(MatrixMultiply(MatrixRotateX(PI), MatrixRotateY(time * 0.5f)), MatrixTranslate(g.pos.x, g.pos.y + 0.75f + sinf(time * 1.4f) * 0.02f, g.pos.z));
            out(hilt_, rubber_, p);
            out(blade_, steel_, p);
            out(core_, coreMat_, p);
            break;
        }
        case Gadget::Palm:
            out(scan_, dark_, m);
            out(scanGlass_, glassMat_, m);
            out(palm_, g.t >= 1 ? greenGlow_ : g.on && fmodf(time, 1.6f) < 1.1f ? blueGlow_ : steel_, m);
            break;
        case Gadget::Fuse:
            out(fuse_, ceramic_, m);
            out(fuseCaps_, copper_, m);
            break;
        case Gadget::Tag:
            out(tag_, copper_, m);
            break;
    }
}

void Gadgets::pair(Frame& f, const Matrix& hand) const {
    for (int s = 0; s < 2; s++) {
        const float k = s ? 1.0f : -1.0f;
        f.opaque.push_back({&held_[s], s ? &redSkin_ : &blueSkin_, hand});
        Lamp l;
        l.pos = Vector3Transform({k * 0.05f, 0.05f, 0.09f}, hand);
        l.color = s ? Vector3{1, 0.25f, 0.18f} : Vector3{0.25f, 0.5f, 1};
        l.power = 0.16f;
        l.range = 1.3f;
        l.radius = 0.04f;
        f.extra.push_back(l);
    }
}
void Gadgets::draw(Frame& f, const World& w, float time) {
    const uint64_t seen = w.pvs[std::max(0, w.roomAt(f.cam.position))];
    for (const Gadget& g : all) {
        if (!g.shown || !(seen >> g.room & 1) || Vector3Distance(g.pos, f.cam.position) > 26) continue;
        emit(g, time, [&](const Mesh3& m, const Material3& mat, const Matrix& t) { f.opaque.push_back({&m, &mat, t}); });
        Lamp l;
        l.pos = g.pos + Vector3{sinf(g.yaw), 0, cosf(g.yaw)} * 0.45f;
        l.range = 2.6f;
        if (g.type == Gadget::Source && g.on) { l.color = {0.2f, 0.55f, 1}; l.power = 0.9f; f.extra.push_back(l); }
        if (g.type == Gadget::Sink && g.on) { l.color = g.t >= 1 ? Vector3{0.2f, 1, 0.3f} : Vector3{1, 0.2f, 0.1f}; l.power = 0.9f; f.extra.push_back(l); }
        if (g.type == Gadget::Palm) { l.color = g.t >= 1 ? Vector3{0.2f, 1, 0.3f} : Vector3{0.2f, 0.55f, 1}; l.power = 0.8f; f.extra.push_back(l); }
        if (g.type == Gadget::Fuse) { l.color = {1, 0.75f, 0.4f}; l.power = 0.35f; l.range = 1.6f; f.extra.push_back(l); }
        if (g.type == Gadget::Sword) { l.pos = g.pos + Vector3{0, 0.6f, 0}; l.color = {0.3f, 0.62f, 1}; l.power = 4 + 0.6f * sinf(time * 23) * sinf(time * 7); l.range = 6; f.extra.push_back(l); }
    }
}
void Gadgets::casters(Vector3 p, float range, std::vector<DrawItem>& out) const {
    for (const Gadget& g : all) if (g.shown && Vector3Distance(g.pos, p) < range)
        emit(g, 0, [&](const Mesh3& m, const Material3& mat, const Matrix& t) { out.push_back({&m, &mat, t}); });
}

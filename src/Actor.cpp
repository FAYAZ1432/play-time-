#include "Actor.h"
#include <algorithm>
#include <cmath>
#include "Sdf.h"

// كل جزء منحوت حول مفصله، والشخصية تواجه -Z
void Actor::load() {
    using namespace sdf;
    auto put = [&](Part p, const Field& f, Vector3 lo, Vector3 hi, float cell, Vector3 color, float rough, float metal = 0) {
        mesh_[p].upload(sdf::mesh(f, lo, hi, cell));
        mat_[p].tint = color;
        mat_[p].rough = rough;
        mat_[p].metal = metal;
    };
    const Vector3 coat = {0.33f, 0.215f, 0.040f}, jeans = {0.055f, 0.075f, 0.12f}, dark = {0.035f, 0.035f, 0.04f}, skin = {0.20f, 0.125f, 0.09f};
    // المعطف: الأصل عند الحوض، وطرفه يتسع فوق الركبة
    put(Coat, [](Vector3 p) {
        const Vector3 q = {p.x, p.y, p.z / 0.72f};
        float d = capsule(q, {0, 0.06f, 0}, {0, 0.36f, 0}, 0.175f, 0.195f);
        d = smin(d, capsule(q, {0, 0.02f, 0}, {0, -0.25f, 0}, 0.18f, 0.245f), 0.06f);
        for (float s : {-1.0f, 1.0f}) d = smin(d, Vector3Distance(q, {s * 0.165f, 0.43f, 0}) - 0.088f, 0.09f);
        d = smin(d, capsule(q, {0, 0.44f, 0}, {0, 0.52f, 0}, 0.10f, 0.075f), 0.06f);
        // طيات تنزل من الخصر، وحافة سفلية مقطوعة
        const float a = atan2f(q.z, q.x), low = smooth(0.12f, -0.24f, p.y);
        d += 0.009f * low * sinf(a * 9 + p.y * 5) + 0.010f * noise({p.x * 9, p.y * 15, p.z * 9}) + 0.005f * noise(p * 31);
        d += 0.010f * smooth(0.030f, 0.0f, fabsf(p.x)) * (p.z < 0 ? -1 : 0);   // فتحة الأزرار
        d = smax(d, -(p.y + 0.205f + 0.010f * sinf(a * 7)), 0.012f);
        d = smax(d, -(capsule(q, {0, -0.36f, 0}, {0, -0.12f, 0}, 0.215f, 0.150f)), 0.012f);
        return d * 0.72f;
    }, {-0.34f, -0.26f, -0.28f}, {0.34f, 0.64f, 0.28f}, 0.0115f, coat, 0.50f);
    // القلنسوة: الأصل عند الرقبة
    auto hood = [](Vector3 p) {
        float d = ellipsoid(p, {0, 0.150f, 0.018f}, {0.137f, 0.170f, 0.158f});
        d = smin(d, ellipsoid(p, {0, 0.225f, 0.100f}, {0.070f, 0.075f, 0.085f}), 0.07f);   // طرف خلفي متدلٍ
        d = smin(d, capsule(p, {-0.085f, 0.0f, 0.02f}, {0.085f, 0.0f, 0.02f}, 0.085f, 0.085f), 0.06f);
        const float in = std::min(ellipsoid(p, {0, 0.145f, -0.015f}, {0.118f, 0.150f, 0.135f}), ellipsoid(p, {0, 0.140f, -0.16f}, {0.098f, 0.132f, 0.16f}));
        return smax(d, -in, 0.012f) + 0.006f * noise(p * 14) + 0.003f * noise(p * 33);
    };
    put(Hood, hood, {-0.22f, -0.13f, -0.20f}, {0.22f, 0.36f, 0.24f}, 0.0095f, coat, 0.52f);
    put(Face, [](Vector3 p) {
        float d = ellipsoid(p, {0, 0.150f, -0.008f}, {0.076f, 0.105f, 0.092f});
        d = smin(d, ellipsoid(p, {0, 0.078f, -0.040f}, {0.046f, 0.042f, 0.048f}), 0.04f);
        d = smin(d, capsule(p, {0, 0.165f, -0.096f}, {0, 0.128f, -0.113f}, 0.009f, 0.014f), 0.016f);
        for (float s : {-1.0f, 1.0f}) d = smax(d, -(Vector3Distance(p, {s * 0.032f, 0.163f, -0.104f}) - 0.018f), 0.014f);
        d = smax(d, -ellipsoid(p, {0, 0.092f, -0.100f}, {0.026f, 0.004f, 0.012f}), 0.006f);
        return smin(d, capsule(p, {0, 0.06f, 0}, {0, -0.06f, 0.01f}, 0.05f, 0.055f), 0.03f);
    }, {-0.12f, -0.10f, -0.16f}, {0.12f, 0.28f, 0.12f}, 0.007f, {0.035f, 0.022f, 0.017f}, 0.8f);
    put(Pack, [](Vector3 p) {
        float d = box(p, {0, 0.20f, 0.215f}, {0.145f, 0.205f, 0.075f}, 0.055f);
        d = smin(d, box(p, {0, 0.115f, 0.300f}, {0.105f, 0.085f, 0.030f}, 0.024f), 0.014f);
        d = smax(d, -(fabsf(p.y - 0.300f) - 0.004f + (p.z < 0.24f ? 1.0f : 0.0f)), 0.006f);
        for (float s : {-1.0f, 1.0f}) {
            d = std::min(d, capsule(p, {s * 0.105f, 0.40f, 0.15f}, {s * 0.112f, 0.475f, 0.0f}, 0.022f, 0.022f));
            d = std::min(d, capsule(p, {s * 0.112f, 0.475f, 0.0f}, {s * 0.112f, 0.40f, -0.128f}, 0.022f, 0.022f));
            d = std::min(d, capsule(p, {s * 0.112f, 0.40f, -0.128f}, {s * 0.125f, 0.12f, -0.128f}, 0.022f, 0.020f));
        }
        return d + 0.003f * noise(p * 16);
    }, {-0.22f, -0.06f, -0.22f}, {0.22f, 0.52f, 0.38f}, 0.011f, {0.045f, 0.10f, 0.12f}, 0.62f);
    put(Thigh, [](Vector3 p) { return capsule(p, {0, 0, 0}, {0, -0.41f, 0}, 0.088f, 0.063f) + 0.006f * noise(p * 13); }, {-0.12f, -0.50f, -0.12f}, {0.12f, 0.12f, 0.12f}, 0.0105f, jeans, 0.82f);
    put(Shin, [](Vector3 p) {
        float d = smin(capsule(p, {0, 0, 0}, {0, -0.37f, 0.005f}, 0.063f, 0.056f), Vector3Distance(p, {0, -0.13f, 0.022f}) - 0.054f, 0.05f);
        return smax(d + 0.006f * noise(p * 13) + 0.004f * sinf(p.y * 90) * smooth(-0.24f, -0.36f, p.y), -(p.y + 0.39f), 0.01f);
    }, {-0.11f, -0.44f, -0.11f}, {0.11f, 0.10f, 0.11f}, 0.0105f, jeans, 0.82f);
    put(Shoe, [](Vector3 p) {
        float d = smin(ellipsoid(p, {0, -0.025f, 0.01f}, {0.050f, 0.060f, 0.068f}), ellipsoid(p, {0, -0.048f, -0.095f}, {0.049f, 0.042f, 0.100f}), 0.05f);
        return smin(smax(d, -(p.y + 0.070f), 0.008f), box(p, {0, -0.072f, -0.055f}, {0.050f, 0.013f, 0.135f}, 0.012f), 0.006f);
    }, {-0.08f, -0.10f, -0.22f}, {0.08f, 0.06f, 0.11f}, 0.0075f, dark, 0.5f);
    put(UpperArm, [](Vector3 p) { return capsule(p, {0, 0.01f, 0}, {0, -0.27f, 0}, 0.074f, 0.058f) + 0.006f * noise({p.x * 11, p.y * 17, p.z * 11}) + 0.004f * noise(p * 29); }, {-0.11f, -0.36f, -0.11f}, {0.11f, 0.11f, 0.11f}, 0.0095f, coat, 0.52f);
    put(Forearm, [](Vector3 p) {
        float d = capsule(p, {0, 0, 0}, {0, -0.215f, 0}, 0.058f, 0.050f) + 0.006f * noise({p.x * 11, p.y * 18, p.z * 11}) + 0.004f * noise(p * 29);
        return smax(d, -(p.y + 0.235f), 0.008f);
    }, {-0.09f, -0.30f, -0.09f}, {0.09f, 0.09f, 0.09f}, 0.0095f, coat, 0.52f);
    put(Hand, [](Vector3 p) {
        float d = smin(ellipsoid(p, {0, -0.035f, 0}, {0.022f, 0.046f, 0.038f}), capsule(p, {0, 0.02f, 0}, {0, -0.02f, 0}, 0.026f, 0.026f), 0.02f);
        for (int k = 0; k < 4; k++) d = smin(d, capsule(p, {0.004f, -0.066f, -0.027f + k * 0.018f}, {-0.026f, -0.090f, -0.025f + k * 0.017f}, 0.010f, 0.009f), 0.008f);
        return smin(d, capsule(p, {-0.006f, -0.020f, -0.036f}, {-0.030f, -0.055f, -0.046f}, 0.011f, 0.009f), 0.01f);
    }, {-0.07f, -0.12f, -0.07f}, {0.07f, 0.06f, 0.07f}, 0.0052f, skin, 0.6f);
    // الكشاف على محور -Z، وعدسته جزء مضيء
    Geo torch, lens;
    torch.lathe({{0, -0.10f}, {0.017f, -0.10f}, {0.018f, 0.035f}, {0.030f, 0.062f}, {0.032f, 0.095f}, {0.027f, 0.097f}, {0.026f, 0.080f}}, 20);
    lens.cylinder({0, 0.080f, 0}, {0, 0.086f, 0}, 0.026f, 0.026f, 20);
    Geo a, b;
    a.add(torch, MatrixRotateX(-PI / 2));
    b.add(lens, MatrixRotateX(-PI / 2));
    mesh_[Torch].upload(a);
    mat_[Torch].tint = {0.12f, 0.12f, 0.13f};
    mat_[Torch].rough = 0.38f;
    mat_[Torch].metal = 1;
    mesh_[Lens].upload(b);
    mat_[Lens].emissive = {30, 27, 22};
    mat_[Lens].metal = 0;
}
void Actor::unload() { for (Mesh3& m : mesh_) m.unload(); }

void Actor::turn(float dt, float yaw, float rate) {
    float d = fmodf(yaw - yaw_ + 3 * PI, 2 * PI) - PI;
    yaw_ += d * (1 - expf(-rate * dt));
}

bool Actor::walk(float dt, Vector3 to, float speed) {
    Vector3 d = {to.x - pos.x, 0, to.z - pos.z};
    const float len = Vector3Length(d), step = std::min(len, speed * dt);
    if (len > 0.02f && speed > 0) { d = d / len; pos = pos + d * step; turn(dt, atan2f(d.x, -d.z), 7); }
    speed_ = approach(speed_, dt > 0 ? step / dt : 0, 9, dt);
    stride_ = approach(stride_, sat(speed_ / 1.2f), 8, dt);
    // طول الخطوة يزيد مع السرعة
    const float before = phase_;
    phase_ += dt * PI * speed_ / (0.52f + 0.13f * speed_);
    Vector3 l, b;
    pose(nullptr, l, b);
    lens_ = l;
    beam_ = b;
    return speed_ > 0.3f && floorf(before / PI) != floorf(phase_ / PI);
}

void Actor::pose(std::vector<DrawItem>* out, Vector3& lens, Vector3& beam) const {
    const float run = sat((speed_ - 1.8f) / 2.4f), s = stride_, ph = phase_;
    auto emit = [&](Part p, const Matrix& m) { if (out) out->push_back({&mesh_[p], &mat_[p], m}); };
    // المفصل: دوران ثم إزاحة ضمن الأب. الأب على اليمين في هذا الترتيب
    auto joint = [](float rx, float ry, float rz, Vector3 at, const Matrix& parent) {
        return MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixRotateX(rx), MatrixRotateY(ry)), MatrixRotateZ(rz)), MatrixTranslate(at.x, at.y, at.z)), parent);
    };
    const float swing = mixf(0.42f, 0.78f, run) * s;
    const float drop = (0.018f + 0.035f * run) * s, bounce = (0.018f + 0.028f * run) * s * fabsf(cosf(ph));
    const Matrix root = MatrixMultiply(MatrixTranslate(0, 0.865f - drop + bounce, 0), trs(pos, -yaw_));
    const float breath = 0.006f * sinf(ph * 0.3f);
    const Matrix body = joint(-(0.05f * s + 0.20f * run) - breath, 0.07f * s * sinf(ph), 0.02f * s * sinf(ph), {0, 0, 0}, root);
    emit(Coat, body);
    emit(Pack, body);
    const Matrix neck = joint(0.04f * s + 0.12f * run, look, 0, {0, 0.505f, 0}, body);
    emit(Hood, neck);
    emit(Face, neck);
    for (int k = 0; k < 2; k++) {
        const float side = k ? 1.0f : -1.0f, a = ph + (k ? PI : 0);
        // الفخذ يتقدم مع الجيب، والركبة تنثني أثناء رفع القدم
        const float hip = swing * sinf(a) + 0.10f * run * s, knee = -(0.10f * s + mixf(0.75f, 1.35f, run) * s * powf(std::max(0.0f, cosf(a - 0.15f)), 1.5f));
        const Matrix thigh = joint(hip, 0, side * 0.02f, {side * 0.088f, -0.02f, 0}, root), shin = joint(knee, 0, 0, {0, -0.41f, 0}, thigh);
        emit(Thigh, thigh);
        emit(Shin, shin);
        emit(Shoe, joint(-(hip + knee) * 0.75f, side * -0.08f, 0, {0, -0.375f, 0}, shin));
        // اليسرى تتأرجح، واليمنى تحمل الكشاف أمامها
        const float free = -swing * 0.85f * sinf(a);
        const bool torch = k == 1;
        const Matrix arm = joint(torch ? 0.32f + free * 0.25f : free, 0, side * (torch ? 0.16f : 0.13f), {side * 0.215f, 0.425f, 0}, body);
        const float bend = torch ? 1.12f + aim : 0.22f + 1.1f * run + 0.15f * s;
        const Matrix fore = joint(bend, torch ? 0.10f : 0, 0, {0, -0.275f, 0}, arm);
        emit(UpperArm, arm);
        emit(Forearm, fore);
        const Matrix hand = joint(0, side > 0 ? 0 : PI, 0, {0, -0.235f, 0}, fore);
        emit(Hand, hand);
        if (!torch) continue;
        // الكشاف في راحة اليد، موازٍ لاتجاه الساعد تقريبًا
        const Matrix hold = joint(-PI / 2 + 0.06f, 0, 0, {-0.016f, -0.285f, 0}, fore);
        emit(Torch, hold);
        emit(Lens, hold);
        const Vector3 o = Vector3Transform({0, 0, -0.12f}, hold), t = Vector3Transform({0, 0, -1.12f}, hold);
        lens = o;
        beam = Vector3Normalize(t - o);
    }
}

Vector3 Actor::eye() const {
    return pos + Vector3{0, 1.60f + (0.032f + 0.010f * std::min(4.0f, speed_)) * stride_ * fabsf(cosf(phase_)), 0} + Vector3{cosf(yaw_), 0, sinf(yaw_)} * (0.026f * stride_ * sinf(phase_));
}

void Actor::draw(std::vector<DrawItem>& out) const {
    Vector3 l, b;
    pose(&out, l, b);
}

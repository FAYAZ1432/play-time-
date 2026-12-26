#include "Hands.h"
#include <algorithm>
#include <cmath>
#include "Sdf.h"

// اليد في إحداثياتها: الأصابع نحو -Z، وظهر اليد نحو +Y. نصف القياس بالأمتار الحقيقية.
static Geo buildGlove(int pose) {
    struct Finger { Vector3 p[4]; float r[4]; };
    std::vector<Finger> fingers;
    const float curl[3][3] = {{0.20f, 0.30f, 0.24f}, {0.04f, 0.10f, 0.08f}, {1.25f, 1.45f, 0.95f}};
    const float spread = pose == 1 ? 0.17f : pose == 0 ? 0.05f : 0.0f;
    const float base[4] = {-0.034f, -0.0115f, 0.0112f, 0.0325f}, len[4] = {0.94f, 1.05f, 0.98f, 0.80f};
    for (int k = 0; k < 4; k++) {
        Finger f;
        f.p[0] = {base[k], 0.002f - 0.003f * fabsf(k - 1.4f), -0.094f + 0.004f * fabsf(k - 1.2f)};
        const float side = (k - 1.5f) * spread;
        float a = 0;
        const float bone[3] = {0.045f, 0.030f, 0.025f};
        for (int j = 0; j < 3; j++) {
            a += curl[pose][j] * (1 + 0.08f * k);
            f.p[j + 1] = f.p[j] + Vector3{sinf(side) * cosf(a), -sinf(a), -cosf(a) * cosf(side)} * (bone[j] * len[k]);
        }
        const float r = k == 3 ? 0.0112f : 0.0128f;
        f.r[0] = r * 1.06f; f.r[1] = r; f.r[2] = r * 0.93f; f.r[3] = r * 0.84f;
        fingers.push_back(f);
    }
    {   // الإبهام
        Finger f;
        f.p[0] = {-0.032f, -0.008f, -0.026f};
        if (pose == 2) { f.p[1] = {-0.050f, -0.024f, -0.056f}; f.p[2] = {-0.036f, -0.046f, -0.084f}; f.p[3] = {-0.012f, -0.055f, -0.094f}; }
        else if (pose == 1) { f.p[1] = {-0.060f, -0.012f, -0.048f}; f.p[2] = {-0.082f, -0.013f, -0.074f}; f.p[3] = {-0.095f, -0.012f, -0.096f}; }
        else { f.p[1] = {-0.054f, -0.016f, -0.054f}; f.p[2] = {-0.063f, -0.024f, -0.086f}; f.p[3] = {-0.060f, -0.030f, -0.108f}; }
        f.r[0] = 0.0175f; f.r[1] = 0.0152f; f.r[2] = 0.0138f; f.r[3] = 0.0118f;
        fingers.push_back(f);
    }
    auto field = [fingers](Vector3 p) {
        float d = sdf::box(p, {0, -0.002f, -0.052f}, {0.0465f, 0.0165f, 0.047f}, 0.0155f);
        d = sdf::smin(d, sdf::ellipsoid(p, {0, 0.004f, -0.055f}, {0.042f, 0.021f, 0.05f}), 0.012f);
        d = sdf::smin(d, sdf::capsule(p, {-0.024f, -0.010f, -0.022f}, {-0.030f, -0.012f, -0.055f}, 0.019f, 0.014f), 0.012f);
        d = sdf::smin(d, sdf::capsule(p, {0.026f, -0.010f, -0.020f}, {0.030f, -0.010f, -0.062f}, 0.015f, 0.012f), 0.012f);
        d = sdf::smin(d, sdf::capsule(p, {0, -0.001f, 0.0f}, {0, -0.001f, 0.035f}, 0.029f, 0.031f), 0.016f);
        // طيات المعصم
        d += 0.0009f * sinf(p.z * 620) * smooth(-0.02f, 0.01f, p.z);
        for (const Finger& f : fingers) {
            float q = 1e9f;
            for (int j = 0; j < 3; j++) {
                q = std::min(q, sdf::capsule(p, f.p[j], f.p[j + 1], f.r[j], f.r[j + 1]));
                // انتفاخ المفصل وتجاعيده
                const float k = Vector3Distance(p, f.p[j + 1]);
                if (j < 2) q = sdf::smin(q, k - f.r[j + 1] * 1.09f, 0.004f) + 0.0007f * sinf(k * 1500) * smooth(0.020f, 0.010f, k);
            }
            d = sdf::smin(d, q, 0.0065f);
        }
        for (int k = 0; k < 4; k++) d = sdf::smin(d, Vector3Distance(p, fingers[k].p[0] + Vector3{0, 0.006f, 0.002f}) - 0.0125f, 0.007f);
        return d + sdf::noise(p * 240) * 0.00035f;
    };
    return sdf::mesh(field, {-0.115f, -0.095f, -0.215f}, {0.075f, 0.045f, 0.05f}, 0.0026f);
}

static Geo mirrored(Geo g) {
    for (Vertex& v : g.v) { v.pos.x = -v.pos.x; v.normal.x = -v.normal.x; }
    for (size_t k = 0; k + 2 < g.i.size(); k += 3) std::swap(g.i[k + 1], g.i[k + 2]);
    return g;
}

bool Hands::load(const std::string& assets) {
    for (int pose = 0; pose < kPoses; pose++) {
        const Geo g = buildGlove(pose);
        if (g.i.empty()) return false;
        glove_[1][pose].upload(g);
        glove_[0][pose].upload(mirrored(g));
    }
    Geo cuff, band, arm, ringGlow;
    const Matrix along = MatrixRotateX(PI / 2);  // المخرطة حول Y، نديرها إلى +Z
    Geo l;
    l.lathe({{0.031f, 0.020f}, {0.037f, 0.022f}, {0.039f, 0.030f}, {0.036f, 0.034f}, {0.036f, 0.046f}, {0.040f, 0.050f}, {0.041f, 0.060f}, {0.037f, 0.064f}, {0.036f, 0.075f}}, 30);
    cuff.add(l, along);
    l = {};
    l.lathe({{0.036f, 0.072f}, {0.046f, 0.074f}, {0.049f, 0.080f}, {0.049f, 0.118f}, {0.046f, 0.124f}, {0.036f, 0.126f}}, 30);
    band.add(l, along);
    for (int k = 0; k < 10; k++) band.box({cosf(k * PI / 5) * 0.049f, sinf(k * PI / 5) * 0.049f, 0.099f}, {0.010f, 0.010f, 0.030f}, 0.002f);
    band.box({0, 0.052f, 0.099f}, {0.044f, 0.016f, 0.036f}, 0.004f);
    for (float x : {-0.03f, 0.03f}) band.tube({{x, 0.046f, 0.085f}, {x * 1.4f, 0.050f, 0.06f}, {x * 1.2f, 0.036f, 0.032f}}, 0.0035f, 8);
    ringGlow.box({0, 0.0605f, 0.099f}, {0.030f, 0.003f, 0.020f}, 0.001f);
    l = {};
    l.torus(0.0495f, 0.0022f, 8, 36);
    ringGlow.add(l, MatrixMultiply(along, MatrixTranslate(0, 0, 0.078f)));
    ringGlow.add(l, MatrixMultiply(along, MatrixTranslate(0, 0, 0.120f)));
    l = {};
    std::vector<Vector2> sleeve;
    for (int k = 0; k <= 40; k++) { const float t = k / 40.0f; sleeve.push_back({0.038f + t * 0.016f + 0.0016f * sinf(t * 47) + 0.001f * sinf(t * 113), 0.12f + t * 0.42f}); }
    l.lathe(sleeve, 26);
    arm.add(l, along);
    for (int s = 0; s < 2; s++) { cuff_[s].upload(cuff); band_[s].upload(band); glow_[s].upload(ringGlow); arm_[s].upload(arm); }

    const unsigned grain = requestTexture(assets + "/textures/concrete_floor_worn_001/normal.jpg", TexKind::Normal);
    const Vector3 color[2] = {{0.13f, 0.34f, 0.62f}, {0.62f, 0.13f, 0.10f}}, glow[2] = {{0.8f, 4.0f, 9.0f}, {9.0f, 1.4f, 0.8f}};
    for (int s = 0; s < 2; s++) {
        skin_[s].tint = color[s];
        skin_[s].rough = 0.44f; skin_[s].metal = 0; skin_[s].rim = 0.02f;
        skin_[s].normal = grain; skin_[s].uvScale = 7; skin_[s].normalScale = 0.35f;
        rope_[s].tint = color[s] * 1.05f;
        rope_[s].rough = 0.2f; rope_[s].metal = 0; rope_[s].rim = 0.22f;
        glowMat_[s].emissive = glow[s];
        glowMat_[s].metal = 0;
    }
    cuffMat_.tint = {0.10f, 0.10f, 0.11f}; cuffMat_.rough = 0.7f; cuffMat_.metal = 0;
    armMat_.tint = {0.12f, 0.13f, 0.12f}; armMat_.rough = 0.9f; armMat_.metal = 0;
    armMat_.normal = grain; armMat_.uvScale = 5; armMat_.normalScale = 0.6f;
    const std::string rust = assets + "/textures/metal_plate_02/";
    bandMat_.albedo = requestTexture(rust + "albedo.jpg", TexKind::Color);
    bandMat_.normal = requestTexture(rust + "normal.jpg", TexKind::Normal);
    bandMat_.arm = requestTexture(rust + "arm.jpg", TexKind::Data);
    bandMat_.uvScale = 4; bandMat_.tint = {0.7f, 0.68f, 0.62f}; bandMat_.rough = 0.8f;

    // السيف: مقبض ملفوف، وواقية بلفائف نحاس، ونصلان من الفولاذ بينهما قلب مضيء
    Geo hilt, coil, blade, core, hg;
    hilt.cylinder({0, -0.13f, 0}, {0, 0.07f, 0}, 0.0145f, 0.0155f, 18);
    for (int k = 0; k < 13; k++) { Geo t; t.torus(0.0165f, 0.0030f, 6, 18); hilt.add(t, MatrixMultiply(MatrixRotateX(0.22f), MatrixTranslate(0, -0.115f + k * 0.0145f, 0))); }
    hilt.sphere({0, -0.142f, 0}, 0.022f, 18, 12);
    hilt.box({0, 0.092f, 0}, {0.150f, 0.030f, 0.034f}, 0.008f);
    hilt.box({0, 0.126f, 0}, {0.066f, 0.044f, 0.030f}, 0.006f);
    for (float x : {-0.07f, 0.07f}) hilt.cylinder({x, 0.075f, 0}, {x * 1.15f, 0.150f, 0}, 0.010f, 0.005f, 12);
    for (float x : {-0.052f, 0.052f}) for (int k = 0; k < 6; k++) { Geo t; t.torus(0.0195f, 0.0028f, 6, 20); coil.add(t, MatrixMultiply(MatrixRotateZ(PI / 2), MatrixTranslate(x + (k - 2.5f) * 0.0062f, 0.092f, 0))); }
    const int n = 26;
    for (int s = -1; s <= 1; s += 2)
        for (int k = 0; k < n; k++) {
            auto edge = [&](int j) { const float t = (float)j / n; return Vector2{0.034f * (1 - 0.35f * t) * (t > 0.9f ? 1 - (t - 0.9f) * 6.5f : 1), 0.145f + t * 0.74f}; };
            const Vector2 a = edge(k), b = edge(k + 1);
            const float in = 0.0075f, th = 0.0062f;
            // مقطع إسفيني: سميك من الداخل وحاد من الخارج
            const Vector3 A = {s * in, a.y, th}, B = {s * in, b.y, th}, C = {s * a.x, a.y, 0}, D = {s * b.x, b.y, 0}, E = {s * in, a.y, -th}, F = {s * in, b.y, -th};
            if (s > 0) { blade.quad(A, C, D, B, {0.03f, 0.03f}); blade.quad(C, E, F, D, {0.03f, 0.03f}); blade.quad(E, A, B, F, {0.03f, 0.03f}); }
            else { blade.quad(C, A, B, D, {0.03f, 0.03f}); blade.quad(E, C, D, F, {0.03f, 0.03f}); blade.quad(A, E, F, B, {0.03f, 0.03f}); }
        }
    for (int k = 0; k < 7; k++) blade.box({0, 0.19f + k * 0.10f, 0}, {0.022f, 0.012f, 0.0135f}, 0.002f);
    core.box({0, 0.52f, 0}, {0.0105f, 0.72f, 0.0070f}, 0.001f);
    hg.sphere({0, 0.126f, 0.016f}, 0.009f, 12, 8);
    hg.sphere({0, 0.126f, -0.016f}, 0.009f, 12, 8);
    hilt_.upload(hilt); coil_.upload(coil); blade_.upload(blade); core_.upload(core); hiltGlow_.upload(hg);
    bladeMat_.tint = {0.42f, 0.45f, 0.50f}; bladeMat_.rough = 0.26f; bladeMat_.metal = 1;
    hiltMat_ = bandMat_; hiltMat_.tint = {0.26f, 0.25f, 0.25f}; hiltMat_.uvScale = 6;
    coilMat_.tint = {0.80f, 0.42f, 0.20f}; coilMat_.rough = 0.32f; coilMat_.metal = 1;
    coreMat_.metal = 0;
    return true;
}

void Hands::unload() {
    for (int s = 0; s < 2; s++) { for (Mesh3& m : glove_[s]) m.unload(); cuff_[s].unload(); band_[s].unload(); glow_[s].unload(); arm_[s].unload(); hand[s].rope.unload(); }
    for (Mesh3* m : {&blade_, &core_, &hilt_, &coil_, &hiltGlow_}) m->unload();
}

void Hands::reset() {
    for (Hand& h : hand) { h.state = Hand::Idle; h.grab = -1; h.carry = -1; h.t = 0; h.length = 0; }
    spark = swing = fear = 0;
}

int Hands::aim(const Player& p, const World& w, const std::vector<GrabPoint>& g, Vector3* at) const {
    const Vector3 e = p.eye(), d = p.dir();
    int best = -1;
    float score = 1e9f;
    for (const GrabPoint& q : g) {
        const Vector3 v = q.pos - e;
        const float along = Vector3DotProduct(v, d), dist = Vector3Length(v);
        if (along < 0.2f || dist > kRange) continue;
        const float off = Vector3Length(v - d * along);
        if (off > q.radius + along * 0.035f) continue;      // مساعدة تصويب بسيطة مع البعد
        const Hit h = w.raycast(e, v / dist, dist - 0.05f, World::RayHands);
        if (h.hit && h.dist < dist - q.radius - 0.12f) continue;
        const float s = off / (q.radius + 0.05f) + along * 0.02f;
        if (s < score) { score = s; best = q.id; if (at) *at = q.pos; }
    }
    return best;
}

Matrix Hands::wristMatrix(int side, const Player& p, float time) const {
    const float s = side ? 1.0f : -1.0f, b = p.bob, a = p.bobAmp;
    const bool blade = side == 1 && raise_ > 0.01f;
    const float run = p.running ? 1.0f : 0.35f;
    Vector3 o = {s * 0.205f, -0.215f, -0.37f};
    Vector3 r = {0.10f, s * 0.10f, s * -0.16f};             // ميل، التفاف، دوران
    o.x += sinf(b) * 0.014f * a + lag_.x;
    o.y += -fabsf(cosf(b)) * 0.018f * a * (1 + run) + sinf(time * 1.5f + side) * 0.0035f + lag_.y;
    o.z += s * sinf(b) * 0.045f * a * run;
    r.x += s * sinf(b) * 0.16f * a * run + lag_.y * 2.2f;
    r.y += lag_.x * 2.5f;
    // ارتجاف الخوف
    o.x += sinf(time * 47 + side * 2) * 0.0022f * fear;
    o.y += sinf(time * 59 + side) * 0.0022f * fear;
    o.z += hand[side].recoil * 0.07f + clip_ * 0.20f;
    o.y -= clip_ * 0.07f;
    if (blade) {
        const float k = smooth(0, 1, raise_);
        Vector3 bo = {0.25f, -0.23f, -0.42f}, br = {-0.12f, 0.12f, -1.38f};
        if (swing > 0) {
            // تجهيز ثم ضربة سريعة ثم رجوع
            const float t = swing, wind = smooth(0, 0.22f, t) * (1 - smooth(0.22f, 0.45f, t)), cut = smooth(0.2f, 0.48f, t) * (1 - smooth(0.62f, 1.0f, t));
            const float dir = combo_ == 1 ? -1.0f : 1.0f;
            if (combo_ == 2) { bo = bo + Vector3{-0.08f, 0.26f, 0.06f} * wind + Vector3{-0.20f, -0.10f, -0.20f} * cut; br = br + Vector3{0.7f, 0, 0} * wind + Vector3{-1.55f, 0, 0.1f} * cut; }
            else { bo = bo + Vector3{0.12f * dir, 0.12f, 0.02f} * wind + Vector3{(dir > 0 ? -0.36f : -0.02f), -0.02f, -0.16f} * cut; br = br + Vector3{0.15f, 0, -0.55f * dir} * wind + Vector3{-0.62f, 0.25f * dir, 1.05f * dir} * cut; }
        }
        o = Vector3Lerp(o, bo + Vector3{lag_.x + sinf(b) * 0.014f * a, lag_.y - fabsf(cosf(b)) * 0.016f * a + sinf(time * 1.5f) * 0.004f, clip_ * 0.16f}, k);
        r = Vector3Lerp(r, br, k);
    }
    Matrix m = MatrixMultiply(MatrixMultiply(MatrixRotateZ(r.z), MatrixRotateX(r.x)), MatrixRotateY(-r.y));
    m = MatrixMultiply(m, MatrixTranslate(o.x, o.y, o.z));
    const Vector3 f = p.dir(), x = p.right(), u = Vector3CrossProduct(x, f);
    return MatrixMultiply(m, basis(x, u, f * -1.0f, p.eye()));
}

void Hands::update(float dt, float time, const Player& p, const World& w, const std::vector<GrabPoint>& grabs, const Input& in, const Events& ev, Audio& audio) {
    // تأخر اليدين عن حركة الرأس
    float dy = p.yaw - lastYaw_;
    if (dy > PI) dy -= 2 * PI;
    if (dy < -PI) dy += 2 * PI;
    lag_.x = approach(lag_.x, std::clamp(-dy * 0.5f, -0.05f, 0.05f), 9, dt);
    lag_.y = approach(lag_.y, std::clamp(-(p.pitch - lastPitch_) * 0.5f, -0.05f, 0.05f) - (p.grounded ? 0 : p.vel.y * 0.006f) - p.dip * 0.35f, 9, dt);
    lastYaw_ = p.yaw;
    lastPitch_ = p.pitch;
    flick_ = 0.8f + 0.2f * sinf(time * 61) * sinf(time * 23);
    const Hit ahead = w.raycast(p.eye(), p.dir(), 0.9f, World::RaySight | World::RayProps);
    clip_ = approach(clip_, ahead.hit ? smooth(0.85f, 0.35f, ahead.dist) : 0, 10, dt);
    raise_ = approach(raise_, drawn && sword ? 1 : 0, 9, dt);

    Vector3 at{};
    aimed = wearing ? aim(p, w, grabs, &at) : -1;

    if (!wearing) return;
    // السيف
    if (drawn && in.swing && swing <= 0) { swing = 0.001f; combo_ = (combo_ + 1) % 3; hitSent_ = false; audio.play("sword_swing", 0.8f, 0.95f + 0.05f * combo_); }
    if (swing > 0) {
        swing += dt / 0.46f;
        if (swing > 0.34f && !hitSent_) { hitSent_ = true; if (ev.swung) ev.swung(); }
        if (swing >= 1) swing = 0;
    }
    if (drawn && !buzz_) buzz_ = audio.loop("buzz_loop", 0);
    if (buzz_) { audio.set(buzz_, drawn ? 0.10f + 0.25f * (swing > 0) : 0, 1 + 0.25f * (swing > 0)); if (!drawn) { audio.stop(buzz_, 0.2f); buzz_ = 0; } }

    for (int s = 0; s < 2; s++) {
        Hand& h = hand[s];
        const Matrix wm = wristMatrix(s, p, time);
        const Vector3 wrist = Vector3Transform({0, 0, 0.05f}, wm), rest = Vector3Transform({0, 0, 0}, wm);
        h.recoil = approach(h.recoil, 0, 9, dt);
        h.t += dt;
        const bool can = !(s == 1 && raise_ > 0.3f) && visible;
        switch (h.state) {
            case Hand::Idle:
                h.pos = rest;
                if (in.press[s] && can) {
                    h.dir = p.dir();
                    h.grab = -1;
                    Vector3 t{};
                    const int g = aim(p, w, grabs, &t);
                    if (g >= 0) { h.target = t; h.grab = g; h.normal = Vector3Normalize(p.eye() - t); }
                    else {
                        const Hit hit = w.raycast(p.eye(), p.dir(), kRange, World::RayHands | World::RayProps);
                        h.target = hit.hit ? hit.pos + hit.normal * 0.03f : p.eye() + p.dir() * kRange;
                        h.normal = hit.hit ? hit.normal : p.dir() * -1.0f;
                        h.grab = -1;
                    }
                    h.state = Hand::Fly;
                    h.t = 0;
                    h.wave = 1;
                    h.recoil = 1;
                    audio.play("hand_shoot", 0.55f, 0.95f + 0.1f * s);
                    if (!h.sound) h.sound = audio.loop("hand_loop", 0.22f);
                }
                break;
            case Hand::Fly: {
                const Vector3 v = h.target - h.pos;
                const float d = Vector3Length(v), step = 30 * dt;
                if (d > 0.01f) h.dir = v / d;
                if (d > step) { h.pos = h.pos + h.dir * step; break; }
                h.pos = h.target;
                h.t = 0;
                audio.playAt("hand_hit", h.pos, 0.9f, 0.9f + 0.2f * (h.grab >= 0));
                if (h.carry >= 0) {
                    const int item = h.carry, on = h.grab;
                    h.carry = -1;
                    if (ev.dropped) ev.dropped(s, item, h.pos, on);
                    h.grab = -1;
                    h.state = Hand::Back;
                } else if (h.grab >= 0) {
                    if (ev.grabbed) ev.grabbed(s, h.grab);
                    if (ev.carries && ev.carries(h.grab)) { h.carry = h.grab; h.grab = -1; h.state = Hand::Back; }
                    else h.state = Hand::Hold;
                } else {
                    const bool wall = Vector3Distance(h.pos, p.eye()) < kRange - 0.2f;
                    if (wall && ev.slapped) ev.slapped(h.pos, h.normal);
                    h.state = wall ? Hand::Hold : Hand::Back;
                }
                break;
            }
            case Hand::Hold:
                if (h.grab >= 0) for (const GrabPoint& g : grabs) if (g.id == h.grab) h.pos = g.pos;
                if (!in.held[s] || Vector3Distance(h.pos, wrist) > kRange + 1.5f || (h.grab < 0 && h.t > 0.5f)) {
                    if (h.grab >= 0 && ev.released) ev.released(s, h.grab);
                    h.grab = -1;
                    h.state = Hand::Back;
                    h.t = 0;
                    h.wave = 1;
                }
                break;
            case Hand::Back: {
                const Vector3 v = rest - h.pos;
                const float d = Vector3Length(v), step = (16 + h.t * 60) * dt;
                if (d <= step + 0.02f) {
                    h.state = Hand::Idle;
                    h.pos = rest;
                    h.recoil = 0.7f;
                    h.t = 0;
                    audio.play("hand_back", 0.5f, 1.0f + 0.1f * s);
                } else { h.pos = h.pos + v / d * step; h.dir = v / d * -1.0f; }
                break;
            }
        }
        if (h.state == Hand::Idle && h.sound) { audio.stop(h.sound, 0.1f); h.sound = 0; }
        h.length = h.state == Hand::Idle ? 0 : Vector3Distance(h.pos, wrist);
        h.wave = approach(h.wave, h.state == Hand::Hold ? 0.12f : 0.7f, h.state == Hand::Hold ? 7 : 3, dt);
    }
    spark = std::max(0.0f, spark - dt * 2);
}

void Hands::draw(Frame& f, const Player& p, float time) {
    if (!wearing || !visible) return;
    for (int s = 0; s < 2; s++) {
        Hand& h = hand[s];
        const Matrix wm = wristMatrix(s, p, time);
        const bool out = h.state != Hand::Idle, blade = s == 1 && raise_ > 0.02f;
        f.opaque.push_back({&cuff_[s], &cuffMat_, wm});
        f.opaque.push_back({&band_[s], &bandMat_, wm});
        {   // الساعد يتجه من المعصم إلى مرفق ثابت أسفل الشاشة
            const Vector3 fw = p.dir(), x = p.right(), u = Vector3CrossProduct(x, fw), a = Vector3Transform({0, 0, 0.11f}, wm);
            const Vector3 elbow = p.eye() + x * (s ? 0.34f : -0.34f) - u * 0.52f + fw * 0.02f;
            const Vector3 z = Vector3Normalize(elbow - a), ax = Vector3Normalize(Vector3CrossProduct(u, z));
            f.opaque.push_back({&arm_[s], &armMat_, basis(ax, Vector3CrossProduct(z, ax), z, a - z * 0.12f)});
        }
        glowMat_[s].emissive = (s ? Vector3{9.0f, 1.4f, 0.8f} : Vector3{0.8f, 4.0f, 9.0f}) * (0.22f + 0.05f * sinf(time * 3 + s) + (out ? 0.3f : 0) + spark);
        f.opaque.push_back({&glow_[s], &glowMat_[s], wm});
        Matrix gm = wm;
        Pose pose = blade ? Grip : h.carry >= 0 ? Grip : Relax;
        if (out) {
            // اليد الطائرة: الأصابع باتجاه الحركة، وعند الإمساك نحو السطح
            const Vector3 fw = h.state == Hand::Hold ? Vector3Normalize(h.normal * -1.0f + h.dir * 0.4f) : h.dir;
            Vector3 x = Vector3CrossProduct(fw, fabsf(fw.y) > 0.95f ? Vector3{1, 0, 0} : Vector3{0, 1, 0});
            x = Vector3Normalize(x);
            Vector3 y = Vector3CrossProduct(x, fw);
            const float roll = (s ? -1 : 1) * 0.25f + sinf(time * 9 + s) * 0.1f * h.wave;
            const Vector3 x2 = x * cosf(roll) + y * sinf(roll), y2 = y * cosf(roll) - x * sinf(roll);
            const float big = 1.0f + 0.9f * smooth(0.5f, 5, h.length);
            gm = basis(x2 * big, y2 * big, fw * -big, h.pos + fw * (h.state == Hand::Hold ? -0.10f : -0.05f));
            pose = h.state == Hand::Hold && h.grab >= 0 ? Grip : h.carry >= 0 ? Grip : Open;
            // الجسم المطاطي: يتلوى وينبض مثل قدم كاذبة
            const Vector3 a = Vector3Transform({0, 0, 0.085f}, wm), b = Vector3Transform({0, 0, 0.028f}, gm), ab = b - a;
            const float len = Vector3Length(ab);
            const Vector3 d = len > 0.001f ? ab / len : fw, u = Vector3Normalize(Vector3CrossProduct(d, fabsf(d.y) > 0.9f ? Vector3{1, 0, 0} : Vector3{0, 1, 0})), v = Vector3CrossProduct(d, u);
            const int n = 44, sides = 12;
            std::vector<Vector3> c(n + 1);
            for (int k = 0; k <= n; k++) {
                const float t = (float)k / n, hump = sinf(PI * t), amp = hump * h.wave * std::min(0.30f, 0.035f * len + 0.02f), w1 = t * (6 + len * 0.9f);
                c[k] = a + ab * t + u * (amp * (sinf(w1 - time * 19 + s) + 0.4f * sinf(w1 * 2.3f + time * 13))) + v * (amp * (cosf(w1 * 0.9f - time * 16) + 0.4f * sinf(w1 * 2.9f - time * 21))) - Vector3{0, hump * 0.012f * len, 0};
            }
            Geo g;
            for (int k = 0; k <= n; k++) {
                const float t = (float)k / n;
                Vector3 dir = Vector3Normalize(c[std::min(n, k + 1)] - c[std::max(0, k - 1)]);
                const Vector3 e1 = Vector3Normalize(Vector3CrossProduct(dir, fabsf(dir.y) > 0.9f ? Vector3{1, 0, 0} : Vector3{0, 1, 0})), e2 = Vector3CrossProduct(dir, e1);
                const float thin = 1 / (1 + len * 0.055f), pulse = 1 + 0.22f * sinf(t * (10 + len * 2.2f) - time * 15) + 0.10f * sinf(t * 57 + time * 6);
                const float r = 0.019f * thin * pulse + 0.013f * (powf(1 - t, 10) + powf(t, 10));
                for (int j = 0; j <= sides; j++) {
                    const float an = 2 * PI * j / sides;
                    const Vector3 o = e1 * cosf(an) + e2 * sinf(an);
                    g.v.push_back({c[k] + o * (r * (1 + 0.16f * sinf(an * 3 + t * 31))), o, {j / (float)sides, t * len * 3}, {255, 0, 0, 0}});
                }
            }
            for (int k = 0; k < n; k++) for (int j = 0; j < sides; j++) {
                const unsigned q = k * (sides + 1) + j, z = q + sides + 1;
                for (unsigned i : {q, q + 1, z, q + 1, z + 1, z}) g.i.push_back(i);
            }
            if (!h.rope.vao) h.rope.upload(g, true); else h.rope.update(g);
            f.opaque.push_back({&h.rope, &rope_[s], MatrixIdentity()});
            Lamp l;
            l.pos = h.pos + h.normal * 0.15f;
            l.color = s ? Vector3{1, 0.25f, 0.15f} : Vector3{0.2f, 0.55f, 1};
            l.power = 0.5f;
            l.range = 2.4f;
            f.extra.push_back(l);
        }
        f.opaque.push_back({&glove_[s][pose], &skin_[s], gm});
        carryM_[s] = MatrixMultiply(MatrixTranslate(0, -0.045f, -0.10f), gm);
        if (blade) {
            const Matrix sm = MatrixMultiply(basis({0, 1, 0}, {-1, 0, 0}, {0, 0, 1}, {0, -0.030f, -0.088f}), wm);
            coreMat_.emissive = Vector3{3.0f, 9.5f, 24.0f} * ((swing > 0 ? 1.25f : 0.75f) * flick_ * raise_ * (0.06f + 0.94f * charge));
            for (const auto& [mesh, mat] : std::vector<std::pair<const Mesh3*, const Material3*>>{{&hilt_, &hiltMat_}, {&coil_, &coilMat_}, {&blade_, &bladeMat_}, {&core_, &coreMat_}, {&hiltGlow_, &coreMat_}}) f.opaque.push_back({mesh, mat, sm});
            bladeBase = Vector3Transform({0, 0.16f, 0}, sm);
            bladeTip = Vector3Transform({0, 0.88f, 0}, sm);
            Lamp l;
            l.pos = Vector3Lerp(bladeBase, bladeTip, 0.55f);
            l.color = {0.30f, 0.62f, 1.0f};
            l.power = (3.2f + (swing > 0 ? 3.0f : 0)) * flick_ * raise_ * (0.08f + 0.92f * charge);
            l.range = 7;
            l.radius = 0.2f;
            f.extra.push_back(l);
        }
    }
}

void Hands::moving(std::vector<DrawItem>& out) const {
    if (!wearing) return;
    for (int s = 0; s < 2; s++) if (hand[s].state != Hand::Idle && hand[s].rope.vao) out.push_back({&hand[s].rope, &rope_[s], MatrixIdentity()});
}

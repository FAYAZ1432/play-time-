#include "Player.h"
#include <algorithm>
#include <cmath>

static constexpr float kGravity = 18, kJump = 6.1f, kStepUp = 0.36f;

void Player::place(Vector3 p, float yawDeg) {
    pos = p;
    vel = {0, 0, 0};
    yaw = yawDeg * DEG2RAD;
    pitch = 0;
    height = kStand;
    grounded = true;
    stamina = 1;
    winded = false;
    top_ = smoothY_ = p.y;
    dip = 0;
}

void Player::look(const PlayerInput& in) {
    yaw = fmodf(yaw + in.lookX, 2 * PI);
    pitch = std::clamp(pitch - in.lookY, -1.45f, 1.45f);
}

// يحرّك محورًا محورًا، ويصعد الدرجات المنخفضة تلقائيًا
bool Player::slide(const World& w, Vector3& p, Vector3 d) {
    bool hit = false;
    for (int axis = 0; axis < 2; axis++) {
        const Vector3 step = axis ? Vector3{0, 0, d.z} : Vector3{d.x, 0, 0};
        const Vector3 q = p + step;
        if (!w.blocked(box(q, height))) { p = q; continue; }
        if (grounded) {
            bool climbed = false;
            for (float up = 0.06f; up <= kStepUp && !climbed; up += 0.06f)
                if (!w.blocked(box(q + Vector3{0, up, 0}, height))) { p = q + Vector3{0, up, 0}; climbed = true; }
            if (climbed) continue;
        }
        (axis ? vel.z : vel.x) = 0;
        hit = true;
    }
    return hit;
}

void Player::update(World& w, const PlayerInput& in, float dt) {
    step = {};
    look(in);

    // الجلوس والوقوف: لا يقف تحت سقف منخفض
    const float want = in.crouch ? kLow : kStand;
    if (height != want) {
        float h = want < height ? std::max(want, height - dt * 5.5f) : std::min(want, height + dt * 4.5f);
        if (h > height && w.blocked(box(pos, h + 0.02f))) h = height;
        height = h;
    }

    Vector2 move = {in.right, in.forward};
    const float len = Vector2Length(move);
    if (len > 1) move = move / len;
    const bool low = crouched();
    running = in.run && !low && !winded && in.forward > 0.1f && len > 0.1f && stamina > 0;
    if (running && speed() > 3) {
        stamina = std::max(0.0f, stamina - dt / 6.5f);
        rest_ = 0.7f;
        if (stamina == 0) winded = true;
    } else {
        rest_ -= dt;
        if (rest_ <= 0) stamina = std::min(1.0f, stamina + dt / 7.0f);
        if (winded && stamina > 0.3f) winded = false;
    }
    const float max = low ? 1.35f : running ? 5.3f : 2.75f;
    const Vector3 f = {sinf(yaw), 0, -cosf(yaw)}, wish = (f * move.y + right() * move.x) * max;
    const float rate = grounded ? (Vector3Length(wish) > 0.1f ? 11 : 13) : 2.4f;
    if (grounded || len > 0.1f) {
        vel.x = approach(vel.x, wish.x, rate, dt);
        vel.z = approach(vel.z, wish.z, rate, dt);
    }

    buffer_ = in.jump ? 0.12f : buffer_ - dt;
    coyote_ = grounded ? 0.1f : coyote_ - dt;
    const Cell& c = w.cell(pos.x, pos.z);
    Surface s = c.surface;
    if (grounded && pos.y > c.floor + 0.12f) s = Surface::Wood;        // فوق صندوق أو درج
    if (buffer_ > 0 && coyote_ > 0 && !w.blocked(box(pos + Vector3{0, 0.25f, 0}, height))) {
        vel.y = kJump;
        grounded = false;
        coyote_ = buffer_ = 0;
        top_ = pos.y;
        stamina = std::max(0.0f, stamina - 0.05f);
        step = {Step::Jump, s, 0.6f, false};
    }

    // خطوات صغيرة حتى لا نخترق الجدران مع بطء الإطارات
    const int n = std::max(1, (int)ceilf(std::max(speed(), fabsf(vel.y)) * dt / 0.12f));
    const float h = dt / n;
    const Vector3 before = pos;
    for (int k = 0; k < n; k++) {
        slide(w, pos, {vel.x * h, 0, vel.z * h});
        const float floor = w.floorAt(pos);
        // أعلى أرض تحت أطراف القدم
        float ground = floor;
        for (float dx : {-0.18f, 0.18f}) for (float dz : {-0.18f, 0.18f}) {
            const Vector3 q = {pos.x + dx, pos.y, pos.z + dz};
            if (w.cell(q.x, q.z).room >= 0) ground = std::max(ground, std::min(w.floorAt(q), pos.y + 0.05f));
        }
        if (grounded) {
            if (pos.y - ground > 0.42f) { grounded = false; vel.y = 0; top_ = pos.y; }
            else { pos.y = ground; vel.y = 0; }
        }
        if (!grounded) {
            vel.y -= kGravity * h;
            float y = pos.y + vel.y * h;
            if (vel.y > 0 && w.blocked(box({pos.x, y, pos.z}, height))) { vel.y = 0; y = pos.y; }
            top_ = std::max(top_, y);
            if (vel.y <= 0 && y <= ground) {
                y = ground;
                grounded = true;
                fell = top_ - y;
                const float hit = std::min(1.0f, -vel.y / 9);
                dip = std::max(dip, 0.05f + hit * 0.17f);
                Surface g = w.cell(pos.x, pos.z).surface;
                if (y > w.cell(pos.x, pos.z).floor + 0.12f) g = Surface::Wood;
                step = {Step::Land, g, 0.35f + hit * 0.65f, false};
                vel.y = 0;
            }
            pos.y = y;
        }
    }

    // اهتزاز الكاميرا مربوط بالخطوة: كل نصف دورة خطوة
    const float moved = Vector2Distance({before.x, before.z}, {pos.x, pos.z});
    const float real = dt > 0 ? moved / dt : 0;
    if (grounded && real > 0.4f) {
        const float stride = low ? 0.62f : running ? 1.22f : 0.78f, old = bob;
        bob += moved / stride * PI;
        if ((int)floorf(bob / PI) != (int)floorf(old / PI)) {
            side_ ^= 1;
            step = {low ? Step::Crouch : running ? Step::Run : Step::Walk, s, 1, side_ == 1};
        }
    }
    bobAmp = approach(bobAmp, grounded && real > 0.4f ? (low ? 0.35f : running ? 1.0f : 0.6f) : 0, 8, dt);
    dip = approach(dip, 0, 7, dt);
    tilt = approach(tilt, -in.right * 0.014f * (real > 0.5f ? 1 : 0), 6, dt);
    smoothY_ = fabsf(smoothY_ - pos.y) > 0.7f || !grounded ? pos.y : approach(smoothY_, pos.y, 16, dt);
}

Vector3 Player::eye() const {
    const float up = height - 0.13f - dip + fabsf(sinf(bob)) * 0.045f * bobAmp;
    return Vector3{pos.x, smoothY_ + up, pos.z} + right() * (cosf(bob) * 0.022f * bobAmp);
}

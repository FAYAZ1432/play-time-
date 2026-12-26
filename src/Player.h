// اللاعب: مشي وركض وقفز وجلوس، بتحمّل ينقص ويرجع، وخطوات تتبع نوع الأرض.
#pragma once
#include "World.h"

struct PlayerInput {
    float forward = 0, right = 0;      // -1..1
    float lookX = 0, lookY = 0;        // بالراديان
    bool run = false, jump = false, crouch = false;
};

struct Step {                          // حدث صوتي من القدم
    enum Kind { None, Crouch, Walk, Run, Jump, Land } kind = None;
    Surface surface = Surface::Concrete;
    float force = 1;
    bool left = false;
};

class Player {
public:
    static constexpr float kRadius = 0.27f, kStand = 1.76f, kLow = 0.86f;

    void place(Vector3 p, float yawDeg);
    void update(World& w, const PlayerInput& in, float dt);
    void look(const PlayerInput& in);
    Vector3 eye() const;               // شاملًا اهتزاز المشي
    Vector3 dir() const { return {sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch)}; }
    Vector3 right() const { return {cosf(yaw), 0, sinf(yaw)}; }
    bool crouched() const { return height < 1.3f; }
    float speed() const { return sqrtf(vel.x * vel.x + vel.z * vel.z); }
    BoundingBox box(Vector3 p, float h) const { return {{p.x - kRadius, p.y + 0.01f, p.z - kRadius}, {p.x + kRadius, p.y + h, p.z + kRadius}}; }

    Vector3 pos{}, vel{};
    float yaw = 0, pitch = 0, height = kStand, stamina = 1, bob = 0, bobAmp = 0, dip = 0, tilt = 0;
    bool grounded = true, running = false, winded = false;
    Step step;                         // حدث هذا الإطار
    float fell = 0;                    // ارتفاع السقوط عند آخر هبوط

private:
    bool slide(const World& w, Vector3& p, Vector3 d);
    float coyote_ = 0, buffer_ = 0, top_ = 0, rest_ = 0, smoothY_ = 0;
    int side_ = 0;
};

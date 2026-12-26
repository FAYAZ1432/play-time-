// قفاز الأقدام الكاذبة: يدان تمتدان بجسم مطاطي شبه حي، والسيف الكهربائي.
#pragma once
#include <functional>
#include "Audio.h"
#include "Player.h"

struct GrabPoint {             // شيء تستطيع اليد إمساكه
    int id;
    Vector3 pos;
    float radius;
};

struct Hand {
    enum State { Idle, Fly, Hold, Back } state = Idle;
    Vector3 pos{}, target{}, normal{0, 1, 0}, dir{0, 0, -1};
    int grab = -1;             // رقم الشيء الممسوك، أو -1
    int carry = -1;            // شيء محمول في اليد
    float t = 0, wave = 0, length = 0, recoil = 0;
    int sound = 0;
    Mesh3 rope;
};

class Hands {
public:
    static constexpr float kRange = 12;
    bool load(const std::string& assets);
    void unload();
    void setSkin(const std::string&) {}

    struct Input { bool press[2] = {false, false}, held[2] = {false, false}; bool swing = false; };
    struct Events {
        std::function<void(int side, int id)> grabbed;      // وصلت اليد وأمسكت
        std::function<void(int side, int id)> released;
        std::function<bool(int id)> carries;                // هل يُحمل هذا الشيء مع اليد؟
        std::function<void(int side, int id, Vector3 at, int hitGrab)> dropped;
        std::function<void(Vector3 at, Vector3 n)> slapped; // ضربت جدارًا
        std::function<void()> swung;
    };
    void update(float dt, float time, const Player& p, const World& w, const std::vector<GrabPoint>& grabs, const Input& in, const Events& ev, Audio& audio);
    void draw(Frame& f, const Player& p, float time);
    void moving(std::vector<DrawItem>& out) const;          // ما يلقي ظلًا في العالم
    Matrix carryMatrix(int side) const { return carryM_[side]; }
    void reset();

    bool wearing = false, sword = false, drawn = false, visible = true;
    Hand hand[2];                                           // 0 يسرى زرقاء، 1 يمنى حمراء
    float spark = 0;                                        // تيار يمر بين اليدين
    float swing = 0;                                        // 0 لا ضربة، وإلا تقدمها
    float fear = 0;                                         // ارتجاف قرب الوحش
    Vector3 bladeTip{}, bladeBase{};
    float charge = 1;                                       // شحنة السيف
    int aimed = -1;                                         // الشيء الذي أمام المؤشر

private:
    int aim(const Player& p, const World& w, const std::vector<GrabPoint>& g, Vector3* at) const;
    Matrix wristMatrix(int side, const Player& p, float time) const;
    enum Pose { Relax, Open, Grip, kPoses };
    Mesh3 glove_[2][kPoses], cuff_[2], band_[2], glow_[2], arm_[2];
    Mesh3 blade_, core_, hilt_, coil_, hiltGlow_;
    Material3 skin_[2], rope_[2], cuffMat_, bandMat_, glowMat_[2], armMat_, bladeMat_, coreMat_, hiltMat_, coilMat_;
    Matrix carryM_[2];
    Vector3 lag_{};
    float lastYaw_ = 0, lastPitch_ = 0, raise_ = 0, hum_ = 0, clip_ = 0, flick_ = 0;
    int combo_ = 0, buzz_ = 0;
    bool hitSent_ = false;
};

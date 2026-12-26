// العيّنة صفر: جسد محدب بستة أطراف عضلية تتحرك كل واحدة وحدها، ورأس بستة عيون مضيئة وفك متدل، وعقل يدور ويسمع ويطارد.
#pragma once
#include <functional>
#include <memory>
#include <random>
#include "Audio.h"
#include "World.h"

struct Prey {                          // ما يعرفه الوحش عن اللاعب
    Vector3 pos{}, eye{};
    bool safe = true, hidden = false, crouched = false, light = false;
};

class Monster {
public:
    enum State { Away, Patrol, Listen, Investigate, Chase, Search, Lurk, Stunned, Flee, Kill };

    bool load(const std::string& assets);
    void unload();
    void evolve(int wing);             // يتغير شكله مع كل جناح ويبقى أصله واحدًا

    void spawn(Vector3 at, float yaw);
    void despawn() { state = Away; path_.clear(); }
    void hear(Vector3 at, float radius);                    // صوت وصل إليه
    void summon(Vector3 at, float seconds);                 // الإنذار: يذهب ويخدش الباب
    void attack();                                          // مواجهة مباشرة
    bool stun(float seconds);
    void startle(Vector3 eye, Vector3 dir);                 // الجمب سكير
    void update(float dt, float time, World& w, const Prey& prey, Audio& audio);
    void draw(Frame& f, Vector3 eye, const Flash& flash, float time);
    void casters(std::vector<DrawItem>& out) const;
    BoundingBox bounds() const;

    bool active() const { return state != Away; }
    bool hunting() const { return state == Chase || state == Kill; }
    bool caught() const { return state == Kill && t_ > 1.55f; }
    float dangerAt(Vector3 p) const;                        // 0 بعيد، 1 ملاصق
    Vector3 head() const { return headPos_; }
    Vector3 chest() const { return pos; }
    float glow() const { return wing_ == 2 ? 1.0f : wing_ > 2 ? 0.6f : 0.0f; }  // ضوء خافت من الفطر على ظهره
    bool cansee() const { return sight_ > 0; }
    // المشاهد: يوضع في مكان محدد، ثم يُحرَّك إليه كل إطار دون عقل
    void pose(Vector3 at, float yaw, bool onCeiling);
    void script(Vector3 at, Vector3 look, bool face = false) { scripted = true; mark_ = at; lookAt_ = look; face_ = face; }   // face: يستدير بجسمه نحو look
    bool face_ = false;
    void dropPath() { path_.clear(); navKey_ = 0; }

    State state = Away;
    Vector3 pos{};                     // مركز الصدر
    bool ceiling = false;              // يمشي على السقف
    bool arena = false;                // مسموح له دخول قاعة البوابة
    bool scripted = false;             // يحركه المشهد
    int justSaw = 0;                   // حدث: رأى اللاعب للتو
    int lostHim = 0;                   // حدث: فقد أثره
    float roar_ = 0, yield_ = 0;       // زئير قبل الهجوم، ومهلة قبل أن يفسح الطريق مرة أخرى
    float ease = 1;                    // يقل كلما تكرر الإمساك باللاعب: مطاردة أبطأ وبصر أقصر
    float soft = 0;                    // الانسلاخ في الجناح الثامن: 0 درع صلب، 1 جسد طري مضيء
    float mouth = 0.15f;               // انفتاح الفم 0..1

private:
    static constexpr int kSegments = 9, kLegs = 6;
    static constexpr float kSpacing = 0.205f, kHead = 1.42f, kHand = 1.45f;
    static constexpr float kGirth[kSegments] = {0.33f, 0.375f, 0.375f, 0.35f, 0.315f, 0.28f, 0.255f, 0.20f, 0.12f};
    static constexpr float kArch[kSegments] = {0, 0.62f, 0.30f, 0.0f, -0.28f, -0.42f, -0.50f, -0.62f, -0.70f};   // تحدب الظهر
    static constexpr float kBone[4] = {0.20f, 0.60f, 0.60f, 0.20f};
    static constexpr float kLegR[5] = {0.125f, 0.112f, 0.088f, 0.066f, 0.066f};
    struct Leg {
        Vector3 joint[5], foot, from, to, normal{0, 1, 0}, wantN{0, 1, 0};
        float t = 1, time = 0.18f, side = 1, fore = 0, size = 1;
        int seg = 0, group = 0;
    };
    struct Tooth { Vector3 base, axis, out; float len; bool lower; int row; };

    void buildNav(const World& w);
    bool passable(int c) const { return c >= 0 && c < (int)nav_.size() && nav_[c]; }
    bool route(const World& w, Vector3 to);
    Vector3 randomSpot(const World& w, Vector3 around, float lo, float hi);
    void think(float dt, const World& w, const Prey& prey, Audio& audio);
    void go(float dt, const World& w, float speed);
    void walkLegs(float dt, const World& w, Audio& audio);
    void solve(Leg& l, Vector3 hip, Vector3 pole);
    bool foothold(const World& w, const Leg& l, Vector3 hip, Vector3 ahead, Vector3& at, Vector3& n) const;
    Vector3 up() const;
    Matrix palm(const Leg& l, float z) const;
    void sculpt();

    // الشكل
    Mesh3 skull_, jaw_, flesh_, tooth_[2], eye_, segment_[kSegments], limb_[4], hand_, claw_, ear_, maw_, tongue_, neck_, spikes_, strand_, cap_, stem_, thread_;
    Material3 fleshMat_, toothMat_, eyeMat_, clawMat_, spikeMat_, droolMat_, furMat_, capMat_, stemMat_;
    FurLook look_;
    struct Fungus { int seg; float along, angle, size, lean; };
    std::vector<Fungus> fungi_;        // ما نبت على ظهره في الجناح الثاني
    int wing_ = 1;
    struct Growth { int seg = 0, mat = 0; float sway = 0, phase = 0; Vector3 pivot{}; std::unique_ptr<Mesh3> mesh; };   // الفقرة -1 هي الرأس
    std::vector<Growth> growth_;       // صفات مخلوقات الفصل من الجناح الثالث فصاعدًا
    Material3 growMat_[4];
    int grown_ = 0;
    void grow(int wing);
    void addGrowth(int seg, const Geo& g, int mat, float sway = 0, Vector3 pivot = {});
    std::vector<Tooth> teeth_;
    std::vector<Vector4> eyes_;
    std::vector<std::pair<const Mesh3*, std::unique_ptr<Mesh3>>> shade_;      // بديل خشن لكل جزء في خرائط الظل
    float scale_ = 1;

    // الحركة
    Vector3 vel_{}, dir_{0, 0, 1}, headPos_{}, headDir_{0, 0, 1}, lookAt_{};
    Vector3 seg_[kSegments];
    Leg leg_[kLegs];
    float roll_ = 0, rollSide_ = 1, height_ = 0.95f, bob_ = 0, climb_ = 14, tiltHead_ = 0, sway_ = 0;
    float t_ = 0, sight_ = 0, unseen_ = 0, patience_ = 0, speed_ = 0, growl_ = 3, scrape_ = 0, flashShine_ = 0, wound_ = 0, summon_ = 0;
    Vector3 mark_{}, seen_{}, goal_{}, killEye_{}, killDir_{};
    std::vector<char> nav_;
    unsigned navKey_ = 0;
    std::vector<Vector3> path_;
    int breath_ = 0;
    std::mt19937 rng_{5};
    float rnd(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng_); }
};

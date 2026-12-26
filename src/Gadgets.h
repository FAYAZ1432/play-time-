// أجهزة يتعامل معها اللاعب: رافعات، ومصدر كهرباء ومقبس، والقفازان، والبطاقة، والسيف على قاعدته، وجهاز الحفظ.
#pragma once
#include "World.h"

struct Gadget {
    enum Type { Lever, Source, Sink, Gloves, Card, Sword, Palm, Fuse, Tag } type;
    int id = 0;
    Vector3 pos{};
    float yaw = 0;            // اتجاه الخروج من الجدار
    float t = 0, target = 0;  // حركة الرافعة، أو امتلاء المقبس
    bool on = true;           // يعمل الآن
    bool shown = true;
    int room = 0;
};

class Gadgets {
public:
    void load(const std::string& assets, const World& w);
    void unload();
    void add(Gadget::Type t, int id, Vector3 pos, float yawDeg, const World& w);
    Gadget* find(int id);
    void update(float dt);
    void draw(Frame& f, const World& w, float time);
    void pair(Frame& f, const Matrix& hand) const;      // القفازان مضمومان في قبضة اليد
    void casters(Vector3 p, float range, std::vector<DrawItem>& out) const;
    std::vector<Gadget> all;

private:
    void emit(const Gadget& g, float time, const std::function<void(const Mesh3&, const Material3&, const Matrix&)>& out) const;
    Mesh3 plate_, arm_, knob_, box_, coil_, tip_, ringOff_, glove_[2], cuff_, held_[2], card_, cardFace_, blade_, core_, hilt_, scan_, scanGlass_, palm_, fuse_, fuseCaps_, tag_;
    Material3 yellow_, dark_, red_, steel_, copper_, blueGlow_, greenGlow_, redGlow_, blueSkin_, redSkin_, cardMat_, cardFaceMat_, coreMat_, rubber_, glassMat_, ceramic_;
};

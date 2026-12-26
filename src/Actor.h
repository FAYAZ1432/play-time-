// جسم الشخصية في المشهد، ونراه في ظلها: معطف مطر بقلنسوة، وحقيبة ظهر، وكشاف في اليد اليمنى.
#pragma once
#include "World.h"

class Actor {
public:
    void load();
    void unload();
    void place(Vector3 p, float yaw) { pos = p; yaw_ = yaw; phase_ = 0; stride_ = 0; }
    // يمشي نحو النقطة بالسرعة المطلوبة؛ يرجع true عندما تلمس قدمٌ الأرض
    bool walk(float dt, Vector3 to, float speed);
    void turn(float dt, float yaw, float rate);
    void draw(std::vector<DrawItem>& out) const;     // للظلال
    Vector3 head() const { return pos + Vector3{0, 1.60f, 0}; }
    Vector3 lens() const { return lens_; }           // مكان ضوء الكشاف واتجاهه
    Vector3 beam() const { return beam_; }
    float speed() const { return speed_; }
    float phase() const { return phase_; }
    float stride() const { return stride_; }
    Vector3 eye() const;                             // للقطات التي نرى فيها بعينيها

    Vector3 pos{};
    float aim = 0;                                   // ميل الكشاف إلى أعلى
    float look = 0;                                  // التفات الرأس

private:
    enum Part { Coat, Hood, Face, Pack, Thigh, Shin, Shoe, UpperArm, Forearm, Hand, Torch, Lens, kParts };
    void pose(std::vector<DrawItem>* out, Vector3& lens, Vector3& beam) const;
    Mesh3 mesh_[kParts];
    Material3 mat_[kParts];
    float yaw_ = 0, phase_ = 0, stride_ = 0, speed_ = 0;
    Vector3 lens_{}, beam_{0, 0, -1};
};

// خريطة المشي للاعب: من أين يصل إلى أي مكان، وأين يقفز وأين يجلس. تستعملها علامة المهمة والاختبار الذاتي.
#pragma once
#include "World.h"

struct NavStep {
    Vector3 pos;
    bool jump = false, crouch = false;
    int door = -1;                         // باب في الطريق
};

class Nav {
public:
    void build(const World& w);            // لا يعيد البناء إلا إذا تغير باب أو كتلة
    std::vector<NavStep> path(const World& w, Vector3 from, Vector3 to);
    // أقرب مكان وقوف يُرى منه الهدف على مسافة بين lo وhi، مع الطريق إليه
    std::vector<NavStep> stand(const World& w, Vector3 from, Vector3 at, float lo, float hi);

private:
    struct Spot { float h = 0; bool walk = false, crouch = false, pit = false; int16_t door = -1; };
    int nearest(Vector3 p, int reach) const;
    void spread(const World& w, int start);
    std::vector<NavStep> trace(int to) const;
    static Vector3 center(int c, float h) { return {(c % World::W + 0.5f) / 2, h, (c / World::W + 0.5f) / 2}; }
    std::vector<Spot> spots_;
    std::vector<float> cost_;
    std::vector<int> from_;
    std::vector<char> leap_;
    unsigned key_ = 0;
};

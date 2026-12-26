// الجسيمات: غبار يظهر في ضوء الكشاف، وشرر الأسلاك، وبخار الأنابيب، وقطرات الماء، وأقواس الكهرباء.
#pragma once
#include <random>
#include "Audio.h"
#include "World.h"

class Particles {
public:
    void reset() { live_.clear(); }
    void update(float dt, World& w, Vector3 eye, Audio& audio);
    void draw(Frame& f, const World& w, float time);
    void burst(Vector3 at, Vector3 dir, int n, float speed, Color c);   // شرر متطاير
    void puff(Vector3 at, float size, int n);                           // غبار أو دخان
    void spores(Vector3 at, float radius, float n, Color c = {120, 255, 170, 255});                      // غبار أخضر مضيء يطفو
    void arc(Vector3 a, Vector3 b, float power) { arcs_.push_back({a, b, power}); }  // لإطار واحد
    float rain = 0;                                                     // المطر: في الساحة المفتوحة فقط
    size_t count() const { return live_.size(); }

private:
    enum Kind { Spark, Smoke, Drop, Mote };
    float owed_ = 0;
    struct P { Kind kind; Vector3 pos, vel; float age, life, size, spin; Color color; };
    struct Arc { Vector3 a, b; float power; };
    float rnd(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng_); }
    std::vector<P> live_;
    std::vector<Arc> arcs_;
    std::vector<float> next_[3];                                        // موعد كل مصدر: شرر، بخار، قطرات
    std::vector<float> flash_;                                          // وميض عند كل سلك مقطوع
    std::mt19937 rng_{3};
};

// يدا اللاعب في مشهد البداية: كشاف في اليمنى، وهاتف فيه رسالة أبيه في اليسرى.
#pragma once
#include "ArabicText.h"
#include "Renderer.h"

class OwnHands {
public:
    void load(const std::string& assets);
    void unload();
    // ما على شاشة الهاتف: 0 المحادثة القديمة، 1 «أنا في المصنع»، 2 «تعال»، 3 «الباب مفتوح»، 4 بلا شبكة
    void screen(ArabicText& text, int stage, bool lit);
    void draw(Frame& f, Vector3 eye, Vector3 dir, float roll);

    void drawTorch(Frame& f, Vector3 at, Vector3 way) const;          // الكشاف على الطاولة قبل أخذه

    float phone = 0;                     // 0 اليد منخفضة، 1 الهاتف أمام العين
    float torch = 0;                     // 0 الكشاف منخفض، 1 مرفوع
    float bob = 0, bobAmp = 0;           // حركة المشي
    float shake = 0;                     // ارتجاف الخوف
    float glow = 1;                      // إضاءة شاشة الهاتف
    float gloves = 0;                    // القفازان في اليسرى بدل الهاتف
    float show = 0;                      // 0 اليد منخفضة، 1 القفازان أمام العين
    float reachK = 0;                    // امتداد اليسرى نحو reach
    float curl = 0;                      // 0 الأصابع مبسوطة، 1 قبضة
    Vector3 reach{};
    Matrix carry{};                      // مكان القفازين في اليد
    Vector3 lens{}, beam{0, 0, -1};

private:
    static constexpr int kPoses = 7;
    Mesh3 hand_[kPoses], handNail_[kPoses];
    Mesh3 grip_, hold_, nails_, torchM_, ring_, glass_, body_, display_, sleeve_, cuff_;
    Material3 skin_, nail_, frame_, metal_, black_, lens_, screen_, coat_;
    RenderTexture2D rt_{};
    int stage_ = -1;
    Vector3 lag_{}, last_{0, 0, -1};
};

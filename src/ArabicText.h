// رسم النص العربي: خط النسخ للعربي، وخط لاتيني للأرقام والحروف الإنجليزية.
#pragma once
#include <raylib.h>
#include <string>
#include <vector>

enum class Align { Left, Center, Right };

class ArabicText {
public:
    bool load(const std::string& fontDir);
    void unload();
    float width(const std::string& s, float size, bool bold = false) const;
    // x هو الحافة أو المنتصف حسب المحاذاة، وy أعلى السطر
    void draw(const std::string& s, float x, float y, float size, Color color,
              Align align = Align::Right, bool bold = false) const;
    // يقسّم النص على أسطر لا تتجاوز العرض المطلوب
    std::vector<std::string> wrap(const std::string& s, float size, float maxWidth, bool bold = false) const;
    // ارتفاع السطر المناسب لحجم معيّن
    static float lineHeight(float size) { return size * 1.55f; }

private:
    struct Face {
        Font arabic{}, latin{};
        float arabicBase = 0, latinBase = 0;  // بُعد خط السطر عن أعلى المحرف
        float arabicScale = 1, latinScale = 1;  // من حجم التحميل إلى حجم 1 بكسل
    };
    Face regular_, bold_;
    static Face loadFace(const std::string& ar, const std::string& la);
};

#include "ArabicText.h"
#include "ArabicShaper.h"
#include <cmath>

static const int kBaseSize = 128;  // حجم تحميل الخط، ثم نصغّره عند الرسم ليبقى ناعمًا

ArabicText::Face ArabicText::loadFace(const std::string& ar, const std::string& la) {
    Face f;
    std::vector<int> cps = ArabicShaper::arabicCodepoints();
    f.arabic = LoadFontEx(ar.c_str(), kBaseSize, cps.data(), (int)cps.size());
    std::vector<int> latin;
    for (int c = 32; c < 127; c++) latin.push_back(c);
    for (int c : {0xAB, 0xBB, 0xB7, 0xD7, 0x2013, 0x2014, 0x2026, 0x2022}) latin.push_back(c);
    f.latin = LoadFontEx(la.c_str(), kBaseSize, latin.data(), (int)latin.size());
    SetTextureFilter(f.arabic.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(f.latin.texture, TEXTURE_FILTER_BILINEAR);

    // الألف وحرف H يقفان على السطر تمامًا، فنقيس منهما مكان السطر وارتفاع الحروف
    auto measure = [](const Font& font, int cp, float& base, float& height) {
        int i = GetGlyphIndex(font, cp);
        height = font.recs[i].height;
        base = font.glyphs[i].offsetY + height;
    };
    float alef = 1, capital = 1;
    measure(f.arabic, 0xFE8D, f.arabicBase, alef);
    measure(f.latin, 'H', f.latinBase, capital);
    // الحجم المطلوب يُقاس بارتفاع الألف، لأن خط النسخ يترك فراغًا كبيرًا فوق الحروف وتحتها
    f.arabicScale = 0.62f / alef;
    f.latinScale = 0.57f / capital;
    return f;
}

bool ArabicText::load(const std::string& dir) {
    regular_ = loadFace(dir + "/NotoNaskhArabic-Regular.ttf", dir + "/NotoSans-Regular.ttf");
    bold_ = loadFace(dir + "/NotoNaskhArabic-Bold.ttf", dir + "/NotoSans-Bold.ttf");
    return regular_.arabic.glyphCount > 100 && bold_.arabic.glyphCount > 100;
}

void ArabicText::unload() {
    for (Face* f : {&regular_, &bold_}) { UnloadFont(f->arabic); UnloadFont(f->latin); }
}

static bool isArabicGlyph(int c) { return c >= 0x600 && !(c >= 0x2000 && c < 0x2100); }

float ArabicText::width(const std::string& s, float size, bool bold) const {
    const Face& f = bold ? bold_ : regular_;
    float w = 0;
    for (int c : ArabicShaper::shape(s)) {
        const bool ar = isArabicGlyph(c);
        const Font& font = ar ? f.arabic : f.latin;
        w += font.glyphs[GetGlyphIndex(font, c)].advanceX * size * (ar ? f.arabicScale : f.latinScale);
    }
    return w;
}

void ArabicText::draw(const std::string& s, float x, float y, float size, Color color, Align align, bool bold) const {
    const Face& f = bold ? bold_ : regular_;
    if (align != Align::Left) x -= width(s, size, bold) * (align == Align::Center ? 0.5f : 1.0f);
    const float baseline = y + size * 0.99f;  // يتوسط الحروف داخل lineHeight
    for (int c : ArabicShaper::shape(s)) {
        const bool ar = isArabicGlyph(c);
        const Font& font = ar ? f.arabic : f.latin;
        const float scale = size * (ar ? f.arabicScale : f.latinScale);
        const int i = GetGlyphIndex(font, c);
        const GlyphInfo& g = font.glyphs[i];
        const Rectangle src = font.recs[i];
        const Rectangle dst = {x + g.offsetX * scale, baseline + (g.offsetY - (ar ? f.arabicBase : f.latinBase)) * scale,
                               src.width * scale, src.height * scale};
        if (c != ' ') DrawTexturePro(font.texture, src, dst, {0, 0}, 0, color);
        x += g.advanceX * scale;
    }
}

std::vector<std::string> ArabicText::wrap(const std::string& s, float size, float maxWidth, bool bold) const {
    std::vector<std::string> lines;
    std::string line, word;
    auto flushWord = [&] {
        if (word.empty()) return;
        std::string joined = line.empty() ? word : line + " " + word;
        if (!line.empty() && width(joined, size, bold) > maxWidth) { lines.push_back(line); line = word; }
        else line = joined;
        word.clear();
    };
    for (char c : s) {
        if (c == ' ') flushWord();
        else if (c == '\n') { flushWord(); lines.push_back(line); line.clear(); }
        else word += c;
    }
    flushWord();
    if (!line.empty()) lines.push_back(line);
    return lines;
}

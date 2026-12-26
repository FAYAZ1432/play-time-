#include "ArabicShaper.h"
#include <algorithm>

namespace {

// نوع اتصال الحرف بما حوله
enum Join { None, Right, Dual };  // لا يتصل، يتصل بما قبله فقط، يتصل بالجهتين

struct Letter { int isolated; Join join; };

// الأشكال متتالية في Unicode: المنفصل، ثم الأخير، ثم الأول، ثم الأوسط
const Letter kLetters[] = {
    /*621 ء*/ {0xFE80, None},  /*622 آ*/ {0xFE81, Right}, /*623 أ*/ {0xFE83, Right},
    /*624 ؤ*/ {0xFE85, Right}, /*625 إ*/ {0xFE87, Right}, /*626 ئ*/ {0xFE89, Dual},
    /*627 ا*/ {0xFE8D, Right}, /*628 ب*/ {0xFE8F, Dual},  /*629 ة*/ {0xFE93, Right},
    /*62A ت*/ {0xFE95, Dual},  /*62B ث*/ {0xFE99, Dual},  /*62C ج*/ {0xFE9D, Dual},
    /*62D ح*/ {0xFEA1, Dual},  /*62E خ*/ {0xFEA5, Dual},  /*62F د*/ {0xFEA9, Right},
    /*630 ذ*/ {0xFEAB, Right}, /*631 ر*/ {0xFEAD, Right}, /*632 ز*/ {0xFEAF, Right},
    /*633 س*/ {0xFEB1, Dual},  /*634 ش*/ {0xFEB5, Dual},  /*635 ص*/ {0xFEB9, Dual},
    /*636 ض*/ {0xFEBD, Dual},  /*637 ط*/ {0xFEC1, Dual},  /*638 ظ*/ {0xFEC5, Dual},
    /*639 ع*/ {0xFEC9, Dual},  /*63A غ*/ {0xFECD, Dual}};
const Letter kLetters2[] = {
    /*641 ف*/ {0xFED1, Dual},  /*642 ق*/ {0xFED5, Dual},  /*643 ك*/ {0xFED9, Dual},
    /*644 ل*/ {0xFEDD, Dual},  /*645 م*/ {0xFEE1, Dual},  /*646 ن*/ {0xFEE5, Dual},
    /*647 ه*/ {0xFEE9, Dual},  /*648 و*/ {0xFEED, Right}, /*649 ى*/ {0xFEEF, Right},
    /*64A ي*/ {0xFEF1, Dual}};

const int kTatweel = 0x640;

bool lookup(int c, Letter& out) {
    if (c >= 0x621 && c <= 0x63A) { out = kLetters[c - 0x621]; return true; }
    if (c >= 0x641 && c <= 0x64A) { out = kLetters2[c - 0x641]; return true; }
    return false;
}
bool joinsForward(int c) {  // هل يمد يده للحرف التالي؟
    Letter l;
    return c == kTatweel || (lookup(c, l) && l.join == Dual);
}
bool joinsBackward(int c) {  // هل يقبل الاتصال بالحرف السابق؟
    Letter l;
    return c == kTatweel || (lookup(c, l) && l.join != None);
}
// الحركات تُحذف: raylib لا تدعم تموضعها فوق الحروف
bool isMark(int c) { return (c >= 0x64B && c <= 0x65F) || c == 0x670; }
bool isControl(int c) { return (c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) || c == 0xFEFF; }

int lamAlef(int alef) {
    switch (alef) {
        case 0x622: return 0xFEF5;
        case 0x623: return 0xFEF7;
        case 0x625: return 0xFEF9;
        case 0x627: return 0xFEFB;
    }
    return 0;
}

std::vector<int> joinLetters(const std::vector<int>& in) {
    std::vector<int> out;
    for (size_t i = 0; i < in.size(); i++) {
        int c = in[i];
        Letter l;
        if (!lookup(c, l)) { out.push_back(c); continue; }
        bool prev = i > 0 && joinsForward(in[i - 1]) && l.join != None;
        if (c == 0x644 && i + 1 < in.size() && lamAlef(in[i + 1])) {
            out.push_back(lamAlef(in[i + 1]) + (prev ? 1 : 0));
            i++;  // الألف اندمجت مع اللام
            continue;
        }
        bool next = l.join == Dual && i + 1 < in.size() && joinsBackward(in[i + 1]);
        out.push_back(l.isolated + (prev && next ? 3 : next ? 2 : prev ? 1 : 0));
    }
    return out;
}

// --- الاتجاه (نسخة مبسطة من خوارزمية Unicode Bidi، والفقرة دائمًا من اليمين) ---
enum Class { R, L, Number, Neutral };

Class classify(int c) {
    if (c >= '0' && c <= '9') return Number;
    if (c >= 0x660 && c <= 0x669) return Number;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0x24F)) return L;
    if ((c >= 0x600 && c <= 0x6FF && c != 0x60C) || (c >= 0xFB50 && c <= 0xFEFC)) return R;
    return Neutral;
}

int mirror(int c) {
    switch (c) {
        case '(': return ')'; case ')': return '(';
        case '[': return ']'; case ']': return '[';
        case '{': return '}'; case '}': return '{';
        case '<': return '>'; case '>': return '<';
        case 0xAB: return 0xBB; case 0xBB: return 0xAB;
    }
    return c;
}

std::vector<int> reorder(const std::vector<int>& in) {
    const int n = (int)in.size();
    std::vector<Class> k(n);
    for (int i = 0; i < n; i++) k[i] = classify(in[i]);

    // فاصل واحد بين رقمين جزء من الرقم (12:30 أو 3.5)، وعلامة النسبة جزء من رقمها.
    // المعيار يستثني % و+ و- إذا سبق الرقم حرف عربي، فتأتي حينها على يسار الرقم.
    bool afterArabic = false;
    for (int i = 0; i < n; i++) {
        if (k[i] == R) afterArabic = true;
        if (k[i] == L) afterArabic = false;
        const int c = in[i];
        const bool before = i > 0 && k[i - 1] == Number, after = i + 1 < n && k[i + 1] == Number;
        if (before && after && (c == '.' || c == ',' || c == ':' || c == '/')) k[i] = Number;
        if (!afterArabic && before && after && (c == '-' || c == '+')) k[i] = Number;
        if (!afterArabic && (before || after) && c == '%') k[i] = Number;
    }
    // رقم بعد كلمة لاتينية يتبع اتجاهها
    Class strong = R;
    for (int i = 0; i < n; i++) {
        if (k[i] == L || k[i] == R) strong = k[i];
        else if (k[i] == Number && strong == L) k[i] = L;
    }
    // المحايد بين لاتينيين يتبعهما، وغيره يتبع الفقرة
    for (int i = 0; i < n;) {
        if (k[i] != Neutral) { i++; continue; }
        int j = i;
        while (j < n && k[j] == Neutral) j++;
        bool latin = i > 0 && j < n && k[i - 1] == L && k[j] == L;
        for (int t = i; t < j; t++) k[t] = latin ? L : R;
        i = j;
    }
    std::vector<int> out(n);
    std::vector<bool> ltr(n);
    for (int i = 0; i < n; i++) {
        bool isLtr = k[i] != R;
        out[n - 1 - i] = isLtr ? in[i] : mirror(in[i]);
        ltr[n - 1 - i] = isLtr;
    }
    // نعيد قلب مقاطع الأرقام واللاتيني لأنها تُقرأ من اليسار
    for (int i = 0; i < n;) {
        if (!ltr[i]) { i++; continue; }
        int j = i;
        while (j < n && ltr[j]) j++;
        std::reverse(out.begin() + i, out.begin() + j);
        i = j;
    }
    return out;
}

}  // namespace

namespace ArabicShaper {

std::vector<int> decodeUtf8(const std::string& s) {
    std::vector<int> out;
    for (size_t i = 0; i < s.size();) {
        unsigned char b = s[i];
        int len = b < 0x80 ? 1 : (b >> 5) == 6 ? 2 : (b >> 4) == 14 ? 3 : (b >> 3) == 30 ? 4 : 0;
        if (len == 0 || i + len > s.size()) { i++; continue; }  // بايت تالف: نتجاوزه
        int cp = len == 1 ? b : b & (0xFF >> (len + 1));
        for (int t = 1; t < len; t++) cp = (cp << 6) | (s[i + t] & 0x3F);
        out.push_back(cp);
        i += len;
    }
    return out;
}

std::vector<int> shape(const std::string& utf8) {
    std::vector<int> clean;
    for (int c : decodeUtf8(utf8))
        if (!isMark(c) && !isControl(c)) clean.push_back(c);
    return reorder(joinLetters(clean));
}

std::vector<int> arabicCodepoints() {
    std::vector<int> v = {0x60C, 0x61B, 0x61F, 0x640};
    for (int c = 0x660; c <= 0x66C; c++) v.push_back(c);
    for (int c = 0xFE80; c <= 0xFEFC; c++) v.push_back(c);
    return v;
}

}  // namespace ArabicShaper

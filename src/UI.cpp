#include "UI.h"
#include <algorithm>
#include <cmath>

const Color kCream = {230, 223, 200, 255}, kDim = {158, 158, 146, 255}, kGreen = {112, 214, 150, 255}, kRed = {232, 84, 66, 255}, kInk = {34, 32, 28, 255},
            kPaper = {226, 217, 192, 255}, kAmber = {240, 186, 92, 255}, kBlue = {96, 170, 246, 255};

static bool inside(const UiInput& in, Rectangle r) { return CheckCollisionPointRec(in.mouse, r); }

void UI::panel(Rectangle r, Color fill, Color edge) {
    DrawRectangleRec({r.x + 5 * s_, r.y + 7 * s_, r.width, r.height}, Fade(BLACK, 0.35f * fill.a / 255.0f));
    DrawRectangleRec(r, fill);
    DrawRectangleLinesEx(r, std::max(1.0f, 1.5f * s_), edge);
}
void UI::dim(float a) { DrawRectangleRec({0, 0, w_, h_}, Fade(BLACK, a)); }

void UI::fit(const std::string& s, Rectangle r, float size, Color c, bool bold, Align a) {
    // يصغّر الخط حتى يدخل النص في المستطيل
    std::vector<std::string> lines;
    for (; size > 8; size *= 0.94f) {
        lines = text_.wrap(s, size, r.width, bold);
        bool ok = lines.size() * ArabicText::lineHeight(size) <= r.height + size * 0.35f;
        for (const std::string& l : lines) ok = ok && text_.width(l, size, bold) <= r.width + 1;
        if (ok) break;
    }
    float y = r.y + (r.height - lines.size() * ArabicText::lineHeight(size)) / 2;
    const float x = a == Align::Center ? r.x + r.width / 2 : a == Align::Right ? r.x + r.width : r.x;
    for (const std::string& l : lines) { text_.draw(l, x, y, size, c, a, bold); y += ArabicText::lineHeight(size); }
}

float UI::paragraph(const std::string& s, float right, float y, float width, float size, Color c, const std::vector<std::string>* terms) {
    for (const std::string& l : text_.wrap(s, size, width)) {
        if (terms) for (const std::string& t : *terms) {
            // تظليل المفردة داخل السطر
            const size_t at = l.find(t);
            if (at == std::string::npos) continue;
            const float before = at ? text_.width(l.substr(0, at), size) : 0, w = text_.width(t, size);
            DrawRectangleRec({right - before - w - 3 * s_, y + size * 0.20f, w + 6 * s_, size * 1.18f}, Fade(Color{240, 190, 60, 255}, 0.55f));
        }
        text_.draw(l, right, y, size, c);
        y += ArabicText::lineHeight(size);
    }
    return y;
}

// ---------------------------------------------------------------- القوائم

void UI::openMenu(std::vector<MenuItem> items, float top, float row, int selected, float center) {
    center_ = center;
    items_ = std::move(items);
    selected_ = std::clamp(selected, 0, std::max(0, (int)items_.size() - 1));
    top_ = top;
    row_ = row;
    dragging_ = false;
}
Rectangle UI::itemRect(int i) const {
    const float w = 560 * s_, h = row_ * s_;
    return {w_ * center_ - w / 2, h_ * top_ + i * (h + 4 * s_), w, h};
}

bool UI::updateMenu(const UiInput& in) {
    if (items_.empty()) return false;
    const int count = (int)items_.size(), before = selected_;
    if (in.down) selected_ = (selected_ + 1) % count;
    if (in.up) selected_ = (selected_ + count - 1) % count;
    if (!in.held) dragging_ = false;
    int hovered = -1;
    for (int i = 0; i < count; i++) if (inside(in, itemRect(i))) hovered = i;
    if (hovered >= 0 && (in.moved || in.click) && !dragging_) selected_ = hovered;
    MenuItem& item = items_[selected_];
    bool changed = before != selected_;
    if (item.slider) {
        const float old = *item.slider;
        *item.slider += (in.right - in.left) * 0.05f;
        if (hovered == selected_ && in.click) dragging_ = true;
        if (dragging_) { const Rectangle r = sliderRect(itemRect(selected_)); *item.slider = (in.mouse.x - r.x) / r.width; }
        *item.slider = std::clamp(*item.slider, 0.0f, 1.0f);
        changed |= old != *item.slider;
    } else if (item.step && (in.left || in.right)) {
        item.step(in.right ? 1 : -1);
        changed = true;
    } else if (in.ok || (hovered >= 0 && in.click)) {
        // نسخة: قد يغيّر الأمر القائمة نفسها
        if (item.step) { auto step = item.step; step(1); }
        else if (auto action = item.action) action();
        return true;
    }
    return changed;
}

void UI::drawMenu() {
    for (int i = 0; i < (int)items_.size(); i++) {
        const Rectangle r = itemRect(i);
        const bool active = i == selected_;
        if (active) {
            DrawRectangleGradientEx(r, Fade(Color{50, 96, 76, 255}, 0.05f), Fade(Color{50, 96, 76, 255}, 0.05f), Fade(Color{70, 120, 94, 255}, 0.62f), Fade(Color{70, 120, 94, 255}, 0.62f));
            DrawRectangleRec({r.x + r.width - 4 * s_, r.y, 4 * s_, r.height}, kGreen);
        }
        const float size = std::min(26.0f, row_ * 0.56f) * s_, y = r.y + (r.height - ArabicText::lineHeight(size)) / 2;
        const Color c = active ? kCream : kDim;
        text_.draw(items_[i].label, r.x + r.width - 22 * s_, y, size, c);
        if (const float* v = items_[i].slider) {
            const Rectangle b = sliderRect(r);
            DrawRectangleRec(b, Fade(kDim, 0.35f));
            DrawRectangleRec({b.x, b.y, b.width * *v, b.height}, active ? kGreen : kDim);
            DrawRectangleRec({b.x + b.width * *v - 4 * s_, b.y - 6 * s_, 8 * s_, b.height + 12 * s_}, c);
        } else if (items_[i].value) text_.draw(items_[i].value(), r.x + 22 * s_, y, size, active ? kGreen : kDim, Align::Left);
    }
}

void UI::drawTitle(bool) {
    const float cx = w_ * center_;
    DrawRectangleGradientH((int)(w_ * 0.42f), 0, (int)(w_ * 0.58f) + 1, (int)h_, Fade(BLACK, 0), Fade(BLACK, 0.8f));
    text_.draw("معمل الأحياء الحيوية", cx + 3 * s_, 88 * s_, 66 * s_, Fade(BLACK, 0.8f), Align::Center, true);
    text_.draw("معمل الأحياء الحيوية", cx, 85 * s_, 66 * s_, kCream, Align::Center, true);
    text_.draw("العيّنة صفر ما زالت في الداخل", cx, 212 * s_, 26 * s_, kRed, Align::Center);
    drawMenu();
}
void UI::heading(const std::string& s, const std::string& sub) {
    text_.draw(s, w_ / 2, 40 * s_, 46 * s_, kCream, Align::Center, true);
    if (!sub.empty()) text_.draw(sub, w_ / 2, 112 * s_, 20 * s_, kDim, Align::Center);
}

// ---------------------------------------------------------------- أثناء اللعب

void UI::crosshair(int aimed, bool hands, bool sword) {
    const Vector2 c = {w_ / 2, h_ / 2};
    DrawCircleV(c, 2.2f * s_, Fade(kCream, aimed >= 0 ? 1 : 0.65f));
    if (!hands || aimed < 0) return;
    DrawRing(c, 11 * s_, 13.5f * s_, 100, 260, 24, kBlue);
    if (!sword) DrawRing(c, 11 * s_, 13.5f * s_, -80, 80, 24, kRed);
}
void UI::prompt(const std::string& key, const std::string& label, int row) {
    const float size = 22 * s_, kw = text_.width(key, size * 0.9f, true) + 18 * s_, lw = text_.width(label, size), y = h_ * 0.60f + row * 40 * s_, right = w_ / 2 + (kw + lw + 10 * s_) / 2;
    DrawRectangleRec({right - kw - lw - 24 * s_, y - 3 * s_, kw + lw + 38 * s_, 38 * s_}, Fade(BLACK, 0.45f));
    DrawRectangleRounded({right - kw, y + 1 * s_, kw, 30 * s_}, 0.25f, 6, kCream);
    text_.draw(key, right - kw / 2, y, size * 0.9f, kInk, Align::Center, true);
    text_.draw(label, right - kw - 10 * s_, y, size, kCream);
}
void UI::press(const std::string& key, const std::string& label, float pulse, float left) {
    const float size = 30 * s_, gap = 12 * s_, kw = 50 * s_ + std::max(0.0f, text_.width(key, size, true) - 26 * s_), hw = text_.width("اضغط", size, true), lw = text_.width(label, size, true), all = hw + kw + lw + 2 * gap, y = h_ * 0.66f, right = w_ / 2 + all / 2;
    DrawRectangleRounded({right - all - 24 * s_, y - 10 * s_, all + 48 * s_, 66 * s_}, 0.3f, 8, Fade(BLACK, 0.62f));
    text_.draw("اضغط", right, y, size, kCream, Align::Right, true);
    const float g = 4 * s_ * (0.5f + 0.5f * sinf(pulse * 7)), kx = right - hw - gap - kw;
    DrawRectangleRounded({kx - g, y - 2 * s_ - g, kw + 2 * g, 48 * s_ + 2 * g}, 0.25f, 8, Fade(kGreen, 0.55f));
    DrawRectangleRounded({kx, y - 2 * s_, kw, 48 * s_}, 0.25f, 8, kCream);
    text_.draw(key, kx + kw / 2, y, size, kInk, Align::Center, true);
    text_.draw(label, kx - gap, y, size, kCream, Align::Right, true);
    if (left >= 0) DrawRectangleRec({w_ / 2 - all / 2 * left, y + 60 * s_, all * left, 5 * s_}, left > 0.4f ? kGreen : kRed);
}
void UI::objective(const std::string& s, const std::string& sub) {
    if (s.empty()) return;
    const float right = w_ - 30 * s_, y = 24 * s_, size = 20 * s_;
    const auto lines = text_.wrap(s, size, w_ * 0.30f);
    float widest = 0;
    for (const std::string& l : lines) widest = std::max(widest, text_.width(l, size));
    if (!sub.empty()) widest = std::max(widest, text_.width(sub, size * 0.9f));
    const float h = (lines.size() + !sub.empty()) * ArabicText::lineHeight(size);
    DrawRectangleGradientEx({right - widest - 60 * s_, y - 4 * s_, widest + 74 * s_, h + 8 * s_}, Fade(BLACK, 0), Fade(BLACK, 0), Fade(BLACK, 0.55f), Fade(BLACK, 0.55f));
    DrawRectangleRec({right + 8 * s_, y, 3 * s_, h}, kGreen);
    float ly = y;
    for (const std::string& l : lines) { text_.draw(l, right, ly, size, kCream); ly += ArabicText::lineHeight(size); }
    if (!sub.empty()) text_.draw(sub, right, ly, size * 0.9f, kGreen);
}
void UI::marker(Vector2 p, float dist, float a) {
    const float r = 7 * s_;
    DrawPoly(p, 4, r + 2 * s_, 45, Fade(BLACK, 0.5f * a));
    DrawPoly(p, 4, r, 45, Fade(kGreen, 0.85f * a));
    text_.draw(TextFormat("%d م", (int)dist), p.x, p.y + 9 * s_, 14 * s_, Fade(kCream, 0.8f * a), Align::Center);
}

void UI::teacher(const std::string& s, float a, float level, float bottom) {
    if (s.empty() || a <= 0) return;
    const float size = 25 * s_, w = std::min(w_ * 0.72f, 980 * s_), step = ArabicText::lineHeight(size), icon = 74 * s_;
    const auto lines = text_.wrap(s, size, w - icon - 54 * s_);
    const float h = std::max(92 * s_, 42 * s_ + lines.size() * step + 14 * s_);
    const Rectangle r = {w_ / 2 - w / 2, h_ - bottom * s_ - h, w, h};
    DrawRectangleRec(r, Fade(Color{10, 14, 14, 255}, 0.80f * a));
    DrawRectangleRec({r.x + r.width - 4 * s_, r.y, 4 * s_, r.height}, Fade(kAmber, a));
    // أيقونة جهاز لاسلكي بموجات تنبض مع الكلام
    const Vector2 c = {r.x + r.width - icon / 2 - 14 * s_, r.y + h / 2};
    const Color k = Fade(kAmber, a);
    DrawRectangleRounded({c.x - 12 * s_, c.y - 14 * s_, 24 * s_, 38 * s_}, 0.25f, 6, k);
    DrawRectangleRec({c.x + 5 * s_, c.y - 32 * s_, 4 * s_, 20 * s_}, k);
    for (int i = 0; i < 3; i++) DrawRectangleRec({c.x - 7 * s_, c.y + (4 + i * 5) * s_, 14 * s_, 2 * s_}, Fade(kInk, a));
    DrawRectangleRec({c.x - 7 * s_, c.y - 9 * s_, 14 * s_, 8 * s_}, Fade(kInk, a));
    for (int i = 0; i < 3; i++) DrawRing({c.x + 7 * s_, c.y - 32 * s_}, (7 + i * 6) * s_, (9 + i * 6) * s_, 110, 210, 16, Fade(kAmber, a * std::clamp(level * 2.2f - i * 0.5f, 0.12f, 1.0f)));
    const float right = r.x + r.width - icon - 26 * s_;
    text_.draw("أ. عبدالرحمن", right, r.y + 8 * s_, 19 * s_, k, Align::Right, true);
    float y = r.y + 40 * s_;
    for (const std::string& l : lines) { text_.draw(l, right, y, size, Fade(kCream, a)); y += step; }
}

void UI::toast(const std::string& s, float seconds, bool bad) { toast_ = s; toastTime_ = seconds; toastAge_ = 0; toastBad_ = bad; }
void UI::drawToast(float dt) {
    if (toastTime_ <= 0) return;
    toastTime_ -= dt;
    toastAge_ += dt;
    const float a = std::clamp(std::min(toastAge_ * 5, toastTime_ * 2.5f), 0.0f, 1.0f), size = 22 * s_, step = ArabicText::lineHeight(size);
    const auto lines = text_.wrap(toast_, size, w_ * 0.5f);
    float widest = 0;
    for (const std::string& l : lines) widest = std::max(widest, text_.width(l, size));
    const Rectangle r = {w_ / 2 - widest / 2 - 24 * s_, h_ * toastTop, widest + 48 * s_, step * lines.size() + 14 * s_};
    DrawRectangleRec(r, Fade(Color{12, 16, 15, 255}, 0.78f * a));
    DrawRectangleRec({r.x, r.y + r.height - 3 * s_, r.width, 3 * s_}, Fade(toastBad_ ? kRed : kGreen, a));
    float y = r.y + 6 * s_;
    for (const std::string& l : lines) { text_.draw(l, w_ / 2, y, size, Fade(kCream, a), Align::Center); y += step; }
}
void UI::lockerSlits() {
    // نرى من فتحات باب الخزانة
    const Color c = {5, 6, 7, 255};
    const float top = h_ * 0.24f, gap = h_ * 0.090f, bar = h_ * 0.028f, side = w_ * 0.18f;
    DrawRectangleRec({0, 0, w_, top}, c);
    for (int k = 0; k < 4; k++) DrawRectangleRec({0, top + gap + k * (gap + bar), w_, bar}, c);
    DrawRectangleRec({0, top + 4 * (gap + bar), w_, h_}, c);
    DrawRectangleRec({0, 0, side, h_}, c);
    DrawRectangleRec({w_ - side, 0, side, h_}, c);
    for (int k = 0; k < 5; k++) DrawRectangleGradientV((int)side, (int)(top + k * (gap + bar) - 3 * s_), (int)(w_ - side * 2), (int)(9 * s_), c, Fade(c, 0));
}

// ---------------------------------------------------------------- الدرس والدفتر

Rectangle UI::card() const { return {w_ / 2 - 380 * s_, 86 * s_, 760 * s_, 420 * s_}; }

void UI::note(const Note& n, Rectangle r, float age) {
    const float k = std::clamp(age * 5, 0.0f, 1.0f);
    r.y += (1 - k) * 40 * s_;
    panel(r, kPaper, Color{120, 100, 70, 255});
    DrawRectangleRec({r.x, r.y, r.width, 6 * s_}, Color{150, 34, 24, 255});
    const float right = r.x + r.width - 34 * s_, wide = r.width - 68 * s_;
    text_.draw(n.title, right, r.y + 18 * s_, 34 * s_, Color{140, 30, 22, 255}, Align::Right, true);
    // الملفات السرية من قصة المصنع، لا من الكتاب
    const bool secret = !n.page;
    text_.draw(secret ? n.lesson : "الدرس " + n.lesson + "  ·  صفحة " + std::to_string(n.page), r.x + 34 * s_, r.y + 30 * s_, 17 * s_, Color{110, 100, 82, 255}, Align::Left);
    DrawRectangleRec({r.x + 34 * s_, r.y + 78 * s_, wide, 1.5f * s_}, Color{170, 150, 118, 255});
    // نختار أكبر خط يدخل
    float size = 23;
    for (; size > 13; size -= 0.5f) {
        float y = 0;
        for (const std::string& p : n.text) y += text_.wrap(p, size * s_, wide - 22 * s_).size() * ArabicText::lineHeight(size * s_) + 7 * s_;
        if (y < r.height - 158 * s_) break;
    }
    float y = r.y + 90 * s_;
    for (const std::string& p : n.text) {
        DrawCircleV({right - 4 * s_, y + size * s_ * 0.85f}, 3.5f * s_, Color{140, 30, 22, 255});
        y = paragraph(p, right - 22 * s_, y, wide - 22 * s_, size * s_, kInk, &n.terms) + 7 * s_;
    }
    // المفردات
    float x = right;
    const float ty = r.y + r.height - 50 * s_;
    const std::string label = secret ? "مهم:" : "المفردات:";
    text_.draw(label, x, ty, 19 * s_, Color{110, 100, 82, 255}, Align::Right, true);
    x -= text_.width(label, 19 * s_, true) + 14 * s_;
    for (const std::string& t : n.terms) {
        const float w = text_.width(t, 19 * s_, true) + 22 * s_;
        if (x - w < r.x + 20 * s_) break;
        DrawRectangleRounded({x - w, ty + 1 * s_, w, 30 * s_}, 0.4f, 8, Color{240, 194, 84, 255});
        text_.draw(t, x - w / 2, ty, 19 * s_, kInk, Align::Center, true);
        x -= w + 9 * s_;
    }
}

int UI::notebook(const std::vector<Note>& notes, const std::vector<char>& have, int page, const std::string& objective, const UiInput& in) {
    dim(0.72f);
    heading("دفتر الملاحظات");
    int hit = -1;
    // قسم لكل جناح، وقسم للملفات السرية
    auto part = [&](size_t i) { return notes[i].page ? notes[i].lesson[0] - '1' : 9; };
    const int open = page >= 0 && page < (int)notes.size() ? part(page) : 0;
    float tx = w_ / 2 + 560 * s_;
    for (int k = 0; k < 10; k++) {
        size_t i = 0;
        while (i < notes.size() && part(i) != k) i++;
        if (i == notes.size()) continue;
        const Rectangle b = {tx - 118 * s_, 76 * s_, 118 * s_, 32 * s_};
        panel(b, k == open ? Color{52, 98, 76, 255} : inside(in, b) ? Color{44, 56, 52, 255} : Color{26, 33, 31, 255}, k == open ? kGreen : Color{70, 82, 76, 255});
        fit(k == 9 ? "ملفات سرية" : "الجناح " + std::to_string(k + 1), {b.x + 6 * s_, b.y, b.width - 12 * s_, b.height}, 18 * s_, k == 9 ? kAmber : kCream, k == open);
        if (in.click && inside(in, b)) hit = (int)i;
        tx -= 125 * s_;
    }
    int rows = 0;
    for (size_t i = 0; i < notes.size(); i++) rows += part(i) == open;
    const float x = w_ / 2 + 270 * s_, w = 270 * s_, row = (rows > 14 ? 27.5f : 31) * s_;
    float y = 118 * s_;
    std::string lesson;
    for (size_t i = 0; i < notes.size(); i++) {
        if (part(i) != open) continue;
        if (notes[i].lesson != lesson) {
            lesson = notes[i].lesson;
            text_.draw(notes[i].page ? "الدرس " + lesson : lesson, x + w, y, 18 * s_, kAmber, Align::Right, true);
            y += 27 * s_;
        }
        const bool got = have[i];
        const Rectangle r = {x, y, w, row - 3 * s_};
        if ((int)i == page) DrawRectangleRec(r, Fade(Color{70, 120, 94, 255}, 0.6f));
        else if (inside(in, r)) DrawRectangleRec(r, Fade(WHITE, 0.08f));
        text_.draw(got ? notes[i].title : "لم تجدها بعد", x + w - 10 * s_, y - 1 * s_, 18 * s_, got ? kCream : Fade(kDim, 0.5f));
        if (in.click && inside(in, r)) hit = (int)i;
        y += row;
    }
    const Rectangle r = {w_ / 2 - 560 * s_, 118 * s_, 800 * s_, 440 * s_};
    if (page >= 0 && page < (int)notes.size() && have[page]) note(notes[page], r, 1);
    else { panel(r, Fade(kPaper, 0.12f), Fade(kPaper, 0.3f)); fit("هذه الصفحة فارغة. ابحث عن محطتها في المصنع.", {r.x + 60 * s_, r.y, r.width - 120 * s_, r.height}, 24 * s_, kDim); }
    if (!objective.empty()) text_.draw("المهمة الآن: " + objective, w_ / 2, h_ - 112 * s_, 21 * s_, kGreen, Align::Center);
    text_.draw("الأسهم للتنقل بين الصفحات", w_ / 2, h_ - 68 * s_, 16 * s_, kDim, Align::Center);
    return hit;
}

// ---------------------------------------------------------------- الاختبار والرمز

bool UI::button(Rectangle r, const std::string& label, const UiInput& in, bool active) {
    const bool over = inside(in, r);
    panel(r, active || over ? Color{52, 98, 76, 255} : Color{32, 40, 38, 255}, active || over ? kGreen : Color{78, 90, 84, 255});
    fit(label, {r.x + 10 * s_, r.y, r.width - 20 * s_, r.height}, 22 * s_, kCream);
    return over && in.click;
}

int UI::quiz(const Lessons& l, Quiz& q, const UiInput& in, bool& next) {
    next = false;
    dim(0.62f);
    const Chapter& ch = l.chapters[q.chapter];
    const Question& k = ch.questions[q.pick[q.at]];
    const Rectangle r = {w_ / 2 - 470 * s_, 54 * s_, 940 * s_, 520 * s_};
    panel(r, Color{14, 24, 22, 245}, Color{74, 128, 104, 255});
    text_.draw(ch.title, r.x + r.width - 30 * s_, r.y + 14 * s_, 20 * s_, kAmber, Align::Right, true);
    text_.draw("السؤال " + std::to_string(q.at + 1) + " من " + std::to_string(q.pick.size()) + "   ·   الصحيح " + std::to_string(q.right), r.x + 30 * s_, r.y + 14 * s_, 19 * s_, kDim, Align::Left);
    DrawRectangleRec({r.x, r.y + 52 * s_, r.width, 3 * s_}, Color{40, 60, 52, 255});
    const float done = r.width * (q.at + (q.chosen >= 0)) / q.pick.size();
    DrawRectangleRec({r.x + r.width - done, r.y + 52 * s_, done, 3 * s_}, kGreen);
    fit(k.q, {r.x + 40 * s_, r.y + 62 * s_, r.width - 80 * s_, 88 * s_}, 28 * s_, kCream, true);
    int hit = -1;
    static const char* tag[4] = {"أ", "ب", "ج", "د"};
    for (int i = 0; i < (int)q.order[q.at].size(); i++) {
        const int o = q.order[q.at][i];
        const Rectangle b = {r.x + 40 * s_, r.y + (158 + i * 58) * s_, r.width - 80 * s_, 50 * s_};
        const bool over = inside(in, b), open = q.chosen < 0;
        if (open && over && in.moved) q.cursor = i;
        Color fill = {28, 42, 38, 255}, edge = {70, 92, 82, 255};
        if (open && i == q.cursor) { fill = {46, 84, 68, 255}; edge = kGreen; }
        if (!open && o == k.answer) { fill = {30, 100, 60, 255}; edge = kGreen; }
        else if (!open && o == q.chosen) { fill = {112, 34, 28, 255}; edge = kRed; }
        DrawRectangleRec(b, fill);
        DrawRectangleLinesEx(b, 1.5f * s_, edge);
        text_.draw(tag[i], b.x + b.width - 24 * s_, b.y + 6 * s_, 23 * s_, kAmber, Align::Center, true);
        fit(k.options[o], {b.x + 16 * s_, b.y, b.width - 66 * s_, b.height}, 23 * s_, kCream, false, Align::Right);
        if (open && ((over && in.click) || (in.ok && i == q.cursor) || in.digit == i + 1)) hit = o;
    }
    const int n = (int)q.order[q.at].size();
    if (q.chosen < 0) { if (in.down) q.cursor = (q.cursor + 1) % n; if (in.up) q.cursor = (q.cursor + n - 1) % n; return hit; }
    const bool ok = q.chosen == k.answer;
    text_.draw(ok ? "إجابة صحيحة" : "إجابة خاطئة", r.x + r.width - 40 * s_, r.y + 392 * s_, 23 * s_, ok ? kGreen : kRed, Align::Right, true);
    fit(k.why + "  (صفحة " + std::to_string(k.page) + ")", {r.x + 230 * s_, r.y + 424 * s_, r.width - 270 * s_, 84 * s_}, 20 * s_, kCream, false, Align::Right);
    if (button({r.x + 40 * s_, r.y + 440 * s_, 170 * s_, 50 * s_}, q.at + 1 < (int)q.pick.size() ? "التالي" : "النتيجة", in, true) || in.ok) next = true;
    return -1;
}

int UI::keypad(const std::string& question, int digits, const std::string& typed, float wrong, const UiInput& in) {
    dim(0.55f);
    const Rectangle r = {w_ / 2 - 170 * s_, 70 * s_, 340 * s_, 470 * s_};
    panel(r, Color{40, 44, 46, 255}, Color{98, 106, 108, 255});
    fit(question, {r.x + 14 * s_, r.y + 4 * s_, r.width - 28 * s_, 48 * s_}, 20 * s_, kAmber, true);
    std::string blank = "-";
    for (int i = 1; i < digits; i++) blank += " -";
    const Rectangle d = {r.x + 24 * s_, r.y + 54 * s_, r.width - 48 * s_, 58 * s_};
    DrawRectangleRec(d, wrong > 0 ? Color{70, 14, 10, 255} : Color{10, 26, 18, 255});
    text_.draw(typed.empty() ? blank : typed, d.x + d.width / 2, d.y + 6 * s_, 32 * s_, wrong > 0 ? kRed : kGreen, Align::Center, true);
    int hit = -1;
    for (int i = 0; i < 12; i++) {
        const int v = i < 9 ? i + 1 : i == 9 ? 10 : i == 10 ? 0 : 11;
        const Rectangle b = {r.x + (24 + i % 3 * 100) * s_, r.y + (128 + i / 3 * 84) * s_, 92 * s_, 74 * s_};
        if (button(b, v == 10 ? "مسح" : v == 11 ? "إدخال" : std::to_string(v), in, false)) hit = v;
    }
    if (in.digit >= 0) hit = in.digit;
    if (in.erase) hit = 10;
    if (in.ok) hit = 11;
    return hit;
}

bool UI::report(const Lessons& l, const Quiz& q, bool pass, float minutes, int caught, const UiInput& in) {
    dim(0.7f);
    const Chapter& ch = l.chapters[q.chapter];
    const Rectangle r = {w_ / 2 - 450 * s_, 36 * s_, 900 * s_, 600 * s_};
    panel(r, kPaper, Color{120, 100, 70, 255});
    const Color head = {140, 30, 22, 255}, soft = {110, 100, 82, 255};
    const float right = r.x + r.width - 40 * s_;
    text_.draw(ch.report, r.x + r.width / 2, r.y + 12 * s_, 36 * s_, head, Align::Center, true);
    const int pct = (int)roundf(100.0f * q.right / std::max<size_t>(1, q.pick.size()));
    text_.draw(std::to_string(pct) + "%", r.x + 120 * s_, r.y + 84 * s_, 64 * s_, pass ? Color{30, 120, 66, 255} : head, Align::Center, true);
    text_.draw(pass ? "ناجح" : "أعد المحاولة", r.x + 120 * s_, r.y + 178 * s_, 24 * s_, pass ? Color{30, 120, 66, 255} : head, Align::Center, true);
    const int parts = std::min(4, (int)ch.lessons.size());
    for (int i = 0; i < parts; i++) {
        const float y = r.y + (parts < 3 ? 84 + i * 50 : 72 + i * (parts < 4 ? 37 : 28)) * s_;
        text_.draw(ch.lessons[i], right, y, 22 * s_, kInk, Align::Right, true);
        const Rectangle b = {r.x + 260 * s_, y + 12 * s_, 260 * s_, 12 * s_};
        const float v = q.totalBy[i] ? (float)q.rightBy[i] / q.totalBy[i] : 0;
        DrawRectangleRec(b, Color{200, 188, 160, 255});
        DrawRectangleRec({b.x + b.width * (1 - v), b.y, b.width * v, b.height}, Color{40, 130, 78, 255});
        text_.draw(std::to_string(q.rightBy[i]) + " من " + std::to_string(q.totalBy[i]), b.x - 8 * s_, y, 18 * s_, soft, Align::Right);
    }
    text_.draw("الوقت: " + std::to_string((int)minutes) + " دقيقة   ·   أمسك بك الوحش: " + std::to_string(caught), right, r.y + 186 * s_, 19 * s_, soft);
    DrawRectangleRec({r.x + 40 * s_, r.y + 226 * s_, r.width - 80 * s_, 1.5f * s_}, Color{170, 150, 118, 255});
    float y = r.y + 236 * s_;
    if (q.wrong.empty()) fit("كل إجاباتك صحيحة. أحسنت!", {r.x + 40 * s_, y, r.width - 80 * s_, 200 * s_}, 30 * s_, Color{30, 120, 66, 255}, true);
    else {
        text_.draw("راجع هذه النقاط:", right, y, 21 * s_, head, Align::Right, true);
        y += 36 * s_;
        const float bottom = r.y + r.height - 84 * s_, each = std::min(74 * s_, (bottom - y) / q.wrong.size());
        for (int i : q.wrong) {
            const Question& k = ch.questions[i];
            // السؤال، ثم جوابه الصحيح وشرحه؛ وعند كثرة الأخطاء يكفي الجواب والشرح
            const std::string answer = "الصحيح: " + k.options[k.answer] + ". " + k.why + " (صفحة " + std::to_string(k.page) + ")";
            if (each > 52 * s_) {
                fit("• " + k.q, {r.x + 44 * s_, y, r.width - 88 * s_, each * 0.45f}, 18 * s_, soft, true, Align::Right);
                fit(answer, {r.x + 44 * s_, y + each * 0.45f, r.width - 106 * s_, each * 0.52f}, 19 * s_, kInk, false, Align::Right);
            } else fit("• " + answer, {r.x + 44 * s_, y, r.width - 88 * s_, each - 4 * s_}, 19 * s_, kInk, false, Align::Right);
            y += each;
        }
    }
    return button({r.x + r.width / 2 - 120 * s_, r.y + r.height - 66 * s_, 240 * s_, 48 * s_}, pass ? "متابعة" : "حسنًا", in, true) || in.ok;
}

bool UI::ending(const std::string& title, const std::string& next, float age, const std::vector<std::string>& rows, const UiInput& in) {
    dim(std::min(0.86f, age * 0.5f));
    if (age < 1.2f) return false;
    const float cx = w_ / 2;
    text_.draw(title, cx, 120 * s_, 60 * s_, kCream, Align::Center, true);
    text_.draw(next, cx, 218 * s_, 25 * s_, kAmber, Align::Center);
    for (size_t i = 0; i < rows.size(); i++) text_.draw(rows[i], cx, (292 + i * 42) * s_, 25 * s_, kDim, Align::Center);
    return button({cx - 150 * s_, (300 + rows.size() * 42) * s_, 300 * s_, 54 * s_}, "القائمة الرئيسية", in, true) || in.ok;
}

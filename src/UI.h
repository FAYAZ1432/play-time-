// الواجهة: القوائم، ومربع الأستاذ، والدفتر، والاختبار، ولوحة الرمز، والتقرير. كلها بالعربية ومن اليمين.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include "ArabicText.h"
#include "Lessons.h"

struct UiInput {
    bool up = false, down = false, left = false, right = false, ok = false, back = false;
    bool click = false, held = false, moved = false, erase = false;
    Vector2 mouse = {-1, -1};
    int digit = -1;
};

struct MenuItem {
    std::string label;
    std::function<void()> action = {};          // عند الاختيار
    float* slider = nullptr;                    // أو شريط
    std::function<std::string()> value = {};    // أو قيمة تتبدل بالأسهم
    std::function<void(int)> step = {};
};

struct Quiz {
    int chapter = 0;
    std::vector<int> pick;                      // أرقام الأسئلة المختارة
    std::vector<std::vector<int>> order;        // ترتيب خيارات كل سؤال
    std::vector<int> wrong;
    int at = 0, chosen = -1, right = 0, cursor = 0;
    int rightBy[4] = {}, totalBy[4] = {};
};

class UI {
public:
    explicit UI(ArabicText& text) : text_(text) {}
    void size(int w, int h) { w_ = (float)w; h_ = (float)h; s_ = h_ / 720; }
    float width() const { return w_; }
    float height() const { return h_; }
    float scale() const { return s_; }

    void openMenu(std::vector<MenuItem> items, float top, float row = 50, int selected = 0, float center = 0.5f);
    float toastTop = 0.17f;      // موضع الإشعار من أعلى الشاشة
    bool updateMenu(const UiInput& in);         // true إذا تغير شيء
    int selected() const { return selected_; }
    void drawMenu();
    void drawTitle(bool ready);
    void heading(const std::string& s, const std::string& sub = "");
    void dim(float a);

    void crosshair(int aimed, bool hands, bool sword);
    void prompt(const std::string& key, const std::string& label, int row = 0);
    void press(const std::string& key, const std::string& label, float pulse, float left);   // «اضغط E» في المشهد، وleft الوقت الباقي أو سالب
    void objective(const std::string& s, const std::string& sub);
    void marker(Vector2 at, float dist, float alpha);
    void teacher(const std::string& s, float alpha, float level, float bottom = 46);
    void toast(const std::string& s, float seconds = 4, bool bad = false);
    void drawToast(float dt);
    void lockerSlits();

    void note(const Note& n, Rectangle r, float age);
    Rectangle card() const;
    // الدفتر: يرجع رقم الصفحة التي ضُغط عليها أو -1
    int notebook(const std::vector<Note>& notes, const std::vector<char>& have, int page, const std::string& objective, const UiInput& in);
    // الاختبار: يرجع الخيار المختار أو -1؛ next تصير true عند المتابعة
    int quiz(const Lessons& l, Quiz& q, const UiInput& in, bool& next);
    // لوحة الرمز: يرجع الزر المضغوط، 10 مسح، 11 إدخال، -1 لا شيء
    int keypad(const std::string& question, int digits, const std::string& typed, float wrong, const UiInput& in);
    bool report(const Lessons& l, const Quiz& q, bool pass, float minutes, int caught, const UiInput& in);
    bool ending(const std::string& title, const std::string& next, float age, const std::vector<std::string>& rows, const UiInput& in);
    bool button(Rectangle r, const std::string& label, const UiInput& in, bool active);

    // للشاشات داخل العالم أيضًا
    void fit(const std::string& s, Rectangle r, float size, Color c, bool bold = false, Align a = Align::Center);
    ArabicText& text() { return text_; }

private:
    Rectangle itemRect(int i) const;
    Rectangle sliderRect(Rectangle r) const { return {r.x + 22 * s_, r.y + r.height / 2 - 4 * s_, 170 * s_, 8 * s_}; }
    void panel(Rectangle r, Color fill, Color edge);
    float paragraph(const std::string& s, float right, float y, float width, float size, Color c, const std::vector<std::string>* terms = nullptr);

    ArabicText& text_;
    float w_ = 1280, h_ = 720, s_ = 1;
    std::vector<MenuItem> items_;
    int selected_ = 0;
    float center_ = 0.5f, top_ = 0.5f, row_ = 50;
    bool dragging_ = false;
    std::string toast_;
    float toastTime_ = 0, toastAge_ = 0;
    bool toastBad_ = false;
};

extern const Color kCream, kDim, kGreen, kRed, kInk, kPaper, kAmber, kBlue;

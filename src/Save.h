// حفظ التقدم والإعدادات والأزرار في ملفين نصيين داخل مجلد بيانات المستخدم.
#pragma once
#include <cstdint>
#include <set>
#include <string>

enum Action { A_Forward, A_Back, A_Left, A_Right, A_Run, A_Jump, A_Crouch, A_Hide, A_Light, A_Sword, A_Use, A_LeftHand, A_RightHand, A_Notebook, A_Count };

struct Binding {
    const char* id;       // اسمه في ملف الإعدادات
    const char* label;
    int preset;           // الزر الأصلي. أزرار الفأرة سالبة: -1 يسار، -2 يمين، -3 وسط
};
extern const Binding kBindings[A_Count];

struct Settings {
    float sensitivity = 0.4f, master = 0.8f, effects = 0.9f, voice = 1, brightness = 0.5f, fov = 0.5f;
    int quality = 2;
    bool fullscreen = true, marker = true, fps = false;
    int keys[A_Count];
    Settings() { resetKeys(); }
    void resetKeys();
};

struct Progress {
    int step = 0;             // رقم مرحلة المهمة، من Quest في Game.h. ومن الجناح الثالث: رقم الجناح × 100 + رقم المهمة
    int spawn = 0;            // آخر غرفة آمنة
    uint64_t notes = 0;       // المحطات التي قُرئت
    uint64_t said = 0;        // جمل لا تُقال إلا مرة
    bool bars = false, vent = false, push = false;
    int best = 0, best2 = 0, caught = 0;    // نتيجة تقويم الجناحين الأول والثاني
    int later[6] = {};                      // ونتائج الأجنحة من الثالث إلى الثامن
    std::set<std::string> read, told;       // المحطات والجمل نفسها للأجنحة من الثالث، بأسمائها
    float time = 0;
};

bool keyDown(int key);
bool keyPressed(int key);
std::string keyName(int key);

namespace Save {
std::string directory();      // ~/.local/share/masna-alhayat
bool load(Progress& p);       // false إن لم يوجد حفظ سليم
bool store(const Progress& p);
void loadSettings(Settings& s);
void storeSettings(const Settings& s);
}

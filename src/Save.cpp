#include "Save.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <raylib.h>
#include <sstream>

namespace fs = std::filesystem;
using Fields = std::map<std::string, std::string>;

const Binding kBindings[A_Count] = {
    {"forward", "المشي للأمام", KEY_W}, {"back", "المشي للخلف", KEY_S}, {"left", "المشي لليسار", KEY_A}, {"right", "المشي لليمين", KEY_D},
    {"run", "الركض", KEY_LEFT_SHIFT}, {"jump", "النط", KEY_SPACE}, {"crouch", "الجلوس", KEY_LEFT_CONTROL}, {"hide", "الاختباء", KEY_C},
    {"light", "الكشاف", KEY_Q}, {"sword", "السيف", KEY_F}, {"use", "التفاعل", KEY_E},
    {"lefthand", "اليد اليسرى", -1}, {"righthand", "اليد اليمنى", -2}, {"notebook", "دفتر الملاحظات", KEY_TAB}};

void Settings::resetKeys() { for (int k = 0; k < A_Count; k++) keys[k] = kBindings[k].preset; }

static int mouseButton(int key) { return key == -1 ? MOUSE_BUTTON_LEFT : key == -2 ? MOUSE_BUTTON_RIGHT : MOUSE_BUTTON_MIDDLE; }
bool keyDown(int key) { return key < 0 ? IsMouseButtonDown(mouseButton(key)) : key > 0 && IsKeyDown(key); }
bool keyPressed(int key) { return key < 0 ? IsMouseButtonPressed(mouseButton(key)) : key > 0 && IsKeyPressed(key); }

std::string keyName(int key) {
    static const std::map<int, const char*> names = {
        {-1, "زر الفأرة الأيسر"}, {-2, "زر الفأرة الأيمن"}, {-3, "زر الفأرة الأوسط"}, {KEY_SPACE, "المسافة"}, {KEY_LEFT_SHIFT, "Shift"}, {KEY_RIGHT_SHIFT, "Shift الأيمن"},
        {KEY_LEFT_CONTROL, "Ctrl"}, {KEY_RIGHT_CONTROL, "Ctrl الأيمن"}, {KEY_LEFT_ALT, "Alt"}, {KEY_RIGHT_ALT, "Alt الأيمن"}, {KEY_TAB, "Tab"}, {KEY_ENTER, "Enter"},
        {KEY_BACKSPACE, "Backspace"}, {KEY_CAPS_LOCK, "Caps Lock"}, {KEY_UP, "السهم الأعلى"}, {KEY_DOWN, "السهم الأسفل"}, {KEY_LEFT, "السهم الأيسر"}, {KEY_RIGHT, "السهم الأيمن"}};
    const auto it = names.find(key);
    if (it != names.end()) return it->second;
    if (key > 32 && key < 127) return std::string(1, (char)key);
    if (key >= KEY_F1 && key <= KEY_F12) return "F" + std::to_string(key - KEY_F1 + 1);
    if (key >= KEY_KP_0 && key <= KEY_KP_9) return "لوحة الأرقام " + std::to_string(key - KEY_KP_0);
    return "زر " + std::to_string(key);
}

static bool read(const std::string& file, Fields& out) {
    std::ifstream in(Save::directory() + "/" + file);
    std::string line;
    while (std::getline(in, line)) {
        const size_t eq = line.find('=');
        if (eq != std::string::npos) out[line.substr(0, eq)] = line.substr(eq + 1);
    }
    return !out.empty();
}

// نكتب ملفًا مؤقتًا ثم نستبدل القديم، حتى لا يتلف الحفظ إذا انقطع التشغيل
static bool write(const std::string& file, const std::string& text) {
    std::error_code ec;
    fs::create_directories(Save::directory(), ec);
    const std::string path = Save::directory() + "/" + file, tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        out << text;
        out.flush();
        if (!out) return false;
    }
    fs::rename(tmp, path, ec);
    return !ec;
}

static float number(const Fields& f, const char* key, float fallback, float lo, float hi) {
    const auto it = f.find(key);
    if (it == f.end()) return fallback;
    char* end = nullptr;
    const float v = strtof(it->second.c_str(), &end);
    return end == it->second.c_str() || !std::isfinite(v) ? fallback : std::clamp(v, lo, hi);
}

// أعداد البتات كبيرة على float فتُقرأ صحيحة
static uint64_t bits(const Fields& f, const char* key) {
    const auto it = f.find(key);
    return it == f.end() ? 0 : strtoull(it->second.c_str(), nullptr, 10);
}

static std::set<std::string> names(const Fields& f, const char* key) {
    std::set<std::string> v;
    const auto it = f.find(key);
    if (it == f.end()) return v;
    std::istringstream in(it->second);
    for (std::string s; std::getline(in, s, ',');) if (!s.empty()) v.insert(s);
    return v;
}
static std::string joined(const std::set<std::string>& v) {
    std::string s;
    for (const std::string& x : v) s += (s.empty() ? "" : ",") + x;
    return s;
}

std::string Save::directory() {
    const char* xdg = getenv("XDG_DATA_HOME");
    const char* home = getenv("HOME");
    return (xdg && *xdg ? std::string(xdg) : std::string(home ? home : ".") + "/.local/share") + "/masna-alhayat";
}

bool Save::load(Progress& p) {
    Fields f;
    if (!read("save.txt", f) || number(f, "version", 0, 0, 99) != 2) return false;   // حفظ المرحلة الأولى لا يناسب هذه الخريطة
    p.step = (int)number(f, "step", 0, 0, 899);
    p.spawn = (int)number(f, "spawn", 0, 0, 40);
    p.notes = bits(f, "notes");
    p.said = bits(f, "said");
    p.bars = number(f, "bars", 0, 0, 1) > 0.5f;
    p.vent = number(f, "vent", 0, 0, 1) > 0.5f;
    p.push = number(f, "push", 0, 0, 1) > 0.5f;
    p.best = (int)number(f, "best", 0, 0, 100);
    p.best2 = (int)number(f, "best2", 0, 0, 100);
    for (int k = 0; k < 6; k++) p.later[k] = (int)number(f, ("best" + std::to_string(k + 3)).c_str(), 0, 0, 100);
    p.read = names(f, "read");
    p.told = names(f, "told");
    p.caught = (int)number(f, "caught", 0, 0, 9999);
    p.time = number(f, "time", 0, 0, 1e6f);
    return true;
}

bool Save::store(const Progress& p) {
    std::ostringstream o;
    o << "version=2\nstep=" << p.step << "\nspawn=" << p.spawn << "\nnotes=" << p.notes << "\nsaid=" << p.said << "\nbars=" << p.bars
      << "\nvent=" << p.vent << "\npush=" << p.push << "\nbest=" << p.best << "\nbest2=" << p.best2 << "\ncaught=" << p.caught << "\ntime=" << p.time << '\n';
    for (int k = 0; k < 6; k++) o << "best" << k + 3 << '=' << p.later[k] << '\n';
    o << "read=" << joined(p.read) << "\ntold=" << joined(p.told) << '\n';
    return write("save.txt", o.str());
}

void Save::loadSettings(Settings& s) {
    Fields f;
    read("settings.txt", f);
    s.sensitivity = number(f, "sensitivity", s.sensitivity, 0, 1);
    s.master = number(f, "master", s.master, 0, 1);
    s.effects = number(f, "effects", s.effects, 0, 1);
    s.voice = number(f, "voice", s.voice, 0, 1);
    s.brightness = number(f, "brightness", s.brightness, 0, 1);
    s.fov = number(f, "fov", s.fov, 0, 1);
    s.quality = (int)number(f, "quality", (float)s.quality, 0, 3);
    s.fullscreen = number(f, "fullscreen", s.fullscreen, 0, 1) > 0.5f;
    s.marker = number(f, "marker", s.marker, 0, 1) > 0.5f;
    s.fps = number(f, "fps", s.fps, 0, 1) > 0.5f;
    for (int k = 0; k < A_Count; k++) s.keys[k] = (int)number(f, (std::string("key_") + kBindings[k].id).c_str(), (float)s.keys[k], -3, 400);
    // تبدل الزران الأصليان: التفاعل E والكشاف Q. من حفظ إعداداته قبل ذلك ولم يغيرهما ينتقل إلى الجديد
    if (f.count("key_use") && number(f, "layout", 1, 0, 99) < 2 && s.keys[A_Light] == KEY_E && s.keys[A_Use] == KEY_Q) std::swap(s.keys[A_Light], s.keys[A_Use]);
}

void Save::storeSettings(const Settings& s) {
    std::ostringstream o;
    o << "sensitivity=" << s.sensitivity << "\nmaster=" << s.master << "\neffects=" << s.effects << "\nvoice=" << s.voice << "\nbrightness=" << s.brightness
      << "\nfov=" << s.fov << "\nquality=" << s.quality << "\nfullscreen=" << s.fullscreen << "\nmarker=" << s.marker << "\nfps=" << s.fps << "\nlayout=2\n";
    for (int k = 0; k < A_Count; k++) o << "key_" << kBindings[k].id << '=' << s.keys[k] << '\n';
    write("settings.txt", o.str());
}

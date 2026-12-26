// اختبار ذاتي: لاعب آلي يمر بالجناح الأول كاملًا بالإدخال نفسه الذي يستعمله اللاعب.
#include "SelfTest.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include "Game.h"

namespace {
bool kReadingSaved(const Game& g) { return g.progress.spawn == 6; }
constexpr float kDt = 1 / 60.0f;

struct Bot {
    Game& g;
    std::string dir;
    RenderTexture2D rt{};
    int failed = 0, passed = 0, lost = 0;
    bool calm = true;       // يبقى الوحش بعيدًا أثناء اختبار الألغاز

    void check(bool ok, const std::string& what) {
        printf("%s %s\n", ok ? "✓" : "✗", what.c_str());
        fflush(stdout);
        ok ? passed++ : failed++;
    }
    void tick(const Input& in = {}, int n = 1) {
        for (int i = 0; i < n; i++) {
            if (calm && g.world.map && g.state == Game::Play && g.monster.active()) g.monster.despawn();
            else if (calm && g.state == Game::Play && g.monster.active()) { g.monster.pos = {5, 1, 28}; g.monster.state = Monster::Listen; }
            Input once = in;
            if (i) { once.hand[0] = once.hand[1] = once.use = once.hide = once.light = once.sword = once.notebook = once.pause = false; once.ui = {}; once.move.jump = false; }
            g.frame(once, kDt, &rt);
        }
    }
    void wait(float s) { tick({}, (int)(s * 60)); }
    void shot(const std::string& name) {
        const bool b = g.blind;
        g.blind = false;
        tick({}, 14);
        g.blind = b;
        Image im = LoadImageFromTexture(rt.texture);
        ImageFlipVertical(&im);
        ImageFormat(&im, PIXELFORMAT_UNCOMPRESSED_R8G8B8);
        ExportImage(im, (dir + "/" + name + ".png").c_str());
        UnloadImage(im);
    }
    void face(Vector3 at) {
        const Vector3 d = at - g.player.eye();
        g.player.yaw = atan2f(d.x, -d.z);
        g.player.pitch = atan2f(d.y, hypotf(d.x, d.z));
    }
    float to(float x, float z) const { return hypotf(g.player.pos.x - x, g.player.pos.z - z); }
    bool go(float x, float z, bool run = false, bool crouch = false, float near = 0.18f) {
        Input in;
        in.move.forward = 1;
        in.move.run = run;
        in.move.crouch = crouch;
        for (int i = 0; i < 60 * 20 && to(x, z) > near; i++) {
            g.player.yaw = atan2f(x - g.player.pos.x, -(z - g.player.pos.z));
            g.player.pitch = 0;
            tick(in);
        }
        Input stop;
        stop.move.crouch = crouch;
        tick(stop, 10);
        const bool ok = to(x, z) < near + 0.35f;
        if (!ok && ++lost > 6) { printf("توقف الاختبار: ضاع اللاعب\n"); exit(1); }
        if (!ok) { char b[120]; snprintf(b, sizeof b, "لم يصل إلى (%.1f, %.1f)، توقف عند (%.1f, %.1f, %.1f)", x, z, g.player.pos.x, g.player.pos.y, g.player.pos.z); check(false, b); }
        return ok;
    }
    void use(Vector3 at) { face(at); tick(); face(at); Input in; in.use = true; tick(in); }
    void shoot(int side, Vector3 at, float hold = 0.6f) {
        face(at);
        tick();
        face(at);
        Input in;
        in.hand[side] = in.handHeld[side] = true;
        tick(in, (int)(hold * 60));
        wait(0.6f);
    }
    void note(const char* key, float x, float z) {
        go(x, z);
        use(g.world.marks[key]);
        const bool open = g.modal == Game::Reading && g.lessons.notes[g.page].key == key;
        check(open, std::string("قراءة محطة: ") + key);
        wait(0.4f);
        if (std::string(key) == "cell" || std::string(key) == "vars" || std::string(key) == "bio") shot(std::string("note-") + key);
        Input in;
        in.use = true;
        tick(in);
        tick();
    }
    void board(const std::string& screen, int next) {
        const int n = (int)(screen == "match" ? g.lessons.match : screen == "gull" ? g.lessons.gull : screen == "terms" ? g.lessons.terms : g.lessons.parts).pairs.size();
        // خطأ متعمد أولًا
        shoot(0, g.tilePos(screen, g.tileOf(screen, true, 0)), 0.5f);
        shoot(1, g.tilePos(screen, g.tileOf(screen, false, 1)), 0.5f);
        check(g.progressLine().rfind("0", 0) == 0, "الوصل الخاطئ لا يُحسب: " + screen);
        for (int i = 0; i < n; i++) {
            shoot(0, g.tilePos(screen, g.tileOf(screen, true, i)), 0.5f);
            shoot(1, g.tilePos(screen, g.tileOf(screen, false, i)), 0.5f);
            if (i == n / 2) shot("puzzle-" + screen);
        }
        check(g.progress.step == next, "اكتمل لوح " + screen);
    }
    void circuit(const char* src, const char* sink, Vector3 n, int next, const char* pic) {
        const Vector3 a = g.world.marks[src] + n * 0.30f, c = g.world.marks[sink] + n * 0.30f;
        face(a);
        tick();
        face(a);
        Input in;
        in.hand[0] = in.handHeld[0] = true;
        tick(in, 40);
        const bool held = g.hands.hand[0].state == Hand::Hold && g.progress.step != next;
        in.hand[0] = false;
        face(c);
        tick(in);
        face(c);
        in.hand[1] = in.handHeld[1] = true;
        tick(in, 30);
        in.hand[1] = false;
        g.blind = false;
        tick(in, 6);
        Image im = LoadImageFromTexture(rt.texture);
        ImageFlipVertical(&im);
        ExportImage(im, (dir + "/" + pic + ".png").c_str());
        UnloadImage(im);
        g.blind = true;
        tick(in, 70);
        wait(0.7f);
        check(held && g.progress.step == next, std::string("الدائرة الكهربائية بين اليدين: ") + src);
    }
};

void hunt(Bot& b);
void wingShots(Bot& b, int n);
bool reach(Bot& b, const std::function<std::vector<NavStep>()>& plan, bool hurry = false, float near = 0.25f);
void specialTask(Bot& b, const Task& t, int tries) {
    Game& g = b.g;
    World& w = g.world;
    const std::string kind = t.keys.at(0);
    const int step = g.progress.step;
    auto to = [&](Vector3 at) { reach(b, [&] { return g.nav.path(w, g.player.pos, at); }); };
    if (kind == "meet") {
        to({14.0f, 0, 52.75f});
        b.wait(8);
        to({20.6f, 0, 52.0f});
        b.wait(5);
        b.face(w.marks["host0"] + Vector3{0, 1.5f, 0});
        b.wait(1);
        b.shot("w8-teacher");
        for (int i = 0; i < 60 && g.progress.step == step; i++) b.wait(1);
    } else if (kind == "home") {
        b.wait(6);
        b.face({60, 1.4f, 41});
        b.shot("w8-walk");
        to({59.6f, 0, 51.8f});
        b.wait(9);
        b.face({60.4f, 1.6f, 60});
        b.shot("w8-dawn");
        to({59.4f, 0, 58.6f});
        b.wait(4);
        b.face({61.0f, 1.5f, 61});
        b.shot("w8-dawn2");
        for (int i = 0; i < 60 && g.progress.step == step && g.modal != Game::Ending; i++) b.wait(1);
    } else {
        b.calm = false;
        if (g.roomKey() != "arena8") to({36.4f, 0, 58.0f});
        const Vector3 ring[8] = {{36.0f, 0, 40.4f}, {44.0f, 0, 39.6f}, {52.4f, 0, 41.0f}, {53.0f, 0, 48.4f}, {51.0f, 0, 55.0f}, {44.0f, 0, 58.6f}, {35.6f, 0, 57.4f}, {35.0f, 0, 48.4f}};
        int goal = 6, swing = -999;
        bool pic = false, pic2 = false;
        for (int i = 0; i < 60 * 150 && g.progress.step == step && g.dying <= 0; i++) {
            Input in;
            if (!g.hands.drawn && i % 30 == 10) in.sword = true;
            const Vector3 h = g.monster.active() ? g.monster.head() : w.marks["lair8"];
            const float d = Vector3Distance(h, g.player.eye());
            const bool soft = g.monster.active() && g.monster.soft > 0.3f && g.monster.state == Monster::Stunned;
            if (soft || (d < 3.0f && i - swing > 230)) {
                b.face(h);
                if (d < 2.7f) { if (i - swing > (soft ? 130 : 230)) { in.hand[1] = true; swing = i; } } else in.move.forward = 1;
                if (soft && d < 5 && !pic) { pic = true; b.shot("w8-molt"); }
            } else {
                if (hypotf(ring[goal].x - g.player.pos.x, ring[goal].z - g.player.pos.z) < 1.2f) {
                    const Vector3 a = ring[(goal + 1) % 8], c = ring[(goal + 7) % 8], m = g.monster.active() ? g.monster.pos : w.marks["lair8"];
                    goal = Vector3Distance(a, m) > Vector3Distance(c, m) ? (goal + 1) % 8 : (goal + 7) % 8;
                }
                b.face(ring[goal] + Vector3{0, 1.6f, 0});
                in.move.forward = 1;
                in.move.run = true;
                if (g.monster.active() && i > 260 && !pic2) { pic2 = true; b.face(h); b.shot("w8-fight"); }
            }
            b.tick(in);
        }
        if (g.dying > 0) { printf("  أمسكه الوحش\n"); b.wait(4); }
        else { b.check(g.progress.step != step, "ثلاث ضربات وقت الانسلاخ تُسقط الوحش"); b.face(g.monster.head()); b.shot("w8-fallen"); }
        b.calm = true;
    }
    (void)tries;
}

// الجناح الثاني من ماسح الكف إلى بوابة الجناح الثالث
void archive(Bot& b) {
    Game& g = b.g;
    World& w = g.world;
    Input ok, esc, fw;
    ok.ui.ok = true;
    fw.move.forward = 1;
    auto close = [&] { b.wait(0.4f); Input in; in.use = true; b.tick(in); b.tick(); };
    auto read = [&](const char* key, float x, float z) {
        b.go(x, z);
        b.use(w.marks[key]);
        const bool open = g.modal == Game::Reading && g.lessons.notes[g.page].key == key;
        b.check(open, std::string("قراءة محطة: ") + key);
        b.wait(0.4f);
        if (open) b.shot(std::string("note2-") + key);
        close();
    };
    auto type = [&](const char* s) { for (; *s; s++) { Input in; in.ui.digit = *s - '0'; b.tick(in); } b.tick(ok); b.tick(); };
    auto look = [&](const char* name, float x, float z, float yaw, float pitch = 0) { b.go(x, z); g.player.yaw = yaw * DEG2RAD; g.player.pitch = pitch; b.shot(name); };
    b.calm = true;
    if (g.progress.step != Q_Palm) { g.progress.spawn = 5; g.setStep(Q_Palm); g.resume(); }
    for (int i = 0; i < 600 && w.wing() != 2; i++) b.tick();
    b.check(w.wing() == 2 && w.doors[w.door("round")].open <= 0, "تنغلق البوابة الدائرية وتضيء مصابيح الأرشيف");
    b.go(55.0f, 36.8f);
    b.face(w.marks["scanner"]);
    b.shot("30-palm");
    b.shoot(0, w.marks["scanner"] + Vector3{0, 0, -0.06f}, 0.5f);
    b.check(g.progress.step == Q_ReadNames, "الكف على الماسح يفتح الأرشيف");
    b.wait(2.5f);
    b.go(53.5f, 37.4f);
    b.go(53.5f, 40.4f);
    g.player.yaw = 200 * DEG2RAD;
    g.player.pitch = 0.12f;
    b.shot("31-atrium");
    b.go(51.2f, 42.6f);
    b.go(50.2f, 45);
    b.go(49.4f, 48.5f);
    b.use(w.doors[w.door("reading")].pos + Vector3{0, 1.15f, 0});
    b.wait(1.6f);
    b.go(45.6f, 48.5f);
    b.check(g.roomKey() == "reading" && kReadingSaved(g), "قاعة القراءة تحفظ التقدم");
    g.player.yaw = 200 * DEG2RAD;
    b.shot("32-reading");
    read("aristotle", 46.3f, 49.0f);
    b.go(43.4f, 48.4f);
    read("binomial", 42.6f, 47.2f);
    read("taxon", 42.6f, 49.2f);
    read("genus", 42.6f, 51.4f);
    b.go(42.6f, 53.4f);
    read("linnaeus", 44.3f, 52.7f);
    read("ranks", 43.0f, 54.5f);
    b.check(g.progress.step == Q_ReadNames, "الشاشة لا تعمل قبل قراءة المحطات السبع");
    read("keytree", 45.6f, 54.5f);
    b.check(g.progress.step == Q_Levels, "قراءة محطات الدرس 2-1 تشغّل شاشة المستويات");
    b.go(45.6f, 53);
    b.go(42.7f, 52.9f);
    b.go(42.7f, 48.4f);
    b.go(44.2f, 48.2f);
    b.shoot(0, g.tilePos("levels", g.orderTile("levels", 5)), 0.5f);
    b.check(g.progressLine().rfind("0", 0) == 0, "المستوى قبل أوانه مرفوض");
    for (int i = 0; i < 8; i++) {
        b.shoot(i % 2, g.tilePos("levels", g.orderTile("levels", i)), 0.5f);
        if (i == 4) b.shot("33-levels");
    }
    b.check(g.progress.step == Q_Terms, "ترتيب مستويات التصنيف");
    b.go(42.7f, 48.4f);
    b.go(42.7f, 53);
    b.go(44.3f, 54);
    b.go(44.3f, 56);
    b.board("terms", Q_Shelf);
    b.check(w.doors[w.door("shelf")].target > 0.5f && g.monster.active(), "خزانة الكتب السرية تُفتح، ويظهر الوحش في الجناح");
    b.go(46.4f, 56.5f);
    b.wait(3);
    b.shot("34-secret-door");

    // المخزن
    b.go(48.8f, 56.7f);
    b.check(g.roomKey() == "stacks", "المرور من الباب السري إلى المخزن");
    b.go(52.5f, 57);
    b.go(52.6f, 63);
    look("35-stacks", 54.4f, 63.8f, 70);
    b.go(60.2f, 63.2f);
    b.use(w.marks["wheel3"] + w.mover("shelf3")->offset());
    b.wait(3.6f);
    b.check(w.mover("shelf3")->t > 0.99f && w.mover("shelf1")->t < 0.01f && g.progress.step == Q_Shelf, "العجلة الخطأ تفتح ممرًا آخر بلا قاطع");
    b.go(57.2f, 63.2f);
    b.use(w.marks["wheel1"] + w.mover("shelf1")->offset());
    b.wait(3.6f);
    b.check(w.mover("shelf1")->t > 0.99f, "عجلة الدب الكسلان تفتح ممره");
    b.shot("36-aisle");
    b.go(57.3f, 62);
    b.go(57.4f, 58.4f);
    b.face(w.marks["fuse"]);
    b.shot("37-fuse");
    b.use(w.marks["fuse"]);
    b.check(g.progress.step == Q_Lift, "أخذ قاطع المصعد");
    {
        // الكتل المتحركة لا تسحق من يقف بينها
        w.mover("shelf1")->target = 0;
        b.wait(4);
        b.check(w.mover("shelf1")->t > 0.2f && !w.blocked(g.player.box(g.player.pos, g.player.height)), "الرف المتحرك يتوقف قبل أن يصدم اللاعب");
        w.mover("shelf1")->target = 1;
        b.wait(3.5f);
    }
    b.go(57.3f, 63.2f);
    b.go(61.5f, 64.3f);
    b.go(65.6f, 62.6f);
    b.go(66.6f, 59);
    b.go(69.5f, 59);
    b.check(g.roomKey() == "spine", "الوصول إلى الممر الضيق");
    look("38-spine", 69.4f, 57.6f, 0);
    b.go(69.4f, 49.3f);
    b.use(w.doors[w.door("push")].pos + Vector3{0, 1.1f, 0});
    b.wait(1.2f);
    b.check(g.progress.push, "باب الدفع يفتح طريقًا مختصرًا");
    b.go(67.0f, 49.3f);
    b.go(65.0f, 48.9f);
    b.circuit("source3", "sink3", {-1, 0, 0}, Q_Badge, "39-lift-power");

    // المصعد والشرفة
    const Vector3 button = {67.5f, 1.24f, 53.46f};
    b.go(66.76f, 50.7f);
    b.go(66.76f, 52.6f);
    b.use(button + w.mover("lift")->offset());
    b.wait(3);
    b.shot("40-lift");
    b.wait(5);
    b.check(g.player.pos.y > 3.5f, "المصعد يرفع اللاعب إلى الشرفة");
    auto leap = [&](float from, float edge, float dir) {
        b.go(66.8f, from);
        Input run = fw;
        run.move.run = true;
        for (int i = 0; i < 240 && (g.player.pos.z - edge) * dir < 0; i++) { g.player.yaw = dir > 0 ? PI : 0; b.tick(run); }
        run.move.jump = true;
        b.tick(run);
        run.move.jump = false;
        b.tick(run, 42);
        b.wait(0.3f);
    };
    g.player.yaw = 0;
    b.go(66.8f, 50.4f);
    g.player.yaw = 0;
    g.player.pitch = -0.25f;
    b.shot("41-gap");
    leap(50.6f, 47.15f, -1);
    b.check(g.player.pos.y > 3.4f && g.player.pos.z < 44.2f, "الركض والقفز فوق الشرفة المكسورة");
    b.go(66.6f, 40.5f);
    b.go(62.5f, 40.4f);
    b.use(w.doors[w.door("records")].pos + Vector3{0, 1.15f, 0});
    b.wait(1.2f);
    b.go(62.5f, 37.2f);
    b.check(g.roomKey() == "records", "دخول مكتب السجلات");
    g.player.yaw = 300 * DEG2RAD;
    b.shot("42-records");
    read("fatherFile", 61.3f, 36.0f);
    b.use(w.marks["card2"]);
    b.check(g.progress.step == Q_Museum, "أخذ بطاقة الأب");
    b.go(62.4f, 36.4f);
    read("staffFile", 63.9f, 36.9f);
    read("tape", 65.7f, 36.6f);
    b.go(62.5f, 37);
    b.go(62.5f, 40.4f);
    b.go(66.6f, 40.5f);
    leap(40.6f, 43.65f, 1);
    b.check(g.player.pos.y > 3.4f && g.player.pos.z > 46.6f, "العودة فوق الفجوة");
    b.go(66.76f, 50.6f);
    b.go(66.76f, 52.6f);
    b.use(button + w.mover("lift")->offset());
    b.wait(7);
    b.check(g.player.pos.y < 0.2f, "المصعد ينزل باللاعب");
    b.go(66.76f, 50.4f);
    b.go(67.2f, 49.3f);
    b.go(69.5f, 49.2f);
    b.go(69.8f, 45);
    b.go(69.9f, 44.1f);
    b.use(w.marks["reader"]);
    b.check(g.progress.step == Q_ReadKinds, "بطاقة الأب تفتح المتحف");
    b.wait(3);
    b.go(69.9f, 42.3f);
    b.go(73.2f, 42.3f);
    b.check(g.roomKey() == "museum", "دخول المتحف");
    g.player.yaw = 100 * DEG2RAD;
    b.shot("43-museum");
    read("modern", 74.6f, 39.8f);
    b.go(74.6f, 43);
    read("archaea", 74.6f, 45.2f);
    read("bacteria", 77.4f, 45.8f);
    read("animals", 80.6f, 46.0f);
    read("protists", 85.2f, 45.8f);
    read("fungi", 88.4f, 45.2f);
    b.go(87.6f, 43.4f);
    read("plants", 89.0f, 43);
    read("virus", 88.4f, 39.9f);
    b.check(g.progress.step == Q_Kinds, "قراءة محطات الدرس 2-2 تبدأ فرز الممالك");
    b.go(87, 43.4f);
    b.go(86.9f, 48.6f);
    b.go(84.4f, 50.2f);
    b.go(81.3f, 50.3f);
    b.face({81.3f, 0.9f, 48.8f});
    b.shot("44-specimens");
    for (int j = 0; j < 6; j++) {
        const SortItem& it = g.lessons.sort[6 + j];
        const Vector3 at = w.marks["sortTable2"] + Vector3{-1.75f + j * 0.70f, 0.08f, j % 2 ? 0.08f : -0.08f};
        for (int pass = j ? 1 : 0; pass < 2; pass++) {
            b.shoot(0, at, 0.4f);
            if (g.hands.hand[0].carry < 0) { b.check(false, "لم تمسك اليد: " + it.name); break; }
            b.shoot(0, w.marks["kind" + std::to_string(pass ? it.bin : (it.bin + 1) % 6)] + Vector3{0, 0.14f, 0}, 0.7f);
            if (!pass) b.check(!g.sorted[6], "المملكة الخطأ ترد العينة إلى الطاولة");
        }
    }
    b.check(g.progress.step == Q_Parts, "العينات الست في ممالكها");
    g.player.yaw = 225 * DEG2RAD;
    b.shot("45-kingdoms");
    b.go(84.6f, 50.2f);
    b.go(86.9f, 47.5f);
    b.go(86.9f, 40.4f);
    b.go(81.5f, 39.8f);
    b.board("parts", Q_Vault);
    b.go(77.4f, 40);
    b.go(76.2f, 44);
    b.go(76.1f, 49.4f);
    b.go(79.2f, 51.5f);
    b.use(w.marks["vaultPad"]);
    b.check(g.modal == Game::Keypad, "لوحة المستودع تفتح");
    type("363");
    b.check(g.modal == Game::Keypad, "رمز خطأ مرفوض");
    b.shot("46-vault-code");
    type("364");
    b.check(g.modal == Game::None && g.progress.step == Q_Wet, "الرمز 364 يفتح المستودع");
    b.wait(4.5f);

    // المستودع
    b.go(81, 51.6f);
    b.go(81, 55.0f);
    b.check(g.roomKey() == "wet", "دخول المستودع");
    g.player.yaw = 185 * DEG2RAD;
    b.shot("47-wet");
    b.go(75.6f, 55.2f);
    read("keyTag", 75.0f, 55.3f);
    b.go(80.9f, 55.4f);
    b.go(80.9f, 59.2f);
    b.wait(2.5f);
    b.face({80.6f, 0.7f, 62.9f});
    b.shot("48-cloud");
    b.go(81.3f, 60.2f);
    b.go(81.1f, 62.5f);
    b.wait(1.4f);
    b.check(g.progress.said >> 48 & 1, "الغبار الأخضر يُسعل اللاعب");
    b.shot("48-spores");
    b.go(83.6f, 63.4f);
    b.go(86, 61.6f);
    b.go(86, 57.6f);
    b.go(91.9f, 57.5f);
    b.use(w.doors[w.door("hatch")].pos + Vector3{0, 0.45f, 0});
    b.wait(1.2f);
    {
        Input c = fw;
        c.move.crouch = true;
        for (int i = 0; i < 300 && g.player.pos.x < 93.9f; i++) { g.player.yaw = PI / 2; b.tick(c); }
        b.go(94, 55, false, true);
        g.player.yaw = 0;
        b.go(94, 52.0f, false, true);
        b.go(95.8f, 51.9f);
    }
    b.check(g.roomKey() == "quiz2" && g.progress.step == Q_Quiz2, "مجرى الخدمة يصل إلى غرفة التقويم");
    look("49-quiz-room", 96.2f, 51.4f, 15);
    b.go(97.0f, 46.6f);
    b.use(w.marks["quiz2"]);
    b.check(g.modal == Game::Test && g.quiz.chapter == 1, "يبدأ تقويم الفصل الثاني");
    for (int i = 0; g.modal == Game::Test && i < 20; i++) {
        const Question& k = g.lessons.chapters[1].questions[g.quiz.pick[g.quiz.at]];
        const auto& o = g.quiz.order[g.quiz.at];
        int right = 0;
        for (int j = 0; j < (int)o.size(); j++) if (o[j] == k.answer) right = j;
        Input in;
        in.ui.digit = (i == 1 || i == 4 ? (right + 1) % 4 : right) + 1;
        b.tick(in);
        if (i == 1) { b.tick(); b.check(w.alarm, "الخطأ يطلق الإنذار"); b.shot("50-question"); }
        b.wait(0.2f);
        b.tick(ok);
    }
    b.check(g.modal == Game::Report && g.quiz.right == g.lessons.chapters[1].count - 2 && g.progress.best2 == 80, "التقرير يحسب 8 من 10");
    b.shot("51-report");
    b.tick(ok);
    b.check(g.progress.step == Q_Run, "النجاح يفتح مخرج الطوارئ");
    b.wait(2.4f);

    // الهروب
    b.calm = false;
    auto dash = [&](float x, float z, bool crouch = false) {
        Input in = fw;
        in.move.run = !crouch;
        in.move.crouch = crouch;
        for (int i = 0; i < 600 && g.player.pos.z > z && g.dying <= 0; i++) { g.player.yaw = atan2f(x - g.player.pos.x, g.player.pos.z - z + 0.6f); b.tick(in); }
    };
    b.go(96.5f, 43);
    b.go(96.5f, 38);
    b.shot("52-escape");
    dash(96.6f, 34);
    b.check(g.monster.active(), "الوحش يسقط خلف اللاعب في ممر الهروب");
    b.face(g.monster.head());
    b.shot("53-behind");
    float gap = 99;
    dash(96.6f, 31.2f);
    { Input j = fw; j.move.run = j.move.jump = true; b.tick(j); }
    dash(96.6f, 23.0f);
    gap = std::min(gap, Vector3Distance(g.monster.pos, g.player.pos));
    dash(96.6f, 20.5f, true);
    gap = std::min(gap, Vector3Distance(g.monster.pos, g.player.pos));
    dash(96.4f, 10.2f);
    b.check(g.dying <= 0, "الركض والقفز والجلوس يكفي للنجاة");
    printf("  أقرب مسافة للوحش أثناء الهروب %.1f م، وعند البوابة %.1f م\n", gap, Vector3Distance(g.monster.pos, g.player.pos));
    b.shoot(0, w.marks["slabLever"] + Vector3{0, 0.18f, -0.24f}, 0.5f);
    b.check(g.progress.step == Q_Petal && g.dying <= 0, "الرافعة تسقط البوابة بين اللاعب والوحش");
    b.face({96.5f, 1.4f, 11.6f});
    b.shot("54-slab");
    b.wait(8);
    b.check(!g.monster.active() && g.dying <= 0, "الوحش يبقى خلف البوابة ثم يبتعد");
    look("55-gate3", 93, 7.8f, 270, 0.08f);
    b.go(89.6f, 7.8f);
    b.check(g.progress.step == Q_End, "الوصول إلى بوابة الجناح الثالث");
    b.wait(9);
    if (g.lessons.wings.count(3)) b.check(w.map == 3 && g.wing() == 3, "البوابة الثالثة تنقل إلى الجناح الثالث");
    else {
        b.check(g.modal == Game::Ending, "شاشة نهاية الجناح الثاني");
        b.shot("56-ending");
        b.tick(ok);
        b.check(g.state == Game::Title && w.wing() == 1, "العودة إلى القائمة");
    }

    // المتابعة من كل خطوة: مكان صحيح ووضع سليم
    int bad = 0;
    for (int q = Q_Palm; q <= Q_End; q++) for (int s : {5, 6, 7, 8, 9, 10}) {
        g.progress.step = q;
        g.progress.spawn = s;
        g.progress.notes = 0;
        g.setStep(q);
        g.resume();
        b.calm = true;
        b.tick({}, 6);
        Vector3 at;
        if (w.wing() != 2 || w.blocked(g.player.box(g.player.pos, g.player.height)) || g.player.pos.y < -0.1f || g.objective().empty() || !g.objectiveSpot(at)) { bad++; printf("  خطوة %d من غرفة %d\n", q, s); }
    }
    b.check(!bad, "المتابعة سليمة من كل خطوة وكل غرفة آمنة في الجناح الثاني");

    hunt(b);
}

// الوحش في الجناح الثاني: يطارد في القاعة، ولا يدخل قاعة القراءة
void hunt(Bot& b) {
    Game& g = b.g;
    World& w = g.world;
    b.calm = false;
    g.progress.spawn = 6;
    g.setStep(Q_Shelf);
    g.resume();
    g.player.place({57, 0, 51.4f}, 90);
    g.monster.spawn({63.5f, 0, 50.4f}, PI * 1.5f);
    g.light = true;
    b.tick({}, 20);
    for (int i = 0; i < 300 && g.monster.state != Monster::Chase; i++) b.tick();
    b.check(g.monster.state == Monster::Chase, "الوحش يطارد في القاعة الكبرى");
    for (int i = 0; i < 200 && Vector3Distance(g.monster.head(), g.player.eye()) > 4.6f; i++) { b.face(g.monster.head()); b.tick(); }
    b.shot("57-monster");
    for (int i = 0; i < 500 && g.dying <= 0; i++) b.tick();
    b.check(g.dying > 0, "يمسك بمن يقف مكانه");
    b.wait(0.45f);
    b.shot("58-caught");
    b.wait(3);
    b.check(g.roomKey() == "reading" && g.dying <= 0, "العودة إلى قاعة القراءة");
    g.monster.spawn({50.5f, 0, 48.5f}, PI * 1.5f);
    g.monster.attack();
    bool inside = false;
    for (int i = 0; i < 600; i++) { b.tick(); inside = inside || w.roomAt(g.monster.pos) == w.findRoom("reading"); }
    b.check(!inside && g.dying <= 0, "الغرفة الآمنة لا يدخلها الوحش");
    // صوت العجلة يجذبه، والاختباء في المخزن ينقذ
    g.player.place({57.2f, 0, 63.4f}, 0);
    g.monster.spawn({57, 0, 47.6f}, 0);
    g.monster.state = Monster::Listen;
    w.doors[w.door("reading")].target = 0;
    b.go(59.3f, 63.4f);
    b.use(w.marks["wheel2"] + w.mover("shelf2")->offset());
    bool drawn = false;
    for (int i = 0; i < 240; i++) { b.tick(); drawn = drawn || g.monster.state == Monster::Investigate || g.monster.state == Monster::Chase; }
    b.check(drawn, "صوت العجلة يجذب الوحش");
    // صورة جانبية للفطر على ظهره
    g.player.place({57, 0, 52.6f}, 0);
    g.monster.spawn({57.5f, 0, 49.2f}, PI * 1.5f);
    g.monster.state = Monster::Listen;
    b.tick({}, 8);
    b.face(g.monster.pos);
    b.shot("59-fungus");
    g.monster.despawn();
}

// ---------------------------------------------------------------- الأجنحة من الثالث: لاعب يقرأ قائمة المهام ويمشي وحده

bool follow(Bot& b, const std::vector<NavStep>& p, bool hurry = false, float near = 0.25f) {
    Game& g = b.g;
    World& w = g.world;
    if (p.empty()) return false;
    const int step0 = g.progress.step, map0 = w.map;
    size_t i = 0;
    float stuck = 0, best = 1e9f;
    for (int t = 0; t < 60 * 150 && i < p.size(); t++) {
        if (g.progress.step != step0 || w.map != map0 || g.dying > 0) return true;     // حدث شيء أثناء الطريق
        Vector3 q = p[i].pos;
        // جسم اللاعب أعرض قليلًا من نصف خلية، فنبتعد عن الجدار الملاصق
        for (int k = 0; k < 4; k++) { const float dx = k < 2 ? (k ? -1.0f : 1.0f) : 0, dz = k > 1 ? (k == 2 ? 1.0f : -1.0f) : 0; const Cell& c = w.cell(q.x + dx * 0.5f, q.z + dz * 0.5f); if (c.room < 0 || w.blocked({{q.x + dx * 0.3f - 0.02f, q.y + 0.4f, q.z + dz * 0.3f - 0.02f}, {q.x + dx * 0.3f + 0.02f, q.y + 0.8f, q.z + dz * 0.3f + 0.02f}})) { q.x -= dx * 0.07f; q.z -= dz * 0.07f; } }
        const float d = b.to(q.x, q.z);
        const bool last = i + 1 == p.size();
        if (d < (last ? near : 0.32f) && g.player.pos.y > q.y - 0.5f) { i++; best = 1e9f; stuck = 0; continue; }
        if (d < best - 0.02f) { best = d; stuck = 0; } else if ((stuck += kDt) > 4) { printf("  علق عند (%.1f %.1f %.1f) نحو (%.1f %.1f %.1f)\n", g.player.pos.x, g.player.pos.y, g.player.pos.z, q.x, q.y, q.z); return false; }
        if (g.player.pos.y < q.y - 1.6f && !p[i].jump) return false;            // سقط: نعيد حساب الطريق
        // باب يُفتح باليد
        if (p[i].door >= 0) {
            const Door& o = w.doors[p[i].door];
            if (!o.locked && o.target < 0.5f && Vector3Distance(o.pos, g.player.pos) < 1.9f) { b.use(o.pos + Vector3{0, std::min(1.15f, o.h * 0.5f), 0}); b.wait(1.0f); stuck = 0; continue; }
            if (o.target > 0.5f && o.open < 0.95f && Vector3Distance(o.pos, g.player.pos) < 1.4f) { b.tick(); stuck = 0; continue; }
        }
        // ننتظر انطفاء الأشعة قبل دخول منطقتها
        bool hold = false;
        for (const World::Zone& z : w.zones) if (!g.doneBefore(z.until)) {
            auto in = [&](Vector3 a, float m) { return a.x > z.box.min.x - m && a.x < z.box.max.x + m && a.z > z.box.min.z - m && a.z < z.box.max.z + m && fabsf(a.y - z.box.min.y) < 2; };
            const float phase = fmodf(g.clock() + z.phase, z.period);
            if (in(q, 0.35f) && !in(g.player.pos, 0.3f) && !(phase > z.on + 0.02f && phase < z.on + 0.35f)) hold = true;
        }
        if (hold) { b.tick(); stuck = 0; continue; }
        Input in;
        in.move.forward = 1;
        bool pit = false, soon = false;
        for (size_t k = i; k < std::min(p.size(), i + 5); k++) { if (p[k].jump && k && hypotf(p[k].pos.x - p[k - 1].pos.x, p[k].pos.z - p[k - 1].pos.z) > 0.9f) { pit = true; soon = soon || k == i; } }
        in.move.crouch = p[i].crouch || (i + 1 < p.size() && p[i + 1].crouch) || (i && p[i - 1].crouch);
        in.move.run = (pit || hurry) && !in.move.crouch;
        if (p[i].jump && g.player.grounded) {
            if (soon) { const Vector3 e = p[i - 1].pos; const float len = hypotf(q.x - e.x, q.z - e.z); in.move.jump = d < len - 0.02f; }
            else in.move.jump = d < 0.8f;
        }
        g.player.yaw = atan2f(q.x - g.player.pos.x, -(q.z - g.player.pos.z));
        g.player.pitch = 0;
        b.tick(in);
    }
    b.tick({}, 6);
    return i >= p.size();
}
bool reach(Bot& b, const std::function<std::vector<NavStep>()>& plan, bool hurry, float near) {
    for (int k = 0; k < 8; k++) if (follow(b, plan(), hurry, near)) return true;
    return false;
}

void wingRun(Bot& b, int n) {
    Game& g = b.g;
    World& w = g.world;
    Input ok;
    ok.ui.ok = true;
    b.calm = true;
    if (w.map != n) { g.progress = {}; g.state = Game::Play; g.modal = Game::None; g.goToWing(n); }
    b.wait(1);
    b.check(w.map == n && g.player.pos.y > -0.2f && !w.blocked(g.player.box(g.player.pos, g.player.height)), "بداية الجناح " + std::to_string(n));
    if (const char* from = getenv("MASNA_STEP")) {      // يبدأ الاختبار من مهمة بعينها
        g.setStep(n * 100 + atoi(from));
        g.resume();
        for (size_t k = 0; k < w.spawns.size(); k++) if (const char* r = getenv("MASNA_ROOM"); r && w.spawns[k].room == r) { g.progress.spawn = (int)k; g.placeAtSpawn(); }
        g.state = Game::Play;
        b.wait(1);
    }
    const std::string pre = "w" + std::to_string(n) + "-";
    char name[64];
    int lastStep = -1, tries = 0;
    while (w.map == n && g.modal != Game::Ending) {
        const Task* tp = g.task();
        if (!tp) { b.check(false, "لا توجد مهمة"); break; }
        const Task t = *tp;
        const int step = g.progress.step;
        tries = step == lastStep ? tries + 1 : 0;
        lastStep = step;
        if (tries > 14) { b.check(false, "تعذرت المهمة: " + t.text + "  " + g.progressLine()); break; }
        Vector3 spot;
        if (!tries && t.kind != "fight" && !g.target(spot) && g.roomKey() != t.mark) b.check(false, "لا علامة للمهمة: " + t.text);
        auto near = [&](Vector3 at, float lo, float hi) {
            return reach(b, [&] { return g.nav.stand(w, g.player.pos, at, lo, hi); });
        };
        auto dead = [&] { if (g.dying > 0) { b.wait(4); return true; } return false; };
        bool fine = true;
        if (t.kind == "read") {
            for (const std::string& k : t.keys) if (!g.known(g.lessons.note(k))) {
                const Vector3 at = w.marks[k];
                fine = near(at, 0.75f, 2.0f);
                if (g.progress.step != step || dead()) break;
                b.use(at);
                b.check(g.modal == Game::Reading && g.lessons.notes[g.page].key == k, "قراءة محطة: " + k);
                b.wait(0.3f);
                if (k == t.keys[0]) b.shot(pre + "note-" + k);
                Input in;
                in.use = true;
                b.tick(in);
                b.tick();
                break;
            }
        } else if (t.kind == "board" || t.kind == "order") {
            const World::Screen& s = w.screens[w.screen(t.mark)];
            const Vector3 c = s.center + Vector3{sinf(s.yaw), 0, cosf(s.yaw)} * (3.2f - 0.4f * (tries % 4));
            fine = reach(b, [&] { return g.nav.path(w, g.player.pos, c); });
            if (t.kind == "board") {
                const int m = (int)g.wingData()->boards.at(t.mark).pairs.size();
                for (int i = 0; i < m && g.progress.step == step; i++) {
                    b.shoot(0, g.tilePos(t.mark, g.tileOf(t.mark, true, i)), 0.5f);
                    b.shoot(1, g.tilePos(t.mark, g.tileOf(t.mark, false, i)), 0.5f);
                    if (i == m / 2) b.shot(pre + "board-" + t.mark);
                }
            } else {
                const int m = (int)g.wingData()->orders.at(t.mark).steps.size();
                for (int i = 0; i < m && g.progress.step == step; i++) { b.shoot(i % 2, g.tilePos(t.mark, g.orderTile(t.mark, i)), 0.5f); if (i == m / 2) b.shot(pre + "order-" + t.mark); }
            }
        } else if (t.kind == "sort") {
            fine = near(w.marks["sortTable"], 1.0f, 2.4f);
            if (!tries) { b.face(w.marks["sortTable"]); b.shot(pre + "sort"); }
            for (size_t i = 0; i < g.lessons.sort.size() && g.progress.step == step; i++) if (g.lessons.sort[i].wing == n && !g.sorted[i]) {
                b.shoot(0, g.itemPos((int)i), 0.4f);
                if (g.hands.hand[0].carry < 0) { b.check(false, "لم تمسك اليد: " + g.lessons.sort[i].name); break; }
                const Vector3 to = w.marks["bin" + std::to_string(g.lessons.sort[i].bin)] + Vector3{0, 0.14f, 0};
                if (w.raycast(g.player.eye(), Vector3Normalize(to - g.player.eye()), Vector3Distance(to, g.player.eye()) - 0.5f, World::RayHands).hit) near(to, 1.0f, 3.0f);
                b.shoot(0, to, 0.7f);
                break;
            }
        } else if (t.kind == "code") {
            const Vector3 at = w.marks[t.mark];
            fine = near(at, 0.6f, 1.8f);
            if (dead()) continue;
            b.use(at);
            if (g.modal != Game::Keypad) { b.check(false, "لوحة الرمز لم تفتح"); continue; }
            b.shot(pre + "code");
            for (char ch : t.answer) { Input in; in.ui.digit = ch - '0'; b.tick(in); b.wait(0.1f); }
            b.tick(ok);
            b.wait(0.4f);
            if (g.modal == Game::Keypad) { Input esc; esc.pause = true; b.tick(esc); }
        } else if (t.kind == "lever" || t.kind == "chain" || t.kind == "palm") {
            Gadget* pick = nullptr;
            const auto ids = g.taskGadgets();
            if (t.kind == "chain") pick = g.gadgets.find(ids[g.chainNext()]);
            else for (int id : ids) if (g.gadgets.find(id)->target < 0.5f) { pick = g.gadgets.find(id); break; }
            if (pick) {
                const Vector3 face = {sinf(pick->yaw), 0, cosf(pick->yaw)}, at = pick->pos + face * 0.2f + Vector3{0, t.kind == "palm" ? 0.0f : 0.15f, 0};
                fine = near(at, 0.8f, 3.4f);
                if (dead()) continue;
                b.shoot(0, at, 0.5f);
            }
        } else if (t.kind == "power") {
            const Vector3 a0 = w.marks[t.mark + "A"], c0 = w.marks[t.mark + "B"];
            const float ya = w.yaws[t.mark + "A"] * DEG2RAD, yc = w.yaws[t.mark + "B"] * DEG2RAD;
            const Vector3 a = a0 + Vector3{sinf(ya), 0, cosf(ya)} * 0.3f, c = c0 + Vector3{sinf(yc), 0, cosf(yc)} * 0.3f;
            fine = near((a + c) * 0.5f + Vector3{sinf(ya), 0, cosf(ya)} * (0.4f + 0.7f * (float)(tries % 4)), 0.4f, 2.6f);
            b.face(a); b.tick(); b.face(a);
            Input in;
            in.hand[0] = in.handHeld[0] = true;
            b.tick(in, 40);
            in.hand[0] = false;
            b.face(c); b.tick(in); b.face(c);
            in.hand[1] = in.handHeld[1] = true;
            b.tick(in, 110);
            b.wait(0.6f);
        } else if (t.kind == "take" || t.kind == "use") {
            const Vector3 at = w.marks[t.mark];
            fine = near(at, 0.5f, 1.9f);
            if (dead()) continue;
            b.use(at);
        } else if (t.kind == "reach") {
            Vector3 at = w.marks.count(t.mark) ? w.marks[t.mark] : Vector3{};
            if (!w.marks.count(t.mark)) { const Room& r = w.rooms[w.findRoom(t.mark)]; at = {(r.x0 + r.x1) / 2, r.floor, (r.z0 + r.z1) / 2}; }
            fine = reach(b, [&] { return g.nav.path(w, g.player.pos, at); });
        } else if (t.kind == "quiz") {
            fine = near(w.marks["quiz"], 0.7f, 2.3f);
            b.use(w.marks["quiz"]);
            if (g.modal != Game::Test) { b.check(false, "لم يبدأ التقويم"); continue; }
            const Chapter& ch = g.lessons.chapters[g.quiz.chapter];
            b.check(g.quiz.chapter == n - 1, "تقويم الفصل " + std::to_string(n));
            for (int i = 0; g.modal == Game::Test && i < 40; i++) {
                const Question& k = ch.questions[g.quiz.pick[g.quiz.at]];
                const auto& o = g.quiz.order[g.quiz.at];
                int right = 0;
                for (int j = 0; j < (int)o.size(); j++) if (o[j] == k.answer) right = j;
                Input in;
                in.ui.digit = (i == 1 ? (right + 1) % 4 : right) + 1;
                b.tick(in);
                if (i == 1) { b.tick(); b.check(w.alarm, "الخطأ يطلق الإنذار"); b.shot(pre + "question"); }
                b.wait(0.2f);
                b.tick(ok);
            }
            b.check(g.modal == Game::Report && g.quiz.right == ch.count - 1, "التقرير يحسب خطأ واحدًا");
            b.shot(pre + "report");
            b.tick(ok);
            b.wait(1);
        } else if (t.kind == "chase") {
            b.calm = false;
            const Room& r = w.rooms[w.findRoom(t.keys[0])];
            const Vector3 burst = w.marks[t.keys[1]], end = {(w.rooms[w.findRoom(t.mark)].x0 + w.rooms[w.findRoom(t.mark)].x1) / 2, 0, (w.rooms[w.findRoom(t.mark)].z0 + w.rooms[w.findRoom(t.mark)].z1) / 2};
            (void)r;
            float close = 99;
            reach(b, [&] { auto p = g.nav.path(w, g.player.pos, end); for (size_t k = 0; k < p.size(); k++) if (w.rooms[w.roomAt(p[k].pos)].key == t.keys[0] && Vector3Distance({p[k].pos.x, 0, p[k].pos.z}, {burst.x, 0, burst.z}) > 4.4f) { p.resize(k + 1); break; } return p; });
            for (int k = 0; k < 90 && !g.monster.active(); k++) b.tick();
            b.check(g.monster.active(), "الوحش يندفع خلف اللاعب");
            b.face(g.monster.active() ? g.monster.head() : burst);
            b.shot(pre + "chase");
            reach(b, [&] { return g.nav.path(w, g.player.pos, end); }, true);
            if (g.monster.active()) close = Vector3Distance(g.monster.pos, g.player.pos);
            b.check(g.dying <= 0 && g.progress.step != step, "النجاة من المطاردة");
            (void)close;
            if (dead()) continue;
            b.calm = true;
        } else if (t.kind == "hold") {
            const Room& r = w.rooms[w.findRoom(t.mark)];
            b.calm = false;
            if (g.roomKey() != t.mark) reach(b, [&] { return g.nav.path(w, g.player.pos, {(r.x0 + r.x1) / 2, r.floor, (r.z0 + r.z1) / 2}); });
            if (w.marks.count("holdSee")) b.go(w.marks["holdSee"].x, w.marks["holdSee"].z);
            b.wait(t.time * 0.3f);
            if (w.marks.count("holdDoor")) b.face(w.marks["holdDoor"]);
            b.tick();
            b.check(g.monster.active() && g.dying <= 0, "الوحش عند الحاجز واللاعب في أمان");
            b.shot(pre + "hold");
            b.wait(t.time * 0.5f + 1);
            b.calm = true;
        } else if (t.kind == "fight") {
            b.calm = false;
            if (g.roomKey() != t.mark) { const Room& r = w.rooms[w.findRoom(t.mark)]; reach(b, [&] { return g.nav.path(w, g.player.pos, {(r.x0 + r.x1) / 2, r.floor, (r.z0 + r.z1) / 2}); }); }
            for (int i = 0; i < 60 * 20 && g.progress.step == step && g.dying <= 0; i++) {
                Input in;
                if (!g.hands.drawn && i % 30 == 10) in.sword = true;
                if (g.monster.active()) { const Vector3 h = g.monster.head(); b.face(h); in.hand[1] = Vector3Distance(h, g.player.eye()) < 3.4f && i % 4 == 0; }
                b.tick(in);
                if (i == 150) b.shot(pre + "fight");
            }
            if (dead()) continue;
            b.check(g.progress.step != step, "السيف يصعق الوحش");
            g.monster.stun(3);
            b.wait(1);
            b.calm = true;
        } else specialTask(b, t, tries);
        if (!fine && g.progress.step == step && tries == 3) { snprintf(name, sizeof name, "  طريق صعب إلى المهمة %d", step); puts(name); }
        if (g.progress.step != step) { b.check(true, "مهمة " + std::to_string(step % 100) + ": " + t.text); if (w.map == n) b.wait(1.2f); }
    }
    b.check(g.lessons.wings.count(n + 1) ? w.map == n + 1 : g.modal == Game::Ending, "اكتمل الجناح " + std::to_string(n));
    if (g.modal == Game::Ending) { b.shot(pre + "ending"); b.tick(ok); }

    // المتابعة من كل مهمة ومن كل غرفة حفظ
    int bad = 0;
    g.progress.step = n * 100;
    const int count = (int)g.lessons.wings.at(n).tasks.size();
    g.state = Game::Play;
    for (int q = 0; q < count; q++) {
        g.progress.spawn = 0;
        g.setStep(n * 100 + q);
        g.resume();
        if (g.progress.step != n * 100 + q) { bad++; printf("  المتابعة لم تعد إلى الخطوة %d\n", q); continue; }
        for (int s = 0; s < (int)w.spawns.size(); s++) {
            g.progress.spawn = s;
            g.placeAtSpawn();
            g.state = Game::Play;
            b.tick({}, 4);
            if (g.progress.step != n * 100 + q) { g.setStep(n * 100 + q); g.resume(); }
            if (w.map != n || w.blocked(g.player.box(g.player.pos, g.player.height)) || g.player.pos.y < w.spawns[s].pos.y - 0.2f) { bad++; printf("  خطوة %d من %s غير سليمة\n", q, w.spawns[s].room.c_str()); }
        }
    }
    b.check(!bad, "المتابعة سليمة من كل خطوة وكل غرفة حفظ في الجناح " + std::to_string(n));
    // الوحش يصل إلى اللاعب في غرفة يتجول فيها، ويمسك بمن لا يتحرك
    b.calm = false;
    int hunt = -1;
    for (int q = 0; q < count; q++) if (g.lessons.wings.at(n).tasks[q].hunt) hunt = q;
    if (hunt >= 0 && !w.lairs.empty()) {
        g.progress.spawn = 0;
        g.setStep(n * 100 + hunt);
        g.resume();
        g.state = Game::Play;
        const Vector3 l = w.lairs[0];
        const auto p = g.nav.stand(w, l, l + Vector3{0, 1.2f, 0}, 5, 7);
        if (!p.empty()) {
            g.player.place(p.back().pos, 0);
            g.monster.spawn({l.x, 0, l.z}, 0);
            g.monster.attack();
            b.face(l + Vector3{0, 1.4f, 0});
            for (int i = 0; i < 40; i++) { b.face(g.monster.head()); b.tick(); }
            b.shot(pre + "monster");
            for (int i = 0; i < 900 && g.dying <= 0; i++) b.tick();
            b.check(g.dying > 0, "الوحش يمسك بمن يقف مكانه في الجناح " + std::to_string(n));
            b.wait(4);
        }
    }
    b.calm = true;
    wingShots(b, n);
}

// لقطات واسعة من كل غرفة، وزمن رسم الإطار فيها
void wingShots(Bot& b, int n) {
    Game& g = b.g;
    World& w = g.world;
    b.calm = true;
    const int count = (int)g.lessons.wings.at(n).tasks.size();
    if (w.map != n) { g.progress = {}; g.state = Game::Play; g.modal = Game::None; g.goToWing(n); }
    g.progress.spawn = 0;
    g.setStep(n * 100 + count - 1);
    g.resume();
    g.state = Game::Play;
    g.modal = Game::None;
    std::string row;
    float worst = 0;
    for (size_t i = 0; i < w.rooms.size(); i++) {
        const Room& r = w.rooms[i];
        const Vector3 mid = {(r.x0 + r.x1) / 2, r.floor + 1.3f, (r.z0 + r.z1) / 2};
        for (int side = 0; side < (r.x1 - r.x0 > 12 && r.z1 - r.z0 > 10 ? 2 : 1); side++) {
            const Vector3 corner = side ? Vector3{r.x1 - 1.3f, r.floor + 1, r.z1 - 1.3f} : Vector3{r.x0 + 1.3f, r.floor + 1, r.z0 + 1.3f};
            const auto p = g.nav.stand(w, w.spawns[0].pos, corner, 0, 3.5f);
            Vector3 at = corner;
            if (!p.empty() && w.roomAt(p.back().pos) == (int)i) at = p.back().pos; else at.y = w.cell(at.x, at.z).floor;
            g.player.place(at, 0);
            g.world.settle();
            b.tick({}, 20);
            g.modal = Game::None;
            b.face(mid);
            g.blind = false;
            glFinish();
            const auto t0 = std::chrono::steady_clock::now();
            b.tick({}, 20);
            glFinish();
            const float ms = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count() / 20;
            worst = std::max(worst, ms);
            if (ms > 14) printf("  %s: %.1f\n", r.key.c_str(), ms);
            b.shot("w" + std::to_string(n) + "-room-" + r.key + (side ? "-b" : ""));
            g.blind = true;
        }
    }
    // زوايا مختارة: العلامة viewN مكان اللاعب، وviewN@ ما ينظر إليه
    for (int k = 1; k < 9; k++) {
        const std::string v = "view" + std::to_string(k);
        if (!w.marks.count(v)) continue;
        g.player.place(w.marks[v], 0);
        b.tick({}, 20);
        b.face(w.marks[v + "@"]);
        g.blind = false;
        b.tick({}, 20);
        b.shot("w" + std::to_string(n) + "-" + v);
        g.blind = true;
    }
    // الوحش كما تطور في هذا الجناح: من الأمام ومن الجنب
    {
        const Vector3 c = w.spawns[0].pos;
        const float yaw = w.spawns[0].yaw * DEG2RAD;
        const Vector3 d = {sinf(yaw), 0, -cosf(yaw)};
        g.player.place(c, w.spawns[0].yaw);
        for (int side = 0; side < 2; side++) {
            g.world.map = 0;      // حتى لا يخفيه اللاعب الآلي
            b.calm = false;
            const Vector3 at = c + d * 3.3f + Vector3{0, 1.22f, 0};
            g.monster.pose(at, (side ? w.spawns[0].yaw + 78 : w.spawns[0].yaw + 180) * DEG2RAD, false);
            for (int i = 0; i < 50; i++) { g.monster.script(at, side ? at + Vector3{d.z, 0, -d.x} * 4 : c + Vector3{0, 1.5f, 0}); g.monster.pos = at; g.world.map = n; b.face(at); b.tick(); }
            b.shot("w" + std::to_string(n) + "-beast" + (side ? "-side" : ""));
            g.monster.despawn();
        }
        g.world.map = n;
        b.calm = true;
    }
    printf("  الجناح %d: أبطأ غرفة %.1f ملي ثانية للإطار (1920x1080، جودة عالية)\n", n, worst);
    b.check(worst < 24, "سرعة الرسم مقبولة في الجناح " + std::to_string(n));
}
}  // namespace

// كم مرة ينجو اللاعب من الممرين الجنوبي والشمالي والوحش طليق؟ خمس طرق للعب، بالضبط القديم والجديد
void corridorOdds(Bot& b) {
    Game& g = b.g;
    const char* names[5] = {"مشي والكشاف مضاء", "مشي والكشاف مطفأ", "جلوس والكشاف مطفأ", "ركض", "متردد يتوقف وينظر"};
    struct Way { float x, z; int how; };                 // 1 جلوس إلزامي، 2 قفزة الحفرة، 3 قفزة الحاجز
    const Way way[] = {{11.5f, 27.8f, 0}, {15.6f, 28.2f, 0}, {18.9f, 28.2f, 1}, {21.5f, 28.0f, 0}, {21.5f, 23.0f, 0}, {21.5f, 13.6f, 2}, {21.5f, 10.0f, 0}, {21.8f, 6.6f, 0}, {26, 7.1f, 0}, {29.6f, 6.3f, 0}, {33.0f, 6.3f, 3}, {34.5f, 5.8f, 0}};
    const int count = sizeof way / sizeof *way;
    b.calm = false;
    g.blind = true;
    World& w = g.world;
    bool saw = false, hides = false, hid = false;
    auto leg = [&](int i, int mode) {
        for (int t = 0; t < 60 * 18 && g.dying <= 0; t++) {
            if (hypotf(way[i].x - g.player.pos.x, way[i].z - g.player.pos.z) < 0.45f) return true;
            const bool hot = g.monster.state == Monster::Chase;
            saw = saw || hot;
            if (hot && hides && !hid) {                  // يركض إلى خزانة قريبة في الممر نفسه، ويختبئ حتى يهدأ الوحش
                int best = -1;
                float d = 10;
                for (int h = 0; h < (int)w.hides.size(); h++) {
                    const Vector3 q = w.doors[w.hides[h].door].pos;
                    const float l = hypotf(q.x - g.player.pos.x, q.z - g.player.pos.z);
                    if (w.roomAt(q + Vector3{sinf(w.hides[h].yaw), 0.5f, cosf(w.hides[h].yaw)} * 0.8f) == w.roomAt(g.player.pos + Vector3{0, 0.5f, 0}) && l < d && l < hypotf(q.x - g.monster.pos.x, q.z - g.monster.pos.z)) { d = l; best = h; }
                }
                if (best >= 0) {
                    hid = true;
                    const Vector3 q = w.doors[w.hides[best].door].pos + Vector3{sinf(w.hides[best].yaw), 0, cosf(w.hides[best].yaw)} * 0.8f;
                    for (int s = 0; s < 240 && g.dying <= 0 && hypotf(q.x - g.player.pos.x, q.z - g.player.pos.z) > 0.4f; s++) { Input r; r.move.forward = 1; r.move.run = true; g.player.yaw = atan2f(q.x - g.player.pos.x, -(q.z - g.player.pos.z)); b.tick(r); }
                    if (g.dying > 0) return false;
                    Input c; c.hide = true;
                    b.tick(c);
                    if (g.hiding >= 0) {
                        for (int s = 0; s < 60 * 45 && g.dying <= 0 && (s < 120 || g.monster.state == Monster::Chase || g.monster.state == Monster::Search || Vector3Distance(g.monster.pos, g.player.pos) < 6); s++) b.tick();
                        if (g.dying > 0) return false;
                        b.tick(c);
                        b.wait(0.5f);
                    }
                    t = 0;
                    continue;
                }
            }
            Input in;
            in.move.forward = 1;
            in.move.crouch = way[i].how == 1 || (mode == 2 && way[i].how < 2 && !hot);
            in.move.run = !in.move.crouch && (way[i].how >= 2 || mode == 3 || hot);
            in.move.jump = way[i].how == 2 && g.player.pos.z < 18.45f && g.player.pos.z > 18.2f;
            if (way[i].how == 3 && g.player.pos.x > 30.7f && g.player.pos.x < 31.2f) in.move.jump = true;
            g.player.yaw = atan2f(way[i].x - g.player.pos.x, -(way[i].z - g.player.pos.z));
            g.player.pitch = 0;
            b.tick(in);
        }
        return false;
    };
    auto start = [&](int k) {
        g.progress = {};
        g.state = Game::Play;
        g.modal = Game::None;
        g.progress.spawn = 2;
        g.setStep(Q_North);
        g.placeAtSpawn();
        b.wait(0.3f + 0.4f * k);
        saw = hid = false;
    };
    b.calm = true;
    start(0);
    for (int i = 0; i < count; i++) if (!leg(i, 0)) { printf("الطريق مسدود عند النقطة %d، الموضع %.1f %.1f %.1f\n", i, g.player.pos.x, g.player.pos.y, g.player.pos.z); return; }
    printf("الطريق سليم بلا وحش\n");
    b.calm = false;
    for (float ease : {0.0f}) for (int style = 0; style < 6; style++) {
        const int n = 12, mode = style % 3 == 2 ? 4 : style % 3 * 2;      // مشي، جلوس، متردد
        hides = style >= 3;
        int alive = 0, stuck = 0, seen = 0, where[16] = {};
        for (int k = 0; k < n; k++) {
            start(k);
            g.falls_ = 0;
            g.mercy();
            if (ease > 0) g.monster.ease = ease;
            g.light = mode != 1 && mode != 2;
            bool ok = true;
            for (int i = 0; i < count && ok && g.dying <= 0; i++) {
                if (mode == 4 && i % 2) for (int q = 0; q < 180 && g.dying <= 0 && g.monster.state != Monster::Chase; q++) { Input in; in.move.lookX = 0.035f; b.tick(in); }
                ok = leg(i, mode);
                if (g.dying > 0) where[i]++;
            }
            if (g.dying > 0) ; else if (ok) alive++; else stuck++;
            seen += saw;
        }
        printf("%s، %s%s: نجا %d من %d، علق %d، رآه %d، الإمساك عند", ease > 0 ? "القديم" : "الجديد", names[mode], hides ? " ويختبئ" : "", alive, n, stuck, seen);
        for (int i = 0; i < count; i++) printf(" %d", where[i]);
        puts("");
        fflush(stdout);
    }
}

static void film(Bot& b) {
    Game& g = b.g;
    // البداية: يلعب الاختبار المشهد كما يلعبه اللاعب
    g.newGame();
    {   // من حفظ الأزرار القديمة ينتقل إلى الجديدة مرة واحدة، ومن بدّلها بنفسه بعد ذلك تبقى له
        const Settings mine = g.settings;
        Settings s;
        b.check(s.keys[A_Use] == KEY_E && s.keys[A_Light] == KEY_Q, "التفاعل E والكشاف Q");
        Save::storeSettings(mine);
        const std::string file = Save::directory() + "/settings.txt";
        std::ofstream(file) << "key_light=" << (int)KEY_E << "\nkey_use=" << (int)KEY_Q << "\n";
        Settings old;
        Save::loadSettings(old);
        const bool moved = old.keys[A_Use] == KEY_E && old.keys[A_Light] == KEY_Q;
        std::swap(old.keys[A_Use], old.keys[A_Light]);
        Save::storeSettings(old);
        Settings again;
        Save::loadSettings(again);
        b.check(moved && again.keys[A_Use] == KEY_Q && again.keys[A_Light] == KEY_E, "الإعدادات المحفوظة قديمًا تنتقل إلى الزرين الجديدين مرة واحدة");
        Save::storeSettings(mine);
    }
    b.check(g.state == Game::Film, "اللعبة الجديدة تبدأ بالمشهد الافتتاحي");
    const int spoke = g.teacher->spoken;
    int n = 0;
    auto shot = [&] { char s[32]; snprintf(s, sizeof s, "film-%02d", ++n); b.shot(s); };
    auto until = [&](const std::string& what, const std::function<bool()>& ok, float most = 20) {
        for (int i = 0; i < most * 60 && !ok(); i++) b.tick();
        b.check(ok(), "المشهد: " + what);
    };
    Input press;
    press.use = true;
    auto label = [&](const char* s) { return g.filmLabel() == s; };
    auto need = [&](const char* text, float most) {
        for (int i = 0; i < most * 60 && !label(text); i++) b.tick();
        b.check(label(text), std::string("المشهد يطلب: اضغط E ") + text);
        shot();
    };
    b.wait(2.2f); shot();
    need("لقراءة الرسالة", 8);
    {   // الإيقاف المؤقت يعود إلى المشهد نفسه
        Input p; p.pause = true;
        b.tick(p); b.tick({}, 3);
        const bool paused = g.state == Game::Paused;
        b.tick(p); b.tick({}, 2);
        b.check(paused && g.state == Game::Film && g.filmScene() == Game::Desk, "المشهد يتوقف ثم يُكمل من مكانه");
    }
    b.tick(press); b.wait(4.4f); shot();
    need("لأخذ الكشاف", 10);
    b.tick(press); b.wait(0.24f); shot();
    need("لفتح الباب", 8);
    b.tick(press); b.wait(0.24f); shot(); b.wait(1.0f); shot();
    until("فتح الباب ينقله إلى المصنع", [&] { return g.filmScene() == Game::Outside && g.filmTime() > 1.0f; }, 4); shot();
    b.wait(3.2f); shot();
    need("لقراءة الرسالة", 20);
    b.tick(press); b.wait(1.4f); shot();
    until("يدخل وحده", [&] { return g.filmScene() == Game::Hall && g.filmTime() > 3.6f; }); shot();
    b.wait(4.6f); shot();
    until("يظهر الوحش على السقف", [&] { return g.filmScene() == Game::Scare && g.filmTime() > 2.7f; }, 30); shot();
    need("لأخذ القفازين", 8);
    until("من لا يضغط يُمسك", [&] { return g.filmCaught() == 1; }, 12);
    b.wait(0.4f);
    need("لأخذ القفازين", 8);
    b.tick(press);
    b.wait(0.45f); shot(); b.wait(0.30f); shot();
    until("يقفز الوحش أمامه", [&] { return g.monster.pos.x < 18; }, 5); shot();
    b.wait(1.9f); shot(); b.wait(1.2f); shot();
    need("لإغلاق الباب", 10);
    b.tick(press); b.wait(0.24f); shot();
    until("ينجو خلف الباب الأخضر", [&] { return g.filmScene() == Game::Safe; }, 5); b.wait(0.9f); shot();
    need("لارتداء القفازين", 8); b.wait(0.6f); shot();
    b.tick(press);
    for (int i = 0; i < 60 * 6 && g.state == Game::Film; i++) b.tick();
    b.check(g.teacher->spoken - spoke >= 3 && g.filmCaught() == 1, "المشهد يكتمل ويقول فيه الأستاذ جمله الثلاث");
    b.check(g.state == Game::Play && g.roomKey() == "start" && !g.world.outdoors && !g.monster.active(), "بعد المشهد يبدأ اللعب من غرفة التجهيز");
}

// المطاردة والإمساك في الممرات بعد تخطي المشهد
static void chase(Bot& b) {
    Game& g = b.g;
    // الوحش: يطارد، ويمسك، ويعود اللاعب إلى الغرفة الآمنة
    g.newGame();
    b.wait(1);
    Input skip;
    skip.ui.ok = true;
    b.tick(skip);
    b.check(g.state == Game::Play, "تخطي المشهد الافتتاحي");
    g.progress.spawn = 2;
    g.setStep(Q_North);
    g.resume();
    b.check(g.roomKey() == "library" && g.hands.wearing && g.progress.step == Q_North, "الحفظ والمتابعة");
    b.calm = false;
    g.player.place({24, 0, 28}, 90);
    g.monster.spawn({32, 0, 28}, PI * 1.5f);
    b.tick({}, 5);
    // قد يفسح الطريق مرة بحسب الصعوبة قبل أن يراه، ولا يعيدها قبل ثانيتين ونصف
    for (int i = 1; i < 240 && g.monster.state != Monster::Chase; i++) { if (i % 60 == 0) g.monster.spawn({32, 0, 28}, PI * 1.5f); b.tick(); }
    b.check(g.monster.state == Monster::Chase, "الوحش يرى اللاعب ويطارده");
    bool pictured = false;
    for (int i = 0; i < 400 && g.dying <= 0; i++) {
        b.tick();
        if (!pictured && Vector3Distance(g.monster.head(), g.player.eye()) < 6.5f) { b.face(g.monster.head()); b.shot("27-chase"); pictured = true; }
    }
    b.check(g.dying > 0, "الوحش يمسك بمن يقف مكانه");
    b.wait(0.45f);
    b.shot("28-jumpscare");
    b.wait(3);
    b.check(g.dying <= 0 && g.roomKey() == "library" && g.progress.caught == 1, "يعود اللاعب إلى آخر غرفة آمنة");
    b.check(g.monster.ease < 0.75f, "الوحش أهدأ قليلًا بعد الإمساك باللاعب");

}

int runSelfTest(Game& g, const std::string& dir, int from) {
    Bot b{g, dir};
    b.rt = LoadRenderTexture(1920, 1080);
    g.settings.quality = 2;
    g.renderer.setQuality(2);
    b.calm = false;
    Input fw;
    fw.move.forward = 1;
    if (from == 6) { film(b); printf("%d نجح، %d فشل\n", b.passed, b.failed); UnloadRenderTexture(b.rt); return b.failed ? 1 : 0; }
    if (from == 9) { corridorOdds(b); UnloadRenderTexture(b.rt); return 0; }
    if (from == 8) {     // لقطات الوحش وحده في ممر مظلم
        g.blind = true;
        g.state = Game::Play;
        g.progress.spawn = 2;
        g.setStep(Q_North);
        g.placeAtSpawn();
        const Vector3 c = {17.5f, 0, 39.5f}, d = {1, 0, 0};      // قاعة الاستقبال: أوضح إضاءة
        for (int k = 0; k < 5; k++) {
            b.calm = false;
            g.player.place(c, 90);
            g.light = true;
            const float far = k == 1 ? 2.6f : k == 3 ? 4.2f : 3.3f, turn = k == 2 ? 80 : k == 3 ? 35 : 0;
            const Vector3 at = c + d * far + Vector3{0, 1.22f, 0};
            g.monster.pose(at, (270 + turn) * DEG2RAD, false);
            const float yaw = (270 + turn) * DEG2RAD;
            for (int i = 0; i < 70; i++) { g.monster.script(at, k == 2 ? at + Vector3{sinf(yaw), 0, -cosf(yaw)} * 4 : c + Vector3{0, 1.4f, 0}); g.monster.pos = at; g.monster.state = k == 1 || k == 3 ? Monster::Chase : Monster::Patrol; b.face(at + Vector3{0, 0.05f, 0}); if (i == 69) g.blind = false; b.tick(); }
            b.shot("beast-" + std::to_string(k));
            g.blind = true;
            if (k == 0) for (int pass = 0; pass < 6; pass++) {      // كلفة رسم الوحش القريب
                g.blind = false;
                const Vector3 keep = pass % 2 ? at + Vector3{0, -40, 0} : at;
                for (int i = 0; i < 10; i++) { g.monster.script(keep, c); g.monster.pos = keep; b.tick(); }
                glFinish();
                const auto t0 = std::chrono::steady_clock::now();
                for (int i = 0; i < 60; i++) { g.monster.script(at, c); if (pass % 2) g.monster.state = Monster::Away; b.tick(); }
                glFinish();
                printf("%s %.1f\n", pass % 2 ? "بلا وحش" : "مع الوحش", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 60);
                g.monster.pose(at, (270 + turn) * DEG2RAD, false);
            }
            g.monster.despawn();
        }
        UnloadRenderTexture(b.rt);
        return 0;
    }
    if (from > 30) {     // جناح واحد من الثالث إلى الثامن: 33 يعني الجناح الثالث، و330 لقطاته فقط
        g.blind = true;
        const int n = from >= 300 ? from / 10 % 10 : from % 10;
        if (from >= 300) wingShots(b, n); else wingRun(b, n);
        printf("%d نجح، %d فشل\n", b.passed, b.failed);
        UnloadRenderTexture(b.rt);
        return b.failed ? 1 : 0;
    }
    if (from == 7) { chase(b); return b.failed ? 1 : 0; }
    b.wait(1.5f);
    b.shot("01-title");
    Input ok;
    ok.ui.ok = true;

    // القوائم وتغيير الأزرار
    Input down;
    down.ui.down = true;
    g.blind = true;
    b.tick(down);
    b.tick(ok);
    b.check(g.state == Game::Options, "تفتح الإعدادات");
    b.shot("02-options");
    {
        Input f3;
        f3.fps = true;
        b.tick(f3);
        b.wait(0.7f);
        b.check(g.settings.fps, "زر F3 يظهر عداد الإطارات");
        b.shot("02-fps");
        b.tick(f3);
        b.check(!g.settings.fps, "وزر F3 يخفيه");
    }
    for (int k = 0; k < 10; k++) b.tick(down);
    b.tick(ok);
    b.check(g.state == Game::Keys, "تفتح شاشة الأزرار");
    b.shot("03-keys");
    for (int k = 0; k < A_Light; k++) b.tick(down);
    b.tick(ok);
    Input raw;
    raw.raw = KEY_G;
    b.tick(raw);
    b.check(g.settings.keys[A_Light] == KEY_G, "يتغير زر الكشاف إلى G");
    raw.raw = KEY_W;
    b.tick(ok);
    b.tick(raw);
    b.check(g.settings.keys[A_Light] == KEY_W && g.settings.keys[A_Forward] == KEY_G, "الزر المستعمل يُبدَّل ولا يتكرر");
    g.settings.resetKeys();
    Input esc;
    esc.pause = true;
    b.tick(esc);
    b.tick(esc);
    b.check(g.state == Game::Title, "الرجوع إلى القائمة الرئيسية");

    if (from < 2) {
    film(b);
    b.calm = true;
    b.wait(1.2f);
    b.check(!g.teacher->text().empty(), "الأستاذ يتكلم من أول ثانية: " + g.teacher->text());
    b.wait(1);
    b.shot("04-start");
    b.check(g.hands.wearing && g.progress.step == Q_Lever, "القفازان في يديه من المشهد");
    b.go(10.4f, 40.2f);
    b.go(10.4f, 37.6f);
    b.go(7.9f, 37.4f);
    {
        const Vector3 l = g.world.marks["lever1"] + Vector3{0, 0.18f, 0.24f};
        b.face(l);
        Input in;
        in.hand[0] = in.handHeld[0] = true;
        b.tick(in, 5);
        b.shot("05-stretch");
        b.shoot(0, l, 0.8f);
    }
    b.check(g.progress.step == Q_Circuit, "اليد تعبر القضبان وتسحب الرافعة");
    b.go(10.4f, 37.6f);
    b.go(10.4f, 39.9f);
    b.circuit("source1", "sink1", {-1, 0, 0}, Q_Card, "06-circuit");
    b.wait(3);

    // الاستقبال والمكاتب
    b.go(12, 40);
    b.go(15.2f, 39.4f);
    b.check(g.roomKey() == "hall", "الخروج إلى قاعة الاستقبال");
    b.go(15.2f, 33.6f);
    g.player.yaw = 100 * DEG2RAD;
    b.shot("07-hall");
    b.go(17, 31.9f);
    b.go(30.6f, 31.7f);
    b.note("bio", 30.9f, 31.9f);
    b.go(32, 33);
    b.go(32.4f, 38.4f);
    b.go(33.2f, 38.5f);
    b.use(g.world.doors[g.world.door("office")].pos + Vector3{0, 1.15f, 0});
    b.wait(1);
    b.go(36, 38.4f);
    b.go(40.4f, 37.0f);
    g.player.yaw = 100 * DEG2RAD;
    b.shot("08-office");
    b.go(41.2f, 36);
    b.go(43.4f, 35.9f);
    b.go(43.6f, 35.2f);
    b.use(g.world.marks["work"]);
    b.check(g.modal == Game::Reading, "قراءة ملف المكتب");
    Input q;
    q.use = true;
    b.wait(0.4f);
    b.tick(q);
    b.go(43.9f, 35.2f);
    b.use(g.world.marks["card"]);
    b.check(g.progress.step == Q_ToLibrary, "أخذ بطاقة المكتبة");

    // الممر الجنوبي والمكتبة
    b.go(43.4f, 36);
    b.go(41.2f, 36);
    b.go(40.2f, 37.2f);
    b.go(35.6f, 38.4f);
    b.go(33, 38.5f);
    b.go(32, 36);
    b.go(31.4f, 31.7f);
    b.go(24, 31.3f);
    b.use(g.world.doors[g.world.door("hall")].pos + Vector3{0, 1.15f, 0});
    b.wait(1.2f);
    b.go(24, 28.2f);
    b.wait(0.2f);
    b.check(g.monster.active(), "الوحش يظهر في الممر");
    { Input l; l.light = true; b.tick(l); }
    g.player.yaw = 265 * DEG2RAD;
    b.shot("09-corridor");
    b.go(18.6f, 28.2f);
    g.player.yaw = 270 * DEG2RAD;
    b.tick(fw, 90);
    b.check(g.player.pos.x > 17, "الشبّاك العالق يمنع الواقف");
    b.go(15.6f, 28.2f, false, true);
    b.check(g.player.pos.x < 16.5f, "يمر تحت الشبّاك جالسًا");
    b.wait(0.4f);
    b.go(11.5f, 28);
    b.use(g.world.doors[g.world.door("library")].pos + Vector3{0, 1.2f, 0.2f});
    b.check(g.progress.step == Q_ReadLife, "البطاقة تفتح المكتبة");
    b.wait(1.2f);
    b.go(11.5f, 24.9f);
    b.shot("10-library");
    b.note("grow", 10.8f, 23.7f);
    b.note("cell", 13.5f, 22.8f);
    b.note("org", 15.6f, 22.8f);
    b.go(11.8f, 22.4f);
    b.go(11.2f, 18.2f);
    b.note("energy", 9.4f, 17.7f);
    b.note("respond", 11.6f, 15.9f);
    b.go(12.6f, 14);
    b.note("homeo", 14.8f, 13.7f);
    b.check(g.progress.step == Q_ReadLife, "الفرز لا يبدأ قبل قراءة المحطات السبع");
    b.note("adapt", 16.6f, 13.7f);
    b.check(g.progress.step == Q_Sort, "قراءة المحطات السبع تفتح الفرز");
    b.go(12.6f, 14);
    b.go(11.8f, 21.8f);
    b.go(14.4f, 22.2f);
    b.face({14.4f, 0.7f, 19.4f});
    b.shot("11-sort");
    for (size_t i = 0; i < 6; i++) {
        auto item = [&] {
            // المجسمات التي لم تُفرز على الطاولة بترتيبها
            return Vector3{14.4f - 0.95f + i * 0.38f, 0.86f, 20.2f + 0.10f * (i % 2 ? 1 : -1)};
        };
        for (int pass = i == 0 ? 0 : 1; pass < 2; pass++) {
            b.shoot(0, item() + Vector3{0, 0.12f, 0}, 0.4f);
            if (g.hands.hand[0].carry < 0) { b.check(false, "لم تمسك اليد: " + g.lessons.sort[i].name); break; }
            const bool living = g.lessons.sort[i].living == (pass == 1);
            b.shoot(0, g.world.marks[living ? "binLiving" : "binDead"] + Vector3{0, 0.7f, 0}, 0.5f);
            if (pass == 0) b.check(!g.sorted[0], "الحاوية الخطأ ترد الشيء إلى الطاولة");
        }
    }
    b.check(g.progress.step == Q_Match, "اكتمل الفرز");
    b.go(11.8f, 21.8f);
    b.go(11.4f, 13.4f);
    b.board("match", Q_North);
    b.shot("12-match-done");

    // الممر الشمالي
    b.go(11.6f, 22);
    b.go(11.5f, 27.8f);
    b.go(15.6f, 28.2f);
    b.go(18.9f, 28.2f, false, true);
    b.wait(2);
    b.go(21.5f, 28);
    b.go(21.5f, 24);
    b.check(g.roomKey() == "c2", "الحاجز ارتفع بعد الدرس الأول");
    b.go(21.5f, 19.5f);
    b.shot("13-pit");
    {
        // السقوط ثم القفز الصحيح
        g.player.yaw = 0;
        b.tick(fw, 90);
        b.wait(0.5f);
        b.check(g.player.pos.y > -0.5f && g.player.pos.z > 18, "السقوط في الحفرة يعيدك إلى حافتها");
        b.wait(1);
        b.go(21.5f, 23);
        Input r = fw;
        r.move.run = true;
        g.player.yaw = 0;
        for (int i = 0; i < 200 && g.player.pos.z > 18.45f; i++) { g.player.yaw = 0; b.tick(r); }
        r.move.jump = true;
        b.tick(r);
        r.move.jump = false;
        b.tick(r, 50);
        b.check(g.player.pos.z < 15.1f && g.player.pos.y > -0.2f, "الركض والنط يعبران الحفرة");
    }
    b.go(21.5f, 10);
    b.go(21.8f, 6.6f);
    b.go(26, 7.1f);
    b.go(29.6f, 6.3f);
    {
        Input r = fw;
        r.move.run = true;
        for (int i = 0; i < 90 && g.player.pos.x < 30.9f; i++) { g.player.yaw = PI / 2; b.tick(r); }
        r.move.jump = true;
        b.tick(r);
        r.move.jump = false;
        b.tick(r, 45);
        b.check(g.player.pos.x > 32.5f, "النط فوق الحاجز الخشبي");
    }
    b.go(34.5f, 5.8f);
    b.shoot(1, g.world.doors[g.world.door("vent")].pos + Vector3{0, 0.5f, -0.05f}, 0.6f);
    b.check(g.progress.vent, "اليد تنزع غطاء التهوية");
    b.wait(0.8f);
    b.shot("14-vent");
    {
        Input c = fw;
        c.move.crouch = true;
        b.go(34.5f, 7.2f, false, true);
        for (int i = 0; i < 240 && g.player.pos.z < 9.3f; i++) { g.player.yaw = PI; c.move.jump = i % 40 == 5; b.tick(c); }
        b.go(34.6f, 9.5f, false, true);
        b.go(37.5f, 9.5f, false, true);
        b.go(37.5f, 13.2f, false, true);
        b.check(g.roomKey() == "lab" && g.progress.step == Q_ReadScience, "الوصول إلى المختبر من المجرى");
    }
    b.wait(0.5f);
    b.go(37.2f, 14.5f);
    g.player.yaw = 230 * DEG2RAD;
    b.shot("15-lab");
    b.go(36.2f, 16.7f);
    b.note("theory", 36.1f, 16.8f);
    b.go(32.7f, 16.6f);
    b.note("science", 29.6f, 16.8f);
    b.go(32.7f, 16.6f);
    b.go(32.7f, 20.2f);
    b.note("method", 29.6f, 20.6f);
    b.go(32.7f, 20.4f);
    b.go(35.7f, 23);
    b.note("groups", 35.7f, 24.4f);
    b.note("vars", 37.6f, 24.4f);
    b.check(g.progress.step == Q_Order, "قراءة محطات المختبر تشغّل الشاشة الكبيرة");
    b.go(39.2f, 22.4f);
    b.go(39.4f, 17);
    b.go(33.4f, 15.4f);
    b.shoot(0, g.tilePos("order", g.orderTile("order", 3)), 0.5f);
    b.check(g.progressLine().rfind("0", 0) == 0, "الخطوة قبل أوانها مرفوضة");
    for (int i = 0; i < (int)g.lessons.order.steps.size(); i++) {
        b.shoot(i % 2, g.tilePos("order", g.orderTile("order", i)), 0.5f);
        if (i == 4) b.shot("16-order");
    }
    b.check(g.progress.step == Q_Gull, "ترتيب خطوات الطريقة العلمية");
    b.go(39.4f, 16.6f);
    b.go(39.0f, 22.4f);
    b.board("gull", Q_Code);
    b.go(40.6f, 17.6f);
    b.use(g.world.marks["keypad"]);
    b.check(g.modal == Game::Keypad, "لوحة الرمز تفتح");
    auto type = [&](const char* s) { for (; *s; s++) { Input in; in.ui.digit = *s - '0'; b.tick(in); } b.tick(ok); b.tick(); };
    type("1000");
    b.check(g.modal == Game::Keypad, "الرمز الخطأ مرفوض");
    b.shot("17-keypad");
    type("1000000");
    b.check(g.modal == Game::None && g.progress.step == Q_Quiz, "الرمز الصحيح يفتح الباب");
    b.wait(2);

    // الاختبار: خطأ واحد متعمد ثم إجابات صحيحة
    b.go(41, 18.7f);
    b.go(43.8f, 18.7f);
    g.player.yaw = 185 * DEG2RAD;
    b.shot("18-emergency");
    b.go(44, 15.3f);
    b.use(g.world.doors[g.world.door("quiz")].pos + Vector3{0, 1.15f, 0});
    b.wait(1.2f);
    b.go(47.2f, 15.3f);
    b.go(50.2f, 14.2f);
    b.use(g.world.marks["quiz"]);
    b.check(g.modal == Game::Test, "يبدأ الاختبار");
    for (int i = 0; g.modal == Game::Test && i < 20; i++) {
        const Question& k = g.lessons.chapters[0].questions[g.quiz.pick[g.quiz.at]];
        const auto& o = g.quiz.order[g.quiz.at];
        int right = 0;
        for (int j = 0; j < (int)o.size(); j++) if (o[j] == k.answer) right = j;
        Input in;
        in.ui.digit = (i == 1 ? (right + 1) % 4 : right) + 1;
        if (i == 0) b.shot("19-question");
        b.tick(in);
        if (i == 1) { b.check(g.world.alarm || (b.tick(), g.world.alarm), "الإجابة الخطأ تطلق الإنذار"); b.shot("20-wrong"); }
        b.wait(0.2f);
        b.tick(ok);
    }
    b.check(g.modal == Game::Report && g.quiz.right == g.lessons.chapters[0].count - 1, "التقرير يحسب 9 من 10");
    b.shot("21-report");
    b.tick(ok);
    b.check(g.progress.step == Q_Gate, "النجاح يفتح المرحلة التالية");
    b.wait(0.4f);

    // البوابة والسيف
    b.go(52.6f, 15.4f);
    b.shoot(0, g.world.marks["gateLever"] + Vector3{-0.24f, 0.18f, 0}, 0.8f);
    b.check(g.progress.step == Q_Sword, "رافعة البوابة من خلف القضبان");
    b.wait(2.5f);
    b.go(51.4f, 18.4f);
    b.go(50, 19.2f);
    b.go(50, 22);
    b.shot("22-gate");
    b.go(53.5f, 24.4f);
    b.go(53.5f, 25.6f);
    b.use(g.world.marks["sword"] + Vector3{0, 0.4f, 0});
    b.check(g.hands.sword && g.hands.drawn && g.progress.step == Q_Fight, "أخذ السيف");
    b.shot("23-sword");
    b.calm = false;
    g.player.yaw = PI / 2;
    bool struck = false;
    for (int i = 0; i < 60 * 14 && !struck; i++) {
        if (g.monster.active()) {
            const Vector3 h = g.monster.head();
            b.face(h);
            Input in;
            in.hand[1] = Vector3Distance(h, g.player.eye()) < 3.4f && i % 4 == 0;
            b.tick(in);
        } else b.tick();
        if (g.dying > 0) break;
        struck = g.monster.state == Monster::Stunned;
    }
    b.check(struck && g.progress.step == Q_Round, "الوحش يندفع والسيف يصعقه");
    b.shot("24-stunned");
    g.monster.stun(60);
    b.calm = true;
    Input sheath;
    sheath.sword = true;
    b.tick(sheath);
    b.go(51, 24.6f);
    b.go(50.6f, 29);
    b.go(53.5f, 30);
    b.circuit("source2", "sink2", {0, 0, -1}, Q_Leave, "25-circuit");
    b.wait(5);
    b.go(53.5f, 32.4f);
    b.go(53.5f, 35.8f);
    b.check(g.progress.step == Q_Palm, "الوصول إلى مدخل الأرشيف");
    }
    if (from == 3) hunt(b); else archive(b);
    if (from >= 2) { printf("%d نجح، %d فشل\n", b.passed, b.failed); return b.failed ? 1 : 0; }

    chase(b);
    Input skip;
    skip.ui.ok = true;

    // الاختباء
    g.player.place({33.2f, 0, 28.2f}, 180);
    g.monster.spawn({8, 0, 28}, PI * 0.5f);
    Input c;
    c.hide = true;
    b.tick(c);
    b.check(g.hiding >= 0, "الاختباء في الخزانة");
    b.wait(0.8f);
    b.shot("29-hiding");
    g.monster.hear({33, 0, 28}, 60);
    float nearest = 99;
    for (int i = 0; i < 60 * 16; i++) { b.tick(); nearest = std::min(nearest, hypotf(g.monster.pos.x - 33.2f, g.monster.pos.z - 28.2f)); }
    char line[160];
    snprintf(line, sizeof line, "مر الوحش على بعد %.1f م من الخزانة ولم يجد اللاعب", nearest);
    b.check(nearest < 5 && g.dying <= 0 && g.hiding >= 0, line);
    b.tick(c);
    b.check(g.hiding < 0, "الخروج من الخزانة");

    // السمع: الجالس لا يُسمع والراكض يُسمع
    auto heard = [&](bool run, bool crouch) {
        g.player.place({24, 0, 28}, 270);
        g.light = false;
        g.monster.spawn({33, 0, 28}, PI * 0.5f);     // ظهره إلى اللاعب
        g.monster.state = Monster::Listen;
        for (int i = 0; i < 60; i++) {
            Input in = fw;
            in.move.run = run;
            in.move.crouch = crouch;
            if (g.monster.state == Monster::Listen) g.monster.pos = {33, 1, 28};
            b.tick(in);
            if (g.monster.state == Monster::Investigate || g.monster.state == Monster::Chase) return true;
        }
        return false;
    };
    b.check(!heard(false, true), "الجلوس يخفي صوت الخطوات");
    b.check(heard(true, false), "الركض يجذب الوحش");

    // الدفتر والأداء
    g.monster.despawn();
    g.progress.notes = (1ull << 33) - 1;
    Input tab;
    tab.notebook = true;
    b.tick(tab);
    b.shot("90-notebook");
    b.tick(tab);
    g.blind = false;
    struct Spot { const char* name; Vector3 p; float yaw; };
    const std::vector<Spot> spots[2] = {{{"المختبر", {25, 0, 24}, 35}, {"المكتبة", {11.5f, 0, 25}, 5}, {"الاستقبال", {14.8f, 0, 38}, 80}, {"البوابة", {50, 0, 22}, 150}},
                                        {{"القاعة الكبرى", {53.5f, 0, 40.6f}, 150}, {"قاعة القراءة", {46, 0, 47}, 220}, {"المخزن", {52.6f, 0, 63.4f}, 70}, {"المتحف", {73.2f, 0, 42.3f}, 105}, {"المستودع", {81, 0, 55}, 170}}};
    for (int wing = 0; wing < 2; wing++) {
        if (wing) { g.progress.step = Q_Wet; g.progress.spawn = 8; g.setStep(Q_Wet); g.resume(); b.calm = true; }
        for (int quality = 0; quality < 4; quality++) {
            g.renderer.setQuality(quality);
            std::string row;
            for (const Spot& s : spots[wing]) {
                g.player.place(s.p, s.yaw);
                b.tick({}, 20);
                glFinish();
                const auto t = std::chrono::steady_clock::now();
                b.tick({}, 40);
                glFinish();
                char x[80];
                snprintf(x, sizeof x, "  %s %.1f", s.name, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count() / 40);
                row += x;
            }
            printf("الجناح %d، زمن الإطار بالملي ثانية عند 1920x1080، جودة %s:%s\n", wing + 1, kQualities[quality].name, row.c_str());
        }
    }
    b.check(glGetError() == 0, "لا أخطاء رسم");
    printf("%d نجح، %d فشل\n", b.passed, b.failed);
    UnloadRenderTexture(b.rt);
    return b.failed ? 1 : 0;
}

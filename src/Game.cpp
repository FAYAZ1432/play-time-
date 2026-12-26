#include "Game.h"
#include <algorithm>
#include <cmath>

namespace {
struct Spawn { const char* room; Vector3 pos; float yaw; };
const Spawn kSpawns[] = {{"start", {8.9f, 0, 41.2f}, 0}, {"save", {10.4f, 0, 32.2f}, 90}, {"library", {11.5f, 0, 25.0f}, 0}, {"lab", {37.4f, 0, 13.0f}, 180}, {"quiz", {47.2f, 0, 15.2f}, 90}, {"wing2", {53.5f, 0, 35.6f}, 180},
    {"reading", {45.4f, 0, 48.5f}, 270}, {"records", {62.5f, 3.6f, 37.2f}, 0}, {"museum", {73.2f, 0, 42.3f}, 90}, {"quiz2", {96.4f, 0, 51.0f}, 0}, {"gate3", {93.4f, 0, 8.2f}, 270}};
const int kSpawnCount = sizeof kSpawns / sizeof *kSpawns;
const char* kLife[] = {"cell", "org", "grow", "energy", "respond", "homeo", "adapt"};
const char* kScience[] = {"science", "theory", "method", "groups", "vars"};
const char* kNames[] = {"aristotle", "linnaeus", "binomial", "taxon", "genus", "ranks", "keytree"};
const char* kKinds[] = {"modern", "archaea", "bacteria", "protists", "fungi", "plants", "animals", "virus"};
float angleTo(Vector3 d) { return atan2f(d.x, -d.z); }
float wrapAngle(float a) { while (a > PI) a -= 2 * PI; while (a < -PI) a += 2 * PI; return a; }
}  // namespace

// ---------------------------------------------------------------- التحميل

bool Game::load(const std::string& assets, bool quiet) {
    assets_ = assets;
    Save::loadSettings(settings);
    if (!loadGl() || !text.load(assets + "/fonts") || !renderer.load(assets + "/shaders") || !lessons.load(assets)) return false;
    ui = std::make_unique<UI>(text);
    if (!quiet) InitAudioDevice();
    audio.load(assets);
    teacher = std::make_unique<Teacher>(lessons, audio);
    if (!world.load(assets, text, renderer) || !hands.load(assets) || !monster.load(assets)) return false;
    actor.load();
    ownHands.load(assets);
    gadgets.load(assets, world);
    buildMap(0);
    applySettings();
    hasSave_ = Save::load(progress);
    progress = {};
    apply();
    openTitle();
    return true;
}

// أجهزة الخريطة وألغازها. العالم نفسه محمّل قبلها
void Game::buildMap(int map) {
    gadgets.all.clear();
    items_.clear();
    boards_.clear();
    sequences_.clear();
    spores_.clear();
    ground_.clear();
    auto board = [&](const char* screen, const Pairs& d, int step, const char* off, const char* line) { Board b; b.screen = screen; b.data = &d; b.step = step; b.off = off; b.line = line; boards_.push_back(b); };
    auto steps = [&](const char* screen, const Steps& d, int step, const char* off, const char* line) { Sequence s; s.screen = screen; s.data = &d; s.step = step; s.off = off; s.line = line; sequences_.push_back(s); };
    if (map) {
        const WingData& d = lessons.wings.at(map);
        auto yaw = [&](const std::string& k) { const auto it = world.yaws.find(k); return it == world.yaws.end() ? 0.0f : it->second; };
        auto need = [&](const std::string& k) { const auto it = world.marks.find(k); if (it == world.marks.end()) { TraceLog(LOG_ERROR, "موضع ناقص في الجناح %d: %s", map, k.c_str()); return Vector3{}; } return it->second; };
        for (size_t i = 0; i < d.tasks.size(); i++) {
            const Task& t = d.tasks[i];
            const int id = I_Task + (int)i * 10;
            auto each = [&](Gadget::Type type) { if (t.keys.empty()) gadgets.add(type, id, need(t.mark), yaw(t.mark), world); for (size_t k = 0; k < t.keys.size(); k++) gadgets.add(type, id + (int)k, need(t.keys[k]), yaw(t.keys[k]), world); };
            if (t.kind == "lever" || t.kind == "chain") each(Gadget::Lever);
            if (t.kind == "palm") each(Gadget::Palm);
            if (t.kind == "power") { gadgets.add(Gadget::Source, id, need(t.mark + "A"), yaw(t.mark + "A"), world); gadgets.add(Gadget::Sink, id + 1, need(t.mark + "B"), yaw(t.mark + "B"), world); }
            const int step = map * 100 + (int)i;
            if (t.kind == "board") board(t.mark.c_str(), d.boards.at(t.mark), step, d.boards.at(t.mark).off.c_str(), t.done.c_str());
            if (t.kind == "order") steps(t.mark.c_str(), d.orders.at(t.mark), step, d.orders.at(t.mark).off.c_str(), t.done.c_str());
        }
        for (const SortItem& s : lessons.sort) items_.push_back(s.wing == map ? world.addProp(s.model, need("sortTable"), 0, s.scale, false, 1) : -1);
        finishTextures();
        sorted.assign(items_.size(), 0);
        return;
    }
    // محطات الاستقبال والمكاتب
    world.marks["bio"] = {30.9f, 1.75f, 30.05f};
    world.marks["work"] = world.marks["officeFile"];
    const auto& m = world.marks;
    gadgets.add(Gadget::Gloves, 0, m.at("gloves"), 0, world);
    gadgets.add(Gadget::Card, 0, m.at("card"), 20, world);
    gadgets.add(Gadget::Sword, 0, m.at("sword"), 0, world);
    gadgets.add(Gadget::Lever, I_Lever1, m.at("lever1"), 0, world);
    gadgets.add(Gadget::Lever, I_BarsLever, m.at("barsLever"), 90, world);
    gadgets.add(Gadget::Lever, I_GateLever, m.at("gateLever"), 270, world);
    gadgets.add(Gadget::Source, I_Source1, m.at("source1"), 270, world);
    gadgets.add(Gadget::Sink, I_Sink1, m.at("sink1"), 270, world);
    gadgets.add(Gadget::Source, I_Source2, m.at("source2"), 180, world);
    gadgets.add(Gadget::Sink, I_Sink2, m.at("sink2"), 180, world);
    gadgets.add(Gadget::Palm, I_Palm, m.at("scanner"), 180, world);
    gadgets.add(Gadget::Source, I_Source3, m.at("source3"), 270, world);
    gadgets.add(Gadget::Sink, I_Sink3, m.at("sink3"), 270, world);
    gadgets.add(Gadget::Lever, I_SlabLever, m.at("slabLever"), 180, world);
    gadgets.add(Gadget::Card, I_Badge, m.at("card2"), 200, world);
    gadgets.add(Gadget::Fuse, I_Fuse, m.at("fuse"), 90, world);
    gadgets.add(Gadget::Tag, I_Tag, m.at("keyTag"), 35, world);

    for (const SortItem& s : lessons.sort) items_.push_back(s.wing > 2 ? -1 : world.addProp(s.model, s.wing == 1 ? Vector3{14.4f, 0.9f, 20.2f} : Vector3{81.3f, 0.9f, 48.8f}, 0, s.scale, false, 1));
    finishTextures();
    sorted.assign(items_.size(), 0);
    board("match", lessons.match, Q_Match, "تعمل الشاشة بعد قراءة المحطات وفرز الأشياء", "lib_done");
    board("gull", lessons.gull, Q_Gull, "تعمل الشاشة بعد ترتيب خطوات الطريقة العلمية", "lab_code");
    board("terms", lessons.terms, Q_Terms, "تعمل الشاشة بعد ترتيب مستويات التصنيف", "shelf_1");
    board("parts", lessons.parts, Q_Parts, "تعمل الشاشة بعد وضع العينات في ممالكها", "vault_1");
    steps("order", lessons.order, Q_Order, "تعمل الشاشة بعد قراءة محطات المختبر الخمس", "lab_gull");
    steps("levels", lessons.levels, Q_Levels, "تعمل الشاشة بعد قراءة محطات القاعة السبع", "terms_1");
}

void Game::unload() {
    audio.stopAll();
    audio.unload();
    if (IsAudioDeviceReady()) CloseAudioDevice();
    gadgets.unload();
    actor.unload();
    ownHands.unload();
    monster.unload();
    hands.unload();
    world.unload();
    renderer.unload();
    text.unload();
}

void Game::applySettings() {
    if (renderer.quality() != settings.quality) renderer.setQuality(settings.quality);
    audio.setVolumes(settings.master, settings.effects, settings.voice);
    if (!automated && !IsWindowState(FLAG_WINDOW_HIDDEN) && settings.fullscreen != IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE)) ToggleBorderlessWindowed();
}

// ---------------------------------------------------------------- القوائم

void Game::openTitle() {
    state = Title;
    modal = None;
    std::vector<MenuItem> v;
    if (hasSave_) v.push_back({"متابعة", [this] { resume(); }});
    v.push_back({"لعبة جديدة", [this] { newGame(); }});
    v.push_back({"الإعدادات", [this] { from_ = Title; openOptions(); }});
    v.push_back({"خروج", [this] { quit = true; }});
    ui->openMenu(std::move(v), 0.47f, 54, 0, 0.76f);
    teacher->hush();
    // مشهد الخلفية: الوحش واقف في آخر الممر
    hiding = -1;
    dying = danger = fade_ = 0;
    from_ = Title;
    enterMap(0);
    world.setWing(1);
    monster.evolve(1);
    spores_.clear();
    player.place({28.6f, 0, 28.3f}, 90);
    monster.spawn({33.5f, 0, 28}, PI * 1.5f);
    if (!automated) EnableCursor();
}
void Game::openPause() {
    state = Paused;
    ui->openMenu({{"متابعة", [this] { state = live_; if (!automated) DisableCursor(); }}, {"الإعدادات", [this] { from_ = Paused; openOptions(); }}, {"القائمة الرئيسية", [this] { if (live_ == Film) clearFilm(); else save(); openTitle(); }}}, 0.38f, 54);
    if (!automated) EnableCursor();
}
void Game::openOptions() {
    state = Options;
    auto yes = [](bool b) { return std::string(b ? "نعم" : "لا"); };
    ui->openMenu({{"الجودة", {}, nullptr, [this] { return std::string(kQualities[settings.quality].name); }, [this](int d) { settings.quality = (settings.quality + d + 4) % 4; }},
                  {"السطوع", {}, &settings.brightness},
                  {"زاوية الرؤية", {}, &settings.fov},
                  {"حساسية الفأرة", {}, &settings.sensitivity},
                  {"الصوت العام", {}, &settings.master},
                  {"المؤثرات", {}, &settings.effects},
                  {"صوت الأستاذ", {}, &settings.voice},
                  {"ملء الشاشة", {}, nullptr, [this, yes] { return yes(settings.fullscreen); }, [this](int) { settings.fullscreen = !settings.fullscreen; }},
                  {"علامة المهمة", {}, nullptr, [this, yes] { return yes(settings.marker); }, [this](int) { settings.marker = !settings.marker; }},
                  {"عداد الإطارات (F3)", {}, nullptr, [this, yes] { return yes(settings.fps); }, [this](int) { settings.fps = !settings.fps; }},
                  {"تغيير الأزرار", [this] { openKeys(); }},
                  {"رجوع", [this] { Save::storeSettings(settings); if (from_ == Title) openTitle(); else openPause(); }}},
                 0.17f, 42);
}
void Game::openKeys(int selected) {
    state = Keys;
    std::vector<MenuItem> v;
    for (int k = 0; k < A_Count; k++)
        v.push_back({kBindings[k].label, [this, k] { rebinding_ = k; }, nullptr, [this, k] { return rebinding_ == k ? std::string("اضغط الزر الجديد…") : keyName(settings.keys[k]); }, {}});
    v.push_back({"إرجاع الأزرار الأصلية", [this] { settings.resetKeys(); Save::storeSettings(settings); }});
    v.push_back({"رجوع", [this] { Save::storeSettings(settings); openOptions(); }});
    ui->openMenu(std::move(v), 0.155f, 32, selected);
}

// ---------------------------------------------------------------- التقدم

void Game::newGame() {
    progress = {};
    falls_ = 0;
    mercy();
    enterMap(0);
    startFilm();
}
void Game::enterFactory() {
    progress.step = Q_Lever;                    // القفازان في يديه من المشهد
    apply();
    placeAtSpawn();
    light = false;
    save();
    for (const char* l : {"intro_1", "intro_2", "intro_5", "intro_3", "glove_1", "glove_2"}) say(l);
}
void Game::resume() {
    if (!Save::load(progress)) { newGame(); return; }
    falls_ = progress.caught >= 4 && progress.step < Q_Quiz ? 2 : 0;      // من تعثر كثيرًا في البداية يكمل بصعوبة أخف
    mercy();
    if (progress.step >= 300) {
        // أنهى آخر جناح كان متاحًا، ثم وصل جناح جديد
        if (const auto old = lessons.wings.find(wing()); old != lessons.wings.end() && progress.step % 100 >= (int)old->second.tasks.size() && lessons.wings.count(wing() + 1)) { progress.step = (wing() + 1) * 100; progress.spawn = 0; }
        const auto it = lessons.wings.find(wing());
        if (it == lessons.wings.end()) { progress.step = Q_Petal; progress.spawn = 10; }
        else progress.step = std::min(progress.step, wing() * 100 + (int)it->second.tasks.size() - 1);
        enterMap(progress.step >= 300 ? wing() : 0);
        apply();
        placeAtSpawn();
        light = true;
        return;
    }
    enterMap(0);
    progress.step = std::min(progress.step, (int)Q_End);
    if (progress.step >= Q_Fight && progress.step <= Q_Round) progress.step = Q_Fight;
    if (progress.step == Q_End) progress.step = Q_Petal;
    apply();
    placeAtSpawn();
    light = true;
}
void Game::save() {
    if (Save::store(progress)) hasSave_ = true;
}

void Game::placeAtSpawn() {
    state = live_ = Play;
    modal = None;
    if (map()) {
        const World::SpawnAt& s = world.spawns[std::clamp(progress.spawn, 0, (int)world.spawns.size() - 1)];
        player.place(s.pos, s.yaw);
    } else {
        const Spawn& s = kSpawns[std::clamp(progress.spawn, 0, kSpawnCount - 1)];
        player.place(s.pos, s.yaw);
    }
    hands.reset();
    hands.drawn = false;
    hiding = -1;
    dying = 0;
    black_ = 1;
    fade_ = 0;
    danger = 0;
    chased_ = false;
    alarm_ = 0;
    world.alarm = false;
    room_ = -1;
    teacher->hush();
    monster.despawn();
    monster.arena = false;
    burst_ = false;
    recharge_ = inSpore_ = hold_ = zoneT_ = eventT_ = 0;
    ground_.clear();
    spores_.clear();
    world.setWing(wing());
    world.settle();
    if (hunted()) spawnMonster(true);
    if (!automated) DisableCursor();
}

bool Game::hunted() const {
    const int q = progress.step;
    if (map()) return task() && task()->hunt;
    return (q > Q_ToLibrary && q < Q_Sword) || (q >= Q_Shelf && q <= Q_Quiz2);
}

void Game::spawnMonster(bool far) {
    std::vector<Vector3> spots = {{40, 0, 28}, {6.5f, 0, 28}, {21.5f, 0, 10.5f}, {40.5f, 0, 6.2f}, {44, 0, 23}};
    if (wing() == 2) spots = progress.step >= Q_Wet ? std::vector<Vector3>{world.marks["monster2b"]} : std::vector<Vector3>{world.marks["monster2"], {66.4f, 0, 64.2f}, {50.4f, 0, 42.6f}, {69.7f, 0, 54.6f}};
    if (map()) spots = world.lairs;
    Vector3 at = map() ? spots[0] : world.marks["monster0"];
    if (far) {
        float best = 0;
        for (const Vector3& s : spots) { const float d = Vector3Distance(s, player.pos); if (d > best) { best = d; at = s; } }
    }
    monster.arena = false;
    monster.spawn(at, PI * 1.5f);
}

// يضبط كل ما في العالم على المرحلة الحالية؛ يصلح للبداية وللتحميل ولكل تقدم
void Game::apply() {
    const int q = progress.step;
    if (map()) { applyWing(); return; }
    auto lever = [&](int id, bool on, bool down) { Gadget* g = gadgets.find(id); g->on = on; g->target = down; };
    auto power = [&](int id, bool on, bool full) { Gadget* g = gadgets.find(id); g->on = on; g->t = full; };
    auto door = [&](const char* k, bool open, bool locked) { Door& d = world.doors[world.door(k)]; d.target = open ? 1 : 0; d.locked = locked; };
    for (Gadget& g : gadgets.all) {
        if (g.type == Gadget::Gloves) g.shown = q <= Q_Gloves;
        if (g.type == Gadget::Card && g.id != I_Badge) g.shown = q <= Q_Card;
        if (g.type == Gadget::Sword) g.shown = q <= Q_Sword;
    }
    hands.wearing = q > Q_Gloves;
    hands.sword = q > Q_Sword;
    lever(I_Lever1, q == Q_Lever, q > Q_Lever);
    lever(I_BarsLever, !progress.bars, progress.bars);
    lever(I_GateLever, q == Q_Gate, q > Q_Gate);
    power(I_Source1, q == Q_Circuit, q > Q_Circuit);
    power(I_Sink1, q == Q_Circuit, q > Q_Circuit);
    power(I_Source2, q == Q_Round, q > Q_Round);
    power(I_Sink2, q == Q_Round, q > Q_Round);
    for (size_t i = 0; i < world.lampLogic.size(); i++) if (world.lampLogic[i].group == 1) world.lampLogic[i].base = q > Q_Lever ? 1 : 0.0f;
    door("start", q > Q_Circuit, q <= Q_Circuit);
    door("library", q > Q_ToLibrary, q <= Q_ToLibrary);
    door("shutter", q > Q_Match, q <= Q_Match);
    door("vent", progress.vent, !progress.vent);
    door("lab", q > Q_Code, q <= Q_Code);
    door("bars", progress.bars, true);
    door("gate", q > Q_Gate, q <= Q_Gate);
    door("round", q > Q_Round && q < Q_Palm, q <= Q_Round);
    apply2();
    for (size_t i = 0; i < items_.size(); i++) {
        if (items_[i] < 0) continue;
        const bool second = lessons.sort[i].wing == 2;
        if (q <= (second ? Q_ReadKinds : Q_ReadLife)) sorted[i] = 0;
        if (q > (second ? Q_Kinds : Q_Sort)) sorted[i] = 1;
        placeItem((int)i, sorted[i]);
    }
    for (Board& b : boards_) {
        const int n = (int)b.data->pairs.size();
        if (q < b.step || (int)b.shuffle.size() != n) { b.shuffle.resize(n); for (int i = 0; i < n; i++) b.shuffle[i] = i; std::shuffle(b.shuffle.begin(), b.shuffle.end(), rng_); b.done.assign(n, 0); }
        if (q > b.step) b.done.assign(n, 1);
        b.pick[0] = b.pick[1] = -1;
    }
    for (Sequence& s : sequences_) {
        const size_t n = s.data->steps.size();
        if (q < s.step || s.shuffle.size() != n) {
            s.shuffle.resize(n);
            for (size_t i = 0; i < n; i++) s.shuffle[i] = (int)i;
            std::shuffle(s.shuffle.begin(), s.shuffle.end(), rng_);
            s.next = 0;
        }
        if (q > s.step) s.next = (int)n;
    }
    screenHash_.assign(world.screens.size(), 0);
}

void Game::setStep(int step) {
    if (step != progress.step) falls_ /= 2;
    progress.step = step;
    mercy();
    chain_ = 0;
    hold_ = eventT_ = 0;
    apply();
    save();
}

std::string Game::objective() const {
    if (map()) return task() ? task()->text : "";
    switch (progress.step) {
        case Q_Gloves: return "التقط القفازين من الطاولة";
        case Q_Lever: return "أطلق يدك على الرافعة خلف الحاجز";
        case Q_Circuit: return "أمسك مصدر الكهرباء بيد ومقبس الباب بالأخرى";
        case Q_Card: return "ابحث عن بطاقة المكتبة في مكاتب الباحثين";
        case Q_ToLibrary: return "افتح المكتبة في الممر الجنوبي";
        case Q_ReadLife: return "اقرأ محطات خصائص الحياة في المكتبة";
        case Q_Sort: return "ضع كل شيء في حاويته: حي أو غير حي";
        case Q_Match: return "صِل كل خاصية بوصفها على اللوحة";
        case Q_North: return progress.vent ? "ادخل فتحة التهوية جالسًا" : "اعبر الحفرة، وانزع غطاء فتحة التهوية";
        case Q_ReadScience: return "اقرأ محطات الدرس الثاني في المختبر";
        case Q_Order: return "رتّب خطوات الطريقة العلمية على الشاشة الكبيرة";
        case Q_Gull: return "صنّف تجربة النورس على الشاشة الثانية";
        case Q_Code: return "أدخل رمز باب المختبر";
        case Q_Quiz: return "اجتز الاختبار في غرفة التقويم";
        case Q_Gate: return "أطلق يدك على الرافعة خلف القضبان";
        case Q_Sword: return "خذ السيف من قاعة البوابة";
        case Q_Fight: return "اصعق الوحش بالسيف";
        case Q_Round: return "مرّر الكهرباء بيديك إلى البوابة الدائرية";
        case Q_Leave: return "ادخل الجناح الثاني";
        default: return objective2();
    }
}
std::string Game::progressLine() const {
    auto have = [&](const char* const* keys, int n) { int c = 0; for (int i = 0; i < n; i++) c += known(lessons.note(keys[i])); return std::to_string(c) + " من " + std::to_string(n); };
    if (map()) { const std::string s = progressWing(); if (!s.empty()) return s; }
    switch (progress.step) {
        case Q_ReadLife: return have(kLife, 7);
        case Q_ReadScience: return have(kScience, 5);
        case Q_ReadNames: return have(kNames, 7);
        case Q_ReadKinds: return have(kKinds, 8);
        case Q_Sort: case Q_Kinds: return std::to_string(sortedCount(wing())) + " من " + std::to_string(sortedCount(wing(), true));
        default: break;
    }
    if (const Board* b = board()) return std::to_string(std::count(b->done.begin(), b->done.end(), 1)) + " من " + std::to_string(b->done.size());
    if (const Sequence* s = sequence()) return std::to_string(s->next) + " من " + std::to_string(s->shuffle.size());
    return "";
}
int Game::sortedCount(int wing, bool all) const {
    int n = 0;
    for (size_t i = 0; i < sorted.size(); i++) n += lessons.sort[i].wing == wing && (all || sorted[i]);
    return n;
}

// أين يذهب اللاعب الآن
bool Game::target(Vector3& at) const {
    if (map()) return targetWing(at);
    auto mark = [&](const char* k) { at = world.marks.at(k); return true; };
    auto door = [&](const char* k) { at = world.doors[world.door(k)].pos + Vector3{0, 1.3f, 0}; return true; };
    auto unread = [&](const char* const* keys, int n) {
        float best = 1e9f;
        for (int i = 0; i < n; i++) if (!known(lessons.note(keys[i]))) { const Vector3 p = world.marks.at(keys[i]); const float d = Vector3Distance(p, player.pos); if (d < best) { best = d; at = p + Vector3{0, 0.35f, 0}; } }
        return best < 1e8f;
    };
    const std::string& here = roomKey();
    switch (progress.step) {
        case Q_Gloves: return mark("gloves");
        case Q_Lever: return mark("lever1");
        case Q_Circuit: return mark("sink1");
        case Q_Card: return here == "office" ? mark("card") : here == "start" ? door("start") : door("office");
        case Q_ToLibrary: return here == "office" ? door("office") : here == "hall" ? door("hall") : door("library");
        case Q_ReadLife: return unread(kLife, 7);
        case Q_Sort: return mark("sortTable");
        case Q_Match: at = world.screens[world.screen("match")].center; return true;
        case Q_North: return here == "library" ? door("library") : here == "c1" ? door("shutter") : door("vent");
        case Q_ReadScience: return unread(kScience, 5);
        case Q_Order: at = world.screens[world.screen("order")].center; return true;
        case Q_Gull: at = world.screens[world.screen("gull")].center; return true;
        case Q_Code: return mark("keypad");
        case Q_Quiz: return here == "lab" ? door("lab") : here == "quiz" ? mark("quiz") : door("quiz");
        case Q_Gate: return mark("gateLever");
        case Q_Sword: return here == "quiz" ? door("gate") : mark("sword");
        case Q_Round: return mark("sink2");
        case Q_Leave: return door("round");
        case Q_ReadNames: if (here == "reading") return unread(kNames, 7); return target2(at);
        case Q_ReadKinds: if (here == "museum") return unread(kKinds, 8); return target2(at);
        default: return target2(at);
    }
}

// ---------------------------------------------------------------- الإدخال

Input Game::readInput() {
    Input in;
    const int* k = settings.keys;
    in.move.forward = (float)keyDown(k[A_Forward]) - keyDown(k[A_Back]);
    in.move.right = (float)keyDown(k[A_Right]) - keyDown(k[A_Left]);
    const Vector2 d = GetMouseDelta();
    const float s = 0.0006f + 0.0042f * settings.sensitivity * settings.sensitivity;
    in.move.lookX = d.x * s;
    in.move.lookY = d.y * s;
    in.move.run = keyDown(k[A_Run]);
    in.move.jump = keyPressed(k[A_Jump]);
    in.move.crouch = keyDown(k[A_Crouch]);
    for (int h = 0; h < 2; h++) { in.hand[h] = keyPressed(k[A_LeftHand + h]); in.handHeld[h] = keyDown(k[A_LeftHand + h]); }
    in.use = keyPressed(k[A_Use]);
    in.light = keyPressed(k[A_Light]);
    in.sword = keyPressed(k[A_Sword]);
    in.hide = keyPressed(k[A_Hide]);
    in.notebook = keyPressed(k[A_Notebook]);
    in.pause = IsKeyPressed(KEY_ESCAPE);
    in.fps = rebinding_ < 0 && IsKeyPressed(KEY_F3);
    UiInput& u = in.ui;
    u.up = IsKeyPressed(KEY_UP) || IsKeyPressedRepeat(KEY_UP);
    u.down = IsKeyPressed(KEY_DOWN) || IsKeyPressedRepeat(KEY_DOWN);
    u.left = IsKeyPressed(KEY_LEFT) || IsKeyPressedRepeat(KEY_LEFT);
    u.right = IsKeyPressed(KEY_RIGHT) || IsKeyPressedRepeat(KEY_RIGHT);
    u.ok = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
    u.back = in.pause;
    u.erase = IsKeyPressed(KEY_BACKSPACE);
    u.click = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    u.held = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    u.mouse = GetMousePosition();
    u.moved = fabsf(d.x) + fabsf(d.y) > 0;
    for (int n = 0; n < 10; n++) if (IsKeyPressed(KEY_ZERO + n) || IsKeyPressed(KEY_KP_0 + n)) u.digit = n;
    if (rebinding_ >= 0) {
        in.raw = GetKeyPressed();
        for (int b = 0; b < 3 && !in.raw; b++) if (IsMouseButtonPressed(b == 0 ? MOUSE_BUTTON_LEFT : b == 1 ? MOUSE_BUTTON_RIGHT : MOUSE_BUTTON_MIDDLE)) in.raw = -1 - b;
    }
    return in;
}

void Game::frame(const Input& in, float dt, RenderTexture2D* out) {
    if (in.fps) { settings.fps = !settings.fps; Save::storeSettings(settings); audio.play("tick", 0.35f); }
    meter_.add(automated ? dt : GetFrameTime());      // الزمن الحقيقي، لا المحدود
    time_ += dt;
    if (time_ > 0.3f) black_ = std::max(0.0f, black_ - dt * 0.8f);
    if (out) ui->size(out->texture.width, out->texture.height); else ui->size(GetScreenWidth(), GetScreenHeight());
    if (state == Film) film(in, dt);
    else if (state == Play) {
        if (in.pause && modal == None && dying <= 0) openPause();
        else play(in, dt);
    } else {
        if (rebinding_ >= 0) {
            if (in.pause) rebinding_ = -1;
            else if (in.raw) {
                // إذا كان الزر مستعملًا لأمر آخر نبدّل بينهما
                for (int k = 0; k < A_Count; k++) if (settings.keys[k] == in.raw) settings.keys[k] = settings.keys[rebinding_];
                settings.keys[rebinding_] = in.raw;
                rebinding_ = -1;
                audio.play("tick", 0.5f);
            }
        } else {
            const State before = state;
            if (in.pause) {
                if (state == Paused) { state = live_; if (!automated) DisableCursor(); }
                else if (state == Keys) { Save::storeSettings(settings); openOptions(); }
                else if (state == Options) { Save::storeSettings(settings); if (from_ == Title) openTitle(); else openPause(); }
            } else if (ui->updateMenu(in.ui)) audio.play("tick", 0.35f, state == before ? 1 : 0.8f);
            if (state == Options) applySettings();
        }
        if (state != Paused && from_ == Title && state != Play) {
            Prey none;
            monster.state = Monster::Listen;
            world.update(dt, time_, {-50, 0, 0}, false);
            monster.update(dt, time_, world, none, audio);
            particles.update(dt, world, player.eye(), audio);
        }
        teacher->update(state == Title ? dt : 0);
        sounds(dt);
    }
    render(in, dt, out);
}

// ---------------------------------------------------------------- اللعب

void Game::play(const Input& given, float dt) {
    Input in = given;
    const bool frozen = modal == Notebook;
    if (!frozen) progress.time += dt;
    const float wdt = frozen ? 0 : dt;
    seenCool_ -= dt;
    stun_ = std::max(0.0f, stun_ - dt * 3);
    shake_ = approach(shake_, 0, 5, dt);
    teacher->update(wdt);
    if (in.notebook && dying <= 0) {
        if (modal == Notebook) { modal = None; audio.play("book_close", 0.5f); if (!automated) DisableCursor(); }
        else if (modal == None) { modal = Notebook; audio.play("book_open", 0.5f); if (!automated) EnableCursor(); }
    }
    if (modal != None) { runModal(in, dt); in.use = in.hide = false; }
    if (frozen) { sounds(dt); return; }

    if (recharge_ > 0 && (recharge_ -= dt) <= 0 && hands.drawn) audio.play("sword_on", 0.35f, 1.3f);
    hands.charge = 1 - smooth(0.3f, 3, recharge_);

    // اللاعب
    PlayerInput mv = in.move;
    const bool free = modal == None && dying <= 0 && hiding < 0;
    if (!free) {
        const float lx = mv.lookX, ly = mv.lookY;
        const bool low = player.crouched();
        mv = {};
        mv.crouch = low;
        if (hiding >= 0 && modal == None && dying <= 0) { mv.lookX = lx; mv.lookY = ly; }
    }
    if (hiding >= 0) {
        // داخل الخزانة: ينظر من الفتحات فقط
        player.look(mv);
        const float base = PI - world.hides[hiding].yaw, off = std::clamp(wrapAngle(player.yaw - base), -0.55f, 0.55f);
        player.yaw = base + off;
        player.pitch = std::clamp(player.pitch, -0.35f, 0.25f);
        player.step = {};
        hideT_ += dt;
        if (hideT_ > 0.35f) world.doors[world.hides[hiding].door].target = 0;
        if ((in.hide || in.use) && hideT_ > 0.6f && dying <= 0) { hide(-1); in.hide = in.use = false; }
    } else player.update(world, mv, dt);
    world.crowd = player.box(player.pos, player.height);
    feet();

    // الحفرة
    if (player.pos.y < -2.2f && dying <= 0 && !map()) {
        audio.play("thud", 0.9f, 0.7f);
        audio.play("cloth", 0.7f);
        player.place({21.5f, 0, player.pos.z < 16 ? 13.2f : 20.6f}, player.pos.z < 16 ? 180.0f : 0.0f);
        black_ = 1;
        ui->toast("سقطت في الحفرة. اركض ثم انطّ من الحافة.", 4, true);
        monster.hear(player.pos, 10);
    }

    const int room = roomNow();
    if (room != room_) enterRoom(room);
    if (progress.step == Q_Card && !teacher->busy()) { hallTime_ += roomKey() == "hall" ? dt : 0; if (hallTime_ > 4 && hallTime_ < 1e5f) { say("hall_3"); hallTime_ = 1e6f; } }

    // الكشاف والسيف
    if (in.light && free) { light = !light; audio.play("torch", 0.4f); }
    if (in.sword && free && hands.sword) {
        hands.drawn = !hands.drawn;
        audio.play(hands.drawn ? "sword_on" : "hand_back", hands.drawn ? 0.7f : 0.4f);
    }

    useThings(in);
    grabPoints();
    Hands::Input hi;
    if (free) for (int s = 0; s < 2; s++) { hi.press[s] = in.hand[s]; hi.held[s] = in.handHeld[s]; }
    hi.swing = free && in.hand[1];
    Hands::Events ev;
    ev.grabbed = [this](int s, int id) { grabbed(s, id); };
    ev.carries = [this](int id) { return id >= I_Item && id < I_Kind; };
    ev.dropped = [this](int, int id, Vector3 at, int on) { dropped(id, at, on); };
    ev.slapped = [this](Vector3 at, Vector3 n) { particles.puff(at + n * 0.05f, 0.12f, 3); monster.hear(at, 6); };
    ev.swung = [this] { swung(); };
    hands.visible = hiding < 0 && dying <= 0;
    hands.fear = danger;
    if (hiding < 0) hands.update(dt, time_, player, world, grabs_, hi, ev, audio);
    circuit(dt);
    // ما تحمله اليد يتبعها
    for (int s = 0; s < 2; s++) if (hands.hand[s].carry >= I_Item) {
        const int i = hands.hand[s].carry - I_Item;
        const SortItem& it = lessons.sort[i];
        const BoundingBox b = world.modelData(world.props[items_[i]].model).bounds;
        const Vector3 c = (b.min + b.max) * 0.5f;
        const float k = it.scale * 0.8f;
        world.moveProp(items_[i], MatrixMultiply(MatrixMultiply(MatrixTranslate(-c.x, -b.min.y, -c.z), MatrixScale(k, k, k)), hands.carryMatrix(s)));
    }

    if (exitT_ > 0 && (exitT_ -= dt) <= 0 && hiding < 0) world.doors[exitDoor_].target = 0;
    gadgets.update(dt);
    particles.update(dt, world, player.eye(), audio);

    // الوحش
    Prey prey;
    prey.pos = player.pos;
    prey.eye = player.eye();
    prey.light = light;
    prey.crouched = player.crouched();
    prey.hidden = hiding >= 0 && hideT_ > 0.5f;
    prey.safe = !(world.rooms[room].roam || (monster.arena && world.rooms[room].arena)) || modal == Ending || (world.wing() == 2 && player.pos.y > 3);
    if (!map() && dying <= 0 && progress.step >= Q_ToLibrary && progress.step < Q_Sword && !monster.active() && room == world.findRoom("c1") && player.pos.x < 30) {
        spawnMonster(false);
        if (!(progress.said >> S_Dark & 1)) { progress.said |= 1ull << S_Dark; teacher->cut("dark_1"); }
    }
    monster.update(dt, time_, world, prey, audio);
    if (monster.justSaw && dying <= 0) {
        chased_ = true;
        shake_ = 1;
        if (seenCool_ <= 0 && progress.step != Q_Fight && progress.step != Q_Round && progress.step != Q_Run) { teacher->cut(rnd(0, 1) < 0.5f ? "seen_1" : "seen_2"); seenCool_ = 14; }
        audio.play("stinger", 0.55f);
    }
    if (monster.lostHim && chased_) { chased_ = false; say("dark_2"); }
    const float flat = hypotf(monster.pos.x - player.pos.x, monster.pos.z - player.pos.z);
    if (dying <= 0 && monster.state == Monster::Chase && !prey.safe && flat < (hiding >= 0 ? 1.8f : 1.55f) && fabsf(monster.pos.y - player.pos.y) < 2.2f) die();
    if (dying > 0) {
        dying += dt;
        const float turn = wrapAngle(faceYaw_ - player.yaw);
        player.yaw += turn * std::min(1.0f, dt * 16);
        player.pitch = approach(player.pitch, 0, 14, dt);
        shake_ = std::max(shake_, dying < 1.5f ? 1.6f : 0);
        fade_ = smooth(1.35f, 1.7f, dying);
        if (dying > 2.6f) {
            placeAtSpawn();
            say(caughtLine_++ % 2 ? "caught_2" : "caught_1");
            if (falls_ >= 2) ui->toast(falls_ % 2 ? "امشِ جالسًا بزر " + key(A_Crouch) + " فلا يكاد يسمعك، وأطفئ الكشاف بزر " + key(A_Light) + " إذا اقترب." : "إذا رآك فاركض بزر " + key(A_Run) + " إلى أقرب خزانة، واختبئ بزر " + key(A_Hide) + " قبل أن يصل.", 9);
        }
    }
    danger = approach(danger, dying > 0 ? 1 : monster.dangerAt(player.pos), 3, dt);

    // قاعة البوابة: الوحش يندفع من المجرى بعد أخذ السيف
    if (progress.step == Q_Fight && dying <= 0) {
        eventT_ += dt;
        if (!burst_ && room == world.findRoom("gate") && eventT_ > 4.2f) {
            burst_ = true;
            const Vector3 b = world.marks["burst"];
            monster.arena = true;
            monster.dropPath();
            monster.spawn({58.4f, 0, b.z}, PI * 1.5f);
            monster.pos.y = 5.2f;
            monster.attack();
            audio.playAt("vent_fall", b, 1.6f, 0.6f, 40);
            audio.playAt("scream", b, 1.6f, 0.7f, 50);
            particles.burst(b, {-1, 0, 0}, 60, 6, {255, 180, 90, 255});
            particles.puff(b - Vector3{0.8f, 0, 0}, 1.2f, 14);
            shake_ = 2;
            teacher->cut("sword_2");
        }
    }
    if (progress.step >= Q_Round && monster.arena && monster.state == Monster::Patrol && dying <= 0 && room == world.findRoom("gate")) monster.attack();

    alarm_ -= dt;
    world.alarm = alarm_ > 0;
    if (vented_ && brokenAt_ == 0 && roomKey() == "vent" && player.pos.x > 35.2f) {
        // حركة فوق المجرى مباشرة
        brokenAt_ = 1;
        shake_ = 1.4f;
        for (int k = 0; k < 5; k++) audio.playAt("scrape", player.pos + Vector3{k * 0.5f - 1, 1.6f, 0.3f}, 1.2f, 0.7f + 0.07f * k, 14);
        audio.playAt("growl", player.pos + Vector3{1, 2, 0}, 1.0f, 0.6f, 14);
        particles.puff(player.eye() + player.dir() * 0.7f + Vector3{0, 0.25f, 0}, 0.25f, 8);
    }

    world.update(dt, time_, monster.pos, monster.active());
    doorNoises();
    if (modal == None && progress.step == Q_Leave && roomKey() == "wing2" && player.pos.z > 35) {
        setStep(Q_Palm);
        monster.despawn();
        teacher->cut("gate_2");
        audio.play("pickup_big", 0.7f);
    }
    if (map()) playWing(dt);
    else if (wing() == 2) play2(dt);
    sounds(dt);
}

void Game::doorNoises() {
    for (int d : world.doorSounds) {
        const Door& o = world.doors[d];
        const Vector3 at = o.pos + Vector3{0, 1, 0};
        switch (o.type) {
            case DoorType::Locker: audio.playAt("locker", at, 0.5f, rnd(0.9f, 1.1f), 14); break;
            case DoorType::Office: audio.playAt("door_wood", at, 0.8f); audio.playAt("creak", at, 0.4f); break;
            case DoorType::Glass: case DoorType::White: audio.playAt("air", at, 0.8f); break;
            case DoorType::Shutter: case DoorType::Bars: case DoorType::Round: audio.playAt("motor_loop", at, 0.9f, 0.9f, 26); audio.playAt("creak", at, 0.6f, 0.7f, 26); break;
            case DoorType::Vent: audio.playAt("vent_fall", at, 1.0f); break;
            case DoorType::Oak: case DoorType::Frost: audio.playAt("door_wood", at, 0.9f, 0.85f); audio.playAt("creak", at, 0.5f, 0.8f); break;
            case DoorType::Shelf: audio.playAt("scrape", at, 0.9f, 0.6f, 20); audio.playAt("creak", at, 0.7f, 0.6f, 20); break;
            case DoorType::Bronze: audio.playAt("creak", at, 0.9f, 0.55f, 26); audio.playAt("door_iron", at, 0.9f, 0.7f, 26); break;
            case DoorType::Vault: case DoorType::Tilt: audio.playAt("motor_loop", at, 0.9f, 0.7f, 26); audio.playAt("unlock", at, 0.9f, 0.7f, 26); break;
            case DoorType::Grid: audio.playAt("scrape", at, 0.7f, 1.1f, 18); break;
            case DoorType::Slab: audio.playAt("vent_fall", at, 1.7f, 0.45f, 50); audio.playAt("thud", at, 1.6f, 0.5f, 50); break;
            case DoorType::Strips: case DoorType::Silk: audio.playAt("cloth", at, 0.9f, 0.7f); break;
            case DoorType::Airlock: case DoorType::Iris: audio.playAt("air", at, 1.0f, 0.8f); audio.playAt("latch", at, 0.8f, 0.7f); break;
            case DoorType::Sluice: case DoorType::Rings: case DoorType::Blast: audio.playAt("motor_loop", at, 0.9f, 0.6f, 26); audio.playAt("scrape", at, 0.7f, 0.6f, 24); break;
            case DoorType::Vines: case DoorType::Roots: audio.playAt("creak", at, 0.9f, 0.7f, 22); audio.playAt("cloth", at, 0.9f, 0.5f, 22); break;
            case DoorType::Disc: audio.playAt("scrape", at, 1.2f, 0.4f, 30); audio.playAt("thud", at, 0.9f, 0.5f, 30); break;
            default: audio.playAt("door_iron", at, 0.9f, rnd(0.9f, 1.05f), 26); audio.playAt("creak", at, 0.4f, 0.8f); break;
        }
    }
    for (int m : world.moverSounds) {
        const Vector3 at = (world.movers[m].bounds.min + world.movers[m].bounds.max) * 0.5f + world.movers[m].offset();
        if (world.movers[m].key == "lift") { audio.playAt("motor_loop", at, 0.9f, 0.8f, 26); audio.playAt("creak", at, 0.6f, 0.8f, 26); }
        else { audio.playAt("scrape", at, 0.6f, rnd(0.45f, 0.6f), 24); audio.playAt("creak", at, 0.35f, rnd(0.6f, 0.8f), 24); }
    }
}

void Game::enterRoom(int room) {
    room_ = room;
    const std::string k = world.rooms[room].key;
    if (map()) { enterWing(k); return; }
    const bool first = !(progress.said >> room & 1) && k != "c1";
    if (k == "hall" && first && progress.step >= Q_Card) { say("hall_1"); }
    if (k == "library" && first) teacher->cut("lib_1");
    if (k == "c3" && first && progress.step == Q_North) teacher->cut("north_1");
    if (k == "vent") { if (first) teacher->cut("vent_1"); vented_ = true; }
    if (k == "lab" && progress.step == Q_North) { setStep(Q_ReadScience); teacher->cut("lab_1"); }
    if (k == "quiz" && first) teacher->cut("quiz_1");
    if (k == "gate" && progress.step == Q_Fight) eventT_ = std::max(eventT_, 2.0f);
    if (wing() == 2) enter2(k, first);
    if (room != world.yard) progress.said |= 1ull << room;
    // الغرف الآمنة تحفظ التقدم
    for (int s = 0; s < kSpawnCount; s++) if (k == kSpawns[s].room && progress.step < Q_End) {
        if (progress.spawn != s) { ui->toast("حُفظ التقدم", 2); }
        progress.spawn = s;
        save();
    }
}

void Game::feet() {
    const Step& s = player.step;
    if (s.kind == Step::None) return;
    static const char* group[] = {"concrete", "tile", "metal", "wood", "water", "soil", "metal"};
    const int k = (int)s.surface;
    const bool grate = s.surface == Surface::Grate;
    float gain = 0.5f, hear = 7;
    switch (s.kind) {
        case Step::Crouch: gain = 0.12f; hear = 1.5f; break;
        case Step::Walk: gain = 0.42f; break;
        case Step::Run: gain = 0.85f; hear = 14; break;
        case Step::Jump: gain = 0.40f; hear = 6; break;
        case Step::Land: gain = 0.55f + 0.6f * s.force; hear = 6 + 6 * s.force; break;
        default: break;
    }
    if (s.surface == Surface::Metal || grate) hear *= 1.25f;
    const Vector3 at = player.pos + player.right() * (s.left ? -0.15f : 0.15f);
    audio.playAt(group[k], at, gain * rnd(0.85f, 1.1f), rnd(0.92f, 1.08f) * (grate ? 0.82f : 1), 16);
    // تحت الشبك فراغ يرد الصوت
    if (grate) audio.playAt("metal", at - Vector3{0, 4, 0}, gain * 0.5f, rnd(0.55f, 0.65f), 18);
    if (s.kind == Step::Land) audio.playAt("cloth", at, gain * 0.5f, rnd(0.9f, 1.1f), 10);
    if (s.surface == Surface::Water) { for (int n = 0; n < 5; n++) particles.burst(at + Vector3{0, 0.03f, 0}, {0, 1, 0}, 1, s.kind == Step::Run ? 1.8f : 1.0f, {90, 110, 120, 60}); }
    if (!world.sees(player.eye(), monster.head())) hear *= 0.7f;
    monster.hear(player.pos, hear);
}

// ---------------------------------------------------------------- التفاعل القريب

void Game::useThings(const Input& in) {
    uses_.clear();
    lit = -1;
    if (modal != None || dying > 0 || hiding >= 0) return;
    const int q = progress.step;
    auto add = [&](Vector3 at, float reach, const std::string& label, std::function<void()> act) { uses_.push_back({label, std::move(act), at, reach}); };
    for (Gadget& g : gadgets.all) {
        if (!g.shown) continue;
        if (g.type == Gadget::Gloves && q == Q_Gloves) add(g.pos, 2.0f, "ارتدِ القفازين", [this] {
            setStep(Q_Lever);
            audio.play("glove_on", 0.9f);
            audio.play("pickup_big", 0.4f);
            teacher->hush();
            say("glove_1");
            say("glove_2");
        });
        if (g.type == Gadget::Card && q == Q_Card) add(g.pos, 2.0f, "خذ بطاقة المكتبة", [this] {
            setStep(Q_ToLibrary);
            audio.play("key", 0.8f);
            teacher->cut("card_1");
            ui->toast("بطاقة المكتبة معك");
        });
        if (g.type == Gadget::Sword && q == Q_Sword) add(g.pos + Vector3{0, 0.4f, 0}, 2.2f, "خذ السيف الكهربائي", [this] {
            setStep(Q_Fight);
            hands.drawn = true;
            eventT_ = 0;
            burst_ = false;
            audio.play("sword_on", 1);
            audio.play("pickup_big", 0.6f);
            particles.burst(world.marks["sword"] + Vector3{0, 0.4f, 0}, {0, 1, 0}, 40, 3, {130, 190, 255, 255});
            teacher->cut("sword_1");
            ui->toast(key(A_Sword) + " لإخراج السيف وإدخاله، و" + key(A_RightHand) + " للضرب", 6);
        });
    }
    for (const Note& n : lessons.notes) {
        const auto it = world.marks.find(n.key);
        if (it == world.marks.end()) continue;
        const bool seen = known(lessons.note(n.key));
        add(it->second, n.key == "bio" || n.key == "animals" ? 3.0f : 2.0f, (seen ? "راجع: " : "اقرأ: ") + n.title, [this, k = n.key] { read(k); });
    }
    if (map()) thingsWing(add);
    else {
    for (const char* k : {"save", "office", "hall", "quiz", "reading", "records"}) {
        Door& d = world.doors[world.door(k)];
        add(d.pos + Vector3{0, 1.15f, 0}, 2.2f, d.target > 0.5f ? "أغلق الباب" : "افتح الباب", [this, i = world.door(k)] { Door& o = world.doors[i]; o.target = o.target > 0.5f ? 0 : 1; monster.hear(o.pos, 9); });
    }
    if (q <= Q_ToLibrary) add(world.doors[world.door("library")].pos + Vector3{0, 1.2f, 0.2f}, 2.4f, q == Q_ToLibrary ? "مرّر البطاقة" : "المكتبة مقفلة ببطاقة", [this] {
        if (progress.step != Q_ToLibrary) { audio.play("wrong", 0.5f); say("hall_3"); return; }
        audio.play("unlock", 0.9f);
        audio.play("correct", 0.4f);
        setStep(Q_ReadLife);
    });
    add(world.doors[world.door("front")].pos + Vector3{0, 1.2f, 0}, 2.0f, "جرّب الباب", [this] {
        Door& d = world.doors[world.door("front")];
        d.rattle = 0.5f;
        audio.playAt("door_iron", d.pos, 0.7f, 0.85f);
        ui->toast("انقفل الباب من الخارج. ابحث عن مخرج آخر.", 3.5f, true);
    });
    add(world.doors[world.door("jammed")].pos + Vector3{0, 1.2f, 0}, 2.0f, "جرّب الباب", [this] {
        world.doors[world.door("jammed")].rattle = 0.5f;
        audio.playAt("door_iron", world.doors[world.door("jammed")].pos, 0.8f, 1.2f);
        monster.hear(player.pos, 10);
        ui->toast("الباب معطل ولا يُفتح.", 3, true);
        if (progress.step == Q_North) teacher->cut("north_1");
    });
    if (q == Q_Code) add(world.marks["keypad"], 1.9f, "أدخل الرمز", [this] { modal = Keypad; typed.clear(); wrong_ = 0; if (!automated) EnableCursor(); });
    else if (q > Q_Match && q < Q_Code) add(world.marks["keypad"], 1.9f, "لوحة الرمز", [this] { audio.play("wrong", 0.4f); ui->toast("اللوحة تعمل بعد حل شاشتي المختبر.", 3.5f, true); });
    if (q == Q_Quiz) add(world.marks["quiz"], 2.6f, "ابدأ الاختبار", [this] { startQuiz(); });
    if (q == Q_Quiz2) add(world.marks["quiz2"], 2.6f, "ابدأ الاختبار", [this] { startQuiz(); });
    things2(add);
    for (const char* k : {"save1", "save2", "save3", "save4"}) add(world.marks[k], 2.0f, "احفظ التقدم", [this] { save(); audio.play("done", 0.5f); ui->toast("حُفظ التقدم"); });
    if (!hands.wearing) add(world.doors[world.door("start")].pos + Vector3{0, 1.3f, 0}, 2.2f, "الباب بلا كهرباء", [this] { audio.play("door_iron", 0.5f, 1.3f); });
    }

    // نختار الأقرب إلى المؤشر
    const Vector3 e = player.eye(), d = player.dir();
    float best = 0.80f;
    for (size_t i = 0; i < uses_.size(); i++) {
        const Vector3 v = uses_[i].pos - e;
        const float dist = Vector3Length(v);
        if (dist > uses_[i].reach) continue;
        const float dot = Vector3DotProduct(v / std::max(0.01f, dist), d) + (dist < 0.7f ? 0.15f : 0);
        if (dot > best) { best = dot; lit = (int)i; }
    }
    if (in.use && lit >= 0) { auto act = uses_[lit].act; act(); return; }
    if (in.hide && player.grounded) for (size_t i = 0; i < world.hides.size(); i++) {
        const World::Hide& h = world.hides[i];
        const Vector3 n = {sinf(h.yaw), 0, cosf(h.yaw)}, front = h.pos + n * 0.9f;
        if (Vector3Distance({player.pos.x, h.pos.y, player.pos.z}, front) < 1.25f) { hide((int)i); return; }
    }
}

void Game::hide(int i) {
    if (i >= 0) {
        hiding = i;
        hideT_ = 0;
        const World::Hide& h = world.hides[i];
        world.doors[h.door].target = 1;
        player.vel = {0, 0, 0};
        player.yaw = PI - h.yaw;
        player.pitch = 0;
        audio.play("cloth", 0.5f);
        hands.reset();
        return;
    }
    const World::Hide& h = world.hides[hiding];
    world.doors[h.door].target = 1;
    const Vector3 n = {sinf(h.yaw), 0, cosf(h.yaw)};
    player.place(h.pos + n * 0.75f, (PI - h.yaw) * RAD2DEG);
    exitDoor_ = h.door;
    exitT_ = 0.7f;
    hiding = -1;
}

void Game::read(const std::string& k) {
    const int i = lessons.note(k);
    page = i;
    modal = Reading;
    readAge_ = 0;
    audio.play("page", 0.7f);
    if (k == "tape") audio.play("radio_in", 0.8f, 0.7f);
    teacher->cut(lessons.notes[i].line);
    if (k == "work" && !known(i)) say("office_2");
    learn(i);
    auto all = [&](const char* const* keys, int n) { for (int j = 0; j < n; j++) if (!known(lessons.note(keys[j]))) return false; return true; };
    if (const Task* t = task()) if (t->kind == "read" && std::all_of(t->keys.begin(), t->keys.end(), [&](const std::string& n) { return known(lessons.note(n)); })) finishTask();
    if (progress.step == Q_ReadLife && all(kLife, 7)) { setStep(Q_Sort); say("sort_1"); }
    if (progress.step == Q_ReadScience && all(kScience, 5)) { setStep(Q_Order); say("lab_order"); }
    if (progress.step == Q_ReadNames && all(kNames, 7)) { setStep(Q_Levels); say("levels_1"); }
    if (progress.step == Q_ReadKinds && all(kKinds, 8)) { setStep(Q_Kinds); say("kinds_1"); }
    save();
}

// ---------------------------------------------------------------- الأيدي

Vector3 Game::screenPoint(const World::Screen& s, Vector2 px) const {
    const float w = (float)s.rt.texture.width, h = (float)s.rt.texture.height;
    const Vector3 r = {cosf(s.yaw), 0, -sinf(s.yaw)}, n = {sinf(s.yaw), 0, cosf(s.yaw)};
    return s.center + r * ((px.x / w - 0.5f) * s.w) + Vector3{0, (0.5f - px.y / h) * s.h, 0} + n * 0.05f;
}
Rectangle Game::boardRect(const Board& b, bool right, int slot) const {
    // المصطلحات يمين الشاشة، والأوصاف يسارها
    const World::Screen& s = world.screens[world.screen(b.screen)];
    const float w = (float)s.rt.texture.width, h = (float)s.rt.texture.height;
    const int n = (int)b.data->pairs.size();
    if (!b.data->image.empty()) {
        if (right) return {1040, 116 + slot * std::min(94.0f, 660.0f / n), 364, std::min(94.0f, 660.0f / n) - 10};
        const auto& c = b.data->at[b.shuffle[slot]];
        return {c[0] - 36, c[1] - 36, 72, 72};
    }
    if (b.screen == "parts") {
        // يسار الشاشة رسمة، ومواضع أرقامها عند الأجزاء
        static const Vector2 at[8] = {{92, 560}, {596, 316}, {584, 738}, {446, 412}, {926, 432}, {456, 716}, {938, 232}, {946, 548}};
        if (right) return {1040, 176 + slot * 76.0f, 364, 66};
        const Vector2 c = at[b.shuffle[slot]];
        return {c.x - 36, c.y - 36, 72, 72};
    }
    const float top = 176, row = (h - top - 24) / n, term = w * (n > 5 ? 0.34f : 0.46f);
    return right ? Rectangle{w - 36 - term, top + slot * row, term, row - 12} : Rectangle{36, top + slot * row, w - 72 - term - 70, row - 12};
}
Rectangle Game::orderRect(int slot) const { return {slot % 2 ? 36.0f : 716.0f, 170.0f + slot / 2 * 152, 656, 136}; }

int Game::tileUnder(Vector3* at) const {
    const Board* b = board();
    const Sequence* q = sequence();
    if (!b && !q) return -1;
    const World::Screen& s = world.screens[world.screen(b ? b->screen : q->screen)];
    const Vector3 n = {sinf(s.yaw), 0, cosf(s.yaw)}, r = {cosf(s.yaw), 0, -sinf(s.yaw)}, e = player.eye(), d = player.dir();
    const float k = Vector3DotProduct(d, n);
    if (k > -0.05f) return -1;
    const float t = Vector3DotProduct(s.center - e, n) / k;
    if (t < 0.3f || t > Hands::kRange) return -1;
    const Vector3 p = e + d * t, o = p - s.center;
    const float w = (float)s.rt.texture.width, h = (float)s.rt.texture.height;
    const Vector2 px = {(Vector3DotProduct(o, r) / s.w + 0.5f) * w, (0.5f - o.y / s.h) * h};
    if (at) *at = p + n * 0.05f;
    if (q) {
        for (int i = 0; i < (int)q->shuffle.size(); i++) if (CheckCollisionPointRec(px, orderRect(i))) return I_Tile + i;
        return -1;
    }
    for (int i = 0; i < (int)b->data->pairs.size(); i++) for (int side = 0; side < 2; side++)
        if (CheckCollisionPointRec(px, boardRect(*b, side, i))) return I_Tile + side * 50 + i;
    return -1;
}
Vector3 Game::tilePos(const std::string& screen, int id) const {
    const World::Screen& s = world.screens[world.screen(screen)];
    const Board* b = boardOn(screen);
    const Rectangle r = b ? boardRect(*b, id - I_Tile >= 50, (id - I_Tile) % 50) : orderRect(id - I_Tile);
    return screenPoint(s, {r.x + r.width / 2, r.y + r.height / 2});
}
int Game::tileOf(const std::string& screen, bool right, int pair) const {
    const Board& b = *boardOn(screen);
    if (right) return I_Tile + 50 + pair;
    for (int i = 0; i < (int)b.shuffle.size(); i++) if (b.shuffle[i] == pair) return I_Tile + i;
    return -1;
}
int Game::orderTile(const std::string& screen, int step) const {
    for (const Sequence& s : sequences_) if (s.screen == screen) for (int i = 0; i < (int)s.shuffle.size(); i++) if (s.shuffle[i] == step) return I_Tile + i;
    return -1;
}

void Game::grabPoints() {
    grabs_.clear();
    if (!hands.wearing || modal != None) return;
    for (const Gadget& g : gadgets.all) {
        const Vector3 n = {sinf(g.yaw), 0, cosf(g.yaw)};
        if (g.type == Gadget::Lever && g.on && g.t < 0.5f) grabs_.push_back({g.id, g.pos + n * 0.24f + Vector3{0, 0.18f, 0}, 0.22f});
        if (g.type == Gadget::Palm && g.on) grabs_.push_back({g.id, g.pos + n * 0.06f, 0.26f});
        if ((g.type == Gadget::Source || g.type == Gadget::Sink) && g.on) grabs_.push_back({g.id, g.pos + n * 0.30f, 0.24f});
    }
    if (!map() && !progress.vent) grabs_.push_back({I_Vent, world.doors[world.door("vent")].pos + Vector3{0, 0.5f, -0.05f}, 0.42f});
    const bool sorting = task() && task()->kind == "sort";
    if (progress.step == Q_Sort || progress.step == Q_Kinds || sorting) {
        const bool second = progress.step == Q_Kinds;
        for (size_t i = 0; i < items_.size(); i++) if (!sorted[i] && lessons.sort[i].wing == wing() && hands.hand[0].carry != I_Item + (int)i && hands.hand[1].carry != I_Item + (int)i) {
            const BoundingBox b = world.props[items_[i]].box;
            grabs_.push_back({I_Item + (int)i, (b.min + b.max) * 0.5f, 0.16f});
        }
        if (sorting) {
            if (hands.hand[0].carry >= 0 || hands.hand[1].carry >= 0) for (int k = 0; k < (int)binNames().size(); k++) grabs_.push_back({I_Kind + k, world.marks["bin" + std::to_string(k)] + Vector3{0, 0.14f, 0}, 0.46f});
        } else if (second && (hands.hand[0].carry >= 0 || hands.hand[1].carry >= 0))
            for (int k = 0; k < 6; k++) grabs_.push_back({I_Kind + k, world.marks["kind" + std::to_string(k)] + Vector3{0, 0.14f, 0}, 0.46f});
        else if (hands.hand[0].carry >= 0 || hands.hand[1].carry >= 0) {
            grabs_.push_back({I_BinLiving, world.marks["binLiving"] + Vector3{0, 0.7f, 0}, 0.42f});
            grabs_.push_back({I_BinDead, world.marks["binDead"] + Vector3{0, 0.7f, 0}, 0.42f});
        }
    }
    Vector3 at;
    const int tile = tileUnder(&at);
    if (tile >= 0) grabs_.push_back({tile, at, 0.2f});
}

void Game::grabbed(int, int id) {
    if (id >= I_Task) { grabbedWing(id); return; }
    if (id >= I_Tile) { pressTile(id); return; }
    if (id == I_Vent) {
        progress.vent = true;
        apply();
        save();
        monster.hear(world.doors[world.door("vent")].pos, 12);
        particles.puff(world.doors[world.door("vent")].pos + Vector3{0, 0.5f, -0.2f}, 0.3f, 8);
        return;
    }
    Gadget* g = gadgets.find(id);
    if (!g) { if (id >= I_Item) audio.play("pickup", 0.6f); return; }
    if (id == I_Palm) {
        if (progress.step != Q_Palm || world.wing() != 2) return;
        setStep(Q_ReadNames);
        g->t = 1;
        audio.playAt("done", g->pos, 0.8f);
        audio.playAt("unlock", g->pos, 0.9f);
        return;
    }
    if (g->type != Gadget::Lever) { audio.playAt("zap", g->pos, 0.6f); return; }
    audio.playAt("lever", g->pos, 1);
    world.markLampsNear(g->pos, 0.5f);
    if (id == I_Lever1) {
        setStep(Q_Circuit);
        audio.play("generator_loop", 0.4f);
        teacher->cut("glove_3");
    } else if (id == I_BarsLever) {
        progress.bars = true;
        apply();
        save();
        ui->toast("انفتح الطريق المختصر إلى الممر الجنوبي");
    } else if (id == I_GateLever) {
        setStep(Q_Sword);
        monster.despawn();
    } else if (id == I_SlabLever) {
        // تسقط البوابة وتدفع ما تحتها إلى الممر
        if (monster.pos.z < 12.9f) { monster.pos.z = 13.2f; monster.dropPath(); }
        setStep(Q_Petal);
        shake_ = 2;
        eventT_ = 0;
        particles.puff({96.5f, 0.3f, 11.2f}, 1.4f, 18);
        teacher->cut("slab_1");
        say("petal_1");
    }
}

void Game::placeItem(int i, bool inBin) {
    const SortItem& it = lessons.sort[i];
    const BoundingBox b = world.modelData(world.props[items_[i]].model).bounds;
    const Vector3 c = (b.min + b.max) * 0.5f;
    Vector3 at;
    float k = it.scale;
    if (it.wing > 2) {
        int j = 0, n = 0, before = 0;
        for (int k = 0; k < (int)items_.size(); k++) if (lessons.sort[k].wing == it.wing) { n++; j += k < i; before += k < i && lessons.sort[k].bin == it.bin; }
        const float yaw = world.yaws.count("sortTable") ? world.yaws["sortTable"] * DEG2RAD : 0;
        const Vector3 along = {cosf(yaw), 0, -sinf(yaw)};
        at = inBin ? world.marks["bin" + std::to_string(it.bin)] + along * (0.24f * (before % 3 - 0.5f)) : world.marks["sortTable"] + along * ((j - (n - 1) / 2.0f) * 0.52f);
    } else if (it.wing == 2) {
        const int j = i - (sortedCount(1, true));
        at = inBin ? world.marks["kind" + std::to_string(it.bin)] : world.marks["sortTable2"] + Vector3{-1.75f + j * 0.70f, 0, j % 2 ? 0.08f : -0.08f};
    } else if (inBin) {
        const Vector3 bin = world.marks[it.living ? "binLiving" : "binDead"];
        const float a = i * 2.1f;
        at = bin + Vector3{cosf(a) * 0.15f, 0.12f + 0.07f * (i / 2), sinf(a) * 0.15f};
        k *= 0.85f;
    } else at = world.marks["sortTable"] + Vector3{-0.95f + i * 0.38f, 0, 0.10f * (i % 2 ? 1 : -1)};
    world.moveProp(items_[i], MatrixMultiply(MatrixMultiply(MatrixTranslate(-c.x, -b.min.y, -c.z), MatrixScale(k, k, k)), trs(at, i * 1.1f)));
    world.markLampsNear(at, 1);
}

void Game::dropped(int id, Vector3 at, int on) {
    const int i = id - I_Item;
    if (i < 0 || i >= (int)items_.size()) return;
    const SortItem& it = lessons.sort[i];
    if (it.wing > 2) {
        if (on < I_Kind || on >= I_Kind + 20) { placeItem(i, false); audio.playAt("thud", at, 0.4f, 1.4f); return; }
        if (on - I_Kind != it.bin) {
            placeItem(i, false);
            audio.play("wrong", 0.6f);
            ui->toast(it.name + ": ليس مكانها عند \"" + binNames()[on - I_Kind] + "\". راجع محطتها.", 4, true);
            say("sort_bad");
            return;
        }
        sorted[i] = 1;
        placeItem(i, true);
        audio.play("correct", 0.6f);
        ui->toast(it.name + ". " + it.why, 6);
        if (sortedCount(it.wing) == sortedCount(it.wing, true)) finishTask();
        return;
    }
    if (it.wing == 2 && on >= I_Kind && on < I_Kind + 6) {
        if (on - I_Kind != it.bin) {
            placeItem(i, false);
            audio.play("wrong", 0.6f);
            ui->toast(it.name + ": ليست من مملكة " + lessons.kingdoms[on - I_Kind] + ". راجع محطتها.", 4, true);
            say("kinds_bad");
            return;
        }
        sorted[i] = 1;
        placeItem(i, true);
        audio.play("correct", 0.6f);
        ui->toast(it.name + ". " + it.why, 6);
        if (sortedCount(2) == sortedCount(2, true)) {
            setStep(Q_Parts);
            audio.play("done", 0.7f);
            teacher->cut("parts_1");
        }
        return;
    }
    if (on != I_BinLiving && on != I_BinDead) { placeItem(i, false); audio.playAt("thud", at, 0.4f, 1.4f); return; }
    if ((on == I_BinLiving) != it.living) {
        placeItem(i, false);
        audio.play("wrong", 0.6f);
        ui->toast(it.name + ": " + (it.living ? "ليس هذا مكانه." : "هل يتكون من خلايا؟"), 4, true);
        say("sort_bad");
        return;
    }
    sorted[i] = 1;
    placeItem(i, true);
    audio.play("correct", 0.6f);
    ui->toast(it.name + ". " + it.why, 5);
    if (sortedCount(1) == sortedCount(1, true)) {
        setStep(Q_Match);
        audio.play("done", 0.7f);
        teacher->cut("sort_ok");
    }
}

void Game::pressTile(int id) {
    if (Sequence* q = const_cast<Sequence*>(sequence())) {
        const int slot = id - I_Tile, step = q->shuffle[slot];
        if (step < q->next) return;
        if (step == q->next) {
            q->next++;
            audio.play("correct", 0.5f, 1 + q->next * 0.03f);
            if (q->next == (int)q->shuffle.size() && task()) finishTask();
            else if (q->next == (int)q->shuffle.size()) { const char* line = q->line; setStep(progress.step + 1); audio.play("done", 0.7f); teacher->cut(line); }
        } else {
            q->bad = slot;
            q->flash = 0.8f;
            audio.play("wrong", 0.6f);
            ui->toast(task() ? "ليس بعد. ما الذي يسبق \"" + q->data->steps[step] + "\"؟" : wing() == 2 ? "ليس بعد. أي مستوى أوسع من \"" + q->data->steps[step] + "\" ولم تضعه؟" : "ليس بعد. فكّر: ماذا يحدث قبل \"" + q->data->steps[step] + "\"؟", 4, true);
        }
        return;
    }
    Board* active = const_cast<Board*>(board());
    if (!active) return;
    Board& b = *active;
    const int side = id - I_Tile >= 50, slot = (id - I_Tile) % 50, pair = side ? slot : b.shuffle[slot];
    if (b.done[pair]) return;
    audio.play("tick", 0.6f, side ? 1.2f : 1);
    b.pick[side] = b.pick[side] == slot ? -1 : slot;
    if (b.pick[0] < 0 || b.pick[1] < 0) return;
    if (b.shuffle[b.pick[0]] == b.pick[1]) {
        b.done[b.pick[1]] = 1;
        audio.play("correct", 0.6f);
        hands.spark = 1;
        if (std::count(b.done.begin(), b.done.end(), 1) == (int)b.done.size()) {
            if (task()) { finishTask(); return; }
            audio.play("done", 0.8f);
            setStep(progress.step + 1);
            teacher->cut(b.line);
            if (progress.step == Q_Shelf) spawnMonster(true);
        }
    } else {
        b.bad = 0.8f;
        audio.play("wrong", 0.6f);
        ui->toast((b.screen == "parts" || !b.data->image.empty() ? "هذا الرقم ليس على: \"" : "هذا الوصف ليس لـ\"") + b.data->pairs[b.pick[1]].first + "\". راجع محطتها أو دفترك.", 4, true);
    }
    b.pick[0] = b.pick[1] = -1;
}

// التيار يمر من المصدر عبر الجسم إلى المقبس إذا أمسكتهما اليدان معًا
void Game::circuit(float dt) {
    int src = -1, sink = -1;
    for (int s = 0; s < 2; s++) if (hands.hand[s].state == Hand::Hold) {
        const int g = hands.hand[s].grab;
        if (g == I_Source1 || g == I_Source2 || g == I_Source3 || (g >= I_Task && g % 10 == 0 && task() && task()->kind == "power")) src = s;
        if (g == I_Sink1 || g == I_Sink2 || g == I_Sink3 || (g >= I_Task && g % 10 == 1 && task() && task()->kind == "power")) sink = s;
    }
    if (src < 0 || sink < 0) {
        charge_ = std::max(0.0f, charge_ - dt * 2);
        if (chargeSound_) { audio.stop(chargeSound_, 0.1f); chargeSound_ = 0; }
        return;
    }
    if (!chargeSound_) chargeSound_ = audio.play("charge", 0.7f);
    charge_ += dt / 1.2f;
    hands.spark = 1;
    shake_ = std::max(shake_, 0.25f);
    const Vector3 a = hands.hand[src].pos, b = hands.hand[sink].pos, chest = player.eye() + player.dir() * 0.5f - Vector3{0, 0.42f, 0};
    particles.arc(a, chest, 0.7f + charge_ * 0.6f);
    particles.arc(chest, b, 0.7f + charge_ * 0.6f);
    if (rnd(0, 1) < dt * 14) { particles.burst(b, player.pos - b, 6, 2.5f, {150, 200, 255, 255}); audio.playAt("zap", b, 0.7f, rnd(0.8f, 1.2f)); }
    if (charge_ < 1) return;
    charge_ = 0;
    audio.play("done", 0.7f);
    audio.play("zap", 1);
    stun_ = 0.25f;
    if (task()) { if (task()->kind == "power") finishTask(); }
    else if (progress.step == Q_Circuit) { setStep(Q_Card); teacher->cut("glove_4"); }
    else if (progress.step == Q_Round) setStep(Q_Leave);
    else if (progress.step == Q_Lift) { setStep(Q_Badge); teacher->cut("lift_1"); }
}

void Game::swung() {
    if (recharge_ > 0) {   // الشحنة تُفرَّغ مع كل صعقة، فلا يعتمد عليه وحده
        audio.play("zap", 0.25f, 1.6f);
        ui->toast("السيف يشحن. بقي " + std::to_string((int)ceilf(recharge_)) + " ثانية.", 2, true);
        monster.hear(player.pos, 5);
        return;
    }
    const Vector3 e = player.eye(), d = player.dir(), v = monster.chest() - e;
    const float dist = Vector3Length(v);
    const bool hit = monster.active() && (Vector3Distance(e, monster.head()) < 2.9f || dist < 3.0f) && Vector3DotProduct(v / std::max(0.1f, dist), d) > 0.35f;
    if (hit && lastHit()) return;
    if (hit && monster.stun(6)) {
        recharge_ = 12;
        audio.playAt("zap", monster.head(), 1.4f, 0.8f);
        audio.playAt("hurt", monster.head(), 1.4f, 0.7f, 40);
        particles.burst(monster.head(), e - monster.head(), 60, 5, {140, 200, 255, 255});
        stun_ = 0.5f;
        shake_ = 1.4f;
        if (task() && task()->kind == "fight") finishTask();
        if (progress.step == Q_Fight) { setStep(Q_Round); hands.sword = true; teacher->cut("sword_3"); }
        return;
    }
    const Hit h = world.raycast(e, d, 1.6f, World::RaySight | World::RayProps);
    if (h.hit) { particles.burst(h.pos + h.normal * 0.03f, h.normal, 26, 3, {150, 200, 255, 255}); audio.playAt("zap", h.pos, 0.6f, 1.2f); }
    monster.hear(player.pos, 9);
}

void Game::die() {
    dying = 0.001f;
    progress.caught++;
    falls_++;
    mercy();
    modal = None;
    if (hiding >= 0) { world.doors[world.hides[hiding].door].target = 1; }
    const Vector3 d = monster.pos - player.pos;
    faceYaw_ = angleTo(d);
    const Vector3 f = {sinf(faceYaw_), 0, -cosf(faceYaw_)};
    monster.startle(player.eye(), f);
    teacher->hush();
    audio.play("scream", 1.4f, 0.8f);
    audio.play("roar", 1.1f, 0.7f);
    audio.play("stinger", 1);
}

// ---------------------------------------------------------------- الاختبار والنوافذ

void Game::startQuiz() {
    quiz = {};
    quiz.chapter = wing() - 1;
    const Chapter& c = lessons.chapters[quiz.chapter];
    std::vector<int> all(c.questions.size());
    for (size_t i = 0; i < all.size(); i++) all[i] = (int)i;
    std::shuffle(all.begin(), all.end(), rng_);
    all.resize(c.count);
    quiz.pick = all;
    for (int i : all) {
        std::vector<int> o(c.questions[i].options.size());
        for (size_t k = 0; k < o.size(); k++) o[k] = (int)k;
        std::shuffle(o.begin(), o.end(), rng_);
        quiz.order.push_back(o);
    }
    modal = Test;
    if (!automated) EnableCursor();
}
void Game::answer(int option) {
    const Question& k = lessons.chapters[quiz.chapter].questions[quiz.pick[quiz.at]];
    quiz.chosen = option;
    const int part = std::clamp(k.lesson.back() - '1', 0, 3);
    quiz.totalBy[part]++;
    if (option == k.answer) { quiz.right++; quiz.rightBy[part]++; audio.play("correct", 0.7f); return; }
    quiz.wrong.push_back(quiz.pick[quiz.at]);
    audio.play("wrong", 0.8f);
    alarm_ = 9;
    if (map()) { if (!monster.active()) spawnMonster(true); monster.summon(world.marks["quizAlarm"], 13); }
    else monster.summon(quiz.chapter ? Vector3{92.3f, 0, 57.4f} : Vector3{44.2f, 0, 15.2f}, 13);
    if (quiz.wrong.size() == 1) teacher->cut("quiz_bad");
}

void Game::runModal(const Input& in, float dt) {
    readAge_ += dt;
    endAge_ += dt * (modal == Ending);
    const bool leave = in.pause || (in.use && readAge_ > 0.25f);
    auto close = [&] { modal = None; if (!automated) DisableCursor(); };
    if (modal == Reading && (leave || in.ui.ok)) { audio.play("page", 0.5f); close(); }
    else if (modal == Notebook) {
        const int n = (int)lessons.notes.size();
        if (in.ui.down || in.ui.left) page = (page + 1) % n;
        if (in.ui.up || in.ui.right) page = (page + n - 1) % n;
        if (in.pause) { audio.play("book_close", 0.5f); close(); }
    } else if (modal == Keypad && in.pause) close();
}

// ---------------------------------------------------------------- الأصوات المستمرة

void Game::sounds(float dt) {
    const Vector3 e = viewEye();
    auto bed = [&](const char* name, float gain, float pitch = 1) {
        int& h = loops_[name];
        if (!h) { if (gain < 0.004f) return; h = audio.loop(name, 0); }
        audio.set(h, gain, pitch);
    };
    const Room& r = world.rooms[std::max(0, world.roomAt(e))];
    const bool title = menu();
    const bool dark = r.roam || r.arena || r.key == "vent" || r.key == "duct" || title;
    auto ease = [&](const char* n, float want, float pitch = 1) { float& l = level_[n]; l = approach(l, want, 1.4f, std::max(dt, 0.001f)); bed(n, l, pitch); };
    const bool out = state == Paused || modal == Notebook;
    const float k = out ? 0.3f : 1;
    const bool later = map() > 0;
    ease("ambient_1_loop", (dark ? 0.30f : 0) * k);
    ease("ambient_2_loop", (r.key == "hall" || r.key == "office" ? 0.28f : 0) * k);
    ease("ambient_3_loop", (r.key == "library" || r.key == "save" || r.key == "start" || r.key == "reading" || r.key == "museum" || r.key == "records" || (later && r.safe) ? 0.16f : 0) * k);
    ease("ambient_4_loop", (r.arena || r.key == "gate3" || r.key == "wing2" || r.key == "c2" || r.key == "wet" || (later && !r.safe && !r.roam) ? 0.26f : 0) * k);
    ease("hum_loop", (r.safe && r.key != "library" && r.key != "vent" ? 0.10f : 0.02f) * k);
    ease("drone_loop", (0.05f + 0.35f * danger) * k);
    ease("chase_loop", (monster.hunting() && !title ? 0.55f : 0) * k);
    ease("heart", (danger > 0.35f && !title ? (danger - 0.35f) * 0.9f : 0) * k, 0.9f + 0.5f * danger);
    ease("alarm_loop", (alarm_ > 0 ? 0.30f : 0) * k);
    ease("rain_loop", (r.key == "yard" || r.key == "porch" ? 0.55f : r.key == "home" ? (world.doors[world.door("street")].open > 0.1f ? 0.42f : 0.20f) : r.key != "hall" || map() ? 0 : world.doors[world.door("front")].open > 0.1f ? 0.26f : 0.05f) * k);
    if (loops_.count("steam") == 0) {
        loops_["steam"] = 1;
        for (const Vector3& p : world.steam) audio.loopAt("steam_loop", p, 0.35f, 9);
        for (const Prop& p : world.props) if (p.model == world.model("portable_generator")) audio.loopAt("generator_loop", (p.box.min + p.box.max) * 0.5f, 0.30f, 9);
        if (!map()) audio.loopAt("water_loop", {21.5f, -4, 16.5f}, 0.5f, 12);
        for (const World::Hum& h : world.hums) audio.loopAt(h.name, h.pos, h.gain, h.range);
    }
    if (state == Play && !out && dark && (farIn_ -= dt) <= 0) {
        farIn_ = rnd(18, 45);
        const float a = rnd(0, 6.28f);
        audio.playAt("far", e + Vector3{cosf(a) * 11, rnd(0, 3), sinf(a) * 11}, 0.8f, rnd(0.8f, 1.05f), 40);
    }
    if (state == Play && player.winded && !audio.playing(loops_["pant"])) loops_["pant"] = audio.play("pant", 0.5f);
    audio.update(dt, e, state == Film ? Vector3Normalize(Vector3CrossProduct(film_.dir, {0, 1, 0})) : player.right(), r.reverb, [this, e](Vector3 p) { return world.sees(e, p); });
}

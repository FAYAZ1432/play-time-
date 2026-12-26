// اللعبة نفسها: مسار المهام، والألغاز، والوحش، والواجهة، وما يحدث كل إطار.
#pragma once
#include <memory>
#include "Actor.h"
#include "Gadgets.h"
#include "Hands.h"
#include "Lessons.h"
#include "Monster.h"
#include "Nav.h"
#include "OwnHands.h"
#include "Particles.h"
#include "Player.h"
#include "Save.h"
#include "Teacher.h"
#include "UI.h"

enum Quest {
    Q_Gloves, Q_Lever, Q_Circuit, Q_Card, Q_ToLibrary, Q_ReadLife, Q_Sort, Q_Match, Q_North,
    Q_ReadScience, Q_Order, Q_Gull, Q_Code, Q_Quiz, Q_Gate, Q_Sword, Q_Fight, Q_Round, Q_Leave,
    // الجناح الثاني
    Q_Palm, Q_ReadNames, Q_Levels, Q_Terms, Q_Shelf, Q_Lift, Q_Badge, Q_Museum, Q_ReadKinds, Q_Kinds, Q_Parts, Q_Vault, Q_Wet, Q_Quiz2, Q_Run, Q_Petal, Q_End
};

struct Input {
    PlayerInput move;
    bool hand[2] = {false, false}, handHeld[2] = {false, false};
    bool use = false, light = false, sword = false, hide = false, notebook = false, pause = false, fps = false;
    UiInput ui;
    int raw = 0;                 // أي زر ضُغط، لتغيير الأزرار
};

class Game {
public:
    enum State { Title, Play, Paused, Options, Keys, Film };
    enum Modal { None, Reading, Notebook, Keypad, Test, Report, Ending };

    bool load(const std::string& assets, bool quiet = false);
    void unload();
    Input readInput();
    // يحدّث ويرسم؛ out فارغ للشاشة
    void frame(const Input& in, float dt, RenderTexture2D* out = nullptr);
    enum Scene { Desk, Home, Outside, Hall, Scare, Chase, Safe };   // مراحل المشهد الافتتاحي
    int filmScene() const { return film_.scene; }
    int filmCaught() const { return film_.fails; }
    const std::string& filmLabel() const { return film_.label; }
    void newGame();              // يبدأ بالمشهد الافتتاحي
    float filmTime() const { return film_.c; }
    void resume();
    void setStep(int step);      // ينتقل إلى مرحلة ويضبط العالم عليها
    std::string objective() const;
    std::string progressLine() const;
    int noteCount() const;
    bool known(int note) const;  // هل قُرئت هذه الصفحة
    int wing() const { return progress.step >= 300 ? progress.step / 100 : progress.step >= Q_Palm ? 2 : 1; }
    // الأجنحة من الثالث إلى الثامن، في GameWing.cpp
    int map() const { return world.map; }
    int taskIndex() const { return progress.step % 100; }
    const WingData* wingData() const { const auto it = lessons.wings.find(world.map); return it == lessons.wings.end() ? nullptr : &it->second; }
    const Task* task() const { const WingData* d = progress.step >= 300 ? wingData() : nullptr; return d && taskIndex() < (int)d->tasks.size() ? &d->tasks[taskIndex()] : nullptr; }
    int chainNext() const { return chain_; }
    std::vector<int> taskGadgets() const;    // أرقام أجهزة المهمة الحالية
    int roomNow() const { return std::max(0, world.roomAt(player.pos)); }
    const std::string& roomKey() const { return world.rooms[roomNow()].key; }

    bool quit = false, automated = false;
    bool blind = false;          // للاختبار السريع: بلا رسم العالم
    State state = Title;
    Modal modal = None;
    Progress progress;
    Settings settings;
    Lessons lessons;
    World world;
    Player player;
    Hands hands;
    Monster monster;
    Actor actor;                 // جسم الشخصية: حركتها وظلها في المشهد
    OwnHands ownHands;           // يداها كما تراهما
    Renderer renderer;
    Audio audio;
    ArabicText text;
    Quiz quiz;
    std::unique_ptr<Teacher> teacher;
    std::unique_ptr<UI> ui;
    Gadgets gadgets;
    Particles particles;
    bool light = true;
    int hiding = -1;             // رقم الخزانة
    float dying = 0;             // زمن الجمب سكير ثم الإظلام
    float danger = 0;
    std::string typed;
    int page = 0;
    std::vector<int> sorted;     // لكل عنصر: 0 على الطاولة، 1 في حاويته
    int lit = -1;                // الشيء القريب الذي يتفاعل معه زر التفاعل

    // مواضع بلاطات الشاشات في العالم، يستعملها اللعب والاختبار
    Vector3 tilePos(const std::string& screen, int id) const;
    int tileOf(const std::string& screen, bool right, int pair) const;   // رقم البلاطة لزوج معين
    bool objectiveSpot(Vector3& at) const { return target(at); }
    int orderTile(const std::string& screen, int step) const;            // بلاطة الخطوة رقم step
    Nav nav;
    float clock() const { return time_; }
    Vector3 itemPos(int i) const { const Prop& p = world.props[items_[i]]; return (p.box.min + p.box.max) * 0.5f; }
    void goToWing(int n);
    void placeAtSpawn();
    bool doneBefore(const std::string& until) const;     // هل انتهت مهمة تفتح هذا المفتاح
    bool target(Vector3& at) const;

private:
    enum Ids { I_Lever1 = 1, I_Source1, I_Sink1, I_Vent, I_BarsLever, I_GateLever, I_Source2, I_Sink2, I_BinLiving, I_BinDead,
               I_Palm, I_Source3, I_Sink3, I_SlabLever, I_Badge, I_Fuse, I_Tag, I_Item = 20, I_Kind = 400, I_Tile = 500, I_Task = 800 };
    enum Once { S_Dark = 15, S_Spore = 48, S_Fall, S_Wrong };
    struct Board { std::string screen; const Pairs* data; int step; const char *off, *line; std::vector<int> shuffle; std::vector<char> done; int pick[2] = {-1, -1}; float bad = 0; int badTile = -1; };
    struct Sequence { std::string screen; const Steps* data; int step; const char *off, *line; std::vector<int> shuffle; int next = 0, bad = -1; float flash = 0; };
    struct Spore { Vector3 pos; float age, life; };
    struct Use { std::string label; std::function<void()> act; Vector3 pos; float reach; };

    void buildMap(int map);      // عالم جديد وأجهزته
    void enterMap(int map);      // مع شاشة انتظار إذا تغيرت الخريطة
    void applyWing();
    void finishTask();
    void playWing(float dt);
    void playSpecial(float dt);  // ما يخص جناحًا واحدًا
    void thingsWing(const std::function<void(Vector3, float, const std::string&, std::function<void()>)>& add);
    void enterWing(const std::string& key);
    bool targetWing(Vector3& at) const;
    std::string progressWing() const;
    bool grabbedWing(int id);
    void learn(int note);
    bool told(const std::string& key) { return !progress.told.insert(key).second; }
    void burn(const char* why, Vector3 back, float yaw);
    const std::vector<std::string>& binNames() const { return wing() > 2 && wingData() ? wingData()->bins : lessons.kingdoms; }
    void startFilm();
    void film(const Input& in, float dt);
    void endFilm();
    void enterFactory();         // أول اللعب بعد المشهد
    void doorNoises();
    bool menu() const { return state != Play && state != Paused && state != Film && from_ == Title; }
    bool filming() const { return live_ == Film && state != Title; }
    Vector3 viewEye() const { return filming() ? film_.eye : player.eye(); }
    Vector3 viewDir() const { return filming() ? film_.dir : player.dir(); }
    void apply();
    bool hunted() const;         // مراحل يتجول فيها الوحش
    // الجناح الثاني، في Game2.cpp
    void apply2();
    void play2(float dt);
    void things2(const std::function<void(Vector3, float, const std::string&, std::function<void()>)>& add);
    void enter2(const std::string& key, bool first);
    void turnWheel(int k);
    bool target2(Vector3& at) const;
    std::string objective2() const;
    void drawParts(const Board& b, int hot);
    void once(int bit, const char* line) { if (!(progress.said >> bit & 1)) { progress.said |= 1ull << bit; teacher->cut(line); } }
    const Board* board() const { for (const Board& b : boards_) if (b.step == progress.step) return &b; return nullptr; }
    const Sequence* sequence() const { for (const Sequence& s : sequences_) if (s.step == progress.step) return &s; return nullptr; }
    const Board* boardOn(const std::string& screen) const { for (const Board& b : boards_) if (b.screen == screen) return &b; return nullptr; }
    int sortedCount(int wing, bool all = false) const;
    void save();
    void openTitle();
    void openPause();
    void openOptions();
    void openKeys(int selected = 0);
    void applySettings();
    void play(const Input& in, float dt);
    void enterRoom(int room);
    void feet();
    void useThings(const Input& in);
    void read(const std::string& key);
    void grabPoints();
    void grabbed(int side, int id);
    void dropped(int id, Vector3 at, int on);
    void pressTile(int id);
    void placeItem(int i, bool inBin);
    void circuit(float dt);
    void swung();
    void hide(int locker);
    void die();
    void spawnMonster(bool far);
    void startQuiz();
    void answer(int option);
    void runModal(const Input& in, float dt);
    void sounds(float dt);
    void drawScreens();
    void drawBoard(const Board& b);
    void drawOrder(const Sequence& s);
    Rectangle boardRect(const Board& b, bool right, int slot) const;
    Rectangle orderRect(int slot) const;
    int tileUnder(Vector3* at) const;
    Vector3 screenPoint(const World::Screen& s, Vector2 px) const;
    void render(const Input& in, float dt, RenderTexture2D* out);
    void drawUi(const Input& in, float dt);
    void say(const char* key) { teacher->say(key); }
    std::string key(Action a) const { return keyName(settings.keys[a]); }

    struct Cinema {
        int scene = 0;
        float t = 0, c = 0;             // زمن المشهد كله، وزمن مرحلته
        float fov = 64, roll = 0, bolt = 0, hint = 0;
        Vector3 eye{}, dir{0, 0, -1}, torch{}, torchDir{0, 0, -1};
        std::string label;              // ما يفعله زر التفاعل الآن
        float wait = -1, waited = 0;    // ما بقي من الوقت للضغط (1..0، وسالب بلا حد)، وكم انتظر
        size_t leg = 0;                 // المحطة التالية في طريق المرحلة
        Vector2 glance{};               // التفاتة الفأرة
        int message = 0;                // ما وصل إلى الهاتف
        float phone = 0;                // كم يبقى الهاتف مرفوعًا
        float read = -1, scare = -1, grab = -1, caught = -1, worn = -1;   // متى حدث كل منها
        bool taken = false, lightOn = false, warned = false, called = false, opened = false;
        int act = 0;                    // ما تمتد إليه اليد
        float actT = 0;
        Vector3 actAt{};
        Vector3 beast{}, perch{}, above{}, ahead{};
        std::vector<Vector3> trail;     // أثر اللاعب، يتبعه الوحش
        size_t step = 0;
        int fails = 0;
    } film_;
    State live_ = Play;          // ما نعود إليه بعد الإيقاف المؤقت
    void clearFilm();
    void scene(int next);
    Frame frame_;
    Texture2D art_{};            // رسمة الشاشة العلمية
    std::string artPath_, assets_;
    std::vector<Board> boards_;
    std::vector<Sequence> sequences_;
    std::vector<Spore> spores_;
    float recharge_ = 0, sporeIn_ = 2, cough_ = 0, inSpore_ = 0;
    int chain_ = 0;              // كم جهازًا شُغّل من سلسلة المهمة
    float hold_ = 0, zoneT_ = 0, safeT_ = 0, navT_ = 0;
    std::vector<Vector3> ground_;    // آخر أماكن وقف فيها اللاعب، للعودة من الحفر
    mutable Vector3 guide_{}, guideFor_{};
    struct Host { Vector3 pos{}; float yaw = 0, look = 0, phase = 0, moving = 0; int body = -1, face = -1, stage = 0; bool ready = false; } host_;   // الأستاذ عبدالرحمن في الجناح الثامن
    void hostMove(float dt);
    void lastFight(float dt);
    bool lastHit();                  // ضربة السيف في المعركة الأخيرة
    // متوسط الإطارات في نصف ثانية، وأبطأ إطار فيها
    struct Meter {
        float time = 0, worst = 0, fps = 0, slow = 0;
        int n = 0;
        void add(float dt) { time += dt; worst = std::max(worst, dt); n++; if (time >= 0.5f) { fps = n / time; slow = worst * 1000; time = worst = 0; n = 0; } }
    } meter_;
    void drawMeter();
public:
    int falls_ = 0;                  // كم مرة أمسكه الوحش في هذه المهمة
    // الأجنحة الأولى أرحم، ثم تشتد. ومن يتعثر في مهمة يخف عنه الوحش
    void mercy() { static const float base[4] = {1, 0.76f, 0.84f, 0.92f}; monster.ease = std::max(0.58f, (wing() < 4 ? base[wing()] : 1.0f) - 0.07f * std::min(falls_, 4)); }
private:
    int aisle_ = 4;              // الممر المفتوح بين رفوف المخزن
    std::vector<int> items_;     // أرقام المجسمات
    std::vector<GrabPoint> grabs_;
    std::vector<Use> uses_;
    std::vector<unsigned> screenHash_;
    float time_ = 0, readAge_ = 0, charge_ = 0, wrong_ = 0, alarm_ = 0, shake_ = 0, black_ = 1, fade_ = 0, exitT_ = 0, hideT_ = 0, faceYaw_ = 0;
    float exposure_ = 1, stun_ = 0, seenCool_ = 0, farIn_ = 20, eventT_ = 0, endAge_ = 0, hallTime_ = 0;
    int room_ = -1, caughtLine_ = 0, rebinding_ = -1, chargeSound_ = 0, brokenAt_ = 0, exitDoor_ = 0;
    bool chased_ = false, hasSave_ = false, burst_ = false, vented_ = false;
    State from_ = Title;
    Vector3 flashDir_{0, 0, -1};
    std::map<std::string, int> loops_;
    std::map<std::string, float> level_;
    std::map<int, bool> lampLive_;
    std::mt19937 rng_{std::random_device{}()};
    float rnd(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng_); }
};

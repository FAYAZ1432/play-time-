// عالم اللعبة: شبكة خلايا نصف متر بارتفاعات مختلفة، وغرف وأبواب ومصابيح ومجسمات.
// البناء العام هنا، وتصميم الأجنحة في Wing1.cpp وWing2.cpp.
#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "ArabicText.h"
#include "Renderer.h"

enum class Surface { Concrete, Tile, Metal, Wood, Water, Soil, Grate, Count };

enum Mat {
    M_PLASTER, M_WORN_PLASTER, M_CONCRETE, M_CONCRETE_ROUGH, M_PANEL, M_WHITE_TILE, M_TILE, M_FLOOR_TILE, M_CHECK, M_LINO, M_PARQUET, M_PLANKS,
    M_WOOD, M_WOODPANEL, M_CONC_FLOOR, M_CONC_BROKEN, M_FACTORY, M_RUST, M_RUST_PLATE, M_METAL, M_METAL2, M_GRATE, M_GREENRUST, M_BLUEMETAL, M_PAINTMETAL,
    M_CORRUGATED, M_CEILTILE, M_YELLOWWALL, M_SOIL, M_BLACK, M_CHROME, M_WHITE, M_RED, M_YELLOW, M_GREEN, M_BLUEPAINT, M_BRASS, M_RUBBER, M_BONE, M_BOOKS, M_PAPER, M_SKY,
    M_MUSEUM, M_GREEN2, M_BOX, M_BOX2, M_RUG, M_COUNT
};

struct Room {
    std::string key, name;
    float x0, z0, x1, z1, floor, ceil;
    int floorMat, wallMat, ceilMat, dadoMat = -1;
    float dado = 0;
    Surface surface = Surface::Concrete;
    bool safe = false;      // لا يدخلها الوحش
    bool roam = false;      // يتجول فيها
    bool arena = false;     // يدخلها في المواجهات فقط
    int wing = 1;           // 0 مشتركة بين جناحين
    float reverb = 0.3f;    // طول الصدى
    float dust = 1;         // كثافة الضباب
    Vector3 albedo = {0.45f, 0.43f, 0.40f};
    BoundingBox box() const { return {{x0, floor, z0}, {x1, ceil, z1}}; }
};

struct Cell {
    int16_t room = -1;       // -1 جدار مصمت
    int16_t door = -1;       // رقم الباب إن كانت الخلية عتبة باب
    float floor = 0, ceil = 0;
    Surface surface = Surface::Concrete;
    int16_t floorMat = -1;
};

// صندوق اصطدام
struct Solid {
    BoundingBox b;
    bool on = true;
    bool sight = true;    // يحجب النظر والضوء
    bool hands = true;    // يوقف اليد المطاطية (القضبان لا توقفها)
    bool prop = false;    // أثاث: لا يحجب الضوء المخبوز
};

struct Hit {
    bool hit = false;
    float dist = 0;
    Vector3 pos{}, normal{};
    int solid = -1;
};

struct Prop {
    int model;
    Matrix m;
    BoundingBox box;
    int room;
    bool visible = true;
    bool shadow = true;
    int tag = 0;          // يستعمله اللعب للعثور على مجسم معين
    float size = 1;
};

struct Fixture {          // جسم المصباح المضيء
    Mesh3 mesh;
    Material3 mat;
    Vector3 glow;
    int lamp;
    int room;
};

enum class DoorType {
    Locker, Iron, Office, Steel, Double, Glass, Shutter, Keypad, White, Bars, Round, Vent, Jammed,
    Scissor, Oak, Shelf, Push, Frost, Bronze, Vault, Grid, Tilt, Slab, Petal,  // أبواب الجناح الثاني
    Iris, Strips, Airlock, Sluice, Hatch, Vines, Roots, Mirror, Disc, Rings, Hex, Silk, Blast   // أبواب الأجنحة من الثالث
};
struct Door {
    DoorType type;
    Vector3 pos;          // منتصف العتبة عند الأرض
    float yaw = 0;        // 0 يعني أن الباب يواجه محور Z
    float w = 1, h = 2.1f;
    float open = 0, target = 0, speed = 0.7f;
    bool locked = true;
    float swing = 1;
    int solid = -1;
    int room = 0;
    bool loud = false;
    float rattle = 0;
};

// كتلة تنزلق بما عليها: منصة المصعد، والرفوف المتحركة
struct Mover {
    std::string key;
    Vector3 travel;
    float t = 0, target = 0, speed = 0.4f;
    int room = 0;
    BoundingBox bounds;                       // قبل الحركة
    std::vector<int> solids;
    std::vector<BoundingBox> base;
    std::vector<std::pair<Mesh3, int>> parts;
    bool loud = false, stuck = false;
    Vector3 offset() const { return travel * (t * t * (3 - 2 * t)); }
};

enum class Flicker { Steady, Buzz, Broken, Pulse, Beacon, Dead };
struct LampLogic {
    Flicker mode = Flicker::Steady;
    float base = 1;       // 0 عند انقطاع التيار
    float scare = 0;      // ينطفئ مع اقتراب الوحش
    bool flees = false;   // يتأثر بالوحش
    float phase = 0;
    int group = 0;
};

class World {
public:
    static constexpr float kCell = 0.5f;
    static constexpr int kBorrow = 1000;                  // مصباح ينتظر بلاطة ظل من الجناح الآخر
    static constexpr int W = 200, H = 134;

    // map: صفر للجناحين الأول والثاني معًا، ثم خريطة مستقلة لكل جناح من الثالث إلى الثامن
    bool load(const std::string& assets, ArabicText& text, Renderer& r, int map = 0);
    void unload();
    void update(float dt, float time, Vector3 monster, bool monsterOut);

    // استعلامات
    const Cell& cell(float x, float z) const;
    const Cell& at(int cx, int cz) const { return cx < 0 || cz < 0 || cx >= W || cz >= H ? outside_ : cells_[cz * W + cx]; }
    int roomAt(Vector3 p) const { return cell(p.x, p.z).room; }
    int findRoom(const std::string& key) const;
    float floorAt(Vector3 p) const;                       // أعلى سطح تحت النقطة، شاملًا الصناديق
    bool blocked(const BoundingBox& b) const;
    enum RayMask { RaySight = 1, RayHands = 2, RayProps = 4 };
    Hit raycast(Vector3 from, Vector3 dir, float max, int mask, const std::vector<int>* only = nullptr) const;
    bool sees(Vector3 a, Vector3 b) const;

    // رسم
    void collect(Frame& f, const Vector3& eye, const Frustum& view, float time);
    void casters(const Vector3& pos, float range, const Frustum& fr, std::vector<DrawItem>& out) const;
    void markLampsNear(Vector3 p, float r);

    Mover* mover(const std::string& key) { for (Mover& m : movers) if (m.key == key) return &m; return nullptr; }
    BoundingBox crowd{{1e9f, 0, 0}, {1e9f, 0, 0}};        // جسم اللاعب: لا تنغلق عليه الكتل المتحركة
    int door(const std::string& key) const { const auto it = doorKeys.find(key); return it == doorKeys.end() ? -1 : it->second; }
    int addSolid(BoundingBox b, bool sight = true, bool hands = true, bool prop = false);
    // يسجل مجسمًا منحوتًا في اللعبة باسم، فيُستعمل كأي مجسم آخر
    int addModel(const std::string& name, Model3 m);
    void settle();                                        // تقفز الأبواب والكتل إلى وضعها الأخير، عند التحميل
    void setWing(int wing);                               // تُضاء مصابيح جناح واحد في كل مرة
    int wing() const { return wing_; }
    int addProp(const std::string& model, Vector3 pos, float yawDeg, float scale = 1, bool solid = true, int tag = 0);
    void moveProp(int prop, const Matrix& m);
    int model(const std::string& name);                   // يحمّل عند أول طلب
    const Model3& modelData(int m) const { return models_[m]; }
    Vector3 ambient(Vector3 p) const;                     // إضاءة الهواء عند نقطة

    std::vector<Room> rooms;
    std::vector<Solid> solids;
    std::vector<Door> doors;
    std::vector<Lamp> lamps;
    std::vector<LampLogic> lampLogic;
    std::vector<Prop> props;
    std::vector<Mover> movers;
    std::map<std::string, int> doorKeys;
    std::map<std::string, Vector3> marks;                 // مواضع مسماة يستعملها اللعب
    std::vector<Vector3> steam, drips, sparks;            // مصادر الجسيمات
    Material3 mats[M_COUNT];
    std::vector<uint64_t> pvs;                            // الغرف التي قد تُرى من كل غرفة
    bool alarm = false;
    int yard = -1;                                        // ساحة المصنع: لا تُرسم إلا في المشهد الافتتاحي
    bool outdoors = false;
    int porch = -1;                                       // عتبة البيت، ينزل فيها المطر
    int pane = -1;                                        // مصباح نافذة البيت، يضيء مع البرق
    float skyFlash = 0;                                   // برق
    struct Hide { Vector3 pos; float yaw; int door; };    // خزانة اختباء
    std::vector<Hide> hides;
    struct Screen { std::string key; Vector3 center; float yaw, w, h; RenderTexture2D rt; };
    std::vector<Screen> screens;                          // شاشات الألغاز، يرسم اللعب محتواها
    int screen(const std::string& key) const { for (size_t i = 0; i < screens.size(); i++) if (screens[i].key == key) return (int)i; return -1; }
    std::vector<int> moverSounds;
    std::vector<int> doorSounds;                          // أبواب بدأت تتحرك هذا الإطار
    std::string assets;
    // ما تحتاجه الأجنحة من الثالث
    int map = 0;
    std::map<std::string, float> yaws;                    // اتجاه وجه الجهاز المعلق في موضعه
    std::map<std::string, int> things;                    // مجسمات تؤخذ أو تختفي، بأسمائها
    struct SpawnAt { std::string room; Vector3 pos; float yaw; };
    std::vector<SpawnAt> spawns;                          // غرف الحفظ بالترتيب
    std::vector<Vector3> lairs;                           // من أين يأتي الوحش
    struct Cloud { Vector3 pos; float radius; Color color; std::string until; };
    std::vector<Cloud> clouds;                            // هواء يخنق ويُسعل
    struct Zone { BoundingBox box; float period, on, phase; Vector3 back; float backYaw; int lamp; std::string until, why; };
    std::vector<Zone> zones;                              // أشعة أو بخار يعمل ويتوقف
    struct Hum { std::string name; Vector3 pos; float gain, range; };
    std::vector<Hum> hums;                                // أصوات ثابتة في أماكنها

private:
    friend struct Builder;
    struct Chunk { Mesh3 mesh; int mat; int room; bool decal = false; Material3 own; bool hasOwn = false; int lamp = -1; Vector3 glow{}; };
    struct DoorPart { Mesh3 mesh; int mat; int kind; };   // kind: أي جزء متحرك
    struct Bounce { int probe; float c[12]; };

    void buildGeometry();
    void buildDoors();
    void shareTiles(Renderer& r);
    void computePvs();
    void bakeLight(Renderer& r);
    void sumProbes(Renderer& r, bool force);
    void drawDoor(const Door& d, const std::function<void(const Mesh3&, int, const Matrix&)>& emit) const;

    Cell outside_;
    std::vector<Cell> cells_ = std::vector<Cell>(W * H);
    std::vector<Chunk> chunks_;
    std::vector<Fixture> fixtures_;
    std::vector<Model3> models_;
    std::map<std::string, int> modelKeys_;
    std::map<int, std::vector<DoorPart>> doorParts_;      // لكل باب أجزاؤه
    std::vector<std::vector<Bounce>> bounce_;
    std::vector<float> bakedLevel_;
    std::vector<float> sh_[3];
    int wing_ = 1;
    int pn_[3] = {0, 0, 0};
    Vector3 pOrigin_{}, pStep_{};
    Renderer* renderer_ = nullptr;
    Material3 fixtureMat_;
};

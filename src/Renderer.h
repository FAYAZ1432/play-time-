// محرك الرسم: إضاءة مؤجلة بخامات PBR، وظلال مخزنة لكل مصباح، وظل حي للكشاف،
// وإضاءة مرتدة مخبوزة، وانعكاسات، وضباب حجمي، وتوهج، وتدرج ألوان.
#pragma once
#include <functional>
#include <string>
#include <vector>
#include "Gfx.h"

struct Quality {
    const char* name;
    float scale;        // دقة الرسم الداخلية نسبة إلى الشاشة
    int shadowTaps, flashSize, ssao, ssr, volume, volumeDiv, shells, lights;
};
extern const Quality kQualities[4];

struct DrawItem {
    const Mesh3* mesh;
    const Material3* mat;
    Matrix m;
};
struct FurItem {
    const Mesh3* mesh;
    Matrix m;
    float length = 0.09f, density = 95;
    Vector3 sway = {0, 0, 0};
    const FurLook* look = nullptr;   // فارغ: لون الوحش
    float shells = 1;                // نسبة القشور
};
struct GlassItem {
    const Mesh3* mesh;
    Matrix m;
    Vector3 tint, glow;
    float opacity;
};
struct Lamp {
    Vector3 pos, dir = {0, -1, 0}, color = {1, 1, 1};
    float power = 10, range = 9;
    float outer = -1, inner = -1;  // جيب تمام الزاوية؛ -1 لكل الاتجاهات
    float radius = 0.1f;
    int tile = -1;                 // بلاطة الظل، أو -1 بلا ظل
    int room = 0;
    float level = 1;               // الشدة الحالية 0..1، يغيرها اللعب
    bool off = false;              // في جناح مغلق: بلاطته مستعارة
    bool dirty = true;             // يحتاج إعادة رسم ظله
    bool live = false;             // فوقه جسم متحرك
    float score = 0;
    float sweep = 0;               // زاوية دوران منارة الإنذار، صفر لغيرها
};
struct Flash {
    Vector3 pos, dir, color = {1.0f, 0.94f, 0.82f};
    float power = 0, range = 26;
};
struct Look {  // عوامل الصورة النهائية
    float exposure = 1, aberration = 0, vignette = 0.75f, grain = 0.022f, danger = 0, fade = 1, stun = 0, density = 0.035f;
    Vector2 shake = {0, 0};
};
struct Frame {
    Camera3D cam;
    std::vector<DrawItem> opaque, decals;
    std::vector<FurItem> fur;
    FurLook furLook;
    std::vector<GlassItem> glass;
    Geo sprites;
    std::vector<Lamp*> lamps;      // المرئية فقط
    std::vector<Lamp> extra;       // مصابيح مؤقتة بلا ظل: السيف والشرر وارتداد الكشاف
    Flash flash;
    Look look;
    float time = 0;
    void clear();
};

struct Frustum {
    Vector4 p[6];
    explicit Frustum(const Matrix& viewProj);
    bool sees(const BoundingBox& b) const;
};
BoundingBox transformBounds(const BoundingBox& b, const Matrix& m);

class Renderer {
public:
    // يملأ القائمة بما يلقي ظلًا ضمن مدى المصباح
    using Casters = std::function<void(const Vector3& pos, float range, const Frustum&, bool moving, std::vector<DrawItem>&)>;

    bool load(const std::string& shaderDir);
    void unload();
    void setQuality(int q) { quality_ = q; w_ = 0; }
    int quality() const { return quality_; }
    void setProbes(int nx, int ny, int nz, Vector3 origin, Vector3 spacing);
    void uploadProbes(const float* r, const float* g, const float* b);
    void resetTiles() { tiles_ = 0; }         // قبل بناء عالم جديد
    int allocateTile() { return tiles_ < 64 ? tiles_++ : -1; }
    void renderShadows(std::vector<Lamp>& lamps, const Casters& casters, int budget);

    void render(Frame& f, const Casters& casters, int width, int height, unsigned outFbo = 0);
    float gpuMs(int pass) const { return ms_[pass]; }
    static constexpr int kPasses = 8;
    static const char* passName(int p);
    bool timing = false;
    bool adaptive = true;        // يخفض الدقة الداخلية إذا ثقل الإطار، ويعيدها إذا خف
    float scale() const { return adapt_; }

private:
    void resize(int width, int height);
    void bindMaterial(Program& p, const Material3& m);
    void sceneUniforms(Program& p, const Frame& f, int firstSlot);
    void drawDepth(const std::vector<DrawItem>& items, const Matrix& vp);
    Matrix lampMatrix(const Lamp& l) const;
    void begin(int pass);
    void end();

    Program gbuffer_, decal_, fur_, shadow_, light_, ssao_, blur_, ssr_, volume_, bloom_, final_, fxaa_, sprite_, glass_;
    Target g_, hdr_, ao_[2], ssrT_, vol_[2], bloomT_[6], ldr_;
    unsigned atlasStatic_ = 0, atlasLive_ = 0, flashTex_ = 0, atlasFbo_[2] = {0, 0}, flashFbo_ = 0;
    int flashSize_ = 0, tiles_ = 0;
    unsigned probe_[3] = {0, 0, 0};
    int pn_[3] = {1, 1, 1};
    Vector3 pOrigin_{}, pScale_{};
    unsigned white_ = 0, flat_ = 0;
    Mesh3 sprites_;
    int quality_ = 2, w_ = 0, h_ = 0;
    // حالة الإطار
    Matrix vp_, inv_, flashVp_;
    std::vector<const Lamp*> active_;
    std::vector<DrawItem> items_;
    unsigned queries_[2][kPasses] = {};
    float ms_[kPasses] = {};
    int qFrame_ = 0, qActive_ = -1;
    float adapt_ = 1, load_ = 0;
    int settle_ = 0;
    unsigned whole_[4] = {};
    int wholeFrame_ = 0;
    void measure();
};

// أدوات الرسم الأساسية: برامج التظليل، وأهداف الرسم، والخامات، والمجسمات.
#pragma once
#include <raylib.h>
#include <raymath.h>
#include <string>
#include <unordered_map>
#include <vector>
#include "gl.h"

class Program {
public:
    // يقرأ الملفين من مجلد التظليل؛ defines أسطر تضاف بعد #version
    bool load(const std::string& dir, const char* vs, const char* fs, const std::string& defines = "");
    void unload();
    void use() const { glUseProgram(id_); }
    int loc(const char* name);
    void set(const char* n, int v) { glUniform1i(loc(n), v); }
    void set(const char* n, float v) { glUniform1f(loc(n), v); }
    void set(const char* n, Vector2 v) { glUniform2f(loc(n), v.x, v.y); }
    void set(const char* n, Vector3 v) { glUniform3f(loc(n), v.x, v.y, v.z); }
    void set(const char* n, Vector4 v) { glUniform4f(loc(n), v.x, v.y, v.z, v.w); }
    void set(const char* n, const Matrix& m) { const float16 f = MatrixToFloatV(m); glUniformMatrix4fv(loc(n), 1, 0, f.v); }
    void texture(const char* n, int slot, unsigned tex, unsigned target = GL_TEXTURE_2D);

private:
    unsigned id_ = 0;
    std::unordered_map<std::string, int> locs_;
};

// هدف رسم له خامات لون وعمق
struct Target {
    unsigned fbo = 0, depth = 0;
    std::vector<unsigned> color;
    int w = 0, h = 0;
    void create(int w, int h, const std::vector<unsigned>& formats, bool depthTex = false, unsigned sharedDepth = 0);
    void destroy();
    void bind() const;

private:
    bool ownsDepth_ = false;
};

struct Vertex {
    Vector3 pos, normal;
    Vector2 uv;
    Color color = WHITE;  // r: ظل التلامس، g: اتساخ، b: بلل، a: مقدار الحركة أو الوبر
};

// هندسة في ذاكرة المعالج
struct Geo {
    std::vector<Vertex> v;
    std::vector<unsigned> i;

    void add(const Geo& g, const Matrix& m);
    void quad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Vector2 uvSize, Vector2 uvAt = {0, 0});
    // صندوق بحواف مشطوفة تلتقط الضوء؛ الإحداثيات على وجهه بالأمتار
    void box(Vector3 center, Vector3 size, float bevel = 0);
    void cylinder(Vector3 a, Vector3 b, float ra, float rb, int sides, bool caps = true);
    // يدوّر مقطعًا (نصف القطر، الارتفاع) حول المحور Y
    void lathe(const std::vector<Vector2>& profile, int sides);
    void torus(float radius, float thickness, int sides, int rings);
    void sphere(Vector3 c, float r, int sides, int rings);
    // أنبوب يتبع مسارًا
    void tube(const std::vector<Vector3>& path, float r, int sides);
    void recomputeNormals();
    void setColor(Color c) { for (Vertex& x : v) x.color = c; }
};

struct Mesh3 {
    unsigned vao = 0, vbo = 0, ebo = 0;
    int count = 0;
    int hairy = 0;              // إن زاد عن صفر: أول hairy فهرسًا هي المثلثات التي عليها وبر، وما بعدها جلد عارٍ
    BoundingBox bounds{};
    void upload(const Geo& g, bool dynamic = false);
    void update(const Geo& g);  // نفس الهندسة بمواضع جديدة
    void unload();
    void draw(int instances = 0, int only = 0) const;
};

struct Material3 {
    unsigned albedo = 0, normal = 0, arm = 0;  // صفر يعني الخامة البيضاء/المستوية
    Vector3 tint = {1, 1, 1};
    float uvScale = 1, rough = 1, metal = 1, normalScale = 1;
    Vector3 emissive = {0, 0, 0};
    float wet = 0;        // قابلية تكوّن البرك
    float grime = 0;      // اتساخ وتنويع على مستوى العالم
    float rim = 0;        // لمعة شبه شفافة للمادة الحية
    bool alphaTest = false, twoSided = false;
    bool emissiveMap = false;  // التوهج يتبع ألوان الخامة
};

enum class TexKind { Color, Normal, Data };
// يرجع رقم الخامة فورًا، ويفك الصورة ويضغطها في خيط آخر؛ finishTextures ترفع كل ما طُلب
unsigned requestTexture(const std::string& path, TexKind kind);
void finishTextures();
void freeTexture(unsigned id);
unsigned uploadImage(const Image& img, bool repeat);  // بلا ضغط، مع مستويات تصغير

struct FurLook {
    Vector3 root = {0.045f, 0.03f, 0.075f}, tip = {0.42f, 0.27f, 0.58f}, highlight = {0.66f, 0.24f, 0.56f};
    Vector3 skin = {0, 0, 0};          // لون الجلد العاري حيث لا وبر؛ صفر لبقية المخلوقات
    float wound = 0;
};

struct ModelPart {
    Mesh3 mesh;
    Material3 mat;
    int node = 0;
    Geo geo;  // تبقى لمن يحتاج شكلها، مثل الاصطدام
    float fur = 0, furDensity = 110;  // طول الوبر على العينات المحنطة
    FurLook look;
};
struct Model3 {
    std::vector<ModelPart> parts;
    BoundingBox bounds{};
};
// node >= 0 يحمّل عقدة واحدة ويعيدها إلى المركز
bool loadGltf(const std::string& path, Model3& out, int node = -1);

void drawFullscreen();  // مثلث يغطي الهدف كله
Matrix trs(Vector3 pos, float yaw, Vector3 scale = {1, 1, 1});
Matrix basis(Vector3 x, Vector3 y, Vector3 z, Vector3 origin);
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline float sat(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
inline float smooth(float a, float b, float x) { x = sat((x - a) / (b - a)); return x * x * (3 - 2 * x); }
// اقتراب سلس لا يعتمد على عدد الإطارات
inline float approach(float a, float b, float rate, float dt) { return b + (a - b) * expf(-rate * dt); }
inline Vector3 approach(Vector3 a, Vector3 b, float rate, float dt) { return Vector3Lerp(b, a, expf(-rate * dt)); }

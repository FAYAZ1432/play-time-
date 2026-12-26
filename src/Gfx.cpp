#include "Gfx.h"
#include <algorithm>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <queue>
#include <thread>
#include "Json.h"

// نسخة raylib الجاهزة لا تقرأ JPG، فنستعمل stb_image مباشرة
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#include "../third_party/stb_image.h"
#pragma GCC diagnostic pop

#define X(ret, name, args) ret(*gl##name) args = nullptr;
GL_FUNCTIONS(X)
#undef X
extern "C" void (*glfwGetProcAddress(const char*))(void);  // موجودة داخل raylib

bool loadGl() {
    bool ok = true;
#define X(ret, name, args) \
    gl##name = reinterpret_cast<ret(*) args>(glfwGetProcAddress("gl" #name)); \
    if (!gl##name) { TraceLog(LOG_ERROR, "OpenGL: gl" #name " غير متوفرة"); ok = false; }
    GL_FUNCTIONS(X)
#undef X
    return ok;
}

// ---------------------------------------------------------------- برامج التظليل

static std::string readShader(const std::string& dir, const std::string& file) {
    char* raw = LoadFileText((dir + "/" + file).c_str());
    std::string s = raw ? raw : "";
    if (raw) UnloadFileText(raw);
    // #include "ملف" لمشاركة الدوال بين البرامج
    for (size_t at; (at = s.find("#include \"")) != std::string::npos;) {
        const size_t a = at + 10, b = s.find('"', a);
        s.replace(at, b + 1 - at, readShader(dir, s.substr(a, b - a)));
    }
    return s;
}

static unsigned compile(unsigned type, const std::string& src, const std::string& name) {
    const unsigned id = glCreateShader(type);
    const char* p = src.c_str();
    glShaderSource(id, 1, &p, nullptr);
    glCompileShader(id);
    int ok = 0;
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048] = {};
        glGetShaderInfoLog(id, sizeof log, nullptr, log);
        TraceLog(LOG_ERROR, "%s: %s", name.c_str(), log);
    }
    return id;
}

bool Program::load(const std::string& dir, const char* vs, const char* fs, const std::string& defines) {
    const std::string head = "#version 330 core\n" + defines + "\n";
    const unsigned v = compile(GL_VERTEX_SHADER, head + readShader(dir, vs), vs);
    const unsigned f = compile(GL_FRAGMENT_SHADER, head + readShader(dir, fs), fs);
    unload();
    id_ = glCreateProgram();
    glAttachShader(id_, v);
    glAttachShader(id_, f);
    glLinkProgram(id_);
    glDeleteShader(v);
    glDeleteShader(f);
    int ok = 0;
    glGetProgramiv(id_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048] = {};
        glGetProgramInfoLog(id_, sizeof log, nullptr, log);
        TraceLog(LOG_ERROR, "%s + %s: %s", vs, fs, log);
    }
    return ok;
}

void Program::unload() {
    if (id_) glDeleteProgram(id_);
    id_ = 0;
    locs_.clear();
}

int Program::loc(const char* name) {
    const auto it = locs_.find(name);
    if (it != locs_.end()) return it->second;
    return locs_[name] = glGetUniformLocation(id_, name);
}

void Program::texture(const char* n, int slot, unsigned tex, unsigned target) {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(target, tex);
    glUniform1i(loc(n), slot);
}

// ---------------------------------------------------------------- أهداف الرسم

static void texParams(unsigned filter, unsigned wrap) {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
}

void Target::create(int width, int height, const std::vector<unsigned>& formats, bool depthTex, unsigned sharedDepth) {
    destroy();
    w = std::max(1, width);
    h = std::max(1, height);
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    std::vector<unsigned> bufs;
    for (unsigned f : formats) {
        unsigned t = 0;
        glGenTextures(1, &t);
        glBindTexture(GL_TEXTURE_2D, t);
        glTexImage2D(GL_TEXTURE_2D, 0, (int)f, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        texParams(GL_LINEAR, GL_CLAMP_TO_EDGE);
        bufs.push_back(GL_COLOR_ATTACHMENT0 + (unsigned)bufs.size());
        glFramebufferTexture2D(GL_FRAMEBUFFER, bufs.back(), GL_TEXTURE_2D, t, 0);
        color.push_back(t);
    }
    if (bufs.empty()) { glDrawBuffer(GL_NONE); glReadBuffer(GL_NONE); }
    else glDrawBuffers((int)bufs.size(), bufs.data());
    ownsDepth_ = depthTex;
    if (depthTex) {
        glGenTextures(1, &depth);
        glBindTexture(GL_TEXTURE_2D, depth);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, w, h, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
        texParams(GL_NEAREST, GL_CLAMP_TO_EDGE);
    } else depth = sharedDepth;
    if (depth) glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) TraceLog(LOG_ERROR, "هدف رسم غير مكتمل");
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Target::destroy() {
    if (!color.empty()) glDeleteTextures((int)color.size(), color.data());
    if (ownsDepth_ && depth) glDeleteTextures(1, &depth);
    if (fbo) glDeleteFramebuffers(1, &fbo);
    color.clear();
    fbo = depth = 0;
}

void Target::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, w, h);
}

void drawFullscreen() {
    static unsigned vao = 0;
    if (!vao) glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

// ---------------------------------------------------------------- الخامات: ضغط BC1/BC3/BC5 في خيوط مستقلة

namespace {
uint16_t to565(int r, int g, int b) { return (uint16_t)((r * 31 + 127) / 255 << 11 | (g * 63 + 127) / 255 << 5 | (b * 31 + 127) / 255); }
void from565(uint16_t c, int* o) {
    o[0] = (c >> 11) * 255 / 31;
    o[1] = (c >> 5 & 63) * 255 / 63;
    o[2] = (c & 31) * 255 / 31;
}

// كتلة 4×4 بلونين على محور التباين الأكبر
void blockColor(const uint8_t px[16][4], uint8_t* out) {
    float mean[3] = {}, cov[6] = {};
    for (int i = 0; i < 16; i++) for (int k = 0; k < 3; k++) mean[k] += px[i][k] / 16.0f;
    for (int i = 0; i < 16; i++) {
        const float r = px[i][0] - mean[0], g = px[i][1] - mean[1], b = px[i][2] - mean[2];
        cov[0] += r * r; cov[1] += r * g; cov[2] += r * b; cov[3] += g * g; cov[4] += g * b; cov[5] += b * b;
    }
    float ax[3] = {0.5f, 0.8f, 0.4f};
    for (int it = 0; it < 4; it++) {
        const float x = cov[0] * ax[0] + cov[1] * ax[1] + cov[2] * ax[2], y = cov[1] * ax[0] + cov[3] * ax[1] + cov[4] * ax[2],
                    z = cov[2] * ax[0] + cov[4] * ax[1] + cov[5] * ax[2], m = std::max({fabsf(x), fabsf(y), fabsf(z), 1e-6f});
        ax[0] = x / m; ax[1] = y / m; ax[2] = z / m;
    }
    int lo = 0, hi = 0;
    float dlo = 1e9f, dhi = -1e9f;
    for (int i = 0; i < 16; i++) {
        const float d = px[i][0] * ax[0] + px[i][1] * ax[1] + px[i][2] * ax[2];
        if (d < dlo) { dlo = d; lo = i; }
        if (d > dhi) { dhi = d; hi = i; }
    }
    uint16_t c0 = to565(px[hi][0], px[hi][1], px[hi][2]), c1 = to565(px[lo][0], px[lo][1], px[lo][2]);
    if (c0 < c1) std::swap(c0, c1);
    uint32_t bits = 0;
    if (c0 != c1) {
        int pal[4][3];
        from565(c0, pal[0]);
        from565(c1, pal[1]);
        for (int k = 0; k < 3; k++) { pal[2][k] = (2 * pal[0][k] + pal[1][k]) / 3; pal[3][k] = (pal[0][k] + 2 * pal[1][k]) / 3; }
        for (int i = 0; i < 16; i++) {
            int best = 0, bd = 1 << 30;
            for (int p = 0; p < 4; p++) {
                const int r = px[i][0] - pal[p][0], g = px[i][1] - pal[p][1], b = px[i][2] - pal[p][2], d = r * r + g * g * 2 + b * b;
                if (d < bd) { bd = d; best = p; }
            }
            bits |= (uint32_t)best << (2 * i);
        }
    }
    memcpy(out, &c0, 2);
    memcpy(out + 2, &c1, 2);
    memcpy(out + 4, &bits, 4);
}

void blockChannel(const uint8_t px[16][4], int ch, uint8_t* out) {
    int lo = 255, hi = 0;
    for (int i = 0; i < 16; i++) { lo = std::min<int>(lo, px[i][ch]); hi = std::max<int>(hi, px[i][ch]); }
    uint64_t bits = 0;
    if (hi > lo)
        for (int i = 0; i < 16; i++) {
            const int t = ((px[i][ch] - lo) * 14 + (hi - lo)) / (2 * (hi - lo));  // 0..7
            const uint64_t idx = t == 7 ? 0 : t == 0 ? 1 : (uint64_t)(8 - t);
            bits |= idx << (3 * i);
        }
    out[0] = (uint8_t)hi;
    out[1] = (uint8_t)lo;
    for (int k = 0; k < 6; k++) out[2 + k] = (uint8_t)(bits >> (8 * k));
}

struct Level {
    int w, h;
    std::vector<uint8_t> data;
};
struct Job {
    std::string path;
    TexKind kind;
    unsigned id;
    unsigned format = 0;
    std::vector<Level> levels;
};

void process(Job& job) {
    int w = 0, h = 0, channels = 0;
    stbi_uc* raw = stbi_load(job.path.c_str(), &w, &h, &channels, 4);
    if (!raw) { TraceLog(LOG_WARNING, "صورة لا تُقرأ: %s", job.path.c_str()); return; }
    const bool alpha = channels == 4;
    job.format = job.kind == TexKind::Normal ? GL_COMPRESSED_RG_RGTC2 : alpha ? GL_COMPRESSED_RGBA_DXT5 : GL_COMPRESSED_RGB_DXT1;
    const int block = job.format == GL_COMPRESSED_RGB_DXT1 ? 8 : 16;
    std::vector<uint8_t> px(raw, raw + (size_t)w * h * 4);
    stbi_image_free(raw);
    while (true) {
        Level lv{w, h, {}};
        const int bw = (w + 3) / 4, bh = (h + 3) / 4;
        lv.data.resize((size_t)bw * bh * block);
        uint8_t* out = lv.data.data();
        for (int by = 0; by < bh; by++)
            for (int bx = 0; bx < bw; bx++, out += block) {
                uint8_t b[16][4];
                for (int i = 0; i < 16; i++) {
                    const int x = std::min(w - 1, bx * 4 + i % 4), y = std::min(h - 1, by * 4 + i / 4);
                    memcpy(b[i], &px[((size_t)y * w + x) * 4], 4);
                }
                if (job.kind == TexKind::Normal) { blockChannel(b, 0, out); blockChannel(b, 1, out + 8); }
                else if (alpha) { blockChannel(b, 3, out); blockColor(b, out + 8); }
                else blockColor(b, out);
            }
        job.levels.push_back(std::move(lv));
        if (w == 1 && h == 1) break;
        const int nw = std::max(1, w / 2), nh = std::max(1, h / 2);
        std::vector<uint8_t> half((size_t)nw * nh * 4);
        for (int y = 0; y < nh; y++)
            for (int x = 0; x < nw; x++)
                for (int k = 0; k < 4; k++) {
                    const int x1 = std::min(w - 1, x * 2 + 1), y1 = std::min(h - 1, y * 2 + 1);
                    half[((size_t)y * nw + x) * 4 + k] = (uint8_t)((px[((size_t)y * 2 * w + x * 2) * 4 + k] + px[((size_t)y * 2 * w + x1) * 4 + k] +
                                                                   px[((size_t)y1 * w + x * 2) * 4 + k] + px[((size_t)y1 * w + x1) * 4 + k] + 2) / 4);
                }
        px.swap(half);
        w = nw;
        h = nh;
    }
}

std::vector<Job*> jobs;
std::unordered_map<std::string, unsigned> known;

void sampler(int maxLevel) {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY, 8);
    if (maxLevel >= 0) glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, maxLevel);
}
}  // namespace

unsigned requestTexture(const std::string& path, TexKind kind) {
    const auto it = known.find(path);
    if (it != known.end()) return it->second;
    unsigned id = 0;
    if (!FileExists(path.c_str())) { TraceLog(LOG_WARNING, "خامة مفقودة: %s", path.c_str()); return known[path] = 0; }
    glGenTextures(1, &id);
    jobs.push_back(new Job{path, kind, id, 0, {}});
    return known[path] = id;
}

void finishTextures() {
    std::mutex m;
    std::condition_variable cv;
    std::queue<Job*> done;
    size_t next = 0;
    std::vector<std::thread> pool;
    for (unsigned t = 0; t < std::max(2u, std::thread::hardware_concurrency()); t++)
        pool.emplace_back([&] {
            while (true) {
                Job* j;
                { std::lock_guard<std::mutex> l(m); if (next >= jobs.size()) return; j = jobs[next++]; }
                process(*j);
                { std::lock_guard<std::mutex> l(m); done.push(j); }
                cv.notify_one();
            }
        });
    for (size_t n = 0; n < jobs.size(); n++) {
        Job* j;
        { std::unique_lock<std::mutex> l(m); cv.wait(l, [&] { return !done.empty(); }); j = done.front(); done.pop(); }
        glBindTexture(GL_TEXTURE_2D, j->id);
        for (size_t k = 0; k < j->levels.size(); k++)
            glCompressedTexImage2D(GL_TEXTURE_2D, (int)k, j->format, j->levels[k].w, j->levels[k].h, 0, (int)j->levels[k].data.size(), j->levels[k].data.data());
        sampler((int)j->levels.size() - 1);
        delete j;
    }
    for (std::thread& t : pool) t.join();
    jobs.clear();
}

void freeTexture(unsigned id) { if (id) glDeleteTextures(1, &id); }
unsigned uploadImage(const Image& src, bool repeat) {
    Image img = ImageCopy(src);
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    unsigned id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, img.width, img.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, img.data);
    glGenerateMipmap(GL_TEXTURE_2D);
    sampler(-1);
    if (!repeat) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    UnloadImage(img);
    return id;
}

// ---------------------------------------------------------------- الهندسة

void Geo::add(const Geo& g, const Matrix& m) {
    const unsigned base = (unsigned)v.size();
    Matrix n = MatrixTranspose(MatrixInvert(m));
    n.m12 = n.m13 = n.m14 = 0;
    for (Vertex x : g.v) {
        x.pos = Vector3Transform(x.pos, m);
        x.normal = Vector3Normalize(Vector3Transform(x.normal, n));
        v.push_back(x);
    }
    const bool flip = MatrixDeterminant(m) < 0;
    for (size_t k = 0; k + 2 < g.i.size(); k += 3) {
        i.push_back(base + g.i[k]);
        i.push_back(base + g.i[k + (flip ? 2 : 1)]);
        i.push_back(base + g.i[k + (flip ? 1 : 2)]);
    }
}

void Geo::quad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Vector2 s, Vector2 at) {
    const unsigned k = (unsigned)v.size();
    const Vector3 n = Vector3Normalize(Vector3CrossProduct(b - a, d - a));
    v.push_back({a, n, {at.x, at.y + s.y}});
    v.push_back({b, n, {at.x + s.x, at.y + s.y}});
    v.push_back({c, n, {at.x + s.x, at.y}});
    v.push_back({d, n, {at.x, at.y}});
    for (unsigned o : {0u, 1u, 2u, 0u, 2u, 3u}) i.push_back(k + o);
}

void Geo::box(Vector3 c, Vector3 size, float bevel) {
    const Vector3 h = size * 0.5f;
    bevel = std::min({bevel, h.x * 0.9f, h.y * 0.9f, h.z * 0.9f});
    const Vector3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    const float half[3] = {h.x, h.y, h.z};
    for (int a = 0; a < 3; a++)
        for (int s = -1; s <= 1; s += 2) {
            const int ui = a == 0 ? 2 : 0, vi = a == 1 ? 2 : 1;
            const Vector3 n = axes[a] * (float)s;
            Vector3 up = axes[vi], right = Vector3CrossProduct(up, n);
            const float u = half[ui] - bevel, w = half[vi] - bevel;
            const Vector3 o = c + n * half[a];
            quad(o - right * u - up * w, o + right * u - up * w, o + right * u + up * w, o - right * u + up * w, {u * 2, w * 2},
                 {o.x * 0.37f + o.z * 0.61f, o.y * 0.43f});
        }
    if (bevel <= 0) return;
    // الحواف: لكل زوج محاور أربع حواف، بميل متوسط بين الوجهين
    for (int a = 0; a < 3; a++) {
        const int b = (a + 1) % 3, e = (a + 2) % 3;
        for (int sb = -1; sb <= 1; sb += 2)
            for (int se = -1; se <= 1; se += 2) {
                const Vector3 nb = axes[b] * (float)sb, ne = axes[e] * (float)se;
                const Vector3 p = c + nb * half[b] + ne * (half[e] - bevel), q = c + nb * (half[b] - bevel) + ne * half[e];
                const Vector3 l = axes[a] * (half[a] - bevel);
                const bool flip = sb * se < 0;
                const unsigned k = (unsigned)v.size();
                v.push_back({p - l, nb, {0, 0}});
                v.push_back({p + l, nb, {half[a] * 2, 0}});
                v.push_back({q + l, ne, {half[a] * 2, bevel}});
                v.push_back({q - l, ne, {0, bevel}});
                if (flip) for (unsigned o : {0u, 1u, 2u, 0u, 2u, 3u}) i.push_back(k + o);
                else for (unsigned o : {0u, 2u, 1u, 0u, 3u, 2u}) i.push_back(k + o);
            }
    }
    // الأركان
    for (int sx = -1; sx <= 1; sx += 2)
        for (int sy = -1; sy <= 1; sy += 2)
            for (int sz = -1; sz <= 1; sz += 2) {
                const Vector3 s = {(float)sx, (float)sy, (float)sz}, in = {h.x - bevel, h.y - bevel, h.z - bevel};
                const Vector3 base = c + s * in;
                const unsigned k = (unsigned)v.size();
                v.push_back({base + Vector3{s.x * bevel, 0, 0}, {s.x, 0, 0}, {0, 0}});
                v.push_back({base + Vector3{0, s.y * bevel, 0}, {0, s.y, 0}, {0, 0}});
                v.push_back({base + Vector3{0, 0, s.z * bevel}, {0, 0, s.z}, {0, 0}});
                if (sx * sy * sz > 0) for (unsigned o : {0u, 1u, 2u}) i.push_back(k + o);
                else for (unsigned o : {0u, 2u, 1u}) i.push_back(k + o);
            }
}

static void perpendicular(Vector3 d, Vector3& x, Vector3& z) {
    x = Vector3Normalize(Vector3CrossProduct(d, fabsf(d.y) < 0.9f ? Vector3{0, 1, 0} : Vector3{1, 0, 0}));
    z = Vector3CrossProduct(x, d);
}

void Geo::cylinder(Vector3 a, Vector3 b, float ra, float rb, int sides, bool caps) {
    const Vector3 d = Vector3Normalize(b - a);
    Vector3 x, z;
    perpendicular(d, x, z);
    const float len = Vector3Distance(a, b);
    const unsigned k = (unsigned)v.size();
    for (int s = 0; s <= sides; s++) {
        const float t = 2 * PI * s / sides;
        const Vector3 dir = x * cosf(t) + z * sinf(t);
        const Vector3 n = Vector3Normalize(dir + d * ((ra - rb) / std::max(len, 1e-4f)));
        const float u = t * std::max(ra, rb);
        v.push_back({a + dir * ra, n, {u, len}});
        v.push_back({b + dir * rb, n, {u, 0}});
    }
    for (int s = 0; s < sides; s++) {
        const unsigned p = k + s * 2;
        for (unsigned o : {p, p + 1, p + 2, p + 1, p + 3, p + 2}) i.push_back(o);
    }
    if (!caps) return;
    for (int e = 0; e < 2; e++) {
        const float r = e ? rb : ra;
        if (r <= 1e-4f) continue;
        const Vector3 c = e ? b : a, n = e ? d : d * -1.0f;
        const unsigned m = (unsigned)v.size();
        v.push_back({c, n, {0, 0}});
        for (int s = 0; s <= sides; s++) {
            const float t = 2 * PI * s / sides;
            v.push_back({c + (x * cosf(t) + z * sinf(t)) * r, n, {cosf(t) * r, sinf(t) * r}});
        }
        for (int s = 0; s < sides; s++) {
            i.push_back(m);
            i.push_back(m + 1 + s + (e ? 1 : 0));
            i.push_back(m + 1 + s + (e ? 0 : 1));
        }
    }
}

void Geo::lathe(const std::vector<Vector2>& p, int sides) {
    const unsigned k = (unsigned)v.size(), n = (unsigned)p.size();
    float len = 0;
    for (unsigned r = 0; r < n; r++) {
        if (r) len += Vector2Distance(p[r], p[r - 1]);
        const Vector2 t = Vector2Normalize(p[std::min(r + 1, n - 1)] - p[r ? r - 1 : 0]);
        for (int s = 0; s <= sides; s++) {
            const float a = 2 * PI * s / sides;
            v.push_back({{cosf(a) * p[r].x, p[r].y, sinf(a) * p[r].x}, Vector3Normalize({cosf(a) * t.y, -t.x, sinf(a) * t.y}), {a * std::max(0.05f, p[r].x), len}});
        }
    }
    for (unsigned r = 0; r + 1 < n; r++)
        for (int s = 0; s < sides; s++) {
            const unsigned a = k + r * (sides + 1) + s, b = a + sides + 1;
            for (unsigned o : {a, b, a + 1, a + 1, b, b + 1}) i.push_back(o);
        }
}

void Geo::torus(float R, float r, int sides, int rings) {
    const unsigned k = (unsigned)v.size();
    for (int a = 0; a <= rings; a++)
        for (int b = 0; b <= sides; b++) {
            const float t = 2 * PI * a / rings, p = 2 * PI * b / sides;
            const Vector3 out = {cosf(t), 0, sinf(t)};
            const Vector3 n = out * cosf(p) + Vector3{0, sinf(p), 0};
            v.push_back({out * R + n * r, n, {t * R, p * r}});
        }
    for (int a = 0; a < rings; a++)
        for (int b = 0; b < sides; b++) {
            const unsigned p = k + a * (sides + 1) + b, q = p + sides + 1;
            for (unsigned o : {p, p + 1, q, q, p + 1, q + 1}) i.push_back(o);
        }
}

void Geo::sphere(Vector3 c, float r, int sides, int rings) {
    Geo g;
    std::vector<Vector2> p;
    for (int k = 0; k <= rings; k++) {
        const float a = PI * k / rings - PI / 2;
        p.push_back({k == 0 || k == rings ? 0 : cosf(a) * r, sinf(a) * r});
    }
    g.lathe(p, sides);
    for (Vertex& x : g.v) x.normal = Vector3Normalize(x.pos);
    add(g, MatrixTranslate(c.x, c.y, c.z));
}

void Geo::tube(const std::vector<Vector3>& path, float r, int sides) {
    if (path.size() < 2) return;
    const unsigned k = (unsigned)v.size();
    Vector3 x, z, d = Vector3Normalize(path[1] - path[0]);
    perpendicular(d, x, z);
    float len = 0;
    for (size_t n = 0; n < path.size(); n++) {
        if (n) len += Vector3Distance(path[n], path[n - 1]);
        const Vector3 t = Vector3Normalize(path[std::min(n + 1, path.size() - 1)] - path[n ? n - 1 : 0]);
        x = Vector3Normalize(x - t * Vector3DotProduct(x, t));  // إطار لا يلتف
        z = Vector3CrossProduct(x, t);
        for (int s = 0; s <= sides; s++) {
            const float a = 2 * PI * s / sides;
            const Vector3 o = x * cosf(a) + z * sinf(a);
            v.push_back({path[n] + o * r, o, {a * r, len}});
        }
    }
    for (size_t n = 0; n + 1 < path.size(); n++)
        for (int s = 0; s < sides; s++) {
            const unsigned a = k + (unsigned)n * (sides + 1) + s, b = a + sides + 1;
            for (unsigned o : {a, b, a + 1, a + 1, b, b + 1}) i.push_back(o);
        }
}

void Geo::recomputeNormals() {
    for (Vertex& x : v) x.normal = {};
    for (size_t k = 0; k + 2 < i.size(); k += 3) {
        Vertex &a = v[i[k]], &b = v[i[k + 1]], &c = v[i[k + 2]];
        const Vector3 n = Vector3CrossProduct(b.pos - a.pos, c.pos - a.pos);
        a.normal += n; b.normal += n; c.normal += n;
    }
    for (Vertex& x : v) x.normal = Vector3Normalize(x.normal);
}

// ---------------------------------------------------------------- المجسمات

void Mesh3::upload(const Geo& g, bool dynamic) {
    unload();
    count = (int)g.i.size();
    if (!count) return;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(g.v.size() * sizeof(Vertex)), g.v.data(), dynamic ? GL_STREAM_DRAW : GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(g.i.size() * 4), g.i.data(), GL_STATIC_DRAW);
    const int offs[] = {0, 12, 24, 32}, sizes[] = {3, 3, 2, 4};
    for (int k = 0; k < 4; k++) {
        glEnableVertexAttribArray(k);
        glVertexAttribPointer(k, sizes[k], k == 3 ? GL_UNSIGNED_BYTE : GL_FLOAT, k == 3, sizeof(Vertex), (void*)(size_t)offs[k]);
    }
    glBindVertexArray(0);
    bounds = {g.v[0].pos, g.v[0].pos};
    for (const Vertex& x : g.v) { bounds.min = Vector3Min(bounds.min, x.pos); bounds.max = Vector3Max(bounds.max, x.pos); }
}

void Mesh3::update(const Geo& g) {
    if (!vao || (int)g.i.size() != count) { upload(g, true); return; }
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(g.v.size() * sizeof(Vertex)), g.v.data(), GL_STREAM_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    bounds = {g.v[0].pos, g.v[0].pos};
    for (const Vertex& x : g.v) { bounds.min = Vector3Min(bounds.min, x.pos); bounds.max = Vector3Max(bounds.max, x.pos); }
}

void Mesh3::unload() {
    if (!vao) return;
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    vao = vbo = ebo = 0;
    count = 0;
}

void Mesh3::draw(int instances, int only) const {
    if (!vao) return;
    glBindVertexArray(vao);
    if (instances > 0) glDrawElementsInstanced(GL_TRIANGLES, only ? only : count, GL_UNSIGNED_INT, nullptr, instances);
    else glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, nullptr);
}

Matrix trs(Vector3 p, float yaw, Vector3 s) {
    return MatrixMultiply(MatrixMultiply(MatrixScale(s.x, s.y, s.z), MatrixRotateY(yaw)), MatrixTranslate(p.x, p.y, p.z));
}

Matrix basis(Vector3 x, Vector3 y, Vector3 z, Vector3 o) {
    Matrix m = MatrixIdentity();
    m.m0 = x.x; m.m1 = x.y; m.m2 = x.z;
    m.m4 = y.x; m.m5 = y.y; m.m6 = y.z;
    m.m8 = z.x; m.m9 = z.y; m.m10 = z.z;
    m.m12 = o.x; m.m13 = o.y; m.m14 = o.z;
    return m;
}

// ---------------------------------------------------------------- glTF

namespace {
struct Accessor {
    const uint8_t* data = nullptr;
    int count = 0, stride = 0, comp = 0;
    float f(int i, int k) const {
        const uint8_t* p = data + (size_t)i * stride;
        if (comp == 5126) { float v; memcpy(&v, p + k * 4, 4); return v; }
        if (comp == 5123) { uint16_t v; memcpy(&v, p + k * 2, 2); return v / 65535.0f; }
        return p[k] / 255.0f;
    }
    unsigned index(int i) const {
        const uint8_t* p = data + (size_t)i * stride;
        if (comp == 5125) { uint32_t v; memcpy(&v, p, 4); return v; }
        if (comp == 5123) { uint16_t v; memcpy(&v, p, 2); return v; }
        return *p;
    }
};

Matrix nodeMatrix(const Json& n) {
    if (n["matrix"].size() == 16) {
        Matrix m;
        float* const f[16] = {&m.m0, &m.m1, &m.m2, &m.m3, &m.m4, &m.m5, &m.m6, &m.m7, &m.m8, &m.m9, &m.m10, &m.m11, &m.m12, &m.m13, &m.m14, &m.m15};
        for (int k = 0; k < 16; k++) *f[k] = (float)n["matrix"][k].number();
        return m;
    }
    const Json &t = n["translation"], &r = n["rotation"], &s = n["scale"];
    Matrix m = MatrixScale((float)s[0].number(1), (float)s[1].number(1), (float)s[2].number(1));
    if (r.size() == 4) m = MatrixMultiply(m, QuaternionToMatrix({(float)r[0].number(), (float)r[1].number(), (float)r[2].number(), (float)r[3].number()}));
    return MatrixMultiply(m, MatrixTranslate((float)t[0].number(), (float)t[1].number(), (float)t[2].number()));
}
}  // namespace

bool loadGltf(const std::string& path, Model3& out, int only) {
    const Json g = Json::load(path);
    const std::string dir = GetDirectoryPath(path.c_str());
    if (g.type != Json::Object) { TraceLog(LOG_WARNING, "مجسم مفقود: %s", path.c_str()); return false; }
    std::vector<std::vector<uint8_t>> buffers;
    for (const Json& b : g["buffers"].items) {
        int n = 0;
        unsigned char* d = LoadFileData((dir + "/" + b["uri"].str).c_str(), &n);
        if (!d) return false;
        buffers.emplace_back(d, d + n);
        UnloadFileData(d);
    }
    auto access = [&](int idx) {
        Accessor a;
        const Json& j = g["accessors"][idx];
        const Json& v = g["bufferViews"][j["bufferView"].integer()];
        const int comps = j["type"].str == "SCALAR" ? 1 : j["type"].str == "VEC2" ? 2 : j["type"].str == "VEC3" ? 3 : 4;
        a.comp = j["componentType"].integer();
        const int size = a.comp == 5126 || a.comp == 5125 ? 4 : a.comp == 5123 ? 2 : 1;
        a.count = j["count"].integer();
        a.stride = v["byteStride"].integer(comps * size);
        const std::vector<uint8_t>& buf = buffers[v["buffer"].integer()];
        const size_t at = (size_t)v["byteOffset"].integer() + (size_t)j["byteOffset"].integer();
        if (at + (size_t)std::max(0, a.count - 1) * a.stride + comps * size > buf.size()) { a.count = 0; return a; }
        a.data = buf.data() + at;
        return a;
    };
    auto tex = [&](const Json& ref, TexKind kind) -> unsigned {
        if (!ref.has("index")) return 0;
        return requestTexture(dir + "/" + g["images"][g["textures"][ref["index"].integer()]["source"].integer()]["uri"].str, kind);
    };
    std::vector<Material3> mats;
    for (const Json& m : g["materials"].items) {
        Material3 r;
        const Json& p = m["pbrMetallicRoughness"];
        r.albedo = tex(p["baseColorTexture"], TexKind::Color);
        r.arm = tex(p["metallicRoughnessTexture"], TexKind::Data);
        r.normal = tex(m["normalTexture"], TexKind::Normal);
        if (p["baseColorFactor"].size() >= 3) r.tint = {(float)p["baseColorFactor"][0].number(), (float)p["baseColorFactor"][1].number(), (float)p["baseColorFactor"][2].number()};
        r.rough = (float)p["roughnessFactor"].number(1);
        r.metal = r.arm ? 1.0f : (float)p["metallicFactor"].number(0);
        r.alphaTest = m["alphaMode"].str == "MASK" || m["alphaMode"].str == "BLEND";
        r.twoSided = m["doubleSided"].truth();
        mats.push_back(r);
    }
    if (mats.empty()) mats.push_back({});

    std::vector<Matrix> world(g["nodes"].size(), MatrixIdentity());
    std::vector<char> seen(world.size(), 0);
    struct Walk { int n; Matrix m; };
    std::vector<Walk> stack;
    std::vector<char> child(world.size(), 0);
    for (const Json& n : g["nodes"].items) for (const Json& c : n["children"].items) if ((size_t)c.integer() < child.size()) child[c.integer()] = 1;
    for (size_t n = 0; n < world.size(); n++) if (!child[n]) stack.push_back({(int)n, MatrixIdentity()});
    while (!stack.empty()) {
        const Walk w = stack.back();
        stack.pop_back();
        if (w.n < 0 || (size_t)w.n >= world.size() || seen[w.n]) continue;
        seen[w.n] = 1;
        world[w.n] = MatrixMultiply(nodeMatrix(g["nodes"][w.n]), w.m);
        for (const Json& c : g["nodes"][w.n]["children"].items) stack.push_back({c.integer(), world[w.n]});
    }

    for (size_t n = 0; n < world.size(); n++) {
        const Json& node = g["nodes"][n];
        if (!node.has("mesh") || (only >= 0 && (int)n != only)) continue;
        for (const Json& p : g["meshes"][node["mesh"].integer()]["primitives"].items) {
            const Json& at = p["attributes"];
            const Accessor pos = access(at["POSITION"].integer()), nor = access(at["NORMAL"].integer(-1) < 0 ? 0 : at["NORMAL"].integer());
            const Accessor idx = access(p["indices"].integer());
            Accessor uv;
            if (at.has("TEXCOORD_0")) uv = access(at["TEXCOORD_0"].integer());
            if (!pos.count || !idx.count) continue;
            Geo geo;
            geo.v.resize(pos.count);
            for (int k = 0; k < pos.count; k++) {
                Vertex& v = geo.v[k];
                v.pos = {pos.f(k, 0), pos.f(k, 1), pos.f(k, 2)};
                if (k < nor.count) v.normal = {nor.f(k, 0), nor.f(k, 1), nor.f(k, 2)};
                if (k < uv.count) v.uv = {uv.f(k, 0), uv.f(k, 1)};
                v.color = {255, 0, 0, 0};
            }
            for (int k = 0; k < idx.count; k++) {
                const unsigned x = idx.index(k);
                if (x >= geo.v.size()) return false;
                geo.i.push_back(x);
            }
            ModelPart part;
            part.geo.add(geo, world[n]);
            part.mat = mats[std::min<size_t>((size_t)p["material"].integer(), mats.size() - 1)];
            part.node = (int)n;
            out.parts.push_back(std::move(part));
        }
    }
    if (out.parts.empty()) return false;
    BoundingBox b = {{1e9f, 1e9f, 1e9f}, {-1e9f, -1e9f, -1e9f}};
    for (const ModelPart& p : out.parts) for (const Vertex& v : p.geo.v) { b.min = Vector3Min(b.min, v.pos); b.max = Vector3Max(b.max, v.pos); }
    if (only >= 0) {
        const Vector3 c = {(b.min.x + b.max.x) / 2, b.min.y, (b.min.z + b.max.z) / 2};
        for (ModelPart& p : out.parts) for (Vertex& v : p.geo.v) v.pos -= c;
        b.min -= c;
        b.max -= c;
    }
    out.bounds = b;
    for (ModelPart& p : out.parts) p.mesh.upload(p.geo);
    return true;
}

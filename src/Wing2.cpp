// تصميم الجناح الثاني: تنظيم تنوع الحياة. أرشيف ضخم من الرفوف والملفات والعينات المحنطة.
#include "Builder.h"
#include "Specimens.h"

namespace {
struct Rng {
    unsigned h;
    explicit Rng(int seed) : h(seed * 2654435761u + 977) { (*this)(); }
    float operator()() { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return (h & 0xffff) / 65535.0f; }
};
using Parts = std::map<int, Geo>;

// كتاب أو ملف قائم على رف: يأخذ لونه من بلاطات الأغلفة
void binder(Geo& g, float x, float y, float zFront, float t, float h, float d, int c, float face) {
    const size_t n = g.v.size();
    g.box({x + t / 2, y + h / 2, zFront - face * d / 2}, {t - 0.003f, h, d});
    for (size_t i = n; i < g.v.size(); i++) {
        const Vector3 q = g.v[i].pos;
        g.v[i].uv = {(c % 8 + 0.06f + 0.88f * sat((q.x - x) / t)) / 8, (c / 8 % 2 + 0.03f + 0.94f * (1 - sat((q.y - y) / h))) / 2};
        g.v[i].color = {(unsigned char)(q.y < y + 0.02f ? 150 : 235), 0, 0, 0};
    }
}
// رف حديدي مفتوح من الجهتين: علب أرشيف وملفات. مركزه في الأصل وواجهته +Z
void rackGeo(Parts& p, float w, float h, float d, int seed, float full = 0.86f) {
    Rng rnd(seed);
    const int bays = std::max(1, (int)roundf(w / 1.5f)), rows = std::max(2, (int)roundf(h / 0.46f));
    const float bw = w / bays, rh = (h - 0.08f) / rows;
    for (int k = 0; k <= bays; k++) for (float z : {-1.0f, 1.0f}) p[M_GREENRUST].box({-w / 2 + k * bw, h / 2, z * (d / 2 - 0.02f)}, {0.045f, h, 0.04f}, 0.004f);
    for (int r = 0; r <= rows; r++) p[M_GREENRUST].box({0, 0.07f + r * rh, 0}, {w, 0.028f, d}, 0.003f);
    for (int b = 0; b < bays; b++) for (int r = 0; r < rows; r++) for (float side : {1.0f, -1.0f}) {
        if (d < 0.5f && side < 0) continue;
        const float x0 = -w / 2 + b * bw + 0.04f, x1 = x0 + bw - 0.08f, y = 0.086f + r * rh, front = side * (d / 2 - 0.035f), dp = d < 0.5f ? d - 0.08f : d / 2 - 0.05f, room = rh - 0.045f;
        const float kind = rnd();
        if (kind > full) {
            // رف شبه فارغ وعليه علبة مائلة
            if (rnd() < 0.5f) p[M_BOX].box({mixf(x0 + 0.2f, x1 - 0.2f, rnd()), y + room * 0.35f, front - side * dp / 2}, {0.3f, room * 0.7f, dp * 0.9f}, 0.004f);
            continue;
        }
        if (kind < full * 0.55f) {
            for (float x = x0; x < x1 - 0.12f;) {
                const float t = 0.13f + 0.20f * rnd(), bh = room * (0.66f + 0.32f * rnd());
                if (x + t > x1) break;
                const float z = front - side * (dp / 2 + rnd() * 0.03f);
                p[rnd() < 0.72f ? M_BOX : M_BOX2].box({x + t / 2, y + bh / 2, z}, {t - 0.008f, bh, dp * 0.94f}, 0.003f);
                p[M_PAPER].box({x + t / 2, y + bh * 0.62f, z + side * dp * 0.472f}, {t * 0.56f, bh * 0.22f, 0.003f});
                p[M_BLACK].box({x + t / 2, y + bh * 0.24f, z + side * dp * 0.472f}, {0.026f, 0.026f, 0.004f});
                x += t + (rnd() < 0.12f ? 0.14f : 0);
            }
        } else {
            const int look = (int)(rnd() * 15.9f);
            const bool set = rnd() < 0.6f;
            for (float x = x0; x < x1 - 0.05f;) {
                const float t = set ? 0.052f : 0.03f + 0.045f * rnd(), bh = room * (set ? 0.86f : 0.62f + 0.34f * rnd());
                if (x + t > x1) break;
                binder(p[M_BOOKS], x, y, front - side * rnd() * 0.02f, t, bh, dp * 0.9f, set ? look : (int)(rnd() * 15.9f), side);
                x += t + (rnd() < 0.05f ? 0.12f : 0);
            }
        }
    }
}
}  // namespace

void Builder::rack(float x, float z, float yawDeg, float width, float height, int seed, float y) {
    Parts p;
    const float d = height > 4 ? 0.62f : 0.6f;
    rackGeo(p, width, height, d, seed);
    const Matrix m = trs({x, y, z}, yawDeg * DEG2RAD);
    const int room = std::max(0, w.roomAt({x, 0, z}));
    for (auto& [mat, g] : p) at(room, mat).add(g, m);
    const bool alongX = fabsf(cosf(yawDeg * DEG2RAD)) > 0.5f;
    const Vector3 h = alongX ? Vector3{width / 2, 0, d / 2} : Vector3{d / 2, 0, width / 2};
    w.addSolid({Vector3{x, y, z} - h, Vector3{x, y + height, z} + h}, true, true);
}

// خزانة بطاقات: عشرات الأدراج الصغيرة بمقابض نحاسية
void Builder::catalog(float x, float z, float yawDeg, float width, float height, int seed) {
    Rng rnd(seed);
    Parts p;
    const float d = 0.5f;
    p[M_WOOD].box({0, 0.05f, 0}, {width - 0.06f, 0.1f, d - 0.06f}, 0.006f);
    p[M_WOOD].box({0, 0.1f + (height - 0.14f) / 2, 0}, {width, height - 0.14f, d}, 0.008f);
    p[M_WOOD].box({0, height - 0.02f, 0}, {width + 0.06f, 0.05f, d + 0.06f}, 0.012f);
    const int cols = (int)(width / 0.19f), rows = (int)((height - 0.24f) / 0.135f);
    const float cw = (width - 0.06f) / cols, rh = (height - 0.24f) / rows;
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        const float px = -width / 2 + 0.03f + (c + 0.5f) * cw, py = 0.15f + (r + 0.5f) * rh, out = rnd() < 0.05f ? 0.06f + 0.16f * rnd() : 0;
        p[M_WOODPANEL].box({px, py, d / 2 + 0.006f + out / 2}, {cw - 0.012f, rh - 0.012f, 0.016f + out}, 0.004f);
        const float f = d / 2 + 0.015f + out;
        p[M_BRASS].box({px, py + rh * 0.14f, f}, {cw * 0.56f, rh * 0.40f, 0.004f}, 0.001f);
        p[M_PAPER].box({px, py + rh * 0.14f, f + 0.002f}, {cw * 0.48f, rh * 0.30f, 0.002f});
        p[M_BRASS].cylinder({px, py - rh * 0.24f, f}, {px, py - rh * 0.24f, f + 0.018f}, 0.006f, 0.010f, 8);
        if (out > 0) p[M_PAPER].box({px, py + rh * 0.10f, d / 2 + out * 0.45f}, {cw - 0.03f, rh * 0.72f, out * 0.8f});
    }
    const float y = w.cell(x, z).floor;
    const Matrix m = trs({x, y, z}, yawDeg * DEG2RAD);
    for (auto& [mat, g] : p) at(std::max(0, w.roomAt({x, 0, z})), mat).add(g, m);
    const bool alongX = fabsf(cosf(yawDeg * DEG2RAD)) > 0.5f;
    const Vector3 h = alongX ? Vector3{width / 2, 0, d / 2} : Vector3{d / 2, 0, width / 2};
    w.addSolid({Vector3{x, y, z} - h, Vector3{x, y + height, z} + h}, height > 1.5f, true);
}

// رف مرطبانات: سائل يضيء ضوءًا خافتًا وفيه عينة معتمة
void Builder::jarRack(float x, float z, float yawDeg, float width, int seed) {
    Rng rnd(seed);
    Parts p;
    Geo liquid, inside;
    const float d = 0.56f, h = 2.3f;
    const int rows = 4;
    for (float sx : {-width / 2, 0.0f, width / 2}) for (float sz : {-1.0f, 1.0f}) p[M_RUST].box({sx, h / 2, sz * (d / 2 - 0.02f)}, {0.05f, h, 0.05f}, 0.004f);
    for (int r = 0; r <= rows; r++) p[M_METAL2].box({0, 0.12f + r * 0.54f, 0}, {width, 0.03f, d}, 0.003f);
    for (int r = 0; r < rows; r++) for (float px = -width / 2 + 0.16f; px < width / 2 - 0.12f;) {
        const float rad = 0.065f + 0.055f * rnd(), jh = 0.20f + 0.20f * rnd(), y = 0.136f + r * 0.54f, pz = (rnd() - 0.5f) * 0.16f;
        if (rnd() < 0.88f) {
            liquid.cylinder({px, y + 0.006f, pz}, {px, y + jh * 0.86f, pz}, rad, rad, 16);
            p[M_BLACK].cylinder({px, y + jh, pz}, {px, y + jh + 0.03f, pz}, rad * 0.96f, rad * 0.94f, 16);
            p[M_CHROME].cylinder({px, y + jh * 0.86f, pz}, {px, y + jh, pz}, rad * 0.98f, rad * 0.86f, 16, false);
            for (float s : {-1.0f, 1.0f}) {
                p[M_PAPER].box({px, y + jh * 0.22f, pz + s * rad * 0.97f}, {rad * 0.9f, jh * 0.22f, rad * 0.10f});
                // ظل العينة يلامس الزجاج
                const float a = (rnd() - 0.5f) * 0.8f;
                inside.sphere({px + sinf(a) * rad * 0.7f, y + jh * (0.50f + 0.14f * rnd()), pz + s * cosf(a) * rad * 0.70f}, rad * (0.34f + 0.06f * rnd()), 10, 8);
                inside.sphere({px + sinf(a) * rad * 0.6f + rad * 0.2f, y + jh * 0.40f, pz + s * cosf(a) * rad * 0.70f}, rad * 0.32f, 10, 8);
            }
        }
        px += rad * 2 + 0.03f + 0.10f * rnd();
    }
    const Matrix m = trs({x, 0, z}, yawDeg * DEG2RAD);
    const int room = std::max(0, w.roomAt({x, 0, z}));
    for (auto& [mat, g] : p) at(room, mat).add(g, m);
    Geo li, in;
    li.add(liquid, m);
    in.add(inside, m);
    const Vector3 hue[3] = {{0.16f, 0.85f, 0.42f}, {0.75f, 0.58f, 0.12f}, {0.12f, 0.62f, 0.66f}};
    const Vector3 c = hue[seed % 3];
    const Vector3 n = {sinf(yawDeg * DEG2RAD), 0, cosf(yawDeg * DEG2RAD)};
    const int id = lamp(Vector3{x, 1.3f, z} + n * 0.55f, n, c, 2.2f, 4.5f, 0, 0.5f, seed % 2 ? Flicker::Pulse : Flicker::Buzz, true, false);
    fixture(li, c * 0.20f, id, room);
    w.fixtures_.back().mat.rough = 0.08f;
    w.fixtures_.back().mat.tint = c * 0.25f;
    fixture(in, c * 0.015f, id, room);
    w.fixtures_.back().mat.tint = {0.10f, 0.08f, 0.05f};
    const bool alongX = fabsf(n.z) > 0.5f;
    const Vector3 half = alongX ? Vector3{width / 2, 0, d / 2} : Vector3{d / 2, 0, width / 2};
    w.addSolid({Vector3{x, 0, z} - half, Vector3{x, h, z} + half}, true, true);
}

void Builder::plinth(const char* key, float x, float z, float half, float height, int mat, int top) {
    const float y = w.cell(x, z).floor;
    block({x - half, y, z - half}, {x + half, y + height, z + half}, mat, 0.02f, true, false);
    block({x - half - 0.04f, y + height, z - half - 0.04f}, {x + half + 0.04f, y + height + 0.05f, z + half + 0.04f}, top, 0.01f, false);
    at({x, 1, z}, M_BLACK).box({x, y + 0.05f, z}, {half * 2 + 0.05f, 0.1f, half * 2 + 0.05f}, 0.008f);
    w.marks[key] = {x, y + height + 0.05f, z};
}

int Builder::mover(const char* key, Vector3 travel, float speed, float x, float z, const std::map<int, Geo>& parts, const std::vector<std::pair<BoundingBox, bool>>& boxes) {
    Mover m;
    m.key = key;
    m.travel = travel;
    m.speed = speed;
    m.room = std::max(0, w.roomAt({x, 0, z}));
    bool first = true;
    for (const auto& [mat, g] : parts) {
        Geo copy = g;
        for (Vertex& v : copy.v) if (v.color.g == 255) v.color = {255, 60, 0, 0};
        Mesh3 mesh;
        mesh.upload(copy);
        m.bounds = first ? mesh.bounds : BoundingBox{Vector3Min(m.bounds.min, mesh.bounds.min), Vector3Max(m.bounds.max, mesh.bounds.max)};
        first = false;
        m.parts.push_back({mesh, mat});
    }
    for (const auto& [b, sight] : boxes) {
        m.solids.push_back(w.addSolid(b, sight, true, true));
        m.base.push_back(b);
    }
    w.movers.push_back(std::move(m));
    return (int)w.movers.size() - 1;
}

// ---------------------------------------------------------------- الغرف

void Builder::archiveRooms() {
    auto R = [&](const char* key, const char* name, float x0, float z0, float x1, float z1, float fl, float h, int fm, int wm, int cm, int dado, float dh, Surface s, bool safe, bool roam, float rev, float dust, Vector3 alb) {
        Room rm;
        rm.key = key; rm.name = name; rm.x0 = x0; rm.z0 = z0; rm.x1 = x1; rm.z1 = z1; rm.floor = fl; rm.ceil = fl + h;
        rm.floorMat = fm; rm.wallMat = wm; rm.ceilMat = cm; rm.dadoMat = dado; rm.dado = dh; rm.surface = s;
        rm.safe = safe; rm.roam = roam; rm.reverb = rev; rm.dust = dust; rm.albedo = alb;
        return room(rm);
    };
    R("atrium", "قاعة الأرشيف الكبرى", 48, 39, 68, 54, 0, 8.4f, M_PLANKS, M_MUSEUM, M_CONCRETE, M_WOODPANEL, 3.0f, Surface::Wood, false, true, 1.0f, 1.5f, {0.26f, 0.25f, 0.20f});
    R("reading", "قاعة القراءة", 41, 45, 47.5f, 58.5f, 0, 4.4f, M_PARQUET, M_YELLOWWALL, M_PLANKS, M_WOODPANEL, 1.8f, Surface::Wood, true, false, 0.35f, 0.6f, {0.44f, 0.36f, 0.26f});
    R("stacks", "مخزن الملفات", 48, 54.5f, 68, 66, 0, 3.4f, M_CONC_FLOOR, M_CONCRETE, M_CONCRETE_ROUGH, M_GREENRUST, 1.2f, Surface::Concrete, false, true, 0.55f, 1.7f, {0.28f, 0.29f, 0.27f});
    R("spine", "الممر الضيق", 68.5f, 39, 71, 60, 0, 3.6f, M_METAL, M_BLUEMETAL, M_METAL2, -1, 0, Surface::Metal, false, true, 0.8f, 1.6f, {0.26f, 0.28f, 0.30f});
    R("records", "مكتب السجلات", 57.5f, 34, 67.5f, 38.5f, 3.6f, 3.0f, M_LINO, M_PLASTER, M_CEILTILE, M_WOODPANEL, 1.0f, Surface::Wood, true, false, 0.25f, 0.7f, {0.5f, 0.47f, 0.4f});
    R("museum", "قاعة العينات المحنطة", 71.5f, 36, 92, 53, 0, 6.4f, M_CHECK, M_MUSEUM, M_CONCRETE, M_WOODPANEL, 1.3f, Surface::Tile, true, false, 0.7f, 0.6f, {0.40f, 0.40f, 0.36f});
    R("wet", "مستودع العينات", 73, 54, 93, 65, 0, 3.2f, M_FLOOR_TILE, M_WHITE_TILE, M_CONCRETE_ROUGH, -1, 0, Surface::Tile, false, true, 0.7f, 1.9f, {0.34f, 0.38f, 0.35f});
    R("duct", "مجرى الخدمة", 93.5f, 53, 94.5f, 58, 0.3f, 0.95f, M_METAL2, M_METAL2, M_METAL2, -1, 0, Surface::Metal, true, false, 0.5f, 1.2f, {0.35f, 0.35f, 0.36f});
    R("quiz2", "غرفة التقويم الثانية", 93.5f, 41, 99.5f, 52.5f, 0, 3.2f, M_TILE, M_PANEL, M_CEILTILE, M_GREEN2, 1.2f, Surface::Tile, true, false, 0.3f, 0.5f, {0.58f, 0.62f, 0.58f});
    const int e = R("escape", "ممر الهروب", 94.5f, 12, 98.5f, 40.5f, 0, 3.6f, M_CONC_BROKEN, M_FACTORY, M_CORRUGATED, M_RUST_PLATE, 1.1f, Surface::Concrete, false, false, 0.9f, 1.8f, {0.27f, 0.26f, 0.26f});
    w.rooms[e].arena = true;
    R("gate3", "قاعة البوابة الثالثة", 86, 4, 99, 11.5f, 0, 6.4f, M_CONC_FLOOR, M_FACTORY, M_CORRUGATED, M_GREENRUST, 1.8f, Surface::Concrete, true, false, 1.0f, 1.4f, {0.28f, 0.29f, 0.28f});

    gap("atrium", 52.5f, 38.5f, 54.5f, 39, 2.6f, M_METAL);
    gap("reading", 47.5f, 47.5f, 48, 49.5f, 2.6f, M_WOOD);
    gap("stacks", 47.5f, 56, 48, 57.5f, 2.3f, M_WOOD);
    gap("spine", 68, 48.5f, 68.5f, 50, 2.3f, M_METAL);
    gap("spine", 68, 58, 68.5f, 60, 2.5f, M_METAL);
    gap("records", 62, 38.5f, 63, 39, 2.15f, M_WOOD);
    gap("museum", 71, 41, 71.5f, 43.5f, 3.2f, M_METAL);
    gap("wet", 80, 53, 82, 54, 2.5f, M_METAL);
    gap("duct", 93, 57, 93.5f, 58, 0.95f, M_METAL2, 0.3f);
    gap("quiz2", 93.5f, 52.5f, 94.5f, 53, 0.95f, M_METAL2, 0.3f);
    gap("escape", 95, 40.5f, 98, 41, 2.7f, M_METAL);
    gap("gate3", 95.5f, 11.5f, 97.5f, 12, 2.7f, M_METAL);
    gap("gate3", 85.5f, 6, 86, 9.5f, 3.4f, M_METAL);
    solidCells(84, 54, 84.5f, 61);                                    // جدار يقسم المستودع
    patch(74, 61, 80, 65, Surface::Water, -1);
    patch(86, 55.5f, 92, 59, Surface::Water, -1);
    patch(94.5f, 14, 98.5f, 19, Surface::Water, -1);
    patch(60, 63, 67, 66, Surface::Water, -1);

    door("archive", DoorType::Scissor, 53.5f, 38.75f, 0, 2, 2.6f, "wing2", false, 0.5f);
    door("reading", DoorType::Oak, 47.75f, 48.5f, 90, 2, 2.6f, "reading", false, 0.8f);
    door("shelf", DoorType::Shelf, 47.75f, 56.75f, 270, 1.5f, 2.3f, "reading", true, 0.35f);
    door("push", DoorType::Push, 68.25f, 49.25f, 270, 1.5f, 2.3f, "spine", true, 1.4f);
    door("records", DoorType::Frost, 62.5f, 38.75f, 0, 1, 2.15f, "records", true, 1.2f);
    door("museum", DoorType::Bronze, 71.25f, 42.25f, 90, 2.5f, 3.2f, "museum", true, 0.4f);
    door("vault", DoorType::Vault, 81, 53.3f, 0, 2, 2.5f, "museum", true, 0.3f);
    door("hatch", DoorType::Grid, 93.2f, 57.5f, 90, 1, 0.95f, "wet", false, 1.6f);
    door("tilt", DoorType::Tilt, 96.5f, 40.75f, 0, 3, 2.7f, "quiz2", true, 0.6f);
    door("slab", DoorType::Slab, 96.5f, 11.75f, 0, 2, 2.7f, "gate3", true, 1.6f);
    door("petal", DoorType::Petal, 85.8f, 7.75f, 90, 3.0f, 3.2f, "gate3", true, 0.4f);
    for (const char* k : {"records"}) w.doors[w.doorKeys[k]].locked = false;
    for (const char* k : {"slab"}) { Door& d = w.doors[w.doorKeys[k]]; d.open = d.target = 1; d.locked = false; w.solids[d.solid].on = false; }

    // خامات الأرشيف
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_PLASTER, {0.42f, 0.56f, 0.47f});
    copy(M_GREEN2, M_PANEL, {0.30f, 0.52f, 0.42f});
    auto flat = [&](int id, Vector3 c, float rough) { Material3& m = w.mats[id]; m.tint = c; m.rough = rough; m.metal = 0; m.grime = 0.5f; };
    flat(M_BOX, {0.40f, 0.29f, 0.18f}, 0.85f);
    flat(M_BOX2, {0.19f, 0.23f, 0.21f}, 0.8f);
    flat(M_RUG, {0.26f, 0.045f, 0.040f}, 0.95f);
}

// ---------------------------------------------------------------- الإضاءة

void Builder::archiveLights() {
    const Vector3 warm = {1.0f, 0.74f, 0.46f}, old = {1.0f, 0.62f, 0.28f}, red = {1.0f, 0.10f, 0.05f}, moon = {0.45f, 0.66f, 0.95f}, green = {0.45f, 1.0f, 0.62f}, white = {0.95f, 0.97f, 0.92f};
    // القاعة الكبرى: ضوء قمر من منور عالٍ، ومصابيح متباعدة
    for (float x : {54.5f, 62.0f}) {
        const float y = 8.4f, z = x < 60 ? 47.6f : 45.6f;
        Geo sky;
        sky.quad({x - 1.5f, y - 0.012f, z - 1.5f}, {x + 1.5f, y - 0.012f, z - 1.5f}, {x + 1.5f, y - 0.012f, z + 1.5f}, {x - 1.5f, y - 0.012f, z + 1.5f}, {1, 1});
        const int id = lamp({x, y - 0.05f, z}, {x < 60 ? 0.12f : -0.14f, -1, -0.06f}, moon, 300, 14, 26, 0.6f, Flicker::Steady, false, true, 12);
        fixture(sky, moon * 4, id, w.lamps[id].room);
        for (int k = 0; k < 5; k++) {
            at({x, 7, z}, M_BLACK).box({x - 1.5f + k * 0.75f, y - 0.04f, z}, {0.05f, 0.08f, 3.1f}, 0.005f);
            at({x, 7, z}, M_BLACK).box({x, y - 0.04f, z - 1.5f + k * 0.75f}, {3.1f, 0.08f, 0.05f}, 0.005f);
        }
    }
    hanging(51.2f, 48.5f, 5.2f, 46, warm, Flicker::Buzz, true, 9, 70);
    hanging(63.6f, 51.6f, 5.0f, 44, warm, Flicker::Broken, true, 9, 70);
    caged({56.0f, 2.8f, 39.0f}, {0, 0, 1}, old, 13, 8, Flicker::Steady, true);
    caged({68.0f, 6.2f, 42.5f}, {-1, 0, 0}, old, 15, 9, Flicker::Buzz, false);
    caged({50.4f, 6.2f, 39.0f}, {0, 0, 1}, old, 13, 8, Flicker::Broken, false);
    caged({68.0f, 2.7f, 53.0f}, {-1, 0, 0}, green, 10, 6, Flicker::Pulse, false);
    // قاعة القراءة: مضيئة ودافئة
    for (float z : {47.6f, 51.8f, 56.0f}) hanging(44.2f, z, 1.3f, 58, {1.0f, 0.80f, 0.54f}, Flicker::Steady, false, 10, 74);
    // المخزن: أنابيب تعبة ومصباح أحمر
    fluoro(51.0f, 64.4f, true, 13, Flicker::Broken, true);
    fluoro(59.2f, 64.2f, true, 12, Flicker::Buzz, true);
    caged({48.0f, 2.6f, 60.6f}, {1, 0, 0}, old, 10, 7, Flicker::Buzz, true);
    caged({68.0f, 2.6f, 56.2f}, {-1, 0, 0}, red, 12, 8, Flicker::Pulse, true);
    // الممر الضيق
    caged({68.5f, 2.8f, 44.0f}, {1, 0, 0}, {0.66f, 0.80f, 1.0f}, 12, 7.5f, Flicker::Pulse, true);
    caged({71.0f, 2.8f, 53.0f}, {-1, 0, 0}, {0.66f, 0.80f, 1.0f}, 12, 7.5f, Flicker::Buzz, true);
    beacon({69.7f, 3.6f, 47.6f});
    // مكتب السجلات
    hanging(60.4f, 36.0f, 0.8f, 26, warm, Flicker::Steady, false, 7, 72);
    fluoro(65.0f, 36.4f, true, 20, Flicker::Buzz, false, {1.0f, 0.95f, 0.84f});
    // قاعة العينات: إضاءة متحف
    lamp({81.5f, 6.2f, 46.6f}, {0, -1, -0.62f}, white, 330, 12, 25, 0.25f, Flicker::Steady, false, true, 14);
    lamp({77.6f, 6.2f, 41.0f}, {0.62f, -1, 0.40f}, {1.0f, 0.80f, 0.55f}, 150, 12, 24, 0.25f, Flicker::Steady, false, true, 14);
    for (auto [x, z] : std::vector<Vector2>{{74.8f, 40.0f}, {88.6f, 40.6f}, {75.8f, 48.6f}, {87.0f, 48.6f}}) hanging(x, z, 2.2f, 64, {1.0f, 0.86f, 0.64f}, Flicker::Steady, false, 11, 74);
    fluoro(81.4f, 49.2f, true, 40, Flicker::Steady, false, {0.92f, 0.97f, 0.94f}, 2.6f);
    // المستودع: ضوء المرطبانات، ومصباحان أحمران
    caged({78.0f, 2.6f, 65.0f}, {0, 0, -1}, red, 13, 8, Flicker::Pulse, true);
    caged({93.0f, 2.6f, 62.4f}, {-1, 0, 0}, red, 12, 8, Flicker::Pulse, true);
    fluoro(81.0f, 55.4f, true, 12, Flicker::Broken, true, {0.75f, 1.0f, 0.86f});
    fluoro(89.0f, 56.6f, true, 10, Flicker::Buzz, true, {0.75f, 1.0f, 0.86f});
    // التقويم
    fluoro(96.4f, 44.4f, false, 28, Flicker::Steady, false, {0.92f, 1.0f, 0.94f});
    fluoro(96.4f, 49.2f, false, 26, Flicker::Steady, false, {0.92f, 1.0f, 0.94f});
    beacon({94.4f, 3.2f, 42.0f});
    // ممر الهروب
    for (int k = 0; k < 4; k++) caged({k % 2 ? 98.5f : 94.5f, 2.7f, 35.0f - k * 6.4f}, {k % 2 ? -1.0f : 1.0f, 0, 0}, red, 16, 9, Flicker::Pulse, false);
    w.lampLogic[beacon({96.5f, 3.6f, 27.0f})].group = 9;
    // البوابة الثالثة
    lamp({88.4f, 6.1f, 7.75f}, {-0.28f, -1, 0}, green, 210, 10, 30, 0.3f, Flicker::Steady, false, true, 14);
    hanging(94.6f, 7.6f, 3.0f, 70, old, Flicker::Buzz, false, 9, 72);
    caged({96.5f, 3.4f, 11.5f}, {0, 0, -1}, red, 12, 7, Flicker::Pulse, false);
}

// ---------------------------------------------------------------- الأثاث

void Builder::archiveDressing() {
    addSpecimens(w);
    auto glassBox = [&](Vector3 lo, Vector3 hi) {
        const Vector3 c = (lo + hi) * 0.5f, s = hi - lo;
        const int room = std::max(0, w.roomAt(c));
        for (float k : {-1.0f, 1.0f}) {
            at(room, -2).box({c.x + k * s.x / 2, c.y, c.z}, {0.006f, s.y, s.z});
            at(room, -2).box({c.x, c.y, c.z + k * s.z / 2}, {s.x, s.y, 0.006f});
        }
        at(room, -2).box({c.x, hi.y, c.z}, {s.x, 0.006f, s.z});
        for (float a : {-1.0f, 1.0f}) for (float b : {-1.0f, 1.0f}) at(room, M_BRASS).box({c.x + a * s.x / 2, c.y, c.z + b * s.z / 2}, {0.018f, s.y, 0.018f}, 0.002f);
        for (float a : {-1.0f, 1.0f}) {
            at(room, M_BRASS).box({c.x, hi.y, c.z + a * s.z / 2}, {s.x, 0.018f, 0.018f}, 0.002f);
            at(room, M_BRASS).box({c.x + a * s.x / 2, hi.y, c.z}, {0.018f, 0.018f, s.z}, 0.002f);
        }
        w.addSolid({lo, hi}, false, true, true);
    };
    auto ladder = [&](float x, float z, float h, bool alongX, float lean) {
        Geo& g = at({x, 1, z}, M_WOOD);
        const Vector3 side = alongX ? Vector3{0.22f, 0, 0} : Vector3{0, 0, 0.22f}, back = alongX ? Vector3{0, 0, lean} : Vector3{lean, 0, 0};
        for (float s : {-1.0f, 1.0f}) g.tube({Vector3{x, 0, z} + side * s, Vector3{x, h, z} + side * s + back}, 0.024f, 8);
        for (float y = 0.3f; y < h - 0.1f; y += 0.3f) g.cylinder(Vector3{x, y, z} + side + back * (y / h), Vector3{x, y, z} - side + back * (y / h), 0.015f, 0.015f, 8);
    };

    // ---------------- مدخل الأرشيف: ماسح الكف
    w.marks["scanner"] = {55.3f, 1.35f, 38.46f};
    pipe({{51.15f, 3.1f, 34.2f}, {51.15f, 3.1f, 38.4f}}, 0.06f, M_RUST_PLATE, 1.6f);

    // ---------------- القاعة الكبرى
    // شرفة شمالية وشرقية، وفي الشرقية ألواح ساقطة
    block({48, 3.42f, 39}, {68, 3.6f, 41.4f}, M_WOODPANEL, 0.015f);
    block({65.6f, 3.42f, 41.4f}, {68, 3.6f, 44.0f}, M_WOODPANEL, 0.015f);
    block({65.6f, 3.42f, 46.8f}, {68, 3.6f, 51.6f}, M_WOODPANEL, 0.015f);
    {
        // أطراف مكسورة، وألواح على الأرض تحتها
        Rng rnd(5);
        for (int k = 0; k < 9; k++) for (float s : {-1.0f, 1.0f}) {
            const float x = 65.74f + k * 0.26f, len = 0.10f + 0.30f * rnd(), z = s < 0 ? 44.0f : 46.8f;
            Geo b;
            b.box({0, 0, s < 0 ? len / 2 : -len / 2}, {0.22f, 0.05f, len}, 0.006f);
            at({67, 3, 45}, M_PLANKS).add(b, MatrixMultiply(MatrixRotateX(s * (0.1f + 0.5f * rnd())), MatrixTranslate(x, 3.52f, z)));
        }
        for (int k = 0; k < 7; k++) {
            Geo b;
            b.box({0, 0, 0}, {0.22f, 0.04f, 1.5f + rnd()}, 0.006f);
            at({67, 0.5f, 45.4f}, M_PLANKS).add(b, MatrixMultiply(MatrixMultiply(MatrixRotateZ(rnd() * 0.3f), MatrixRotateY(rnd() * 2.6f)), MatrixTranslate(66.6f + rnd() * 0.7f, 0.08f + k * 0.04f, 45.2f + rnd() * 0.8f)));
        }
    }
    railing({48.1f, 3.6f, 41.34f}, {65.6f, 3.6f, 41.34f}, true);
    railing({65.66f, 3.6f, 41.4f}, {65.66f, 3.6f, 43.9f}, true);
    railing({65.66f, 3.6f, 46.9f}, {65.66f, 3.6f, 51.5f}, true);
    for (float x : {50.0f, 54.6f, 59.2f, 63.6f}) {
        at({x, 1, 41.2f}, M_WOOD).cylinder({x, 0, 41.2f}, {x, 3.42f, 41.2f}, 0.11f, 0.09f, 18);
        at({x, 1, 41.2f}, M_BRASS).cylinder({x, 0, 41.2f}, {x, 0.22f, 41.2f}, 0.16f, 0.14f, 18);
        at({x, 1, 41.2f}, M_BRASS).cylinder({x, 3.2f, 41.2f}, {x, 3.42f, 41.2f}, 0.11f, 0.17f, 18);
        w.addSolid({{x - 0.12f, 0, 41.08f}, {x + 0.12f, 3.42f, 41.32f}}, false, true);
    }
    for (float z : {43.2f, 47.6f}) {
        at({65.8f, 1, z}, M_WOOD).cylinder({65.8f, 0, z}, {65.8f, 3.42f, z}, 0.11f, 0.09f, 18);
        w.addSolid({{65.68f, 0, z - 0.12f}, {65.92f, 3.42f, z + 0.12f}}, false, true);
    }
    // رفوف شاهقة
    for (int k = 0; k < 4; k++) rack(50.4f + k * 4.0f, 53.62f, 180, 3.9f, 7.2f, 11 + k);
    for (int k = 0; k < 2; k++) rack(53.0f + k * 3.1f, 45.4f, k ? 0 : 180, 3.0f, 4.9f, 21 + k);
    rack(61.6f, 47.6f, 0, 3.6f, 4.9f, 31);
    rack(48.36f, 44.0f, 90, 3.4f, 7.2f, 41);
    ladder(55.2f, 52.55f, 4.6f, true, 0.72f);
    ladder(61.0f, 48.7f, 3.8f, true, -0.72f);
    catalog(55.4f, 49.7f, 0, 3.0f, 1.30f, 1);
    catalog(55.4f, 49.18f, 180, 3.0f, 1.30f, 2);
    catalog(59.6f, 42.2f, 180, 2.2f, 2.0f, 3);
    catalog(48.3f, 51.6f, 90, 2.4f, 2.0f, 4);
    prop("desk_lamp_arm_01", 54.6f, 49.5f, 40, 0.7f, false, 1.31f);
    prop("binder_notebook", 55.8f, 49.55f, 20, 1, false, 1.31f);
    prop("skull_bear", 56.5f, 49.45f, 30, 1, false, 1.31f);
    prop("owl", 60.2f, 42.2f, 190, 1, false, 2.0f);
    prop("wooden_crate_02", 63.0f, 44.0f, 14);
    prop("wooden_crate_01", 64.0f, 43.6f, -20);
    prop("cardboard_box_01", 63.0f, 44.0f, 40, 1, false, 0.72f);
    prop("hand_truck", 57.8f, 44.2f, 30);
    prop("trashbag", 64.6f, 53.4f, 10);
    prop("GothicCabinet_01", 58.2f, 39.4f, 0, 1.0f);
    prop("marble_bust_01", 51.0f, 39.6f, 0, 1.5f, false, 1.1f);
    block({50.65f, 0, 39.2f}, {51.35f, 1.1f, 39.9f}, M_CONCRETE, 0.03f);
    locker(61.6f, 39.36f, 0, "atrium");
    locker(66.8f, 39.36f, 0, "atrium");
    // أعلى الشرفة
    for (float x : {49.6f, 51.2f, 52.8f, 56.0f, 57.6f, 59.2f, 65.0f}) bookcase(x, 39.42f, 0, 1.1f, 3.6f);
    prop("cardboard_box_01", 54.4f, 39.6f, 15, 1.1f, true, 3.6f);
    prop("fern_02#0", 67.6f, 39.4f, 0, 1.6f, false, 3.6f);
    prop("cardboard_box_01", 67.5f, 48.0f, 40, 1.0f, true, 3.6f);
    // المصعد: منصة وأربع قوائم وبكرة
    {
        for (float x : {65.66f, 67.86f}) for (float z : {51.66f, 53.86f}) at({66.7f, 1, 52.7f}, M_YELLOW).box({x, 4.2f, z}, {0.09f, 8.4f, 0.09f}, 0.008f);
        for (float x : {65.66f, 67.86f}) at({66.7f, 1, 52.7f}, M_RUST_PLATE).box({x, 7.6f, 52.76f}, {0.12f, 0.2f, 2.3f}, 0.01f);
        at({66.7f, 1, 52.7f}, M_RUST_PLATE).box({66.76f, 7.75f, 52.76f}, {2.3f, 0.14f, 0.5f}, 0.01f);
        at({66.7f, 1, 52.7f}, M_BLACK).cylinder({66.4f, 7.5f, 52.76f}, {67.1f, 7.5f, 52.76f}, 0.24f, 0.24f, 22);
        at({66.7f, 1, 52.7f}, M_PAINTMETAL).box({66.75f, 8.05f, 52.76f}, {0.9f, 0.5f, 0.6f}, 0.03f);
        Parts p;
        p[M_GRATE].box({66.76f, 0.06f, 52.76f}, {2.1f, 0.05f, 2.1f}, 0.004f);
        for (float s : {-1.0f, 1.0f}) { p[M_YELLOW].box({66.76f + s * 1.03f, 0.055f, 52.76f}, {0.07f, 0.09f, 2.12f}, 0.006f); p[M_YELLOW].box({66.76f, 0.055f, 52.76f + s * 1.03f}, {2.12f, 0.09f, 0.07f}, 0.006f); }
        for (float y : {0.55f, 1.05f}) p[M_RUST_PLATE].cylinder({65.8f, y, 53.74f}, {67.72f, y, 53.74f}, 0.02f, 0.02f, 10);
        for (float x : {65.8f, 66.76f, 67.72f}) p[M_RUST_PLATE].cylinder({x, 0.05f, 53.74f}, {x, 1.07f, 53.74f}, 0.022f, 0.022f, 10);
        for (float x : {66.5f, 67.0f}) p[M_BLACK].cylinder({x, 1.0f, 53.72f}, {x, 7.4f, 53.0f}, 0.012f, 0.012f, 6);
        p[M_METAL2].box({67.55f, 0.6f, 53.6f}, {0.1f, 1.1f, 0.1f}, 0.01f);
        p[M_YELLOW].box({67.50f, 1.22f, 53.52f}, {0.24f, 0.22f, 0.12f}, 0.012f);
        p[M_RED].cylinder({67.45f, 1.24f, 53.46f}, {67.45f, 1.24f, 53.435f}, 0.024f, 0.022f, 14);
        p[M_GREEN].cylinder({67.55f, 1.24f, 53.46f}, {67.55f, 1.24f, 53.435f}, 0.024f, 0.022f, 14);
        mover("lift", {0, 3.51f, 0}, 0.19f, 66.7f, 52.7f, p, {{{{65.72f, 0, 51.72f}, {67.80f, 0.09f, 53.80f}}, false}});
        // حاجز المصعد من الجنوب يبقى ثابتًا بارتفاع القاعة
        w.addSolid({{65.6f, 0, 53.78f}, {67.9f, 8, 53.9f}}, false, false);
        w.addSolid({{67.82f, 0, 51.6f}, {67.92f, 8, 53.9f}}, false, false);
        w.marks["lift"] = {66.76f, 0, 52.76f};
        w.marks["liftLow"] = {65.55f, 1.30f, 51.5f};
        w.marks["liftHigh"] = {65.9f, 4.80f, 51.35f};
        for (const char* k : {"liftLow", "liftHigh"}) {
            const Vector3 c = w.marks[k];
            at(c, M_YELLOW).box(c, {0.16f, 0.24f, 0.10f}, 0.012f);
            at(c, M_RED).cylinder(c + Vector3{0, 0.02f, -0.05f}, c + Vector3{0, 0.02f, -0.075f}, 0.03f, 0.027f, 14);
            at(c, M_RUST_PLATE).box(c - Vector3{0, 0.68f, 0}, {0.06f, 1.2f, 0.06f}, 0.006f);
        }
        w.marks["source3"] = {67.94f, 1.45f, 46.4f};
        w.marks["sink3"] = {67.94f, 1.45f, 50.9f};
    }
    stain(Leak, {48.0f, 6.0f, 47.6f}, 90, 3.0f, 4.0f, 0.8f, 2);
    stain(Claws, {68.0f, 1.7f, 41.4f}, 270, 1.4f, 1.9f, 0.95f, 3);
    stain(Cracks, {57.0f, 6.6f, 39.0f}, 0, 3.0f, 2.8f, 0.8f, 4);
    floorStain({57.6f, 0, 51.4f}, 2.6f, 0.6f, 11);
    w.drips.push_back({58.6f, 8.3f, 51.0f});
    w.marks["monster2"] = {57.0f, 0, 47.6f};

    // ---------------- قاعة القراءة
    for (float z : {53.6f, 55.2f}) bookcase(41.36f, z, 90, 1.15f);
    bookcase(47.14f, 46.3f, 270, 1.1f);
    for (float z : {51.0f, 52.6f, 54.2f}) bookcase(47.14f, z, 270, 1.15f);
    prop("WoodenTable_01", 44.3f, 50.6f, 90, 1.45f);
    prop("painted_wooden_chair_01", 45.4f, 50.2f, 265);
    prop("painted_wooden_chair_01", 43.3f, 51.2f, 95);
    prop("desk_lamp_arm_01", 44.3f, 49.7f, 200, 0.7f, false, 0.86f);
    at({44, 0.5f, 52}, M_RUG).box({44.2f, 0.006f, 51.8f}, {3.4f, 0.012f, 8.4f}, 0.003f);
    at({44, 0.5f, 52}, M_BRASS).box({44.2f, 0.007f, 51.8f}, {3.1f, 0.012f, 8.1f}, 0.002f);
    at({44, 0.5f, 52}, M_RUG).box({44.2f, 0.008f, 51.8f}, {3.0f, 0.012f, 8.0f}, 0.002f);
    prop("Sofa_01", 41.75f, 57.4f, 90, 1.0f);
    prop("potted_plant_04", 46.9f, 45.5f, 0, 2.0f, false);
    prop("television_02", 46.7f, 58.0f, 215, 1, false, 0.81f);
    block({46.2f, 0, 57.65f}, {47.3f, 0.8f, 58.4f}, M_WOODPANEL, 0.015f);
    w.marks["save2"] = {46.7f, 1.0f, 57.8f};
    plinth("aristotle", 46.6f, 50.0f, 0.30f, 0.98f);
    prop("marble_bust_01", 46.6f, 50.0f, 270, 1.25f, false, 1.03f);
    w.marks["linnaeus"] = {44.3f, 0.92f, 51.1f};
    prop("book_encyclopedia_set_01", 44.55f, 51.3f, 75, 1, false, 0.80f);
    prop("magnifying_glass_01", 44.1f, 50.9f, 30, 1, false, 0.80f);
    plinth("binomial", 41.6f, 47.2f, 0.30f, 0.98f);
    prop("owl", 41.6f, 47.2f, 90, 0.95f, false, 1.03f);
    plinth("taxon", 41.6f, 49.2f, 0.32f, 0.90f);
    // صناديق متداخلة: كل مجموعة داخل مجموعة أكبر
    for (int k = 0; k < 4; k++) {
        const float s = 0.46f - k * 0.10f;
        Geo& g = at({41.8f, 1, 49.2f}, k % 2 ? M_BRASS : M_WOOD);
        const float y = 0.955f + k * 0.022f, h = 0.05f + k * 0.045f;
        for (float a : {-1.0f, 1.0f}) { g.box({41.6f + a * s / 2, y + h / 2, 49.2f}, {0.014f, h, s}, 0.002f); g.box({41.6f, y + h / 2, 49.2f + a * s / 2}, {s, h, 0.014f}, 0.002f); }
        g.box({41.6f, y, 49.2f}, {s, 0.012f, s}, 0.002f);
    }
    at({41.8f, 1, 49.2f}, M_RED).sphere({41.6f, 1.10f, 49.2f}, 0.045f, 18, 12);
    plinth("genus", 41.6f, 51.2f, 0.34f, 0.92f);
    prop("skull_bear", 41.56f, 51.02f, 260, 0.86f, false, 0.97f);
    prop("skull_sloth", 41.62f, 51.38f, 275, 0.86f, false, 0.97f);
    // هرم المصنفات: ثماني درجات من الأوسع إلى الأضيق
    plinth("ranks", 43.0f, 55.6f, 0.36f, 0.80f);
    {
        const int tone[8] = {M_WOOD, M_BRASS, M_RUG, M_BONE, M_GREENRUST, M_BLUEPAINT, M_YELLOW, M_RED};
        for (int k = 0; k < 8; k++) at({43, 1, 55.6f}, tone[k]).box({43.0f, 0.88f + k * 0.062f, 55.6f}, {0.62f - k * 0.075f, 0.058f, 0.62f - k * 0.075f}, 0.006f);
    }
    plinth("keytree", 45.6f, 55.6f, 0.36f, 0.86f);
    {
        // شجرة خيارات: كل عقدة تتفرع إلى اثنتين
        Geo& g = at({45.6f, 1, 55.6f}, M_BRASS);
        const Vector3 o = {45.6f, 0.91f, 55.6f};
        std::function<void(Vector3, float, int)> grow = [&](Vector3 a, float spread, int depth) {
            if (!depth) { at(o, spread > 0 ? M_GREEN : M_RED).sphere(a, 0.024f, 12, 10); return; }
            g.sphere(a, 0.018f, 10, 8);
            for (float s : {-1.0f, 1.0f}) { const Vector3 b = a + Vector3{s * fabsf(spread), 0.15f, 0}; g.tube({a, a + Vector3{s * fabsf(spread) * 0.6f, 0.03f, 0}, b}, 0.007f, 8); grow(b, s * fabsf(spread) * 0.5f, depth - 1); }
        };
        g.cylinder(o, o + Vector3{0, 0.12f, 0}, 0.012f, 0.010f, 10);
        grow(o + Vector3{0, 0.12f, 0}, 0.15f, 3);
    }
    screen("levels", {44.2f, 2.25f, 45.08f}, 0, 4.2f, 2.4f, 1408, 800);
    screen("terms", {44.0f, 2.25f, 58.42f}, 180, 4.2f, 2.4f, 1408, 800);

    // ---------------- المخزن
    rack(50.2f, 58.6f, 0, 3.6f, 2.7f, 61);
    rack(53.6f, 56.7f, 90, 3.6f, 2.7f, 62);
    rack(50.0f, 61.4f, 0, 3.6f, 2.7f, 63);
    rack(55.2f, 58.3f, 90, 7.2f, 2.7f, 64);
    // أربع وحدات على قضبان، تفتح ممرًا واحدًا كل مرة
    {
        const char* names[4] = {"Ursus", "Melursus", "Canis", "Felis"};
        for (float z : {55.4f, 58.4f, 61.4f}) at({60, 0.1f, z}, M_CHROME).box({61.2f, 0.012f, z}, {10.4f, 0.024f, 0.05f}, 0.003f);
        for (int k = 0; k < 4; k++) {
            const float x = 56.12f + k * 1.03f, z0 = 54.6f, z1 = 62.0f;
            Parts rk, p;
            rackGeo(rk, z1 - z0 - 0.12f, 2.62f, 0.94f, 71 + k, 0.93f);
            for (auto& [mat, g] : rk) p[mat].add(g, trs({x, 0.08f, (z0 + z1) / 2}, PI / 2));
            p[M_GREENRUST].box({x, 0.07f, (z0 + z1) / 2}, {0.98f, 0.08f, z1 - z0}, 0.006f);
            p[M_GREENRUST].box({x, 1.38f, z1 - 0.03f}, {1.0f, 2.66f, 0.05f}, 0.008f);
            p[M_GREENRUST].box({x, 1.38f, z0 + 0.03f}, {1.0f, 2.66f, 0.05f}, 0.008f);
            Geo wheel;
            wheel.torus(0.19f, 0.015f, 8, 30);
            for (int j = 0; j < 3; j++) wheel.cylinder({cosf(j * PI / 3) * -0.19f, 0, sinf(j * PI / 3) * -0.19f}, {cosf(j * PI / 3) * 0.19f, 0, sinf(j * PI / 3) * 0.19f}, 0.011f, 0.011f, 8);
            wheel.cylinder({0, -0.07f, 0}, {0, 0.02f, 0}, 0.035f, 0.045f, 14);
            p[M_CHROME].add(wheel, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(x, 1.12f, z1 + 0.07f)));
            mover(("shelf" + std::to_string(k)).c_str(), {1.32f, 0, 0}, 0.30f, x, 58, p, {{{{x - 0.5f, 0, z0}, {x + 0.5f, 2.72f, z1}}, true}});
            w.marks["wheel" + std::to_string(k)] = {x, 1.12f, z1 + 0.09f};
            // لافتة فوق طرف الممر، ثابتة على جسر معدني
            sign({x - 0.02f, 3.02f, 62.02f}, 0, 0.94f, 0.34f, {20, 46, 40, 255}, {{names[k], 62, {232, 224, 200, 255}}}, {0.35f, 0.5f, 0.4f});
        }
        at({60, 3, 61.9f}, M_RUST_PLATE).box({61.0f, 3.24f, 61.95f}, {11.0f, 0.08f, 0.08f}, 0.006f);
        w.marks["fuse"] = {56.625f, 1.32f, 57.6f};
        at({57.2f, 1, 57.6f}, M_YELLOW).box({56.615f, 1.32f, 57.6f}, {0.02f, 0.30f, 0.20f}, 0.004f);
    }
    prop("WoodenTable_02", 50.4f, 65.4f, 0, 1.4f);
    prop("television_02", 50.4f, 65.5f, 180, 0.9f, false, 0.42f);
    prop("cardboard_box_01", 63.4f, 65.4f, 10, 1.2f);
    prop("cardboard_box_01", 64.0f, 65.3f, 60, 1.0f);
    prop("cardboard_box_01", 63.6f, 65.4f, 32, 1.0f, false, 0.42f);
    prop("wooden_crate_01", 66.8f, 65.2f, 4, 1.2f);
    prop("hand_truck", 54.6f, 65.4f, 160);
    prop("WetFloorSign_01", 62.6f, 63.4f, 30);
    locker(56.6f, 65.64f, 180, "stacks");
    locker(48.36f, 63.0f, 90, "stacks");
    pipe({{48.2f, 3.1f, 65.7f}, {67.8f, 3.1f, 65.7f}}, 0.12f, M_RUST_PLATE, 2.4f);
    pipe({{67.7f, 3.05f, 65.6f}, {67.7f, 3.05f, 60.2f}}, 0.06f, M_RUST, 2.4f);
    stain(Leak, {60.0f, 1.9f, 66.0f}, 180, 2.4f, 2.6f, 0.8f, 7);
    stain(Claws, {68.0f, 1.6f, 62.4f}, 270, 1.3f, 1.8f, 0.95f, 6);
    w.drips.push_back({64.0f, 3.35f, 64.4f});
    w.sparks.push_back({59.2f, 3.2f, 64.2f});

    // ---------------- الممر الضيق
    pipe({{70.85f, 3.2f, 39.2f}, {70.85f, 3.2f, 59.8f}}, 0.13f, M_RUST_PLATE, 2.2f);
    pipe({{70.88f, 0.4f, 44.6f}, {70.88f, 0.4f, 59.8f}}, 0.07f, M_RED, 2.2f);
    pipe({{68.62f, 3.3f, 39.2f}, {68.62f, 3.3f, 59.8f}}, 0.08f, M_PAINTMETAL, 2.2f);
    prop("Barrel_01", 70.6f, 39.5f, 20);
    prop("tool_cart", 70.6f, 56.6f, 90);
    prop("korean_fire_extinguisher_01", 70.8f, 46.0f, 270);
    locker(70.68f, 51.2f, 270, "spine");
    w.steam.push_back({70.7f, 0.5f, 50.0f});
    w.sparks.push_back({68.8f, 3.2f, 55.4f});
    stain(Claws, {68.5f, 1.8f, 46.2f}, 90, 1.3f, 1.9f, 0.95f, 2);
    w.marks["reader"] = {70.96f, 1.35f, 44.1f};
    {
        const Vector3 c = w.marks["reader"];
        at({70.8f, 1.3f, c.z}, M_METAL2).box({70.975f, c.y, c.z}, {0.05f, 0.30f, 0.18f}, 0.01f);
        at({70.8f, 1.3f, c.z}, M_BLACK).box({70.945f, c.y - 0.05f, c.z}, {0.02f, 0.10f, 0.13f}, 0.004f);
        glowDot({70.94f, c.y + 0.09f, c.z}, {1, 0.2f, 0.1f}, 0.25f, 1.2f);
    }

    // ---------------- مكتب السجلات
    prop("metal_office_desk", 60.4f, 34.8f, 0, 1.05f, true, 3.6f);
    prop("SchoolChair_01", 60.6f, 36.0f, 200, 1, true, 3.6f);
    prop("desk_lamp_arm_01", 61.1f, 34.7f, 210, 0.7f, false, 4.43f);
    w.marks["card2"] = {60.2f, 4.45f, 34.95f};
    w.marks["fatherFile"] = {60.6f, 4.47f, 34.95f};
    prop("binder_notebook", 60.65f, 34.9f, 10, 1, false, 4.42f);
    catalog(58.0f, 36.6f, 90, 2.0f, 1.9f, 8);
    prop("worn_metal_rack", 64.0f, 34.4f, 0, 1, true, 3.6f);
    prop("worn_metal_rack", 65.0f, 34.4f, 0, 1, true, 3.6f);
    prop("GothicCabinet_01", 67.1f, 35.2f, 270, 0.9f, true, 3.6f);
    block({66.5f, 3.6f, 37.1f}, {67.4f, 4.35f, 38.2f}, M_METAL2, 0.012f);
    prop("television_02", 66.95f, 37.65f, 270, 1.05f, false, 4.36f);
    w.marks["tape"] = {66.7f, 4.60f, 37.65f};
    prop("WoodenTable_02", 64.6f, 38.0f, 0, 1.5f, true, 3.6f);
    prop("clipboard", 64.6f, 38.0f, 12, 1, false, 4.05f);
    w.marks["staffFile"] = {64.6f, 4.10f, 38.0f};
    prop("wall_clock", 62.5f, 34.03f, 0, 1.3f, false, 5.9f);
    prop("trashbag", 58.0f, 34.6f, 30, 1, false, 3.6f);

    // ---------------- قاعة العينات
    // منصة الدب في الوسط
    block({79.6f, 0, 41.6f}, {83.4f, 0.32f, 44.6f}, M_WOODPANEL, 0.03f);
    block({79.5f, 0.32f, 41.5f}, {83.5f, 0.38f, 44.7f}, M_BRASS, 0.012f, false);
    at({81.5f, 1, 43}, M_SOIL).box({81.5f, 0.39f, 43.1f}, {3.7f, 0.05f, 2.9f}, 0.02f);
    prop("bear", 81.3f, 43.0f, 38, 1.15f, true, 0.41f);
    prop("fern_02#0", 80.2f, 42.2f, 0, 1.2f, false, 0.40f);
    prop("moon_rock_02", 82.7f, 42.3f, 40, 2.2f, false, 0.40f);
    for (float x : {79.3f, 81.5f, 83.7f}) for (float z : {41.3f, 44.95f}) {
        at({x, 0.5f, z}, M_BRASS).cylinder({x, 0, z}, {x, 0.85f, z}, 0.022f, 0.022f, 12);
        at({x, 0.5f, z}, M_BRASS).sphere({x, 0.88f, z}, 0.04f, 14, 10);
        at({x, 0.5f, z}, M_BRASS).cylinder({x, 0, z}, {x, 0.03f, z}, 0.13f, 0.12f, 18);
        if (x < 83) at({x, 0.5f, z}, M_RUG).tube({{x, 0.80f, z}, {x + 0.55f, 0.66f, z}, {x + 1.1f, 0.61f, z}, {x + 1.65f, 0.66f, z}, {x + 2.2f, 0.80f, z}}, 0.020f, 8);
    }
    w.marks["animals"] = {81.5f, 1.0f, 44.7f};
    // خزائن زجاجية
    const struct { const char* key; float x, z; } cases[] = {{"archaea", 74.6f, 46.4f}, {"bacteria", 77.6f, 47.0f}, {"protists", 85.4f, 47.0f}, {"fungi", 88.6f, 46.4f}, {"plants", 90.2f, 43.0f}, {"virus", 88.8f, 38.6f}};
    for (const auto& c : cases) {
        plinth(c.key, c.x, c.z, 0.40f, 0.92f, M_WOODPANEL, M_BRASS);
        glassBox({c.x - 0.40f, 0.97f, c.z - 0.40f}, {c.x + 0.40f, 1.62f, c.z + 0.40f});
        w.marks[c.key].y = 1.15f;
        glowDot({c.x - 0.36f, 1.60f, c.z}, {1.0f, 0.88f, 0.66f}, 1.5f, 2.2f, 0.010f);
    }
    prop("methanopyrus", 74.6f, 46.4f, 20, 1.6f, false, 0.97f);
    prop("pseudomonas", 77.6f, 47.0f, 50, 1.8f, false, 0.97f);
    prop("paramecium", 85.24f, 46.9f, 70, 1.35f, false, 0.97f);
    prop("amoeba", 85.6f, 47.18f, 10, 0.85f, false, 0.97f);
    prop("mushroom", 88.6f, 46.4f, 0, 1.9f, false, 0.97f);
    prop("moss", 90.05f, 43.1f, 0, 1.3f, false, 0.97f);
    prop("fern_02#0", 90.36f, 42.85f, 60, 0.75f, false, 0.97f);
    prop("virus", 88.8f, 38.6f, 340, 1.7f, false, 0.97f);
    plinth("modern", 74.6f, 38.6f, 0.44f, 0.86f, M_CONCRETE, M_BRASS);
    {
        // ثلاث دوائر كبيرة تضم ست كرات: ثلاث فوق ممالك وست ممالك
        const Vector3 o = {74.6f, 0.92f, 38.6f};
        const struct { float x, z, r; int n, mat; } rings[3] = {{-0.26f, -0.16f, 0.11f, 1, M_YELLOW}, {-0.26f, 0.17f, 0.11f, 1, M_GREENRUST}, {0.13f, 0, 0.26f, 4, M_BLUEPAINT}};
        for (const auto& q : rings) {
            Geo t;
            t.torus(q.r, 0.014f, 10, 40);
            at(o, M_BRASS).add(t, MatrixTranslate(o.x + q.x, o.y + 0.015f, o.z + q.z));
            for (int k = 0; k < q.n; k++) {
                const float a = k * PI / 2 + PI / 4, d = q.n > 1 ? 0.13f : 0;
                at(o, q.mat).sphere({o.x + q.x + cosf(a) * d, o.y + 0.062f, o.z + q.z + sinf(a) * d}, 0.055f, 20, 14);
            }
        }
    }
    // طاولة الفرز وقواعد الممالك الست
    block({79.2f, 0, 48.35f}, {83.4f, 0.80f, 49.25f}, M_WOODPANEL, 0.02f);
    block({79.1f, 0.80f, 48.25f}, {83.5f, 0.86f, 49.35f}, M_BLACK, 0.010f, false);
    w.marks["sortTable2"] = {81.3f, 0.86f, 48.8f};
    const float kindX[6] = {74.0f, 75.9f, 77.8f, 84.4f, 86.3f, 88.2f};
    for (int k = 0; k < 6; k++) {
        const std::string key = "kind" + std::to_string(k);
        const float x = kindX[k], z = 51.6f;
        Geo tub;
        tub.lathe({{0.40f, 0}, {0.40f, 0.07f}, {0.26f, 0.14f}, {0.22f, 0.66f}, {0.40f, 0.80f}, {0.42f, 0.86f}, {0.38f, 0.86f}, {0.34f, 0.80f}, {0, 0.79f}}, 36);
        at({x, 1, z}, M_CONCRETE).add(tub, MatrixTranslate(x, 0, z));
        Geo ring;
        ring.torus(0.40f, 0.016f, 10, 40);
        at({x, 1, z}, M_BRASS).add(ring, MatrixTranslate(x, 0.865f, z));
        w.addSolid({{x - 0.32f, 0, z - 0.32f}, {x + 0.32f, 0.79f, z + 0.32f}}, false, true, true);
        w.marks[key] = {x, 0.80f, z};
    }
    screen("parts", {81.5f, 2.55f, 36.08f}, 0, 5.4f, 3.0f, 1440, 800);
    // أسماك معلقة وأعمدة ملتصقة بالجدار
    for (auto [x, y, z, a] : std::vector<Vector4>{{76.8f, 4.3f, 43.2f, 30}, {86.6f, 4.6f, 43.6f, 210}, {79.0f, 4.9f, 47.4f, 120}}) {
        prop("fish", x, z, a, 4.2f, false, y);
        for (float s : {-0.35f, 0.35f}) at({x, y, z}, M_BLACK).cylinder({x + sinf(a * DEG2RAD) * s, y + 0.3f, z + cosf(a * DEG2RAD) * s}, {x, 6.4f, z}, 0.004f, 0.004f, 5);
    }
    for (float x : {76.8f, 86.2f}) for (float z : {36.0f, 53.0f}) {
        const float s = z < 40 ? 1.0f : -1.0f;
        at({x, 1, z + s * 0.3f}, M_CONCRETE).box({x, 3.2f, z + s * 0.16f}, {0.6f, 6.4f, 0.32f}, 0.03f);
        at({x, 1, z + s * 0.3f}, M_BRASS).box({x, 0.5f, z + s * 0.17f}, {0.66f, 0.08f, 0.38f}, 0.01f);
        at({x, 1, z + s * 0.3f}, M_CONCRETE).box({x, 6.1f, z + s * 0.2f}, {0.84f, 0.5f, 0.42f}, 0.04f);
        w.addSolid({{x - 0.3f, 0, z < 40 ? z : z - 0.32f}, {x + 0.3f, 6.4f, z < 40 ? z + 0.32f : z}}, false);
    }
    prop("coral", 91.4f, 48.6f, 0, 2.6f, false, 0.9f);
    prop("starfish", 91.3f, 49.4f, 20, 1.4f, false, 0.9f);
    block({90.9f, 0, 47.9f}, {92, 0.9f, 50.0f}, M_WOODPANEL, 0.02f);
    prop("painted_wooden_bench", 74.0f, 36.6f, 0);
    prop("painted_wooden_bench", 91.5f, 40.6f, 270);
    prop("potted_plant_04", 72.1f, 52.3f, 0, 2.6f, false);
    prop("potted_plant_04", 91.4f, 52.4f, 60, 2.6f, false);
    prop("television_02", 72.2f, 39.0f, 90, 1, false, 0.81f);
    block({71.6f, 0, 38.5f}, {72.6f, 0.8f, 39.5f}, M_WOODPANEL, 0.015f);
    w.marks["save3"] = {72.4f, 1.0f, 39.0f};
    w.marks["vaultPad"] = {79.2f, 1.42f, 52.94f};
    {
        const Vector3 c = w.marks["vaultPad"];
        at({c.x, c.y, 52.8f}, M_METAL2).box({c.x, c.y, 52.97f}, {0.26f, 0.36f, 0.06f}, 0.01f);
        for (int y = 0; y < 4; y++) for (int x = 0; x < 3; x++) at({c.x, c.y, 52.8f}, M_BLACK).box({c.x - 0.06f + x * 0.06f, c.y - 0.11f + y * 0.05f, 52.935f}, {0.042f, 0.034f, 0.012f}, 0.004f);
        glowDot({c.x + 0.08f, c.y + 0.13f, 52.93f}, {1, 0.15f, 0.08f}, 0.25f, 1.2f);
    }

    // ---------------- المستودع
    jarRack(76.6f, 57.4f, 0, 4.6f, 3);
    jarRack(76.6f, 57.98f, 180, 4.6f, 4);
    jarRack(82.4f, 58.4f, 90, 4.6f, 6);
    jarRack(77.8f, 61.2f, 0, 5.6f, 8);
    jarRack(85.0f, 57.4f, 90, 5.0f, 9);
    jarRack(89.2f, 60.3f, 0, 5.2f, 10);
    jarRack(89.4f, 54.4f, 0, 5.6f, 12);
    prop("chemistry_set", 73.8f, 55.0f, 60, 1, false, 0.91f);
    block({73.05f, 0, 54.3f}, {74.3f, 0.91f, 56.2f}, M_WHITE, 0.012f);
    w.marks["keyTag"] = {74.08f, 0.915f, 55.36f};
    prop("vintage_microscope", 73.7f, 55.8f, 100, 1.1f, false, 0.91f);
    prop("Barrel_02", 92.4f, 64.4f, 0);
    prop("Barrel_02", 91.7f, 64.5f, 50);
    prop("plastic_crate_02", 87.6f, 63.9f, 14, 1.1f);
    prop("tool_cart", 83.4f, 64.4f, 10);
    locker(73.36f, 63.6f, 90, "wet");
    locker(86.4f, 64.64f, 180, "wet");
    pipe({{73.2f, 2.9f, 64.7f}, {92.8f, 2.9f, 64.7f}}, 0.12f, M_RUST_PLATE, 2.4f);
    pipe({{92.8f, 2.9f, 54.3f}, {92.8f, 2.9f, 64.4f}}, 0.08f, M_RUST, 2.4f);
    stain(Leak, {76.4f, 1.8f, 65.0f}, 180, 2.4f, 2.6f, 0.8f, 5);
    stain(Claws, {84.0f, 1.7f, 56.6f}, 270, 1.3f, 1.8f, 0.9f, 4);
    stain(Claws, {84.5f, 1.7f, 60.0f}, 90, 1.2f, 1.8f, 0.9f, 7);
    w.drips.push_back({77.4f, 3.15f, 63.4f});
    w.drips.push_back({89.6f, 3.15f, 57.2f});
    w.steam.push_back({92.6f, 0.4f, 60.6f});
    // فطريات على الجدران والأرض: من هنا أخذ الوحش صفاته
    {
        Rng rnd(91);
        const Vector2 spots[] = {{83.4f, 61.6f}, {85.6f, 62.4f}, {92.5f, 59.4f}, {74.0f, 60.6f}, {80.8f, 63.9f}, {90.4f, 63.8f}};
        for (const Vector2 s : spots) prop("mushroom", s.x, s.y, rnd() * 360, 1.7f + 1.6f * rnd(), false);
        for (int k = 0; k < 16; k++) prop("mushroom", 73.4f + rnd() * 19, rnd() < 0.5f ? 64.7f : 61.8f + rnd() * 0.8f, rnd() * 360, 0.7f + 1.2f * rnd(), false);
        for (float x : {83.6f, 86.0f}) glowDot({x, 0.4f, 62.0f}, {0.20f, 1.0f, 0.70f}, 3.4f, 3.6f, 0.02f, Flicker::Pulse);
    }
    w.marks["monster2b"] = {91.0f, 0, 62.4f};

    // ---------------- غرفة التقويم
    prop("metal_office_desk", 98.9f, 46.8f, 270, 1.05f);
    prop("television_02", 98.95f, 46.8f, 270, 1.25f, false, 0.83f);
    prop("SchoolChair_01", 97.7f, 48.0f, 60);
    w.marks["quiz2"] = {98.6f, 1.1f, 46.8f};
    for (float z : {46.0f, 48.2f}) { prop("WoodenTable_02", 95.0f, z, 90, 1.65f); prop("SchoolChair_01", 94.4f, z, 90); }
    prop("wall_clock", 99.47f, 46.8f, 270, 1.5f, false, 2.65f);
    prop("medical_box", 94.0f, 50.9f, 90, 1, false, 0.8f);
    block({93.55f, 0, 50.4f}, {94.4f, 0.8f, 51.4f}, M_WHITE, 0.012f);
    prop("GothicCabinet_01", 98.9f, 51.6f, 180, 0.9f);
    prop("television_02", 98.9f, 43.0f, 270, 1, false, 0.81f);
    block({98.4f, 0, 42.5f}, {99.4f, 0.8f, 43.5f}, M_METAL2, 0.012f);
    w.marks["save4"] = {98.7f, 1.0f, 43.0f};

    // ---------------- ممر الهروب
    // حاجز يُقفز فوقه، ثم مجرى ساقط يُعبر جلوسًا
    prop("wooden_crate_01", 95.3f, 29.8f, 88, 1.15f);
    prop("old_military_crate", 96.5f, 29.8f, 92, 1.05f);
    prop("wooden_crate_01", 97.8f, 29.8f, 93, 1.15f);
    w.addSolid({{94.5f, 0, 29.5f}, {98.5f, 0.60f, 30.1f}}, false, true, true);
    {
        Geo& g = at({96.5f, 1.5f, 21.5f}, M_METAL2);
        Geo b;
        b.box({0, 0, 0}, {4.3f, 0.75f, 0.62f}, 0.02f);
        for (float x : {-1.4f, 0.0f, 1.4f}) b.box({x, 0, 0}, {0.06f, 0.80f, 0.67f}, 0.006f);
        g.add(b, MatrixMultiply(MatrixRotateZ(0.05f), MatrixTranslate(96.5f, 1.58f, 21.5f)));
        w.addSolid({{94.5f, 1.12f, 21.2f}, {98.5f, 2.1f, 21.8f}}, false, true);
        for (float x : {95.2f, 97.6f}) at({96.5f, 1.5f, 21.5f}, M_BLACK).tube({{x, 3.58f, 21.5f}, {x + 0.05f, 2.8f, 21.42f}, {x, 1.95f, 21.5f}}, 0.016f, 6);
        w.addSolid({{94.5f, 2.1f, 21.3f}, {98.5f, 3.6f, 21.7f}}, false, true);
        for (float x : {94.75f, 95.5f, 96.3f, 97.2f, 98.2f}) at({96.5f, 2.6f, 21.5f}, M_RUST).cylinder({x, 1.95f, 21.5f}, {x + 0.1f, 3.6f, 21.5f}, 0.02f, 0.02f, 6);
    }
    pipe({{94.7f, 3.2f, 12.2f}, {94.7f, 3.2f, 40.3f}}, 0.15f, M_RUST_PLATE, 2.4f);
    pipe({{98.35f, 0.5f, 12.2f}, {98.35f, 0.5f, 40.3f}}, 0.08f, M_RED, 2.4f);
    prop("Barrel_01", 98.0f, 33.8f, 0);
    prop("Barrel_02", 95.0f, 25.6f, 0);
    prop("trashbag", 97.9f, 17.2f, 0);
    prop("propane_tank", 95.0f, 14.6f, 0);
    w.steam.push_back({98.2f, 0.7f, 26.0f});
    w.steam.push_back({94.9f, 2.9f, 18.0f});
    w.sparks.push_back({96.0f, 3.3f, 21.5f});
    w.sparks.push_back({97.8f, 3.3f, 33.0f});
    for (int k = 0; k < 4; k++) stain(k % 2 ? Leak : Claws, {k % 2 ? 98.5f : 94.5f, 1.8f, 36.6f - k * 6.0f}, k % 2 ? 270 : 90, 1.6f, 2.2f, 0.9f, k + 2);
    w.marks["burst2"] = {96.5f, 0, 39.2f};

    // ---------------- البوابة الثالثة
    w.marks["slabLever"] = {94.7f, 1.35f, 11.44f};
    w.marks["petal"] = {87.6f, 1.6f, 7.75f};
    {
        Geo glow;
        glow.quad({85.52f, 0.1f, 9.4f}, {85.52f, 0.1f, 6.1f}, {85.52f, 3.3f, 6.1f}, {85.52f, 3.3f, 9.4f}, {1, 1});
        fixture(glow, {0.05f, 0.28f, 0.16f}, -1, w.findRoom("gate3"));
    }
    pipe({{98.8f, 0.2f, 4.2f}, {98.8f, 5.8f, 4.2f}, {86.3f, 5.8f, 4.2f}}, 0.18f, M_RUST_PLATE, 2.4f);
    pipe({{86.3f, 5.2f, 4.3f}, {86.3f, 5.2f, 11.3f}}, 0.10f, M_GREENRUST, 2.2f);
    for (float x : {89.5f, 93.0f, 96.5f}) at({x, 6, 7.7f}, M_RUST_PLATE).box({x, 6.2f, 7.75f}, {0.24f, 0.4f, 7.4f}, 0.012f);
    prop("Barrel_01", 98.3f, 5.0f, 0);
    prop("barrel_03", 97.6f, 4.7f, 0);
    prop("wooden_crate_02", 90.6f, 10.8f, 5);
    prop("portable_generator", 91.6f, 4.8f, 0, 1.2f);
    prop("security_camera_01", 86.4f, 11.2f, 150, 1, false, 4.0f);
    for (float z : {5.3f, 10.2f}) prop("mushroom", 86.5f, z, z * 40, 2.4f, false);
    w.steam.push_back({86.6f, 0.4f, 10.8f});
    w.drips.push_back({92.0f, 6.3f, 8.8f});
}

// ---------------------------------------------------------------- الكلمات

void Builder::archiveWords() {
    const Color cream = {232, 224, 200, 255}, ink = {28, 30, 28, 255}, green = {24, 58, 46, 255}, teal = {22, 44, 52, 255}, redc = {150, 26, 20, 255}, paper = {222, 214, 190, 255}, gold = {226, 178, 92, 255};
    sign({53.5f, 2.98f, 38.45f}, 180, 3.6f, 0.56f, {34, 26, 16, 255}, {{"الجناح 2  ·  تنظيم تنوع الحياة", 80, gold}}, {1.3f, 0.9f, 0.4f});
    // القاعة الكبرى
    sign({53.5f, 3.02f, 39.04f}, 0, 2.4f, 0.4f, teal, {{"الجناح الأول", 58, cream}});
    stencil({64.6f, 6.6f, 39.0f}, 0, 2.6f, 2.6f, {200, 190, 160, 255}, {{"2", 380, WHITE}}, 0.6f);
    sign({57.0f, 7.4f, 39.05f}, 0, 6.4f, 1.0f, green, {{"الأرشيف العام للمخلوقات الحية", 122, cream}}, {0.5f, 0.6f, 0.5f});
    sign({48.05f, 3.02f, 48.5f}, 90, 2.4f, 0.44f, green, {{"قاعة القراءة  2-1", 62, cream}}, {0.5f, 0.6f, 0.5f});
    sign({62.5f, 6.1f, 39.04f}, 0, 1.7f, 0.36f, teal, {{"مكتب السجلات", 52, cream}}, {0.4f, 0.5f, 0.5f});
    sign({67.94f, 2.75f, 49.25f}, 270, 1.6f, 0.34f, redc, {{"يفتح من الجهة الأخرى", 42, cream}}, {0.5f, 0.4f, 0.4f});
    sign({65.60f, 2.35f, 51.60f}, 0, 0.9f, 0.3f, {150, 112, 24, 255}, {{"مصعد", 50, ink}});
    // قاعة القراءة
    sign({47.44f, 3.2f, 48.5f}, 270, 3.0f, 0.5f, green, {{"2-1  تاريخ التصنيف", 80, cream}});
    sign({41.05f, 2.75f, 49.2f}, 90, 3.4f, 1.5f, paper, {{"الفكرة الرئيسة", 62, redc},
        {"يستخدم علماء الأحياء نظامًا دقيقًا للتصنيف لتنظيم الكم الكبير من المعلومات المتعلقة بتنوع المخلوقات الحية.", 52, ink}});
    // المخزن
    stencil({53.0f, 2.1f, 66.0f}, 180, 5.0f, 0.9f, {180, 140, 40, 255}, {{"أدر العجلة ليُفتح الممر", 96, WHITE}}, 0.75f);
    sign({67.94f, 2.75f, 59.0f}, 270, 1.6f, 0.36f, teal, {{"الممر الضيق", 52, cream}});
    sign({59.0f, 1.95f, 65.94f}, 180, 2.4f, 1.5f, paper, {{"بطاقة الحفظ", 60, redc}, {"مفتاح تشغيل المصعد محفوظ في رف جنس الدب الكسلان.", 60, ink}});
    // الممر الضيق
    stencil({69.75f, 1.9f, 39.0f}, 0, 1.9f, 0.9f, {180, 40, 30, 255}, {{"طريق مسدود", 72, WHITE}}, 0.7f);
    sign({70.95f, 2.95f, 45.6f}, 270, 2.2f, 0.42f, green, {{"قاعة العينات  2-2", 60, cream}}, {0.5f, 0.6f, 0.5f});
    // قاعة العينات
    sign({81.5f, 4.7f, 36.05f}, 0, 6.0f, 0.8f, green, {{"2-2  التصنيف الحديث", 124, cream}}, {0.5f, 0.6f, 0.5f});
    sign({89.6f, 2.5f, 36.05f}, 0, 3.6f, 1.7f, paper, {{"الفكرة الرئيسة", 66, redc},
        {"يتكون نظام التصنيف الحديث من ست ممالك تقع ضمن ثلاث فئات كبيرة تسمى فوق ممالك.", 58, ink}});
    const char* kinds[6] = {"البدائيات", "البكتيريا", "الطلائعيات", "الفطريات", "النباتات", "الحيوانات"};
    const float kindX[6] = {74.0f, 75.9f, 77.8f, 84.4f, 86.3f, 88.2f};
    for (int k = 0; k < 6; k++) sign({kindX[k], 2.05f, k == 4 ? 52.62f : 52.95f}, 180, 1.55f, 0.46f, k == 0 ? Color{108, 66, 20, 255} : k == 1 ? Color{30, 70, 62, 255} : Color{26, 48, 78, 255}, {{kinds[k], 76, cream}}, {0.7f, 0.7f, 0.7f});
    sign({74.6f, 3.0f, 52.95f}, 180, 2.0f, 0.4f, {60, 40, 16, 255}, {{"بدائية النوى", 56, gold}});
    sign({88.4f, 3.0f, 52.95f}, 180, 2.0f, 0.4f, {60, 40, 16, 255}, {{"حقيقية النوى", 56, gold}});
    sign({81.0f, 3.1f, 52.94f}, 180, 3.0f, 0.44f, redc, {{"مستودع العينات", 62, cream}}, {0.5f, 0.4f, 0.4f});
    // بطاقات العينات
    auto tag = [&](float x, float z, float yaw, const char* a, const char* b) {
        const float r = yaw * DEG2RAD;
        sign(Vector3{x, 0.66f, z} + Vector3{sinf(r), 0, cosf(r)} * 0.43f, yaw, 0.72f, 0.44f, paper, {{a, 38, redc}, {b, 26, ink, false}});
    };
    tag(74.6f, 46.4f, 0, "البدائيات", "Methanopyrus");
    tag(77.6f, 47.0f, 0, "البكتيريا", "Pseudomonas");
    tag(85.4f, 47.0f, 0, "الطلائعيات", "براميسيوم وأميبا");
    tag(88.6f, 46.4f, 0, "الفطريات", "فطر المشروم");
    tag(90.2f, 43.0f, 270, "النباتات", "حزازيات وسرخسيات");
    tag(88.8f, 38.6f, 0, "الفيروسات", "حالة استثنائية");
    sign({81.5f, 0.75f, 44.98f}, 0, 1.3f, 0.46f, paper, {{"الدب الأمريكي الأسود", 38, redc}, {"Ursus americanus", 32, ink, false}});
    // المستودع وما بعده
    stencil({75.5f, 2.0f, 54.0f}, 0, 3.4f, 0.8f, {40, 90, 70, 255}, {{"عينات محفوظة", 100, WHITE}}, 0.8f);
    stencil({93.0f, 1.75f, 57.5f}, 270, 1.6f, 0.6f, {180, 140, 40, 255}, {{"مجرى الخدمة", 58, WHITE}}, 0.85f);
    sign({99.44f, 2.2f, 46.8f}, 270, 2.8f, 0.5f, green, {{"تقويم الفصل الثاني", 82, cream}});
    sign({96.5f, 2.95f, 41.05f}, 0, 1.6f, 0.3f, redc, {{"مخرج الطوارئ", 44, cream}}, {0.7f, 0.5f, 0.5f});
    stencil({98.5f, 1.9f, 24.0f}, 270, 3.0f, 1.0f, {190, 40, 30, 255}, {{"اركض", 150, WHITE}}, 0.8f);
    sign({86.05f, 4.35f, 7.75f}, 90, 5.4f, 0.9f, {34, 26, 16, 255}, {{"الجناح 3  ·  الفيروسات والبكتيريا", 112, gold}}, {1.3f, 0.9f, 0.4f});
    stencil({89.5f, 2.6f, 4.0f}, 0, 2.0f, 2.2f, {200, 190, 160, 255}, {{"3", 300, WHITE}}, 0.6f);
}

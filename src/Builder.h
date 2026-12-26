// أدوات بناء العالم المشتركة بين الأجنحة: خامات، وغرف، ومصابيح، ولوحات، وأثاث.
#pragma once
#include <algorithm>
#include <cmath>
#include <functional>
#include "World.h"

struct Builder {
    World& w;
    ArabicText& text;
    Renderer& r;
    std::map<std::pair<int, int>, Geo> extra;  // هندسة ثابتة إضافية حسب الغرفة والخامة

    // ------------------------------------------------------------ خامات
    void materials() {
        auto tex = [&](int id, const char* name, float metersPerTile, float rough = 1, float metal = 1, Vector3 tint = {1, 1, 1}, float grime = 0.6f, float wet = 0, float normal = 1) {
            Material3& m = w.mats[id];
            const std::string d = w.assets + "/textures/" + name;
            m.albedo = requestTexture(d + "/albedo.jpg", TexKind::Color);
            m.normal = requestTexture(d + "/normal.jpg", TexKind::Normal);
            m.arm = requestTexture(d + "/arm.jpg", TexKind::Data);
            m.uvScale = 1 / metersPerTile;
            m.rough = rough; m.metal = metal; m.tint = tint; m.grime = grime; m.wet = wet; m.normalScale = normal;
        };
        tex(M_PLASTER, "yellow_plaster", 2.6f, 1, 0, {0.93f, 0.95f, 0.92f}, 0.7f);
        tex(M_WORN_PLASTER, "worn_plaster_wall", 3.0f, 1, 0, {0.95f, 0.95f, 0.9f}, 0.8f);
        tex(M_CONCRETE, "concrete_wall_008", 3.0f, 0.95f, 0, {0.85f, 0.86f, 0.86f}, 0.8f);
        tex(M_CONCRETE_ROUGH, "concrete_wall_006", 2.5f, 1, 0, {0.7f, 0.7f, 0.68f}, 0.7f);
        tex(M_PANEL, "painted_concrete_02", 2.6f, 0.95f, 0, {0.92f, 0.98f, 0.96f}, 0.45f);
        tex(M_WHITE_TILE, "long_white_tiles", 1.6f, 0.8f, 0, {0.92f, 0.95f, 0.93f}, 0.65f);
        tex(M_TILE, "interior_tiles", 2.0f, 0.75f, 0, {0.9f, 0.96f, 0.95f}, 0.5f, 0.12f);
        tex(M_FLOOR_TILE, "worn_tile_floor", 2.4f, 0.8f, 0, {0.95f, 0.95f, 0.95f}, 0.6f, 0.2f);
        tex(M_CHECK, "floor_tiles_06", 2.4f, 0.7f, 0, {0.92f, 0.9f, 0.86f}, 0.55f, 0.32f);
        tex(M_LINO, "old_linoleum_flooring_01", 2.2f, 0.85f, 0, {0.95f, 0.95f, 0.92f}, 0.6f);
        tex(M_PARQUET, "herringbone_parquet", 2.0f, 0.75f, 0, {0.62f, 0.56f, 0.52f}, 0.5f);
        tex(M_PLANKS, "dark_wooden_planks", 2.0f, 0.85f, 0, {0.9f, 0.85f, 0.8f}, 0.4f);
        tex(M_WOOD, "wood_table_001", 1.4f, 0.8f, 0, {0.62f, 0.50f, 0.42f}, 0.2f);
        tex(M_WOODPANEL, "wooden_panels", 2.4f, 0.8f, 0, {0.72f, 0.62f, 0.55f}, 0.35f);
        tex(M_CONC_FLOOR, "concrete_floor_worn_001", 3.0f, 0.85f, 0, {0.75f, 0.76f, 0.78f}, 0.7f, 0.62f);
        tex(M_CONC_BROKEN, "damaged_concrete_floor", 3.0f, 0.9f, 0, {0.78f, 0.77f, 0.74f}, 0.7f, 0.5f);
        tex(M_FACTORY, "factory_wall", 3.2f, 1, 1, {0.9f, 0.92f, 0.95f}, 0.7f);
        tex(M_RUST, "rusty_metal_02", 1.2f, 1, 1, {1, 1, 1}, 0.2f);
        tex(M_RUST_PLATE, "rusty_painted_metal", 2.0f, 0.95f, 1, {0.8f, 0.82f, 0.82f}, 0.45f);
        tex(M_METAL, "metal_plate_02", 1.0f, 0.9f, 1, {0.75f, 0.77f, 0.8f}, 0.15f);
        tex(M_METAL2, "rusty_metal_sheet", 1.6f, 0.9f, 1, {0.8f, 0.82f, 0.85f}, 0.3f);
        tex(M_GRATE, "metal_grate_rusty", 1.6f, 0.9f, 1, {0.9f, 0.9f, 0.92f}, 0.3f);
        tex(M_GREENRUST, "green_metal_rust", 1.6f, 0.9f, 1, {0.85f, 0.95f, 0.92f}, 0.35f);
        tex(M_BLUEMETAL, "blue_metal_plate", 1.6f, 0.9f, 1, {0.75f, 0.85f, 0.95f}, 0.4f);
        tex(M_PAINTMETAL, "rusty_painted_metal", 1.3f, 0.8f, 0.4f, {0.95f, 1.0f, 0.86f}, 0.3f);
        tex(M_CORRUGATED, "corrugated_iron", 2.0f, 0.95f, 1, {0.75f, 0.78f, 0.8f}, 0.5f);
        tex(M_CEILTILE, "painted_concrete_02", 2.4f, 1, 0, {0.85f, 0.86f, 0.84f}, 0.6f);
        tex(M_YELLOWWALL, "yellow_plaster", 2.8f, 1, 0, {0.86f, 0.84f, 0.74f}, 0.75f);
        tex(M_SOIL, "concrete_wall_006", 1.4f, 1, 0, {0.30f, 0.21f, 0.14f}, 0.5f, 0.45f, 1.6f);
        auto flat = [&](int id, Vector3 c, float rough, float metal) { Material3& m = w.mats[id]; m.tint = c; m.rough = rough; m.metal = metal; };
        flat(M_BLACK, {0.07f, 0.07f, 0.075f}, 0.55f, 0);
        flat(M_CHROME, {0.80f, 0.81f, 0.83f}, 0.22f, 1);
        flat(M_WHITE, {0.80f, 0.83f, 0.83f}, 0.42f, 0);
        flat(M_RED, {0.55f, 0.09f, 0.07f}, 0.45f, 0);
        flat(M_YELLOW, {0.80f, 0.58f, 0.12f}, 0.5f, 0);
        flat(M_GREEN, {0.15f, 0.62f, 0.40f}, 0.4f, 0);
        flat(M_BLUEPAINT, {0.32f, 0.44f, 0.52f}, 0.45f, 0.1f);
        flat(M_BRASS, {0.68f, 0.50f, 0.26f}, 0.34f, 1);
        flat(M_RUBBER, {0.05f, 0.05f, 0.055f}, 0.8f, 0);
        flat(M_BONE, {0.78f, 0.72f, 0.58f}, 0.35f, 0);
        for (int id : {M_BLUEPAINT, M_WHITE, M_YELLOW, M_RED}) w.mats[id].grime = 0.35f;
    }

    // ------------------------------------------------------------ غرف
    int wing = 1;                              // الجناح الذي نبنيه الآن
    int room(Room rm) {
        const int id = (int)w.rooms.size();
        rm.wing = wing;
        for (int z = (int)roundf(rm.z0 * 2); z < (int)roundf(rm.z1 * 2); z++)
            for (int x = (int)roundf(rm.x0 * 2); x < (int)roundf(rm.x1 * 2); x++) {
                Cell& c = w.cells_[z * World::W + x];
                if (c.room >= 0) continue;
                c.room = (int16_t)id;
                c.floor = rm.floor;
                c.ceil = rm.ceil;
                c.surface = rm.surface;
            }
        w.rooms.push_back(std::move(rm));
        return id;
    }
    void each(float x0, float z0, float x1, float z1, const std::function<void(Cell&, float, float)>& f) {
        for (int z = (int)roundf(z0 * 2); z < (int)roundf(z1 * 2); z++)
            for (int x = (int)roundf(x0 * 2); x < (int)roundf(x1 * 2); x++) f(w.cells_[z * World::W + x], (x + 0.5f) / 2, (z + 0.5f) / 2);
    }
    // فتحة في جدار: خلاياها تتبع الغرفة المذكورة بسقف منخفض
    void gap(const char* key, float x0, float z0, float x1, float z1, float h, int floorMat = -1, float floor = -99) {
        const int id = w.findRoom(key);
        each(x0, z0, x1, z1, [&](Cell& c, float, float) {
            c.room = (int16_t)id;
            c.floor = floor > -90 ? floor : w.rooms[id].floor;
            c.ceil = c.floor + h;
            c.surface = w.rooms[id].surface;
            c.floorMat = (int16_t)floorMat;
        });
    }
    void solidCells(float x0, float z0, float x1, float z1) { each(x0, z0, x1, z1, [](Cell& c, float, float) { c = Cell(); }); }
    void patch(float x0, float z0, float x1, float z1, Surface s, int mat) {
        each(x0, z0, x1, z1, [&](Cell& c, float, float) { if (c.room >= 0) { c.surface = s; if (mat >= 0) c.floorMat = (int16_t)mat; } });
    }
    int door(const char* key, DoorType t, float x, float z, float yawDeg, float width, float h, const char* roomKey, bool sight = true, float speed = 0.7f) {
        Door d;
        d.type = t;
        d.yaw = yawDeg * DEG2RAD;
        d.w = width;
        d.h = h;
        d.speed = speed;
        d.room = w.findRoom(roomKey);
        d.pos = {x, w.cell(x, z).floor, z};
        const bool alongX = fabsf(sinf(d.yaw)) < 0.5f;
        const float t2 = 0.1f;
        const Vector3 half = alongX ? Vector3{width / 2, 0, t2} : Vector3{t2, 0, width / 2};
        d.solid = w.addSolid({d.pos - half, d.pos + half + Vector3{0, h, 0}}, sight, true);
        w.doors.push_back(d);
        return w.doorKeys[key] = (int)w.doors.size() - 1;
    }

    // ------------------------------------------------------------ هندسة إضافية
    Geo& at(int room, int mat) { return extra[{room, mat}]; }
    Geo& at(Vector3 p, int mat) { return extra[{std::max(0, w.roomAt(p)), mat}]; }
    void block(Vector3 lo, Vector3 hi, int mat, float bevel = 0.01f, bool solid = true, bool sight = true, bool hands = true) {
        const Vector3 c = (lo + hi) * 0.5f;
        at(c, mat).box(c, hi - lo, bevel);
        if (solid) w.addSolid({lo, hi}, sight, hands);
    }
    void pipe(std::vector<Vector3> path, float radius, int mat, float clampStep = 1.6f) {
        // نستدير عند الزوايا بقوس صغير
        std::vector<Vector3> p;
        for (size_t i = 0; i < path.size(); i++) {
            if (i == 0 || i + 1 == path.size()) { p.push_back(path[i]); continue; }
            const float k = radius * 2.4f;
            const Vector3 a = path[i] + Vector3Normalize(path[i - 1] - path[i]) * k, b = path[i] + Vector3Normalize(path[i + 1] - path[i]) * k;
            for (int s = 0; s <= 6; s++) { const float t = s / 6.0f; p.push_back(Vector3Lerp(Vector3Lerp(a, path[i], t), Vector3Lerp(path[i], b, t), t)); }
        }
        // نقسم الأنبوب على الغرف التي يمر بها
        Geo& g = at((path[0] + path[1]) * 0.5f, mat);
        g.tube(p, radius, 14);
        Geo& c = at((path[0] + path[1]) * 0.5f, M_RUST);
        for (size_t i = 0; i + 1 < path.size(); i++) {
            const float len = Vector3Distance(path[i], path[i + 1]);
            const Vector3 d = (path[i + 1] - path[i]) / len;
            for (float t = clampStep * 0.5f; t < len - 0.1f; t += clampStep) c.cylinder(path[i] + d * (t - 0.03f), path[i] + d * (t + 0.03f), radius * 1.22f, radius * 1.22f, 14);
        }
    }

    // ------------------------------------------------------------ مصابيح
    int lamp(Vector3 pos, Vector3 dir, Vector3 color, float power, float range, float halfDeg, float radius, Flicker f, bool flees, bool shadow = true, float softDeg = 30) {
        Lamp l;
        l.pos = pos;
        l.dir = Vector3Normalize(dir);
        l.color = color;
        l.power = power;
        l.range = range;
        l.outer = halfDeg > 0 ? cosf(halfDeg * DEG2RAD) : -1;
        l.inner = halfDeg > 0 ? cosf(std::max(1.0f, halfDeg - softDeg) * DEG2RAD) : -1;
        l.radius = radius;
        l.room = std::max(0, w.roomAt(pos));
        l.tile = !shadow ? -1 : w.rooms[l.room].wing == 2 ? World::kBorrow : r.allocateTile();
        w.lamps.push_back(l);
        LampLogic g;
        g.mode = f;
        g.flees = flees;
        g.phase = w.lamps.size() * 3.7f;
        w.lampLogic.push_back(g);
        return (int)w.lamps.size() - 1;
    }
    void fixture(const Geo& g, Vector3 glow, int lampId, int room) {
        Fixture f;
        f.mesh.upload(g);
        f.glow = glow;
        f.lamp = lampId;
        f.room = room;
        f.mat.rough = 0.5f;
        f.mat.metal = 0;
        w.fixtures_.push_back(f);
    }
    // أنبوب فلورسنت معلق تحت السقف
    int fluoro(float x, float z, bool alongX, float power = 26, Flicker f = Flicker::Steady, bool flees = false, Vector3 color = {0.86f, 0.95f, 1.0f}, float drop = 0.09f) {
        const float y = w.cell(x, z).ceil - drop;
        const Vector3 c = {x, y, z}, ax = alongX ? Vector3{1, 0, 0} : Vector3{0, 0, 1}, side = alongX ? Vector3{0, 0, 1} : Vector3{1, 0, 0};
        Geo& h = at(c, M_WHITE);
        h.box(c, alongX ? Vector3{1.36f, 0.07f, 0.26f} : Vector3{0.26f, 0.07f, 1.36f}, 0.01f);
        if (drop > 0.2f) for (float s : {-0.5f, 0.5f}) at(c, M_BLACK).cylinder(c + ax * s, c + ax * s + Vector3{0, drop, 0}, 0.006f, 0.006f, 6);
        Geo tubes;
        for (float s : {-0.06f, 0.06f}) tubes.cylinder(c + side * s - ax * 0.62f - Vector3{0, 0.05f, 0}, c + side * s + ax * 0.62f - Vector3{0, 0.05f, 0}, 0.018f, 0.018f, 10);
        const int id = lamp(c - Vector3{0, 0.09f, 0}, {0, -1, 0}, color, power, 9.5f, 78, 0.35f, f, flees, true, 40);
        fixture(tubes, color * 15, id, w.lamps[id].room);
        return id;
    }
    // مصباح صناعي معلق بغطاء معدني
    int hanging(float x, float z, float drop, float power = 30, Vector3 color = {1.0f, 0.72f, 0.42f}, Flicker f = Flicker::Steady, bool flees = false, float range = 10, float half = 66) {
        const float top = w.cell(x, z).ceil, y = top - drop;
        const Vector3 c = {x, y, z};
        at(c, M_BLACK).cylinder({x, y + 0.2f, z}, {x, top, z}, 0.008f, 0.008f, 6);
        Geo shade;
        shade.lathe({{0.27f, 0.0f}, {0.26f, 0.03f}, {0.12f, 0.15f}, {0.05f, 0.18f}, {0.045f, 0.26f}, {0.0f, 0.27f}}, 28);
        at(c, M_GREENRUST).add(shade, MatrixTranslate(x, y - 0.02f, z));
        Geo in;
        in.lathe({{0.0f, 0.14f}, {0.11f, 0.13f}, {0.255f, 0.02f}, {0.262f, 0.0f}}, 28);
        for (Vertex& v : in.v) v.normal = v.normal * -1.0f;
        for (size_t k = 0; k + 2 < in.i.size(); k += 3) std::swap(in.i[k + 1], in.i[k + 2]);
        for (size_t k = 0; k < in.v.size(); k++) if (in.v[k].normal.y > 0) in.v[k].normal = in.v[k].normal * -1.0f;
        at(c, M_WHITE).add(in, MatrixTranslate(x, y - 0.02f, z));
        Geo bulb;
        bulb.sphere({x, y + 0.03f, z}, 0.05f, 14, 10);
        const int id = lamp({x, y - 0.03f, z}, {0, -1, 0}, color, power, range, half, 0.12f, f, flees);
        fixture(bulb, color * 24, id, w.lamps[id].room);
        return id;
    }
    // مصباح جداري داخل قفص
    int caged(Vector3 p, Vector3 n, Vector3 color, float power, float range, Flicker f, bool flees) {
        const Vector3 c = p + n * 0.13f, up = {0, 1, 0}, s = Vector3CrossProduct(up, n);
        at(c, M_METAL2).cylinder(p, p + n * 0.05f, 0.11f, 0.10f, 18);
        Geo& cage = at(c, M_BLACK);
        for (int k = 0; k < 6; k++) {
            const float a = k * PI / 3;
            const Vector3 o = up * cosf(a) + s * sinf(a);
            cage.tube({p + o * 0.095f + n * 0.05f, p + o * 0.09f + n * 0.16f, p + o * 0.05f + n * 0.235f, p + n * 0.25f}, 0.005f, 6);
        }
        Geo ring;
        ring.torus(0.092f, 0.005f, 6, 20);
        cage.add(ring, basis(s, n, up * -1.0f, p + n * 0.13f));
        Geo bulb;
        bulb.sphere(p + n * 0.13f, 0.06f, 14, 10);
        const int id = lamp(p + n * 0.24f, Vector3Normalize(n + Vector3{0, -0.35f, 0}), color, power, range, 74, 0.1f, f, flees, true, 45);
        fixture(bulb, color * 20, id, w.lamps[id].room);
        return id;
    }
    // منارة إنذار حمراء دوارة
    int beacon(Vector3 p) {
        at(p, M_BLACK).cylinder(p, p - Vector3{0, 0.05f, 0}, 0.09f, 0.09f, 16);
        Geo dome;
        dome.sphere(p - Vector3{0, 0.08f, 0}, 0.07f, 16, 10);
        const int id = lamp(p - Vector3{0, 0.16f, 0}, {0, -1, 0}, {1.0f, 0.06f, 0.03f}, 70, 11, 80, 0.1f, Flicker::Beacon, false, true, 20);
        fixture(dome, {14, 0.6f, 0.3f}, id, w.lamps[id].room);
        return id;
    }
    // نقطة ضوء صغيرة بلا ظل
    int glowDot(Vector3 p, Vector3 color, float power, float range, float size = 0.012f, Flicker f = Flicker::Steady) {
        Geo g;
        g.sphere(p, size, 8, 6);
        const int id = lamp(p, {0, -1, 0}, color, power, range, 0, 0.05f, f, false, false);
        fixture(g, color * 14, id, w.lamps[id].room);
        return id;
    }

    // ------------------------------------------------------------ لوحات ونصوص
    struct Line { std::string s; float size; Color c; bool bold = true; };
    Image paint(int pw, int ph, Color bg, const std::vector<Line>& lines, const std::function<void(int, int)>& art = {}, float top = -1, float wrapAt = 0.9f) {
        RenderTexture2D rt = LoadRenderTexture(pw, ph);
        BeginTextureMode(rt);
        ClearBackground(bg);
        if (art) art(pw, ph);
        std::vector<std::pair<std::string, const Line*>> out;
        float total = 0;
        for (const Line& l : lines)
            for (const std::string& s : text.wrap(l.s, l.size, pw * wrapAt, l.bold)) { out.push_back({s, &l}); total += ArabicText::lineHeight(l.size); }
        float y = top >= 0 ? top : (ph - total) / 2;
        for (auto& [s, l] : out) { text.draw(s, pw / 2.0f, y, l->size, l->c, Align::Center, l->bold); y += ArabicText::lineHeight(l->size); }
        EndTextureMode();
        Image img = LoadImageFromTexture(rt.texture);
        ImageFlipVertical(&img);
        UnloadRenderTexture(rt);
        return img;
    }
    // لوح مسطح بصورة؛ yaw اتجاه الوجه
    void panel(Image img, Vector3 c, float yawDeg, float pw, float ph, Vector3 glow, bool decal, float rough = 0.5f, bool frame = true) {
        if (!decal) boards_.push_back({c.x, c.z, pw / 2});
        const float yaw = yawDeg * DEG2RAD;
        const Matrix m = trs(c, yaw);
        Geo g, q;
        q.quad({-pw / 2, -ph / 2, 0}, {pw / 2, -ph / 2, 0}, {pw / 2, ph / 2, 0}, {-pw / 2, ph / 2, 0}, {1, 1});
        for (Vertex& v : q.v) v.color = {255, 0, 0, 255};
        g.add(q, MatrixMultiply(MatrixTranslate(0, 0, decal ? 0.004f : 0.021f), m));
        World::Chunk ch;
        ch.mesh.upload(g);
        ch.room = std::max(0, w.roomAt(c + Vector3{sinf(yaw), 0, cosf(yaw)} * 0.1f));
        ch.mat = 0;
        ch.decal = decal;
        ch.hasOwn = true;
        ch.own.albedo = uploadImage(img, false);
        ch.own.rough = rough;
        ch.own.metal = 0;
        ch.own.emissive = glow;
        ch.own.emissiveMap = glow.x + glow.y + glow.z > 0;
        w.chunks_.push_back(ch);
        UnloadImage(img);
        if (!decal && frame) {
            Geo f;
            f.box({0, 0, 0}, {pw + 0.05f, ph + 0.05f, 0.04f}, 0.008f);
            at(ch.room, M_METAL2).add(f, m);
        }
    }
    void sign(Vector3 c, float yaw, float pw, float ph, Color bg, std::vector<Line> lines, Vector3 glow = {0, 0, 0}) {
        const float k = 256;
        panel(paint((int)(pw * k), (int)(ph * k), bg, lines, [&](int a, int b) { DrawRectangleLinesEx({6, 6, a - 12.0f, b - 12.0f}, 4, Fade(lines[0].c, 0.7f)); }), c, yaw, pw, ph, glow, false);
    }
    // كتابة مطلية على الجدار مباشرة، متآكلة قليلًا
    void stencil(Vector3 c, float yaw, float pw, float ph, Color color, std::vector<Line> lines, float alpha = 0.8f) {
        for (Line& l : lines) l.c = WHITE;
        Image img = paint((int)(pw * 200), (int)(ph * 200), BLACK, lines);
        ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        Image n = GenImagePerlinNoise(img.width, img.height, (int)(c.x * 50), (int)(c.z * 50), 9);
        Color* p = (Color*)img.data;
        Color* q = (Color*)n.data;
        for (int i = 0; i < img.width * img.height; i++) {
            const float wear = 1 - smooth(0.52f, 0.72f, q[i].r / 255.0f) * 0.85f;
            p[i] = {color.r, color.g, color.b, (unsigned char)(p[i].r * alpha * wear)};
        }
        UnloadImage(n);
        panel(img, c, yaw, pw, ph, {0, 0, 0}, true);
    }
    enum Stain { Leak, Blob, Claws, Cracks };
    void stain(Stain kind, Vector3 c, float yaw, float pw, float ph, float alpha = 0.7f, int seed = 0) {
        const int n = 256;
        Image img = GenImageColor(n, n, BLANK);
        Color* p = (Color*)img.data;
        Image noise = GenImagePerlinNoise(n, n, seed * 71 + (int)(c.x * 13), seed * 37 + (int)(c.z * 17), 7);
        Image fine = GenImagePerlinNoise(n, n, seed * 11 + 400, 90, 34);
        const Color* a = (Color*)noise.data;
        const Color* b = (Color*)fine.data;
        for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) {
            const int i = y * n + x;
            const float u = (float)x / n, v = (float)y / n, m = a[i].r / 255.0f, f = b[i].r / 255.0f, edge = smooth(0, 0.12f, u) * smooth(0, 0.12f, 1 - u);
            float k = 0;
            Color col = {38, 30, 20, 255};
            if (kind == Leak) {
                const float col1 = a[(20 * n + x) % (n * n)].r / 255.0f, col2 = b[(60 * n + x)].r / 255.0f;
                k = smooth(0.45f, 0.75f, col1 * 0.6f + col2 * 0.5f) * (1 - v) * (0.6f + 0.6f * f) * edge;
                col = {62, 38, 18, 255};
            } else if (kind == Blob) {
                const float d = sqrtf((u - 0.5f) * (u - 0.5f) + (v - 0.5f) * (v - 0.5f)) * 2;
                k = smooth(1.0f, 0.3f, d + (m - 0.5f) * 0.9f) * (0.5f + 0.7f * f);
            } else if (kind == Claws) {
                for (int s = 0; s < 3; s++) {
                    const float cx = 0.25f + s * 0.24f + (v - 0.5f) * 0.28f + sinf(v * 5 + s) * 0.02f, wd = 0.022f * sinf(PI * sat(v * 1.1f - 0.05f * s)) * (0.7f + 0.6f * f);
                    k = std::max(k, smooth(wd, wd * 0.35f, fabsf(u - cx)) * (wd > 0.002f ? 1.0f : 0.0f));
                }
                col = {12, 11, 12, 255};
            } else {
                const float r1 = fabsf(m - 0.5f), r2 = fabsf(f - 0.5f);
                const float d = sqrtf((u - 0.5f) * (u - 0.5f) + (v - 0.5f) * (v - 0.5f)) * 2;
                k = std::max(smooth(0.018f, 0.004f, r1), smooth(0.02f, 0.004f, r2) * 0.4f) * smooth(1, 0.5f, d);
                col = {14, 13, 12, 255};
            }
            col.a = (unsigned char)(sat(k * alpha) * 255);
            p[i] = col;
        }
        UnloadImage(noise);
        UnloadImage(fine);
        panel(img, c, yaw, pw, ph, {0, 0, 0}, true);
    }
    void floorStain(Vector3 c, float size, float alpha, int seed) {
        // لوح أفقي: نبنيه يدويًا لأنه على الأرض
        const int n = 128;
        Image img = GenImageColor(n, n, BLANK), noise = GenImagePerlinNoise(n, n, seed * 91, seed * 17, 5);
        Color *p = (Color*)img.data, *a = (Color*)noise.data;
        for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) {
            const float u = (x + 0.5f) / n - 0.5f, v = (y + 0.5f) / n - 0.5f, d = sqrtf(u * u + v * v) * 2;
            p[y * n + x] = {30, 25, 18, (unsigned char)(sat(smooth(1, 0.35f, d + (a[y * n + x].r / 255.0f - 0.5f) * 1.1f)) * alpha * 255)};
        }
        Geo g;
        const float s = size / 2;
        g.quad({c.x - s, c.y + 0.006f, c.z + s}, {c.x + s, c.y + 0.006f, c.z + s}, {c.x + s, c.y + 0.006f, c.z - s}, {c.x - s, c.y + 0.006f, c.z - s}, {1, 1});
        for (Vertex& v : g.v) v.color = {255, 0, 0, 255};
        World::Chunk ch;
        ch.mesh.upload(g);
        ch.room = std::max(0, w.roomAt(c));
        ch.mat = 0;
        ch.decal = ch.hasOwn = true;
        ch.own.albedo = uploadImage(img, false);
        w.chunks_.push_back(ch);
        UnloadImage(img);
        UnloadImage(noise);
    }
    // شاشة يرسم عليها اللعب
    void screen(const char* key, Vector3 c, float yawDeg, float pw, float ph, int px, int py) {
        boards_.push_back({c.x, c.z, pw / 2});
        World::Screen s;
        s.key = key;
        s.center = c;
        s.yaw = yawDeg * DEG2RAD;
        s.w = pw;
        s.h = ph;
        s.rt = LoadRenderTexture(px, py);
        BeginTextureMode(s.rt);
        ClearBackground({8, 14, 14, 255});
        EndTextureMode();
        GenTextureMipmaps(&s.rt.texture);
        SetTextureFilter(s.rt.texture, TEXTURE_FILTER_TRILINEAR);
        w.screens.push_back(s);
        const Matrix m = trs(c, s.yaw);
        Geo q, g;
        q.quad({-pw / 2, -ph / 2, 0.036f}, {pw / 2, -ph / 2, 0.036f}, {pw / 2, ph / 2, 0.036f}, {-pw / 2, ph / 2, 0.036f}, {1, -1}, {0, 1});
        for (Vertex& v : q.v) v.color = {255, 0, 0, 0};
        g.add(q, m);
        World::Chunk ch;
        ch.mesh.upload(g);
        ch.room = std::max(0, w.roomAt(c + Vector3{sinf(s.yaw), 0, cosf(s.yaw)} * 0.15f));
        ch.mat = 0;
        ch.hasOwn = true;
        ch.own.albedo = s.rt.texture.id;
        ch.own.rough = 0.25f;
        ch.own.metal = 0;
        ch.own.emissive = {2.6f, 2.6f, 2.6f};
        ch.own.emissiveMap = true;
        w.chunks_.push_back(ch);
        Geo f;
        f.box({0, ph / 2 + 0.04f, 0.02f}, {pw + 0.16f, 0.08f, 0.10f}, 0.012f);
        f.box({0, -ph / 2 - 0.04f, 0.02f}, {pw + 0.16f, 0.08f, 0.10f}, 0.012f);
        for (float x : {-pw / 2 - 0.04f, pw / 2 + 0.04f}) f.box({x, 0, 0.02f}, {0.08f, ph, 0.10f}, 0.012f);
        f.box({0, 0, 0}, {pw, ph, 0.05f});
        at(ch.room, M_BLACK).add(f, m);
        // ضوء الشاشة على ما أمامها
        const Vector3 n = {sinf(s.yaw), 0, cosf(s.yaw)};
        lamp(c + n * 0.25f, n, {0.45f, 0.85f, 0.75f}, 3.0f * pw * ph, 5, 80, 0.6f, Flicker::Steady, false, false, 60);
    }
    void locker(float x, float z, float yawDeg, const char* roomKey) {
        const std::string key = "locker" + std::to_string(w.hides.size());
        const float yaw = yawDeg * DEG2RAD, y = w.cell(x, z).floor;
        Door d;
        d.type = DoorType::Locker;
        d.yaw = yaw;
        d.w = 0.72f;
        d.h = 2.0f;
        d.speed = 2.2f;
        d.room = w.findRoom(roomKey);
        const Vector3 n = {sinf(yaw), 0, cosf(yaw)};
        d.pos = Vector3{x, y, z} + n * 0.31f;
        d.locked = false;
        const bool alongX = fabsf(n.z) > 0.5f;
        const Vector3 h = alongX ? Vector3{0.37f, 0, 0.32f} : Vector3{0.32f, 0, 0.37f};
        w.addSolid({Vector3{x, y, z} - h, Vector3{x, y + 2.03f, z} + h}, true, true, true);
        d.solid = -1;
        w.doors.push_back(d);
        w.doorKeys[key] = (int)w.doors.size() - 1;
        w.hides.push_back({{x, y, z}, yaw, (int)w.doors.size() - 1});
    }
    // درابزين
    void railing(Vector3 a, Vector3 b, bool solid = true) {
        const float len = Vector3Distance(a, b);
        const Vector3 d = (b - a) / len, up = {0, 1, 0};
        Geo& g = at((a + b) * 0.5f + up * 0.5f, M_RUST_PLATE);
        for (float y : {0.55f, 1.05f}) g.cylinder(a + up * y, b + up * y, 0.02f, 0.02f, 10);
        const int n = std::max(1, (int)roundf(len / 1.1f));
        for (int k = 0; k <= n; k++) g.cylinder(a + d * (len * k / n), a + d * (len * k / n) + up * 1.07f, 0.022f, 0.022f, 10);
        if (solid) w.addSolid({Vector3Min(a, b) - Vector3{0.04f, 0, 0.04f}, Vector3Max(a, b) + Vector3{0.04f, 1.07f, 0.04f}}, false, false);
    }
    // كتب على رفوف خزانة؛ البلاطات الست عشرة في الخامة تصاميم أغلفة مختلفة
    void books(float x, float z, float yawDeg, float scale, float y, int seed, float full = 0.8f) {
        static const float shelf[6] = {0.115f, 0.405f, 0.695f, 0.975f, 1.285f, 1.665f}, gap[6] = {0.26f, 0.26f, 0.25f, 0.27f, 0.34f, 0.36f};
        unsigned h = seed * 2654435761u + 12345;
        auto rnd = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return (h & 0xffff) / 65535.0f; };
        Geo g, paper;
        for (int s = 0; s < 6; s++) {
            float at = -0.585f;
            while (at < 0.55f) {
                if (rnd() > full) { at += 0.04f + rnd() * 0.22f; continue; }
                const int run = 3 + (int)(rnd() * 9), look = (int)(rnd() * 16);
                const bool set = rnd() < 0.4f;
                const float runH = std::min(gap[s] - 0.02f, 0.17f + rnd() * 0.13f), runT = 0.022f + rnd() * 0.03f;
                for (int k = 0; k < run; k++) {
                    const float t = set ? runT : 0.016f + rnd() * 0.038f, bh = set ? runH : std::min(gap[s] - 0.015f, 0.15f + rnd() * 0.16f), dp = bh * 0.72f;
                    if (at + t > 0.585f) { at = 1; break; }
                    const int cell = set ? look : (int)(rnd() * 16);
                    const float u0 = (cell % 8) / 8.0f + 0.004f, v0 = (cell / 8) / 2.0f + 0.004f, du = 0.117f, dv = 0.492f, zf = 0.20f - rnd() * 0.035f, zb = zf - dp, y0 = shelf[s], y1 = y0 + bh, x0 = at + 0.0008f, x1 = at + t - 0.0008f;
                    auto face = [&](Geo& o, Vector3 a, Vector3 b, Vector3 c, Vector3 d, Vector4 uv) {
                        const size_t n = o.v.size();
                        o.quad(a, b, c, d, {1, 1});
                        const Vector2 q[4] = {{uv.x, uv.w}, {uv.z, uv.w}, {uv.z, uv.y}, {uv.x, uv.y}};
                        for (int j = 0; j < 4; j++) { o.v[n + j].uv = q[j]; o.v[n + j].color = {(unsigned char)(j < 2 ? 130 : 235), 0, 0, 0}; }
                    };
                    face(g, {x0, y0, zf}, {x1, y0, zf}, {x1, y1, zf}, {x0, y1, zf}, {u0, v0, u0 + du, v0 + dv});
                    const Vector4 plain = {u0 + 0.004f, v0 + 0.004f, u0 + 0.012f, v0 + 0.012f};
                    face(g, {x1, y0, zf}, {x1, y0, zb}, {x1, y1, zb}, {x1, y1, zf}, plain);
                    face(g, {x0, y0, zb}, {x0, y0, zf}, {x0, y1, zf}, {x0, y1, zb}, plain);
                    face(paper, {x0, y1 - 0.003f, zf - 0.004f}, {x1, y1 - 0.003f, zf - 0.004f}, {x1, y1 - 0.003f, zb}, {x0, y1 - 0.003f, zb}, {0, 0, 0.1f, 0.1f});
                    at += t;
                }
            }
        }
        const Matrix m = trs({x, y, z}, yawDeg * DEG2RAD, {scale, scale, scale});
        const Vector3 c = Vector3Transform({0, 1, 0.1f}, m);
        at(c, M_BOOKS).add(g, m);
        at(c, M_PAPER).add(paper, m);
    }
    void bookcase(float x, float z, float yaw, float scale = 1, float y = -99) {
        prop("wooden_bookshelf_worn", x, z, yaw, scale, true, y);
        books(x, z, yaw, scale, y > -90 ? y : w.cell(x, z).floor, (int)(x * 31 + z * 173 + yaw), 0.82f);
    }
    void bookCovers() {
        const int cw = 64, ch = 256;
        Image img = GenImageColor(cw * 8, ch * 2, BLACK);
        const Color base[16] = {{92, 30, 26, 255}, {34, 52, 74, 255}, {38, 66, 48, 255}, {112, 82, 46, 255}, {46, 34, 30, 255}, {128, 112, 82, 255}, {62, 26, 44, 255}, {28, 60, 66, 255},
                                {122, 56, 30, 255}, {70, 74, 78, 255}, {24, 30, 44, 255}, {86, 92, 58, 255}, {140, 128, 104, 255}, {74, 44, 28, 255}, {40, 44, 40, 255}, {104, 24, 32, 255}};
        const Color gold = {186, 146, 74, 255}, cream = {206, 194, 160, 255};
        for (int k = 0; k < 16; k++) {
            const int x = k % 8 * cw, y = k / 8 * ch;
            ImageDrawRectangle(&img, x, y, cw, ch, base[k]);
            const Color ink = k % 3 == 1 ? cream : gold;
            if (k % 4 == 0) for (int b : {26, 74, 178, 226}) ImageDrawRectangle(&img, x, y + b, cw, 5, ink);
            if (k % 4 == 1) { ImageDrawRectangle(&img, x + 8, y + 40, cw - 16, 74, cream); for (int l = 0; l < 4; l++) ImageDrawRectangle(&img, x + 16, y + 52 + l * 14, cw - 32 - (l & 1) * 8, 5, base[k]); }
            if (k % 4 == 2) { ImageDrawRectangle(&img, x, y + 20, cw, 3, ink); ImageDrawRectangle(&img, x, y + 28, cw, 3, ink); ImageDrawRectangle(&img, x + 24, y + 56, 16, 110, ink); ImageDrawRectangle(&img, x, y + 228, cw, 3, ink); }
            if (k % 4 == 3) { for (int l = 0; l < 7; l++) ImageDrawRectangle(&img, x + 26, y + 48 + l * 18, 12, 10, ink); ImageDrawRectangle(&img, x, y + 206, cw, 20, ink); }
        }
        Color* p = (Color*)img.data;
        Image n = GenImagePerlinNoise(img.width, img.height, 3, 9, 22);
        for (int i = 0; i < img.width * img.height; i++) {
            const float f = 0.62f + 0.6f * ((Color*)n.data)[i].r / 255.0f;
            p[i] = {(unsigned char)std::min(255.0f, p[i].r * f), (unsigned char)std::min(255.0f, p[i].g * f), (unsigned char)std::min(255.0f, p[i].b * f), 255};
        }
        w.mats[M_BOOKS].albedo = uploadImage(img, false);
        w.mats[M_BOOKS].rough = 0.62f;
        w.mats[M_BOOKS].metal = 0;
        w.mats[M_PAPER].tint = {0.72f, 0.66f, 0.52f};
        w.mats[M_PAPER].metal = 0;
        UnloadImage(n);
        UnloadImage(img);
    }
    void prop(const char* m, float x, float z, float yaw, float scale = 1, bool solid = true, float y = -99, int tag = 0) {
        w.addProp(m, {x, y > -90 ? y : w.cell(x, z).floor, z}, yaw, scale, solid, tag);
    }

    void rooms();
    void lights();
    void dressing();
    void words();
    void yard();
    void home();                              // غرفة في بيت اللاعب، للمشهد الافتتاحي وحده
    void homeDressing();
    void finish();
    // الجناح الثاني
    void archiveRooms();
    void archiveLights();
    void archiveDressing();
    void archiveWords();
    void catalog(float x, float z, float yawDeg, float width, float height, int seed);
    void rack(float x, float z, float yawDeg, float width, float height, int seed, float y = 0);
    void jarRack(float x, float z, float yawDeg, float width, int seed);
    void plinth(const char* key, float x, float z, float half, float height, int mat = M_WOODPANEL, int top = M_BRASS);
    // الأجنحة من الثالث إلى الثامن: ملف لكل جناح
    void wingRooms(int n);
    void wingContent(int n);
    void rooms3(); void content3();
    void rooms4(); void content4();
    void aquarium(Vector3 c, float yaw, float pw, float ph, Vector3 glow, float power, int seed);   // نافذة على ماء مضيء
    void mushroom(float x, float z, float y, float h, float r, int capMat, int seed, Vector3 glow = {0, 0, 0}, float power = 0, bool platform = false);  // فطر عملاق
    void mycelium(Vector3 c, float yaw, float pw, float ph, int seed, int mat = M_BONE);                 // غزل فطري على جدار، yaw = -1 للأرض
    void bracket(Vector3 c, float yaw, float r, int seed, int mat);                                     // فطر رفّي على جدار
    void roots(std::vector<Vector3> path, float r, int seed, int mat = M_BOX2);                          // جذر غليظ ملتف
    void cage(float x0, float z0, float x1, float z1, float h, float y = 0, bool open = false);          // قفص بقضبان
    void kelp(float x, float z, float y, float h, int seed, int mat = M_RUG);                         // خصلة عشب بحر
    void glowMoss(Vector3 c, float yaw, float pw, float ph, Vector3 glow, float power, int seed);       // بقعة حية مضيئة على جدار، yaw = -1 للأرض
    void rooms5(); void content5();
    void rooms6(); void content6();
    void rooms7(); void content7();
    void rooms8(); void content8();
    // أدوات مشتركة بينها، في WingKit.cpp
    struct Skin { int floor, wall, ceil, dado; float dadoH; Surface surface; Vector3 albedo; };
    enum Life { Safe, Roam, Quiet, Arena };              // آمنة، أو يتجول فيها، أو لا يدخلها، أو للمطاردة
    int area(const char* key, const char* name, float x0, float z0, float x1, float z1, float floor, float h, const Skin& s, Life life, float reverb = 0.5f, float dust = 1);
    void spawn(const char* room, float x, float z, float yaw);
    void spot(const char* key, Vector3 p, float yaw) { w.marks[key] = p; w.yaws[key] = yaw; }
    void station(const char* key, const char* title, float x, float z, float yaw, const char* model, float scale, int body, int top, float turn = 0, float half = 0.34f, float height = 0.92f);
    void paper(const char* key, const char* model, float x, float y, float z, float yaw, float scale = 1);
    void thing(const char* key, const char* model, float x, float y, float z, float yaw, float scale = 1);
    void keypadBox(const char* key, Vector3 p, float yaw);
    void readerBox(const char* key, Vector3 p, float yaw, int mat = M_METAL2);
    void buttonPost(const char* key, float x, float z, float yaw, int mat, const char* label);
    void savePoint(const char* key, float x, float z, float yaw);
    void quizDesk(float x, float z, float yaw, Vector3 alarm);
    void idea(Vector3 c, float yaw, float pw, float ph, const char* text, Color ground = {222, 214, 190, 255});
    void title(Vector3 c, float yaw, float pw, float ph, const char* text, Color ground, Color ink = {232, 224, 200, 255}, Vector3 glow = {0.5f, 0.6f, 0.5f});
    void tank(float x, float z, float radius, float height, Vector3 glow, float power, int seed);
    void beams(const char* until, float x0, float z0, float x1, float z1, float period, float on, float phase, Vector3 color, Vector3 back, float backYaw, const char* why);
    void bench(float x0, float z0, float x1, float z1, int body = M_WHITE, int top = M_BLACK, float h = 0.86f);
    void overhead(float x0, float z0, float x1, float z1, int seed);      // مجارٍ وأنابيب وأسلاك تحت السقف
    void pillar(float x, float z, float half, int mat, int band = M_YELLOW);
    void clutter(float x0, float z0, float x1, float z1, int seed, int n);
    enum Style { Lab, Office, Depot };
    bool roomFor(float x, float z, float hx, float hz, float h) const;                                 // لا باب ولا لوحة ولا محطة قريبة
    void furnish(float x0, float z0, float x1, float z1, Style style, int seed, float gap = 1.0f);     // أثاث بمحاذاة الجدران
    void pupils(float x0, float z0, float x1, float z1, float look, int seed);                         // صفوف طاولات طلاب
    std::vector<Vector3> boards_;                                                                      // مواضع اللوحات على الجدران: x وz ونصف العرض
    int mover(const char* key, Vector3 travel, float speed, float x, float z, const std::map<int, Geo>& parts, const std::vector<std::pair<BoundingBox, bool>>& boxes);
};

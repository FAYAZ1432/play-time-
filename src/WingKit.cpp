// أدوات تتكرر في الأجنحة من الثالث إلى الثامن: محطة درس، وطاولة تقويم، ولوحة فكرة، وأشعة، وخزان سائل.
#include "Builder.h"

void Builder::wingRooms(int n) {
    switch (n) {
        case 3: rooms3(); break;
        case 4: rooms4(); break;
        case 5: rooms5(); break;
        case 6: rooms6(); break;
        case 7: rooms7(); break;
        case 8: rooms8(); break;
        default: break;
    }
}
void Builder::wingContent(int n) {
    switch (n) {
        case 3: content3(); break;
        case 4: content4(); break;
        case 5: content5(); break;
        case 6: content6(); break;
        case 7: content7(); break;
        case 8: content8(); break;
        default: break;
    }
}

static const Color kPaperC = {222, 214, 190, 255}, kInkC = {34, 28, 24, 255}, kRedC = {140, 30, 22, 255}, kCreamC = {232, 224, 200, 255}, kMark = {246, 204, 82, 255};

int Builder::area(const char* key, const char* name, float x0, float z0, float x1, float z1, float fl, float h, const Skin& s, Life life, float reverb, float dust) {
    Room m;
    m.key = key; m.name = name; m.x0 = x0; m.z0 = z0; m.x1 = x1; m.z1 = z1; m.floor = fl; m.ceil = fl + h;
    m.floorMat = s.floor; m.wallMat = s.wall; m.ceilMat = s.ceil; m.dadoMat = s.dado; m.dado = s.dadoH; m.surface = s.surface; m.albedo = s.albedo;
    m.safe = life == Safe; m.roam = life == Roam; m.arena = life == Arena;
    m.reverb = reverb; m.dust = dust;
    return room(m);
}

void Builder::spawn(const char* room, float x, float z, float yaw) { w.spawns.push_back({room, {x, w.cell(x, z).floor, z}, yaw}); }

static Vector3 facing(float yaw) { return {sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD)}; }

void Builder::station(const char* key, const char* name, float x, float z, float yaw, const char* model, float scale, int body, int top, float turn, float half, float height) {
    plinth(key, x, z, half, height, body, top);
    const float y = w.cell(x, z).floor + height + 0.05f;
    if (*model) prop(model, x, z, yaw + turn, scale, false, y);
    w.marks[key].y = y + 0.18f;
    const Vector3 n = facing(yaw);
    sign(Vector3{x, y - 0.24f, z} + n * (half + 0.03f), yaw, std::min(0.96f, half * 2.2f), 0.26f, kPaperC, {{name, 34, kRedC}});
    lamp(Vector3{x, y + 1.35f, z} + n * 0.55f, Vector3{-n.x * 0.4f, -1, -n.z * 0.4f}, {1.0f, 0.92f, 0.78f}, 9, 3.4f, 36, 0.1f, Flicker::Steady, false, false, 16);
}

void Builder::paper(const char* key, const char* model, float x, float y, float z, float yaw, float scale) {
    prop(model, x, z, yaw, scale, false, y);
    w.marks[key] = {x, y + 0.06f, z};
}
void Builder::thing(const char* key, const char* model, float x, float y, float z, float yaw, float scale) {
    w.things[key] = w.addProp(model, {x, y, z}, yaw, scale, false);
    w.marks[key] = {x, y + 0.06f, z};
    glowDot({x, y + 0.22f, z}, {1.0f, 0.85f, 0.5f}, 0.5f, 1.4f, 0.004f, Flicker::Pulse);
}

void Builder::keypadBox(const char* key, Vector3 p, float yaw) {
    spot(key, p + facing(yaw) * 0.06f, yaw);
    const Matrix m = trs(p, yaw * DEG2RAD);
    const Vector3 in = p + facing(yaw) * 0.15f;
    Geo a, b;
    a.box({0, 0, 0.03f}, {0.26f, 0.36f, 0.06f}, 0.01f);
    for (int y = 0; y < 4; y++) for (int x = 0; x < 3; x++) b.box({-0.06f + x * 0.06f, -0.11f + y * 0.05f, 0.065f}, {0.042f, 0.034f, 0.012f}, 0.004f);
    at(in, M_METAL2).add(a, m);
    at(in, M_BLACK).add(b, m);
    glowDot(p + facing(yaw) * 0.07f + Vector3{0, 0.13f, 0}, {1, 0.15f, 0.08f}, 0.25f, 1.2f);
}
void Builder::readerBox(const char* key, Vector3 p, float yaw, int mat) {
    spot(key, p + facing(yaw) * 0.05f, yaw);
    const Matrix m = trs(p, yaw * DEG2RAD);
    const Vector3 in = p + facing(yaw) * 0.15f;
    Geo a, b;
    a.box({0, 0, 0.025f}, {0.20f, 0.32f, 0.05f}, 0.01f);
    b.box({0, -0.05f, 0.055f}, {0.14f, 0.10f, 0.02f}, 0.004f);
    at(in, mat).add(a, m);
    at(in, M_BLACK).add(b, m);
    glowDot(p + facing(yaw) * 0.06f + Vector3{0, 0.09f, 0}, {1, 0.2f, 0.1f}, 0.25f, 1.2f);
}
void Builder::buttonPost(const char* key, float x, float z, float yaw, int mat, const char* label) {
    const float y = w.cell(x, z).floor;
    const Vector3 n = facing(yaw), c = {x, y + 1.08f, z};
    at(c, mat).box({x, y + 0.5f, z}, {0.12f, 1.0f, 0.12f}, 0.01f);
    at(c, M_METAL2).box(c, {0.30f, 0.26f, 0.30f}, 0.02f);
    at(c, M_RED).cylinder(c + n * 0.15f, c + n * 0.19f, 0.06f, 0.055f, 20);
    w.addSolid({{x - 0.12f, y, z - 0.12f}, {x + 0.12f, y + 1.2f, z + 0.12f}}, false, true, true);
    spot(key, c + n * 0.16f, yaw);
    if (*label) sign({x, y + 1.42f, z}, yaw, 0.62f, 0.22f, {24, 40, 40, 255}, {{label, 30, kCreamC}}, {0.4f, 0.4f, 0.4f});
}
void Builder::savePoint(const char* key, float x, float z, float yaw) {
    const float y = w.cell(x, z).floor;
    block({x - 0.5f, y, z - 0.5f}, {x + 0.5f, y + 0.8f, z + 0.5f}, M_METAL2, 0.015f);
    prop("television_02", x, z, yaw, 1, false, y + 0.81f);
    w.marks[key] = Vector3{x, y + 1.0f, z} + facing(yaw) * 0.2f;
}
void Builder::quizDesk(float x, float z, float yaw, Vector3 alarm) {
    const float y = w.cell(x, z).floor;
    prop("metal_office_desk", x, z, yaw, 1.05f, true, y);
    prop("television_02", x, z, yaw, 1.25f, false, y + 0.83f);
    const Vector3 n = facing(yaw);
    prop("SchoolChair_01", x + n.x * 1.15f + n.z * 0.9f, z + n.z * 1.15f - n.x * 0.9f, yaw + 150, 1, true, y);
    w.marks["quiz"] = Vector3{x, y + 1.1f, z} + n * 0.3f;
    w.marks["quizAlarm"] = alarm;
}

// لوحة فيها فكرة الدرس، وما بين نجمتين يُظلَّل بالأصفر كما في الكتاب
void Builder::idea(Vector3 c, float yaw, float pw, float ph, const char* body, Color ground) {
    const int iw = (int)(pw * 256), ih = (int)(ph * 256);
    std::vector<std::pair<std::string, bool>> words;
    bool on = false;
    std::string s;
    for (const char* p = body;; p++) {
        if (*p == '*' || *p == ' ' || !*p) { if (!s.empty()) words.push_back({s, on}); s.clear(); if (*p == '*') on = !on; if (!*p) break; }
        else s += *p;
    }
    const float wide = iw * 0.88f;
    float size = 74;
    std::vector<std::vector<int>> rows;
    for (; size > 20; size -= 2) {
        rows.assign(1, {});
        float x = 0;
        const float sp = size * 0.28f;
        for (int i = 0; i < (int)words.size(); i++) {
            const float ww = text.width(words[i].first, size, true);
            if (x > 0 && x + ww > wide) { rows.push_back({}); x = 0; }
            rows.back().push_back(i);
            x += ww + sp;
        }
        if (rows.size() * ArabicText::lineHeight(size) < ih - 120) break;
    }
    panel(paint(iw, ih, ground, {}, [&](int a, int b) {
        DrawRectangle(0, 0, a, 12, kRedC);
        text.draw("الفكرة الرئيسة", a / 2.0f, 22, 46, kRedC, Align::Center, true);
        const float lh = ArabicText::lineHeight(size), sp = size * 0.28f;
        float y = 92 + std::max(0.0f, (b - 110 - rows.size() * lh) / 2);
        for (const auto& r : rows) {
            float total = -sp;
            for (int i : r) total += text.width(words[i].first, size, true) + sp;
            float x = a / 2.0f + total / 2;
            for (size_t k = 0; k < r.size(); k++) {
                const auto& [t, hi] = words[r[k]];
                const float ww = text.width(t, size, true);
                const bool more = k + 1 < r.size() && hi && words[r[k + 1]].second;
                if (hi) DrawRectangleRec({x - ww - (more ? sp : 5), y + lh * 0.10f, ww + 5 + (more ? sp : 5), lh * 0.84f}, kMark);
                text.draw(t, x, y, size, kInkC, Align::Right, true);
                x -= ww + sp;
            }
            y += lh;
        }
    }), c, yaw, pw, ph, {0, 0, 0}, false);
}
void Builder::title(Vector3 c, float yaw, float pw, float ph, const char* body, Color ground, Color ink, Vector3 glow) {
    float size = ph * 256 * 0.56f;
    while (size > 16 && text.width(body, size, true) > pw * 256 * 0.86f) size -= 2;
    sign(c, yaw, pw, ph, ground, {{body, size, ink}}, glow);
}

// خزان زجاجي بسائل مضيء
void Builder::tank(float x, float z, float radius, float height, Vector3 glow, float power, int seed) {
    const float y = w.cell(x, z).floor;
    const Vector3 c = {x, y + 1, z};
    const int room = std::max(0, w.roomAt(c));
    at(room, M_METAL2).cylinder({x, y, z}, {x, y + 0.35f, z}, radius * 1.12f, radius * 1.08f, 32);
    at(room, M_METAL2).cylinder({x, y + height, z}, {x, y + height + 0.28f, z}, radius * 1.08f, radius * 0.9f, 32);
    for (float t : {0.35f, 0.66f, 1.0f}) { Geo r; r.torus(radius * 1.02f, 0.03f, 8, 40); at(room, M_CHROME).add(r, MatrixTranslate(x, y + 0.35f + (height - 0.35f) * t - (t > 0.9f ? 0.02f : 0), z)); }
    at(room, -2).cylinder({x, y + 0.35f, z}, {x, y + height, z}, radius, radius, 36, false);
    Geo liquid, bits;
    liquid.cylinder({x, y + 0.36f, z}, {x, y + height * 0.90f, z}, radius * 0.94f, radius * 0.94f, 32);
    unsigned h = seed * 7919u + 13;
    auto rnd = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return (h & 0xffff) / 65535.0f; };
    for (int k = 0; k < 22; k++) { const float a = rnd() * 2 * PI; bits.sphere({x + cosf(a) * radius * 0.93f, y + 0.5f + rnd() * (height * 0.8f - 0.4f), z + sinf(a) * radius * 0.93f}, 0.02f + 0.05f * rnd(), 10, 8); }
    const int id = lamp({x, y + height * 0.55f, z}, {0, -1, 0}, glow, power, 7, 0, radius, seed % 3 ? Flicker::Pulse : Flicker::Steady, false, false);
    w.lamps[id].pos.y = y + height * 0.55f;
    fixture(liquid, glow * 0.55f, id, room);
    w.fixtures_.back().mat.rough = 0.08f;
    w.fixtures_.back().mat.tint = glow * 0.25f;
    fixture(bits, glow * 2.2f, id, room);
    w.addSolid({{x - radius * 0.9f, y, z - radius * 0.9f}, {x + radius * 0.9f, y + height + 0.28f, z + radius * 0.9f}}, true, true, false);
}

void Builder::beams(const char* until, float x0, float z0, float x1, float z1, float period, float on, float phase, Vector3 color, Vector3 back, float backYaw, const char* why) {
    const float fl = w.cell((x0 + x1) / 2, (z0 + z1) / 2).floor, top = w.cell((x0 + x1) / 2, (z0 + z1) / 2).ceil;
    const Vector3 c = {(x0 + x1) / 2, top - 0.25f, (z0 + z1) / 2};
    const bool alongX = x1 - x0 < z1 - z0;               // الأنابيب على الجدارين المتقابلين
    const int id = lamp({c.x, top - 0.5f, c.z}, {0, -1, 0}, color, 55, 6, 80, 0.4f, Flicker::Steady, false, false, 30);
    Geo g;
    const float gapy = (top - fl - 0.5f) / 4;
    for (int k = 0; k < 5; k++) for (float s : {-1.0f, 1.0f}) {
        const float y = fl + 0.25f + k * gapy;
        if (alongX) { const float z = s < 0 ? z0 + 0.06f : z1 - 0.06f; g.cylinder({x0 + 0.1f, y, z}, {x1 - 0.1f, y, z}, 0.022f, 0.022f, 10); at(c, M_CHROME).box({(x0 + x1) / 2, y, z + s * 0.03f}, {x1 - x0, 0.10f, 0.05f}, 0.006f); }
        else { const float x = s < 0 ? x0 + 0.06f : x1 - 0.06f; g.cylinder({x, y, z0 + 0.1f}, {x, y, z1 - 0.1f}, 0.022f, 0.022f, 10); at(c, M_CHROME).box({x + s * 0.03f, y, (z0 + z1) / 2}, {0.05f, 0.10f, z1 - z0}, 0.006f); }
    }
    fixture(g, color * 16, id, w.lamps[id].room);
    for (float s : {0.0f, 1.0f}) {
        if (alongX) at(c, M_YELLOW).box({s ? x1 : x0, fl + 0.006f, c.z}, {0.10f, 0.01f, z1 - z0}); else at(c, M_YELLOW).box({c.x, fl + 0.006f, s ? z1 : z0}, {x1 - x0, 0.01f, 0.10f});
    }
    w.zones.push_back({{{x0 + 0.25f, fl, z0 + (alongX ? 0 : 0.25f)}, {x1 - 0.25f, top, z1 - (alongX ? 0 : 0.25f)}}, period, on, phase, back, backYaw, id, until, why});
}

void Builder::bench(float x0, float z0, float x1, float z1, int body, int top, float h) {
    const float y = w.cell((x0 + x1) / 2, (z0 + z1) / 2).floor;
    block({x0 + 0.04f, y, z0 + 0.04f}, {x1 - 0.04f, y + h - 0.05f, z1 - 0.04f}, body, 0.012f, true, false);
    block({x0, y + h - 0.05f, z0}, {x1, y + h, z1}, top, 0.008f, false);
    const Vector3 c = {(x0 + x1) / 2, y + 0.4f, (z0 + z1) / 2};
    const bool alongX = x1 - x0 > z1 - z0;
    const int n = std::max(1, (int)((alongX ? x1 - x0 : z1 - z0) / 0.6f));
    for (int k = 0; k < n; k++) for (float s : {-1.0f, 1.0f}) {
        const float t = (k + 0.5f) / n;
        if (alongX) { const Vector3 p = {mixf(x0, x1, t), y + h * 0.70f, s < 0 ? z0 + 0.03f : z1 - 0.03f}; at(c, M_CHROME).box(p, {0.18f, 0.02f, 0.02f}, 0.004f); at(c, M_BLACK).box({mixf(x0, x1, (float)k / n) + 0.04f, y + h * 0.46f, p.z}, {0.006f, h * 0.8f, 0.014f}); }
        else { const Vector3 p = {s < 0 ? x0 + 0.03f : x1 - 0.03f, y + h * 0.70f, mixf(z0, z1, t)}; at(c, M_CHROME).box(p, {0.02f, 0.02f, 0.18f}, 0.004f); at(c, M_BLACK).box({p.x, y + h * 0.46f, mixf(z0, z1, (float)k / n) + 0.04f}, {0.014f, h * 0.8f, 0.006f}); }
    }
}

// أشياء متروكة على الأرض عند الجدران، لا تسد الطريق
void Builder::clutter(float x0, float z0, float x1, float z1, int seed, int n) {
    unsigned h = seed * 2654435761u + 97;
    auto rnd = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return (h & 0xffff) / 65535.0f; };
    rnd();
    const struct { const char* m; float s; } things[] = {{"cardboard_box_01", 1.0f}, {"trashbag", 1.0f}, {"plastic_crate_02", 1.0f}, {"metal_trash_can", 1.0f}, {"wooden_crate_02", 0.9f}, {"Barrel_02", 0.9f}, {"cardboard_box_01", 1.2f}};
    for (int k = 0; k < n; k++) {
        const auto& t = things[(int)(rnd() * 6.99f)];
        const bool side = rnd() < 0.5f;
        const float x = side ? (rnd() < 0.5f ? x0 + 0.5f : x1 - 0.5f) : mixf(x0 + 0.6f, x1 - 0.6f, rnd()), z = side ? mixf(z0 + 0.6f, z1 - 0.6f, rnd()) : (rnd() < 0.5f ? z0 + 0.5f : z1 - 0.5f);
        bool clear = w.cell(x, z).room >= 0 && w.cell(x, z).floor > -1;
        for (const auto& [key, i] : w.doorKeys) if (hypotf(w.doors[i].pos.x - x, w.doors[i].pos.z - z) < 1.9f) clear = false;
        for (const auto& [key, p] : w.marks) if (hypotf(p.x - x, p.z - z) < 1.2f) clear = false;
        for (const auto& q : w.spawns) if (hypotf(q.pos.x - x, q.pos.z - z) < 1.6f) clear = false;
        const float y = w.cell(x, z).floor;
        if (clear && w.blocked({{x - 0.35f, y + 0.05f, z - 0.35f}, {x + 0.35f, y + 1, z + 0.35f}})) clear = false;
        if (clear) prop(t.m, x, z, rnd() * 360, t.s * (0.9f + 0.2f * rnd()), true, y);
    }
}

bool Builder::roomFor(float x, float z, float hx, float hz, float h) const {
    auto near = [&](Vector3 p, float m) { return hypotf(std::max(0.0f, fabsf(p.x - x) - hx), std::max(0.0f, fabsf(p.z - z) - hz)) < m; };
    for (const Door& d : w.doors) if (near(d.pos, 1.9f)) return false;
    for (const auto& [key, p] : w.marks) if (near(p, 1.25f)) return false;
    for (const auto& s : w.spawns) if (near(s.pos, 1.5f)) return false;
    for (const auto& l : w.hides) if (near(w.doors[l.door].pos, 1.4f)) return false;
    for (const Vector3& b : boards_) if (h > 1.0f && near({b.x, 0, b.y}, 0.35f + b.z)) return false;
    const float y = w.cell(x, z).floor;
    if (y < -0.5f) return false;
    for (float sx : {-1.0f, 1.0f}) for (float sz : {-1.0f, 1.0f}) { const Cell& c = w.cell(x + sx * hx, z + sz * hz); if (c.room != w.cell(x, z).room || fabsf(c.floor - y) > 0.01f) return false; }
    return !w.blocked({{x - hx - 0.12f, y + 0.02f, z - hz - 0.12f}, {x + hx + 0.12f, y + h, z + hz + 0.12f}});
}

void Builder::furnish(float x0, float z0, float x1, float z1, Style style, int seed, float gap) {
    unsigned r = seed * 2654435761u + 131;
    auto rnd = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return (r & 0xffff) / 65535.0f; };
    rnd();
    struct Item { const char* m; float wide, deep, tall, s; };           // نصف العرض ونصف العمق
    static const std::vector<Item> sets[3] = {
        {{"@jars", 1.4f, 0.32f, 2.3f, 1}, {"@bench", 1.3f, 0.34f, 1.4f, 1}, {"tool_cart", 0.5f, 0.35f, 1.0f, 1}, {"@bench", 1.0f, 0.34f, 1.4f, 1}, {"potted_plant_04", 0.35f, 0.35f, 1.0f, 1}, {"@jars", 1.1f, 0.32f, 2.3f, 1}, {"standing_chalkboard_01", 0.55f, 0.45f, 1.3f, 1}},
        {{"@files", 1.3f, 0.34f, 2.1f, 1}, {"@books", 0.75f, 0.32f, 2.1f, 1}, {"GothicCabinet_01", 0.75f, 0.36f, 2.1f, 1}, {"cardboard_box_01", 0.4f, 0.35f, 0.5f, 1}, {"potted_plant_04", 0.35f, 0.35f, 1.0f, 1}, {"@files", 1.0f, 0.34f, 2.1f, 1}, {"wooden_crate_01", 0.5f, 0.5f, 0.9f, 0.9f}},
        {{"old_military_crate", 0.6f, 0.42f, 0.7f, 1}, {"@files", 1.3f, 0.34f, 2.1f, 1}, {"Barrel_01", 0.36f, 0.36f, 1.0f, 1}, {"wooden_crate_01", 0.5f, 0.5f, 0.9f, 1}, {"painted_wooden_bench", 0.7f, 0.35f, 0.8f, 1}, {"barrel_03", 0.36f, 0.36f, 1.0f, 1}, {"hand_truck", 0.4f, 0.4f, 1.2f, 1}, {"propane_tank", 0.3f, 0.3f, 0.9f, 1}, {"wooden_crate_02", 0.5f, 0.5f, 0.9f, 1}}};
    const auto& set = sets[style];
    int next = (int)(rnd() * 97);
    for (int side = 0; side < 4; side++) {
        const bool alongX = side < 2;
        const float a0 = alongX ? x0 : z0, a1 = alongX ? x1 : z1, yaw = side == 0 ? 0 : side == 1 ? 180 : side == 2 ? 90 : 270;
        for (float a = a0 + 0.3f; a < a1 - 0.6f;) {
            const Item& it = set[next % set.size()];
            const float c = a + it.wide, off = it.deep + 0.13f;
            const float x = alongX ? c : side == 2 ? x0 + off : x1 - off, z = alongX ? (side == 0 ? z0 + off : z1 - off) : c;
            const float hx = alongX ? it.wide : it.deep, hz = alongX ? it.deep : it.wide;
            if (c + it.wide > a1 - 0.1f || !roomFor(x, z, hx, hz, it.tall)) { a += 0.5f; if (rnd() < 0.3f) next++; continue; }
            const std::string m = it.m;
            const int k = seed * 31 + next * 7 + side;
            if (m == "@jars") jarRack(x, z, yaw, it.wide * 2 - 0.1f, k);
            else if (m == "@files") rack(x, z, yaw, it.wide * 2 - 0.1f, 2.0f, k);
            else if (m == "@books") bookcase(x, z, yaw);
            else if (m == "@bench") {
                bench(x - hx, z - hz, x + hx, z + hz);
                const float t = it.wide * 0.55f;
                prop(k % 2 ? "industrial_microscope" : "chemistry_set", x + (alongX ? t : 0), z + (alongX ? 0 : t), yaw + 10, 1, false, 0.86f);
                prop(k % 3 ? "desk_lamp_arm_01" : "book_encyclopedia_set_01", x - (alongX ? t : 0), z - (alongX ? 0 : t), yaw - 15, 1, false, 0.86f);
            } else prop(it.m, x, z, yaw + (it.tall < 1.05f && style != Lab ? rnd() * 24 - 12 : 0), it.s);
            next++;
            a = c + it.wide + 0.15f + gap * (0.4f + 1.3f * rnd());
        }
    }
}

void Builder::pupils(float x0, float z0, float x1, float z1, float look, int seed) {
    const Vector3 f = {roundf(sinf(look * DEG2RAD)), 0, roundf(cosf(look * DEG2RAD))};
    const float dx = f.x ? 2.3f : 2.4f, dz = f.x ? 2.4f : 2.3f, hx = f.x ? 0.28f : 0.55f, hz = f.x ? 0.55f : 0.28f;
    int k = seed;
    for (float z = z0; z <= z1; z += dz) for (float x = x0; x <= x1; x += dx) {
        k++;
        const Vector3 seat = {x - f.x * 0.62f, 0, z - f.z * 0.62f};
        if (!roomFor((x + seat.x) / 2, (z + seat.z) / 2, hx + fabsf(f.x) * 0.35f, hz + fabsf(f.z) * 0.35f, 0.9f)) continue;
        block({x - hx, 0.70f, z - hz}, {x + hx, 0.74f, z + hz}, M_WOOD, 0.01f, false);
        for (float sx : {-1.0f, 1.0f}) for (float sz : {-1.0f, 1.0f}) { const float px = x + sx * (hx - 0.06f), pz = z + sz * (hz - 0.06f); at({x, 0.5f, z}, M_BLACK).cylinder({px, 0, pz}, {px, 0.70f, pz}, 0.016f, 0.016f, 8); }
        w.addSolid({{x - hx, 0, z - hz}, {x + hx, 0.74f, z + hz}}, false, true, true);
        prop("SchoolChair_01", seat.x, seat.z, look + k * 13 % 30 - 10);
        if (k % 3 == 0) prop("binder_notebook", x - 0.1f, z + 0.05f, k * 31, 0.9f, false, 0.74f);
        if (k % 4 == 1) prop("clipboard", x + 0.1f, z, k * 47, 0.9f, false, 0.74f);
    }
}

void Builder::overhead(float x0, float z0, float x1, float z1, int seed) {
    const Vector3 mid = {(x0 + x1) / 2, 0, (z0 + z1) / 2};
    const float top = w.cell(mid.x, mid.z).ceil;
    const bool alongX = x1 - x0 > z1 - z0;
    const Vector3 ax = alongX ? Vector3{1, 0, 0} : Vector3{0, 0, 1}, side = alongX ? Vector3{0, 0, 1} : Vector3{1, 0, 0};
    const float len = (alongX ? x1 - x0 : z1 - z0) - 0.4f, wide = alongX ? z1 - z0 : x1 - x0;
    const int room = std::max(0, w.roomAt({mid.x, top - 0.5f, mid.z}));
    // مجرى هواء بفواصل وفتحات
    const Vector3 c = Vector3{mid.x, top - 0.34f, mid.z} + side * (wide * (seed % 2 ? 0.27f : -0.27f));
    const Vector3 half = ax * (len / 2) + side * 0.28f + Vector3{0, 0.21f, 0};
    at(room, M_METAL2).box(c, half * 2, 0.012f);
    for (float t = -len / 2 + 0.6f; t < len / 2; t += 1.8f) {
        at(room, M_METAL2).box(c + ax * t, ax * 0.05f + side * 0.62f + Vector3{0, 0.48f, 0}, 0.004f);
        for (float s : {-1.0f, 1.0f}) at(room, M_BLACK).box(c + ax * t + side * (s * 0.27f) + Vector3{0, 0.33f, 0}, {0.012f, 0.3f, 0.012f});
    }
    for (float t = -len / 2 + 1.5f; t < len / 2 - 0.5f; t += 3.6f) at(room, M_BLACK).box(c + ax * t - Vector3{0, 0.215f, 0}, ax * 0.55f + side * 0.32f + Vector3{0, 0.012f, 0});
    // أنابيب متوازية وأسلاك مرتخية
    const int mats[4] = {M_RUST_PLATE, M_PAINTMETAL, M_RED, M_CHROME};
    for (int k = 0; k < 3; k++) {
        const Vector3 p = Vector3{mid.x, top - 0.16f - 0.03f * k, mid.z} + side * (wide * (seed % 2 ? -0.30f : 0.30f) + k * 0.20f);
        pipe({p - ax * (len / 2), p + ax * (len / 2)}, 0.075f - 0.02f * k, mats[(seed + k) % 4], 2.6f);
    }
    for (int k = 0; k < 3; k++) {
        std::vector<Vector3> q;
        const float a = -len / 2 + len * (0.12f + 0.27f * k), b = a + len * 0.24f;
        for (int j = 0; j <= 10; j++) { const float t = j / 10.0f; q.push_back(Vector3{mid.x, top - 0.05f - 0.55f * (1 - (2 * t - 1) * (2 * t - 1)) * (0.6f + 0.2f * k), mid.z} + ax * mixf(a, b, t) + side * (0.25f * sinf(seed + k * 2.0f))); }
        at(room, M_BLACK).tube(q, 0.011f, 6);
    }
}
void Builder::pillar(float x, float z, float half, int mat, int band) {
    const Cell& c = w.cell(x, z);
    block({x - half, c.floor, z - half}, {x + half, c.ceil, z + half}, mat, 0.03f);
    at({x, c.floor + 1, z}, band).box({x, c.floor + 0.62f, z}, {half * 2 + 0.03f, 0.16f, half * 2 + 0.03f}, 0.006f);
    at({x, c.floor + 1, z}, M_METAL2).box({x, c.floor + 0.08f, z}, {half * 2 + 0.12f, 0.16f, half * 2 + 0.12f}, 0.02f);
    at({x, c.floor + 1, z}, mat).box({x, c.ceil - 0.18f, z}, {half * 2 + 0.24f, 0.36f, half * 2 + 0.24f}, 0.03f);
}

namespace {
struct Seeded {
    unsigned h;
    explicit Seeded(int s) : h(s * 2654435761u + 77) { (*this)(); }
    float operator()() { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return (h & 0xffff) / 65535.0f; }
    float operator()(float a, float b) { return a + (b - a) * (*this)(); }
};
}
void Builder::aquarium(Vector3 c, float yaw, float pw, float ph, Vector3 glow, float power, int seed) {
    boards_.push_back({c.x, c.z, pw / 2});
    const Matrix m = trs(c, yaw * DEG2RAD);
    const Vector3 n = {sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD)}, in = c + n * 0.3f;
    const int room = std::max(0, w.roomAt(in));
    const int id = lamp(c + n * 0.35f, n, glow, power, 9, 82, 1.0f, seed % 2 ? Flicker::Pulse : Flicker::Steady, false, false, 60);
    Seeded u(seed);
    // ماء بطبقات: قاتم في الأسفل ومضيء عند السطح
    for (int k = 0; k < 5; k++) {
        Geo q, wq;
        const float y0 = -ph / 2 + ph * k / 5, y1 = y0 + ph / 5;
        q.quad({-pw / 2, y0, 0.012f}, {pw / 2, y0, 0.012f}, {pw / 2, y1, 0.012f}, {-pw / 2, y1, 0.012f}, {1, 1});
        wq.add(q, m);
        fixture(wq, glow * (0.10f + 0.16f * k), id, room);
        w.fixtures_.back().mat.tint = glow * 0.1f;
        w.fixtures_.back().mat.rough = 0.05f;
    }
    Geo dark, dots, frame;
    for (int k = 0; k < (int)(pw * 2.2f); k++) {      // ظلال أعشاب
        std::vector<Vector3> p;
        const float x = u(-pw / 2 + 0.1f, pw / 2 - 0.1f), h = u(0.35f, 0.9f) * ph;
        for (int j = 0; j <= 8; j++) p.push_back({x + 0.09f * sinf(j * 0.9f + k), -ph / 2 + h * j / 8, 0.02f});
        dark.tube(p, 0.014f, 5);
        for (int j = 1; j < 8; j++) dark.sphere(p[j] + Vector3{j % 2 ? 0.05f : -0.05f, 0.03f, 0}, 0.034f, 6, 4);
    }
    for (int k = 0; k < 26; k++) dots.sphere({u(-pw / 2 + 0.05f, pw / 2 - 0.05f), u(-ph / 2 + 0.05f, ph / 2 - 0.05f), 0.02f}, u(0.008f, 0.03f), 8, 6);
    at(room, M_BLACK).add(dark, m);
    Geo wd;
    wd.add(dots, m);
    fixture(wd, glow * 2.6f, id, room);
    for (float s : {-1.0f, 1.0f}) { frame.box({0, s * (ph / 2 + 0.07f), 0.05f}, {pw + 0.28f, 0.14f, 0.16f}, 0.02f); frame.box({s * (pw / 2 + 0.07f), 0, 0.05f}, {0.14f, ph, 0.16f}, 0.02f); }
    for (float x = -pw / 2 + 1.5f; x < pw / 2 - 0.7f; x += 1.5f) frame.box({x, 0, 0.05f}, {0.07f, ph, 0.12f}, 0.012f);
    for (float x = -pw / 2; x <= pw / 2; x += 0.3f) for (float s : {-1.0f, 1.0f}) frame.cylinder({x, s * (ph / 2 + 0.07f), 0.12f}, {x, s * (ph / 2 + 0.07f), 0.15f}, 0.02f, 0.018f, 8);
    at(room, M_PAINTMETAL).add(frame, m);
}
void Builder::kelp(float x, float z, float y, float h, int seed, int mat) {
    Seeded u(seed);
    const int room = std::max(0, w.roomAt({x, 1, z}));
    Geo& g = at(room, mat);
    for (int k = 0; k < 4; k++) {
        std::vector<Vector3> p;
        const float a = u(0, 6.28f), r = u(0.02f, 0.18f), hh = h * u(0.6f, 1.0f), lean = u(-0.3f, 0.3f);
        for (int j = 0; j <= 14; j++) { const float t = j / 14.0f; p.push_back({x + cosf(a) * r + lean * t * t + 0.10f * sinf(t * 7 + k), y + hh * t, z + sinf(a) * r + 0.10f * cosf(t * 6 + k * 2)}); }
        g.tube(p, 0.014f, 6);
        for (int j = 1; j < 14; j++) {        // شفرات مسطحة
            const float b = u(0, 6.28f), len = u(0.18f, 0.42f);
            const Vector3 d = {cosf(b), u(-0.7f, 0.2f), sinf(b)}, s = Vector3{-sinf(b), 0, cosf(b)} * 0.035f, q0 = p[j], q1 = q0 + d * (len * 0.5f) + Vector3{0, 0.03f, 0}, q2 = q0 + d * len;
            g.quad(q0 - s * 0.4f, q0 + s * 0.4f, q1 + s, q1 - s, {1, 1});
            g.quad(q1 - s, q1 + s, q2 + s * 0.2f, q2 - s * 0.2f, {1, 1});
            g.quad(q0 + s * 0.4f, q0 - s * 0.4f, q1 - s, q1 + s, {1, 1});
            g.quad(q1 + s, q1 - s, q2 - s * 0.2f, q2 + s * 0.2f, {1, 1});
        }
    }
}
void Builder::glowMoss(Vector3 c, float yaw, float pw, float ph, Vector3 glow, float power, int seed) {
    Seeded u(seed);
    const bool flat = yaw < 0;
    const Vector3 n = flat ? Vector3{0, 1, 0} : Vector3{sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD)}, x = flat ? Vector3{1, 0, 0} : Vector3{n.z, 0, -n.x}, y = flat ? Vector3{0, 0, 1} : Vector3{0, 1, 0};
    const int room = std::max(0, w.roomAt(c + n * 0.3f));
    const int id = lamp(c + n * 0.45f, n, glow, power, 6, 0, 0.6f, Flicker::Pulse, false, false);
    Geo soft, bright;
    for (int k = 0; k < (int)(26 * pw * ph) + 14; k++) {
        const float a = u(0, 6.28f), r = sqrtf(u()) * 0.5f;
        const Vector3 p = c + x * (cosf(a) * r * pw) + y * (sinf(a) * r * ph);
        const float s = u(0.02f, 0.075f) * (1.2f - r);
        (k % 4 ? soft : bright).sphere(p + n * (s * 0.15f), s * (k % 4 ? 1 : 0.6f), 8, 6);
    }
    fixture(soft, glow * 0.16f, id, room);
    w.fixtures_.back().mat.tint = glow * 0.22f;
    fixture(bright, glow * 1.8f, id, room);
}

void Builder::mushroom(float x, float z, float y, float h, float r, int capMat, int seed, Vector3 glow, float power, bool platform) {
    Seeded u(seed);
    const int room = std::max(0, w.roomAt({x, 1, z}));
    const float sr = std::max(0.05f, r * 0.17f), lean = platform ? 0 : u(-0.12f, 0.12f) * h;
    std::vector<Vector3> p;
    for (int i = 0; i <= 10; i++) { const float t = i / 10.0f; p.push_back({x + lean * t * t, y + h * t, z + lean * 0.5f * sinf(t * 2)}); }
    Geo stem;
    for (int i = 0; i < 10; i++) { const float t0 = i / 10.0f, t1 = (i + 1) / 10.0f; auto rr = [&](float t) { return sr * (1.0f + 0.55f * (1 - t) * (1 - t) + 0.12f * t); }; stem.cylinder(p[i], p[i + 1], rr(t0), rr(t1), 20, false); }
    Geo ring;
    ring.lathe({{sr * 1.0f, 0.10f * r}, {sr * 1.9f, 0}, {sr * 2.0f, -0.03f * r}, {sr * 1.0f, 0.02f * r}}, 24);
    stem.add(ring, trs(p[7], 0));
    at(room, M_BONE).add(stem, MatrixIdentity());
    const Vector3 top = p[10];
    const Matrix m = trs(top, u(0, 6.28f));
    Geo cap, under, warts;
    const float ch = platform ? r * 0.16f : r * u(0.42f, 0.62f);      // ارتفاع القلنسوة
    std::vector<Vector2> pr = {{r * 0.93f, -r * 0.10f}, {r, -r * 0.05f}};
    for (int i = 0; i <= 9; i++) { const float a = i / 9.0f * PI / 2; pr.push_back({r * cosf(a), ch * sinf(a)}); }
    cap.lathe(pr, 40);
    at(room, capMat).add(cap, m);
    for (int k = 0; k < 64; k++) {       // خياشيم
        const float a = k * 2 * PI / 64;
        const Vector3 d = {cosf(a), 0, sinf(a)};
        const Vector3 a0 = d * (sr * 0.9f), a1 = d * (r * 0.90f);
        under.quad(a0 + Vector3{0, -r * 0.16f, 0}, a1 + Vector3{0, -r * 0.055f, 0}, a1 + Vector3{0, -r * 0.02f, 0}, a0 + Vector3{0, 0, 0}, {1, 1});
        under.quad(a1 + Vector3{0, -r * 0.055f, 0}, a0 + Vector3{0, -r * 0.16f, 0}, a0, a1 + Vector3{0, -r * 0.02f, 0}, {1, 1});
    }
    Geo disc;
    disc.lathe({{0, -r * 0.03f}, {r * 0.93f, -r * 0.03f}}, 40);
    under.add(disc, MatrixIdentity());
    if (!platform) for (int k = 0; k < 16; k++) { const float a = u(0, 6.28f), b = u(0.2f, 1.35f); warts.sphere({cosf(a) * r * cosf(b), ch * sinf(b), sinf(a) * r * cosf(b)}, r * u(0.025f, 0.06f), 8, 6); }
    at(room, M_BONE).add(warts, m);
    if (power > 0) {
        const int id = lamp(top + Vector3{0, -r * 0.3f, 0}, {0, -1, 0}, glow, power, 3.5f + h, 85, 1.0f, seed % 2 ? Flicker::Pulse : Flicker::Steady, false, false, 70);
        Geo wu;
        wu.add(under, m);
        fixture(wu, glow * 0.55f, id, room);
        w.fixtures_.back().mat.tint = glow * 0.3f;
    } else at(room, M_BONE).add(under, m);
    const float s = sr * 1.1f;
    if (h > 0.5f) w.addSolid({{x - s, y, z - s}, {x + s, y + h - 0.02f, z + s}}, sr > 0.25f, true);
    if (platform) { const float q = r * 0.86f; w.addSolid({{x - q, y + h - 0.16f, z - q}, {x + q, y + h + r * 0.10f, z + q}}, false, true); }
}
void Builder::mycelium(Vector3 c, float yaw, float pw, float ph, int seed, int mat) {
    Seeded u(seed);
    const bool flat = yaw < 0;
    const Vector3 n = flat ? Vector3{0, 1, 0} : Vector3{sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD)}, x = flat ? Vector3{1, 0, 0} : Vector3{n.z, 0, -n.x}, y = flat ? Vector3{0, 0, 1} : Vector3{0, 1, 0};
    Geo& g = at(std::max(0, w.roomAt(c + n * 0.3f)), mat);
    std::function<void(Vector2, float, float, int)> grow = [&](Vector2 p, float a, float r, int depth) {
        std::vector<Vector3> q;
        const int steps = 7;
        for (int i = 0; i <= steps; i++) {
            q.push_back(c + x * p.x + y * p.y + n * (r * 0.5f));
            if (i == steps) break;
            a += u(-0.35f, 0.35f);
            p = {p.x + cosf(a) * pw * 0.045f, p.y + sinf(a) * ph * 0.045f};
            if (fabsf(p.x) > pw / 2 || fabsf(p.y) > ph / 2) break;
        }
        if (q.size() > 1) g.tube(q, r, 5);
        if (depth > 0 && fabsf(p.x) < pw / 2 && fabsf(p.y) < ph / 2) { grow(p, a + u(0.25f, 0.8f), r * 0.72f, depth - 1); grow(p, a - u(0.25f, 0.8f), r * 0.72f, depth - 1); }
    };
    for (int k = 0; k < 11; k++) grow({u(-0.10f, 0.10f) * pw, u(-0.10f, 0.10f) * ph}, k * 0.571f + u(-0.2f, 0.2f), 0.013f, 5);
}
void Builder::bracket(Vector3 c, float yaw, float r, int seed, int mat) {
    Seeded u(seed);
    const Matrix m = trs(c, yaw * DEG2RAD);
    const int room = std::max(0, w.roomAt(c + Vector3{sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD)} * 0.3f));
    Geo top, under;
    for (int l = 0; l < 3; l++) {
        const float q = r * (1 - l * 0.24f), y = l * r * 0.42f, dx = u(-0.3f, 0.3f) * r;
        const int n = 18;
        for (int i = 0; i < n; i++) {
            auto at = [&](int k, float s, float h) { const float a = PI * k / n, wv = 1 + 0.06f * sinf(a * 9 + l * 2); return Vector3{dx + cosf(a) * q * s * wv, y + h, sinf(a) * q * 0.8f * s * wv}; };
            for (int j = 0; j < 4; j++) { const float s0 = j / 4.0f, s1 = (j + 1) / 4.0f; auto hh = [&](float s) { return q * 0.22f * (1 - s * s); }; top.quad(at(i, s0, hh(s0)), at(i, s1, hh(s1)), at(i + 1, s1, hh(s1)), at(i + 1, s0, hh(s0)), {0.3f, 0.3f}); }
            under.quad(at(i, 1, 0), at(i, 0.02f, -q * 0.10f), at(i + 1, 0.02f, -q * 0.10f), at(i + 1, 1, 0), {1, 1});
        }
    }
    at(room, mat).add(top, m);
    at(room, M_BONE).add(under, m);
}
void Builder::roots(std::vector<Vector3> path, float r, int seed, int mat) {
    Seeded u(seed);
    // منحنى ناعم بين النقاط ثم ثلاثة أفرع ملتفة حوله
    std::vector<Vector3> p;
    const int n = (int)path.size();
    for (int i = 0; i + 1 < n; i++) for (int k = 0; k < 10; k++) {
        const float t = k / 10.0f;
        const Vector3 a = path[std::max(0, i - 1)], b = path[i], c = path[i + 1], d = path[std::min(n - 1, i + 2)];
        p.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * (t * t) + (b * 3 - a - c * 3 + d) * (t * t * t)) * 0.5f);
    }
    p.push_back(path.back());
    Geo& g = at(std::max(0, w.roomAt(path[n / 2])), mat);
    g.tube(p, r, 14);
    for (int s = 0; s < 3; s++) {
        std::vector<Vector3> q;
        const float ph = u(0, 6.28f), rr = r * u(0.28f, 0.5f), f = u(0.25f, 0.5f);
        for (size_t i = 0; i < p.size(); i++) q.push_back(p[i] + Vector3{cosf(i * f + ph) * r * 0.9f, sinf(i * f + ph) * r * 0.9f, sinf(i * f * 0.8f + ph) * r * 0.5f});
        g.tube(q, rr, 8);
    }
}

void Builder::cage(float x0, float z0, float x1, float z1, float h, float y, bool open) {
    const Vector3 c = {(x0 + x1) / 2, y + h / 2, (z0 + z1) / 2};
    Geo& g = at(c, M_METAL2);
    auto side = [&](Vector3 a, Vector3 b) {
        const float len = Vector3Distance(a, b);
        const int n = std::max(2, (int)(len / 0.16f));
        for (int i = 0; i <= n; i++) { const Vector3 p = Vector3Lerp(a, b, i / (float)n); g.cylinder(p, p + Vector3{0, h, 0}, 0.013f, 0.013f, 7); }
        for (float t : {0.02f, 0.5f, 0.98f}) g.cylinder(a + Vector3{0, h * t, 0}, b + Vector3{0, h * t, 0}, 0.028f, 0.028f, 8);
        w.addSolid({{std::min(a.x, b.x) - 0.04f, y, std::min(a.z, b.z) - 0.04f}, {std::max(a.x, b.x) + 0.04f, y + h, std::max(a.z, b.z) + 0.04f}}, false, false);
    };
    side({x0, y, z0}, {x1, y, z0});
    side({x0, y, z0}, {x0, y, z1});
    side({x1, y, z0}, {x1, y, z1});
    if (!open) side({x0, y, z1}, {x1, y, z1});
    else {      // باب مفتوح مائل
        const float d = std::min(1.0f, (x1 - x0) * 0.5f);
        for (int i = 0; i <= 6; i++) { const Vector3 p = {x0 + 0.35f * d * i / 6, y, z1 + d * i / 6.0f}; g.cylinder(p, p + Vector3{0, h * 0.94f, 0}, 0.013f, 0.013f, 7); }
        for (float t : {0.02f, 0.94f}) g.cylinder({x0, y + h * t, z1}, {x0 + 0.35f * d, y + h * t, z1 + d}, 0.024f, 0.024f, 8);
    }
    const int n = std::max(2, (int)((x1 - x0) / 0.2f));
    for (int i = 0; i <= n; i++) { const float x = x0 + (x1 - x0) * i / n; g.cylinder({x, y + h, z0}, {x, y + h, z1}, 0.013f, 0.013f, 6); }
}

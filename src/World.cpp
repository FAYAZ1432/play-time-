#include "World.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <thread>

// ---------------------------------------------------------------- استعلامات

const Cell& World::cell(float x, float z) const { return at((int)floorf(x / kCell), (int)floorf(z / kCell)); }

int World::findRoom(const std::string& key) const {
    for (size_t i = 0; i < rooms.size(); i++) if (rooms[i].key == key) return (int)i;
    return -1;
}

int World::addSolid(BoundingBox b, bool sight, bool hands, bool prop) {
    solids.push_back({b, true, sight, hands, prop});
    return (int)solids.size() - 1;
}

float World::floorAt(Vector3 p) const {
    const Cell& c = cell(p.x, p.z);
    float y = c.room < 0 ? p.y : c.floor;
    for (const Solid& s : solids)
        if (s.on && p.x > s.b.min.x && p.x < s.b.max.x && p.z > s.b.min.z && p.z < s.b.max.z && s.b.max.y <= p.y + 0.05f) y = std::max(y, s.b.max.y);
    return y;
}

bool World::blocked(const BoundingBox& b) const {
    const int x0 = (int)floorf(b.min.x / kCell), x1 = (int)floorf(b.max.x / kCell), z0 = (int)floorf(b.min.z / kCell), z1 = (int)floorf(b.max.z / kCell);
    for (int z = z0; z <= z1; z++)
        for (int x = x0; x <= x1; x++) {
            const Cell& c = at(x, z);
            if (c.room < 0 || b.min.y < c.floor - 1e-3f || b.max.y > c.ceil + 1e-3f) return true;
        }
    for (const Solid& s : solids)
        if (s.on && b.min.x < s.b.max.x && b.max.x > s.b.min.x && b.min.y < s.b.max.y - 1e-3f && b.max.y > s.b.min.y && b.min.z < s.b.max.z && b.max.z > s.b.min.z) return true;
    return false;
}

Hit World::raycast(Vector3 o, Vector3 d, float max, int mask, const std::vector<int>* only) const {
    Hit h;
    h.dist = max;
    // الصناديق
    const size_t count = only ? only->size() : solids.size();
    for (size_t k0 = 0; k0 < count; k0++) {
        const size_t i = only ? (size_t)(*only)[k0] : k0;
        const Solid& s = solids[i];
        if (!s.on || ((mask & RaySight) && !s.sight) || ((mask & RayHands) && !s.hands) || (!(mask & RayProps) && s.prop)) continue;
        float t0 = 0, t1 = h.dist;
        int axis = -1;
        const float O[3] = {o.x, o.y, o.z}, D[3] = {d.x, d.y, d.z}, lo[3] = {s.b.min.x, s.b.min.y, s.b.min.z}, hi[3] = {s.b.max.x, s.b.max.y, s.b.max.z};
        bool ok = true;
        for (int k = 0; k < 3 && ok; k++) {
            if (fabsf(D[k]) < 1e-7f) { ok = O[k] > lo[k] && O[k] < hi[k]; continue; }
            float a = (lo[k] - O[k]) / D[k], b = (hi[k] - O[k]) / D[k];
            if (a > b) std::swap(a, b);
            if (a > t0) { t0 = a; axis = k; }
            t1 = std::min(t1, b);
            ok = t0 <= t1;
        }
        if (!ok || axis < 0) continue;
        h.hit = true;
        h.dist = t0;
        h.solid = (int)i;
        h.normal = {axis == 0 ? (d.x > 0 ? -1.0f : 1.0f) : 0, axis == 1 ? (d.y > 0 ? -1.0f : 1.0f) : 0, axis == 2 ? (d.z > 0 ? -1.0f : 1.0f) : 0};
    }
    // الخلايا
    int cx = (int)floorf(o.x / kCell), cz = (int)floorf(o.z / kCell);
    const int sx = d.x > 0 ? 1 : -1, sz = d.z > 0 ? 1 : -1;
    const float ix = fabsf(d.x) > 1e-8f ? 1 / d.x : 1e30f, iz = fabsf(d.z) > 1e-8f ? 1 / d.z : 1e30f;
    float tx = fabsf(d.x) > 1e-8f ? ((cx + (sx > 0)) * kCell - o.x) * ix : 1e30f, tz = fabsf(d.z) > 1e-8f ? ((cz + (sz > 0)) * kCell - o.z) * iz : 1e30f;
    float t = 0;
    const Cell* c = &at(cx, cz);
    if (c->room < 0) return h;
    auto set = [&](float dist, Vector3 n) { if (dist < h.dist) { h.hit = true; h.dist = dist; h.normal = n; h.solid = -1; } };
    for (int step = 0; step < 400 && t < h.dist; step++) {
        const float next = std::min(tx, tz);
        if (d.y < 0) { const float f = (c->floor - o.y) / d.y; if (f <= next) { set(std::max(f, 0.0f), {0, 1, 0}); break; } }
        if (d.y > 0) { const float f = (c->ceil - o.y) / d.y; if (f <= next) { set(std::max(f, 0.0f), {0, -1, 0}); break; } }
        const bool onX = tx < tz;
        if (onX) { cx += sx; tx += fabsf(kCell * ix); } else { cz += sz; tz += fabsf(kCell * iz); }
        t = next;
        const Cell* n = &at(cx, cz);
        const float y = o.y + d.y * t;
        if (n->room < 0 || y < n->floor || y > n->ceil) { set(t, onX ? Vector3{(float)-sx, 0, 0} : Vector3{0, 0, (float)-sz}); break; }
        c = n;
    }
    h.pos = o + d * h.dist;
    return h;
}

bool World::sees(Vector3 a, Vector3 b) const {
    const Vector3 d = b - a;
    const float len = Vector3Length(d);
    return len < 0.01f || !raycast(a, d / len, len - 0.02f, RaySight | RayProps).hit;
}

Vector3 World::ambient(Vector3 p) const {
    const int x = std::clamp((int)((p.x - pOrigin_.x) / pStep_.x + 0.5f), 0, pn_[0] - 1), y = std::clamp((int)((p.y - pOrigin_.y) / pStep_.y + 0.5f), 0, pn_[1] - 1),
              z = std::clamp((int)((p.z - pOrigin_.z) / pStep_.z + 0.5f), 0, pn_[2] - 1);
    const size_t i = ((size_t)z * pn_[1] + y) * pn_[0] + x;
    return {sh_[0][i * 4], sh_[1][i * 4], sh_[2][i * 4]};
}

// ---------------------------------------------------------------- المجسمات

int World::model(const std::string& name) {
    const auto it = modelKeys_.find(name);
    if (it != modelKeys_.end()) return it->second;
    // "اسم#رقم" يعني عقدة واحدة من الملف
    const size_t hash = name.find('#');
    const std::string file = name.substr(0, hash);
    Model3 m;
    loadGltf(assets + "/models/" + file + "/" + file + ".gltf", m, hash == std::string::npos ? -1 : atoi(name.c_str() + hash + 1));
    models_.push_back(std::move(m));
    return modelKeys_[name] = (int)models_.size() - 1;
}

int World::addModel(const std::string& name, Model3 m) {
    m.bounds = m.parts[0].mesh.bounds;
    for (const ModelPart& p : m.parts) { m.bounds.min = Vector3Min(m.bounds.min, p.mesh.bounds.min); m.bounds.max = Vector3Max(m.bounds.max, p.mesh.bounds.max); }
    models_.push_back(std::move(m));
    return modelKeys_[name] = (int)models_.size() - 1;
}

int World::addProp(const std::string& name, Vector3 pos, float yawDeg, float scale, bool solid, int tag) {
    const int id = model(name);
    Prop p;
    p.model = id;
    p.m = trs(pos, yawDeg * DEG2RAD, {scale, scale, scale});
    p.box = transformBounds(models_[id].bounds, p.m);
    p.room = std::max(0, roomAt((p.box.min + p.box.max) * 0.5f));
    p.tag = tag;
    p.size = Vector3Length(p.box.max - p.box.min);
    if (solid) {
        BoundingBox b = p.box;
        const Vector3 in = {std::min(0.03f, (b.max.x - b.min.x) * 0.1f), 0, std::min(0.03f, (b.max.z - b.min.z) * 0.1f)};
        addSolid({b.min + in, b.max - in}, p.size > 2.2f, true, true);
    }
    props.push_back(p);
    return (int)props.size() - 1;
}

void World::moveProp(int i, const Matrix& m) {
    Prop& p = props[i];
    p.m = m;
    p.box = transformBounds(models_[p.model].bounds, m);
    p.room = std::max(0, roomAt((p.box.min + p.box.max) * 0.5f));
}

// ---------------------------------------------------------------- هندسة الغرف

namespace {
struct Wall { int room; float y0, y1; int mat; };
bool same(const Wall& a, const Wall& b) { return a.room == b.room && a.mat == b.mat && fabsf(a.y0 - b.y0) < 1e-4f && fabsf(a.y1 - b.y1) < 1e-4f; }
Color shade(float ao, float grime, float wet = 0) { return {(unsigned char)(ao * 255), (unsigned char)(grime * 255), (unsigned char)(wet * 255), 0}; }
}  // namespace

void World::buildGeometry() {
    std::map<std::pair<int, int>, Geo> geo;  // الغرفة والخامة
    // جدار رأسي بين نقطتين، مقسّم إلى شرائح: وزرة، وسط، أعلى
    auto wall = [&](Vector3 a, Vector3 b, const Wall& w) {
        if (w.mat < 0) return;  // سماء مفتوحة
        const Room& r = rooms[w.room];
        const float base = r.floor, len = Vector2Distance({a.x, a.z}, {b.x, b.z});
        std::vector<float> ys = {w.y0};
        auto cut = [&](float y) { if (y > w.y0 + 0.02f && y < w.y1 - 0.02f) ys.push_back(y); };
        cut(base + 0.45f);
        if (r.dadoMat >= 0) cut(base + r.dado);
        cut(w.y1 - 0.5f);
        std::sort(ys.begin(), ys.end());
        ys.push_back(w.y1);
        const float u0 = fabsf(b.x - a.x) > fabsf(b.z - a.z) ? a.x * (b.x > a.x ? 1 : -1) : a.z * (b.z > a.z ? 1 : -1);
        // تقسيم أفقي حتى لا تتمدد قيم الأطراف
        const int parts = std::max(1, (int)ceilf(len / 4));
        for (size_t k = 0; k + 1 < ys.size(); k++) {
            const float y0 = ys[k], y1 = ys[k + 1];
            const int mat = r.dadoMat >= 0 && y1 <= base + r.dado + 0.01f ? r.dadoMat : w.mat;
            Geo& g = geo[{w.room, mat}];
            auto dirt = [&](float y) { return std::clamp(1 - (y - base) / 0.45f, 0.0f, 1.0f) * 0.9f + (y > w.y1 - 0.01f ? 0.55f : 0.0f); };
            for (int p = 0; p < parts; p++) {
                const float f0 = (float)p / parts, f1 = (float)(p + 1) / parts;
                const Vector3 s = Vector3Lerp(a, b, f0), e = Vector3Lerp(a, b, f1);
                const size_t n = g.v.size();
                g.quad({s.x, y0, s.z}, {e.x, y0, e.z}, {e.x, y1, e.z}, {s.x, y1, s.z}, {len * (f1 - f0), y1 - y0}, {u0 + len * f0, -y1});
                g.v[n].color = g.v[n + 1].color = shade(y0 <= base + 0.01f ? 0.72f : 1, dirt(y0));
                g.v[n + 2].color = g.v[n + 3].color = shade(y1 >= r.ceil - 0.01f ? 0.78f : 1, dirt(y1));
            }
        }
    };
    // وزرة بارزة أسفل الجدار
    auto skirting = [&](Vector3 a, Vector3 b, Vector3 n, int room, float y) {
        const Room& r = rooms[room];
        if (r.ceil - r.floor < 1.5f || r.wallMat < 0) return;
        const bool industrial = r.wallMat == M_FACTORY || r.wallMat == M_CORRUGATED || r.wallMat == M_RUST_PLATE;
        Geo& g = geo[{room, industrial ? M_RUST_PLATE : r.wallMat == M_WOODPANEL ? M_WOOD : M_CONCRETE_ROUGH}];
        const float h = industrial ? 0.18f : 0.12f, d = 0.025f;
        const Vector3 up = {0, 1, 0}, o = n * d;
        const Vector3 p = {a.x, y, a.z}, q = {b.x, y, b.z};
        const float len = Vector3Distance(p, q);
        size_t s = g.v.size();
        g.quad(p + o, q + o, q + o + up * h, p + o + up * h, {len, h});
        g.quad(p + o + up * h, q + o + up * h, q + up * (h + 0.02f), p + up * (h + 0.02f), {len, d});
        for (; s < g.v.size(); s++) g.v[s].color = shade(0.8f, 0.8f);
    };

    // لكل خط بين صفين من الخلايا نجمع الأوجه المتشابهة المتجاورة
    for (int axis = 0; axis < 2; axis++)
        for (int side = 0; side < 2; side++) {
            const int A = axis ? W : H, B = axis ? H : W;
            for (int a = 0; a < A; a++) {
                std::vector<Wall> open;
                std::vector<int> start;
                auto flush = [&](size_t k, int b) {
                    // الوجه عند حافة الخلية المقابلة للجار
                    const float edge = (a + side) * kCell, s = start[k] * kCell, e = b * kCell;
                    Vector3 p, q, n;
                    if (axis == 0) { p = {s, 0, edge}; q = {e, 0, edge}; n = {0, 0, side ? -1.0f : 1.0f}; if (side) std::swap(p, q); }
                    else { p = {edge, 0, s}; q = {edge, 0, e}; n = {side ? -1.0f : 1.0f, 0, 0}; if (!side) std::swap(p, q); }
                    wall(p, q, open[k]);
                    if (open[k].y1 - open[k].y0 > 1.2f && fabsf(open[k].y0 - rooms[open[k].room].floor) < 0.01f) skirting(p, q, n, open[k].room, open[k].y0);
                };
                for (int b = 0; b <= B; b++) {
                    std::vector<Wall> now;
                    if (b < B) {
                        const int x = axis ? a : b, z = axis ? b : a;
                        const Cell& c = at(x, z);
                        const Cell& n = axis ? at(x + (side ? 1 : -1), z) : at(x, z + (side ? 1 : -1));
                        if (c.room >= 0) {
                            const int mat = rooms[c.room].wallMat;
                            if (n.room < 0) now.push_back({c.room, c.floor, c.ceil, mat});
                            else {
                                if (n.floor > c.floor + 0.01f) now.push_back({c.room, c.floor, std::min(n.floor, c.ceil), n.floor - c.floor < 0.4f ? (n.floorMat >= 0 ? n.floorMat : rooms[n.room].floorMat) : mat});
                                if (n.ceil < c.ceil - 0.01f) now.push_back({c.room, std::max(n.ceil, c.floor), c.ceil, mat});
                            }
                        }
                    }
                    for (size_t k = 0; k < open.size();) {
                        bool keep = false;
                        for (Wall& w : now) if (same(w, open[k])) { keep = true; w.room = -2; break; }
                        if (keep) { k++; continue; }
                        flush(k, b);
                        open.erase(open.begin() + k);
                        start.erase(start.begin() + k);
                    }
                    for (const Wall& w : now) if (w.room >= 0) { open.push_back(w); start.push_back(b); }
                }
            }
        }

    // الأرضيات والأسقف: مستطيلات متشابهة حتى مترين، ليبقى لون الأطراف مضبوطًا
    for (int pass = 0; pass < 2; pass++) {
        std::vector<char> done(W * H, 0);
        for (int z = 0; z < H; z++)
            for (int x = 0; x < W; x++) {
                const Cell& c = at(x, z);
                if (c.room < 0 || done[z * W + x]) continue;
                auto like = [&](int i, int j) {
                    const Cell& o = at(i, j);
                    return o.room == c.room && !done[j * W + i] && (pass ? o.ceil == c.ceil : o.floor == c.floor && o.floorMat == c.floorMat && o.surface == c.surface);
                };
                int w = 1, h = 1;
                while (w < 4 && x + w < W && like(x + w, z)) w++;
                for (bool ok = true; ok && h < 4 && z + h < H;) {
                    for (int i = 0; i < w && ok; i++) ok = like(x + i, z + h);
                    if (ok) h++;
                }
                for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) done[(z + j) * W + x + i] = 1;
                const Room& r = rooms[c.room];
                if (pass && r.ceilMat < 0) continue;
                const float x0 = x * kCell, z0 = z * kCell, x1 = (x + w) * kCell, z1 = (z + h) * kCell, y = pass ? c.ceil : c.floor;
                Geo& g = geo[{c.room, pass ? r.ceilMat : c.floorMat >= 0 ? c.floorMat : r.floorMat}];
                const size_t n = g.v.size();
                if (pass) g.quad({x0, y, z0}, {x1, y, z0}, {x1, y, z1}, {x0, y, z1}, {x1 - x0, z1 - z0}, {x0, z0});
                else g.quad({x0, y, z1}, {x1, y, z1}, {x1, y, z0}, {x0, y, z0}, {x1 - x0, z1 - z0}, {x0, z0});
                for (size_t k = n; k < g.v.size(); k++) {
                    const Vector3 p = g.v[k].pos;
                    bool edge = false;
                    for (float ox : {-0.1f, 0.1f}) for (float oz : {-0.1f, 0.1f}) edge |= cell(p.x + ox, p.z + oz).room < 0;
                    g.v[k].color = shade(edge ? 0.7f : 1, edge ? 0.85f : 0.12f, !pass && c.surface == Surface::Water ? 1.0f : 0);
                }
            }
    }
    for (auto& [key, g] : geo) {
        if (g.i.empty()) continue;
        Chunk c;
        c.mesh.upload(g);
        c.room = key.first;
        c.mat = key.second;
        chunks_.push_back(c);
    }
}

// ---------------------------------------------------------------- الغرف المتبادلة الرؤية

void World::computePvs() {
    pvs.assign(rooms.size(), 0);
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> u(0, 1);
    for (size_t r = 0; r < rooms.size(); r++) {
        const Room& R = rooms[r];
        pvs[r] |= 1ull << r;
        const int points = 60 + (int)((R.x1 - R.x0) * (R.z1 - R.z0) * 3);
        for (int k = 0; k < points; k++) {
            const float ox = mixf(R.x0, R.x1, u(rng)), oz = mixf(R.z0, R.z1, u(rng));
            if (roomAt({ox, 0, oz}) != (int)r) continue;
            for (int a = 0; a < 160; a++) {
                const float t = 2 * PI * (a + u(rng)) / 160, dx = cosf(t) * 0.2f, dz = sinf(t) * 0.2f;
                float x = ox, z = oz;
                for (int s = 0; s < 320; s++) {
                    x += dx;
                    z += dz;
                    const int o = cell(x, z).room;
                    if (o < 0) break;
                    pvs[r] |= 1ull << o;
                }
            }
        }
    }
    for (size_t a = 0; a < rooms.size(); a++) for (size_t b = 0; b < rooms.size(); b++) if (pvs[a] >> b & 1) pvs[b] |= 1ull << a;
}

// ---------------------------------------------------------------- الإضاءة المرتدة

void World::bakeLight(Renderer& r) {
    pStep_ = {1.0f, 1.2f, 1.0f};
    pOrigin_ = {0.5f, 0.35f, 0.5f};
    pn_[0] = 100; pn_[1] = 6; pn_[2] = 67;
    const int total = pn_[0] * pn_[1] * pn_[2];
    for (auto& v : sh_) v.assign((size_t)total * 4, 0);
    r.setProbes(pn_[0], pn_[1], pn_[2], pOrigin_, pStep_);

    // أثناء الخبز نعد الأبواب مغلقة والأثاث غير موجود
    std::vector<char> valid(total);
    std::vector<Vector3> pos(total);
    for (int i = 0; i < total; i++) {
        const int x = i % pn_[0], y = i / pn_[0] % pn_[1], z = i / (pn_[0] * pn_[1]);
        Vector3 p = {pOrigin_.x + x * pStep_.x, pOrigin_.y + y * pStep_.y, pOrigin_.z + z * pStep_.z};
        // إن وقع المجس داخل جدار ننقله إلى أقرب خلية مفتوحة
        const Cell* c = &cell(p.x, p.z);
        for (float d = 0.5f; c->room < 0 && d <= 0.75f; d += 0.25f)
            for (int k = 0; k < 8 && c->room < 0; k++) {
                const Vector3 q = p + Vector3{cosf(k * PI / 4) * d, 0, sinf(k * PI / 4) * d};
                if (cell(q.x, q.z).room >= 0) { c = &cell(q.x, q.z); p = q; }
            }
        valid[i] = c->room >= 0 && p.y > c->floor - 1.1f && p.y < c->ceil + 1.1f;
        if (valid[i]) p.y = std::clamp(p.y, c->floor + 0.12f, c->ceil - 0.12f);
        pos[i] = p;
    }
    bounce_.assign(lamps.size(), {});
    bakedLevel_.assign(lamps.size(), -1);
    std::vector<std::thread> pool;
    const unsigned n = std::max(2u, std::thread::hardware_concurrency());
    for (unsigned t = 0; t < n; t++)
        pool.emplace_back([&, t] {
            for (size_t li = t; li < lamps.size(); li += n) {
                const Lamp& L = lamps[li];
                std::mt19937 rng((unsigned)li + 1);
                std::uniform_real_distribution<float> u(0, 1);
                // لا نفحص إلا الجدران القريبة من المصباح
                std::vector<int> close;
                for (size_t k = 0; k < solids.size(); k++) {
                    const Solid& s = solids[k];
                    if (s.on && s.sight && !s.prop && Vector3Distance(Vector3Clamp(L.pos, s.b.min, s.b.max), L.pos) < L.range + 10) close.push_back((int)k);
                }
                struct Vpl { Vector3 p, n, c; };
                std::vector<Vpl> vpl;
                const int rays = 420;
                const float outer = L.outer > -0.99f ? L.outer : -1;
                const float solidAngle = 2 * PI * (1 - outer);
                Vector3 bx = Vector3Normalize(Vector3CrossProduct(L.dir, fabsf(L.dir.y) > 0.9f ? Vector3{1, 0, 0} : Vector3{0, 1, 0})), bz = Vector3CrossProduct(bx, L.dir);
                for (int k = 0; k < rays; k++) {
                    const float c = mixf(outer, 1, u(rng)), s = sqrtf(std::max(0.0f, 1 - c * c)), a = 2 * PI * u(rng);
                    const Vector3 d = L.dir * c + bx * (s * cosf(a)) + bz * (s * sinf(a));
                    const Hit h = raycast(L.pos, d, L.range * 1.4f, RaySight, &close);
                    if (!h.hit) continue;
                    const float edge = outer > -0.99f ? smooth(outer, std::max(L.inner, outer + 0.01f), c) : 1;
                    const int room = roomAt(h.pos + h.normal * 0.05f);
                    const Vector3 alb = room >= 0 ? rooms[room].albedo : Vector3{0.4f, 0.4f, 0.4f};
                    vpl.push_back({h.pos + h.normal * 0.04f, h.normal, L.color * alb * (L.power * edge * solidAngle / rays)});
                }
                const float R = 9;
                for (int i = 0; i < total; i++) {
                    if (!valid[i] || Vector3Distance(pos[i], L.pos) > L.range + R) continue;
                    float c[12] = {};
                    for (const Vpl& v : vpl) {
                        const Vector3 d = v.p - pos[i];
                        const float d2 = Vector3DotProduct(d, d);
                        if (d2 > R * R) continue;
                        const float dist = sqrtf(d2);
                        const Vector3 w = dist > 1e-3f ? d / dist : v.n;
                        const float cosv = std::max(0.0f, -Vector3DotProduct(w, v.n));
                        if (cosv <= 0.01f) continue;
                        if (dist > 0.15f && raycast(pos[i], w, dist - 0.06f, RaySight, &close).hit) continue;
                        const float e = cosv / PI / std::max(d2, 0.5f);
                        const float rgb[3] = {v.c.x * e, v.c.y * e, v.c.z * e};
                        for (int k = 0; k < 3; k++) {
                            c[k * 4] += rgb[k] * 0.0796f * 4;  // نعوّض الارتدادات التالية
                            c[k * 4 + 1] += rgb[k] * w.x * 0.159f * 3;
                            c[k * 4 + 2] += rgb[k] * w.y * 0.159f * 3;
                            c[k * 4 + 3] += rgb[k] * w.z * 0.159f * 3;
                        }
                    }
                    if (c[0] + c[4] + c[8] < 1e-5f) continue;
                    Bounce b;
                    b.probe = i;
                    std::copy(c, c + 12, b.c);
                    bounce_[li].push_back(b);
                }
            }
        });
    for (std::thread& t : pool) t.join();
    sumProbes(r, true);
}

void World::sumProbes(Renderer& r, bool force) {
    bool changed = force;
    for (size_t l = 0; l < lamps.size(); l++) {
        const float level = lamps[l].level, old = std::max(0.0f, bakedLevel_[l]);
        if (fabsf(level - old) < 0.02f && !(level == 0 && old != 0) && !(force && level != old)) continue;
        for (const Bounce& b : bounce_[l])
            for (int k = 0; k < 3; k++) for (int j = 0; j < 4; j++) sh_[k][(size_t)b.probe * 4 + j] += b.c[k * 4 + j] * (level - old);
        bakedLevel_[l] = level;
        changed = true;
    }
    if (changed) r.uploadProbes(sh_[0].data(), sh_[1].data(), sh_[2].data());
}

// ---------------------------------------------------------------- الحركة كل إطار

void World::markLampsNear(Vector3 p, float r) {
    for (Lamp& l : lamps) if (Vector3Distance(l.pos, p) < l.range + r) l.dirty = true;
}

void World::setWing(int wing) {
    if (wing == wing_) return;
    wing_ = wing;
    for (Lamp& l : lamps) l.dirty = true;
}

// أطلس الظلال لا يتسع لكل المصابيح: مصابيح الجناح الثاني تستعير بلاطات الأول، ولا يعملان معًا
void World::shareTiles(Renderer& r) {
    std::vector<int> free;
    for (const Lamp& l : lamps) if (l.tile >= 0 && rooms[l.room].wing == 1) free.push_back(l.tile);
    size_t k = 0;
    for (Lamp& l : lamps) if (l.tile == kBorrow) l.tile = k < free.size() ? free[k++] : r.allocateTile();
}

static bool shuts(const Door& d) {   // هل يسد الباب طريقه الآن
    return d.open < (d.type == DoorType::Shutter || d.type == DoorType::Bars || d.type == DoorType::Slab || d.type == DoorType::Sluice || d.type == DoorType::Silk ? 0.9f : 0.55f);
}
void World::settle() {
    for (Door& d : doors) { d.open = d.target; if (d.solid >= 0) solids[d.solid].on = shuts(d); }
    for (Mover& m : movers) {
        m.t = m.target;
        for (size_t s = 0; s < m.solids.size(); s++) solids[m.solids[s]].b = {m.base[s].min + m.offset(), m.base[s].max + m.offset()};
    }
    for (Lamp& l : lamps) l.dirty = true;
}

void World::update(float dt, float time, Vector3 monster, bool monsterOut) {
    doorSounds.clear();
    moverSounds.clear();
    for (size_t i = 0; i < movers.size(); i++) {
        Mover& m = movers[i];
        m.stuck = false;
        if (m.t == m.target) { m.loud = false; continue; }
        const float old = m.t;
        m.t = m.t < m.target ? std::min(m.target, m.t + m.speed * dt) : std::max(m.target, m.t - m.speed * dt);
        const Vector3 o = m.offset();
        // لا تسحق اللاعب: تتوقف إن كان جسمه في طريقها، إلا إذا كان واقفًا فوقها
        for (const BoundingBox& b : m.base) {
            const BoundingBox q = {b.min + o, b.max + o};
            if (CheckCollisionBoxes(q, crowd) && crowd.min.y < q.max.y - 0.12f) m.stuck = true;
        }
        if (m.stuck) { m.t = old; continue; }
        for (size_t s = 0; s < m.solids.size(); s++) solids[m.solids[s]].b = {m.base[s].min + o, m.base[s].max + o};
        if (!m.loud) { m.loud = true; moverSounds.push_back((int)i); }
        markLampsNear((m.bounds.min + m.bounds.max) * 0.5f + o, 1.5f);
    }
    for (size_t i = 0; i < doors.size(); i++) {
        Door& d = doors[i];
        d.rattle = std::max(0.0f, d.rattle - dt);
        if (d.open == d.target) { d.loud = false; continue; }
        if (!d.loud) { d.loud = true; doorSounds.push_back((int)i); }
        const float step = d.speed * dt;
        d.open = d.open < d.target ? std::min(d.target, d.open + step) : std::max(d.target, d.open - step);
        if (d.solid >= 0) solids[d.solid].on = shuts(d);
        markLampsNear(d.pos, 0.5f);
    }
    for (size_t i = 0; i < lamps.size(); i++) {
        LampLogic& g = lampLogic[i];
        Lamp& l = lamps[i];
        const int where = rooms[l.room].wing;
        l.off = where && where != wing_;
        if (l.off) { l.level = 0; continue; }
        const float t = time + g.phase;
        float want = g.base, noise = sinf(t * 31) * sinf(t * 17.3f) * sinf(t * 7.1f);
        switch (g.mode) {
            case Flicker::Steady: break;
            case Flicker::Buzz: want *= noise > 0.55f ? 0.45f : 1; break;
            case Flicker::Broken: { const float w = sinf(t * 0.9f) + sinf(t * 2.3f + 1); want *= w > 0.7f ? (noise > 0 ? 1 : 0.1f) : w > -0.2f ? 1 : 0.06f; break; }
            case Flicker::Pulse: want *= 0.55f + 0.45f * sinf(t * 1.7f); break;
            case Flicker::Beacon: want *= alarm || g.group == 9 ? 1 : 0; l.sweep = 0.01f + fmodf(t * 4.2f, 2 * PI); break;
            case Flicker::Dead: want = 0; break;
        }
        // المصابيح تخفت ثم تنطفئ قرب الوحش، وتعود بعد ذهابه
        float near = 0;
        if (g.flees && monsterOut) near = 1 - smooth(4.5f, 8.5f, Vector3Distance(monster, l.pos));
        g.scare = near > g.scare ? std::min(near, g.scare + dt * 3) : std::max(near, g.scare - dt * 0.35f);
        if (g.scare > 0.02f) want *= g.scare > 0.85f ? 0 : (noise * 1.4f + 0.4f > g.scare ? 1 : 0.12f) * (1 - g.scare * 0.5f);
        l.level = approach(l.level, want, want < l.level ? 34 : 20, dt);
        if (l.level < 0.004f) l.level = 0;
    }
    if (renderer_) sumProbes(*renderer_, false);
}

// ---------------------------------------------------------------- جمع ما يُرسم

void World::collect(Frame& f, const Vector3& eye, const Frustum& view, float) {
    const int here = std::max(0, roomAt(eye));
    const uint64_t seen = pvs[here] & (outdoors || yard < 0 ? ~0ull : ~(1ull << yard));
    mats[M_SKY].emissive = Vector3{0.055f, 0.062f, 0.085f} + Vector3{1.5f, 1.8f, 2.4f} * skyFlash;
    for (Chunk& c : chunks_) {
        if (!(seen >> c.room & 1) || !view.sees(c.mesh.bounds)) continue;
        if (c.lamp >= 0) c.own.emissive = c.glow * lamps[c.lamp].level;
        if (c.mat == -2) { f.glass.push_back({&c.mesh, MatrixIdentity(), {0.20f, 0.26f, 0.24f}, {0, 0, 0}, 0.022f}); continue; }
        const Material3* m = c.hasOwn ? &c.own : &mats[c.mat];
        (c.decal ? f.decals : f.opaque).push_back({&c.mesh, m, MatrixIdentity()});
    }
    for (const Prop& p : props) {
        if (!p.visible || !(seen >> p.room & 1) || !view.sees(p.box)) continue;
        const float d = Vector3Distance(eye, (p.box.min + p.box.max) * 0.5f);
        if (d > 6 && p.size / d < 0.022f) continue;
        for (const ModelPart& part : models_[p.model].parts) {
            if (part.fur > 0 && d < 16) f.fur.push_back({&part.mesh, p.m, part.fur, part.furDensity, {0, 0, 0}, &part.look});
            else f.opaque.push_back({&part.mesh, &part.mat, p.m});
        }
    }
    for (const Mover& m : movers) {
        const Vector3 o = m.offset();
        if (!(seen >> m.room & 1) || !view.sees({m.bounds.min + o, m.bounds.max + o})) continue;
        for (const auto& [mesh, mat] : m.parts) f.opaque.push_back({&mesh, &mats[mat], MatrixTranslate(o.x, o.y, o.z)});
    }
    for (Fixture& x : fixtures_) {
        if (!(seen >> x.room & 1)) continue;
        x.mat.emissive = x.glow * (x.lamp >= 0 ? lamps[x.lamp].level : 1.0f);
        f.opaque.push_back({&x.mesh, &x.mat, MatrixIdentity()});
    }
    for (const Door& d : doors) {
        if (!(seen >> d.room & 1)) continue;
        const BoundingBox b = {d.pos - Vector3{d.w, 0.2f, d.w}, d.pos + Vector3{d.w, d.h + 1.2f, d.w}};
        if (!view.sees(b)) continue;
        drawDoor(d, [&](const Mesh3& m, int mat, const Matrix& t) {
            if (mat == -2) f.glass.push_back({&m, t, {0.5f, 0.62f, 0.60f}, {0, 0, 0}, 0.10f});
            else f.opaque.push_back({&m, &mats[mat], t});
        });
    }
    for (Lamp& l : lamps) if (l.level > 0.002f && (seen >> l.room & 1)) f.lamps.push_back(&l);
}

void World::casters(const Vector3& pos, float range, const Frustum& fr, std::vector<DrawItem>& out) const {
    const int room = roomAt(pos);
    const uint64_t seen = room >= 0 ? pvs[room] : ~0ull;
    auto close = [&](const BoundingBox& b) {
        const Vector3 q = Vector3Clamp(pos, b.min, b.max);
        return Vector3DistanceSqr(q, pos) < range * range && fr.sees(b);
    };
    for (const Chunk& c : chunks_)
        if (!c.decal && c.mat != M_SKY && c.mat != -2 && (seen >> c.room & 1) && close(c.mesh.bounds)) out.push_back({&c.mesh, c.hasOwn ? &c.own : &mats[c.mat], MatrixIdentity()});
    for (const Prop& p : props)
        if (p.visible && p.shadow && (seen >> p.room & 1) && close(p.box))
            for (const ModelPart& part : models_[p.model].parts) out.push_back({&part.mesh, &part.mat, p.m});
    for (const Mover& m : movers) {
        const Vector3 o = m.offset();
        if ((seen >> m.room & 1) && close({m.bounds.min + o, m.bounds.max + o}))
            for (const auto& [mesh, mat] : m.parts) out.push_back({&mesh, &mats[mat], MatrixTranslate(o.x, o.y, o.z)});
    }
    for (const Door& d : doors)
        if ((seen >> d.room & 1) && close({d.pos - Vector3{d.w, 0, d.w}, d.pos + Vector3{d.w, d.h + 1, d.w}}))
            drawDoor(d, [&](const Mesh3& m, int mat, const Matrix& t) { if (mat != -2) out.push_back({&m, &mats[mat], t}); });
}

void World::unload() {
    for (Chunk& c : chunks_) c.mesh.unload();
    for (Fixture& f : fixtures_) f.mesh.unload();
    for (Mover& m : movers) for (auto& p : m.parts) p.first.unload();
    for (Model3& m : models_) for (ModelPart& p : m.parts) p.mesh.unload();
    for (auto& [k, parts] : doorParts_) for (DoorPart& p : parts) p.mesh.unload();
    // لوحات الجدران وشاشات الألغاز لا يشترك فيها عالمان
    for (const Chunk& c : chunks_) {
        bool shared = !c.hasOwn;
        for (const Screen& s : screens) shared = shared || s.rt.texture.id == c.own.albedo;
        if (!shared) freeTexture(c.own.albedo);
    }
    for (const Screen& s : screens) UnloadRenderTexture(s.rt);
    freeTexture(mats[M_BOOKS].albedo);
}

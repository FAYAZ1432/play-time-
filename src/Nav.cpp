#include "Nav.h"
#include <algorithm>
#include <cmath>
#include <queue>

void Nav::build(const World& w) {
    unsigned key = 17u + w.map;
    for (const Solid& s : w.solids) key = key * 31 + s.on;
    for (const Mover& m : w.movers) key = key * 31 + (unsigned)(m.t * 8);
    for (const Door& d : w.doors) key = key * 3 + d.locked;
    if (key == key_ && !spots_.empty()) return;
    key_ = key;
    std::vector<std::vector<int>> near(World::W * World::H);
    std::vector<int> doorOf(w.solids.size(), -1);
    for (size_t d = 0; d < w.doors.size(); d++) if (w.doors[d].solid >= 0) doorOf[w.doors[d].solid] = (int)d;
    const float r = 0.26f;
    for (size_t i = 0; i < w.solids.size(); i++) {
        const Solid& s = w.solids[i];
        if (!s.on) continue;
        const int x0 = std::max(0, (int)ceilf((s.b.min.x - r) * 2 - 0.5f)), x1 = std::min(World::W - 1, (int)floorf((s.b.max.x + r) * 2 - 0.5f));
        const int z0 = std::max(0, (int)ceilf((s.b.min.z - r) * 2 - 0.5f)), z1 = std::min(World::H - 1, (int)floorf((s.b.max.z + r) * 2 - 0.5f));
        for (int z = z0; z <= z1; z++) for (int x = x0; x <= x1; x++) near[z * World::W + x].push_back((int)i);
    }
    spots_.assign(near.size(), {});
    for (size_t c = 0; c < near.size(); c++) {
        const Cell& cell = w.at((int)c % World::W, (int)c / World::W);
        if (cell.room < 0) continue;
        Spot& s = spots_[c];
        s.h = cell.floor;
        if (cell.floor < -1.5f) {      // حفرة، إلا إذا امتد فوقها جسر
            float top = -9;
            for (int i : near[c]) { const BoundingBox& b = w.solids[i].b; const float x = (c % World::W + 0.5f) / 2, z = (c / World::W + 0.5f) / 2; if (b.max.y > -0.4f && b.max.y < 0.4f && x > b.min.x && x < b.max.x && z > b.min.z && z < b.max.z) top = std::max(top, b.max.y); }
            if (top < -1) { s.pit = true; continue; }
            s.h = top;
        }
        auto clear = [&](float h, float tall, float* top) {
            if (h + tall > cell.ceil + 0.01f) return false;
            for (int i : near[c]) {
                const BoundingBox& b = w.solids[i].b;
                if (b.min.y >= h + tall || b.max.y <= h + 0.02f) continue;
                if (doorOf[i] >= 0) { s.door = (int16_t)doorOf[i]; continue; }
                if (top) *top = std::max(*top, b.max.y);
                return false;
            }
            return true;
        };
        for (int tries = 0; tries < 4 && !s.walk; tries++) {
            if (clear(s.h, 1.74f, nullptr)) { s.walk = true; break; }
            if (clear(s.h, 0.87f, nullptr)) { s.walk = s.crouch = true; break; }
            // فوق ما يسد المكان إذا كان منخفضًا
            float top = 1e9f;
            for (int i : near[c]) { const float t = w.solids[i].b.max.y; if (doorOf[i] < 0 && t > s.h + 0.02f && t < cell.floor + 0.92f) top = std::min(top, t); }
            if (top > 1e8f) break;
            s.h = top;
        }
    }
}

int Nav::nearest(Vector3 p, int reach) const {
    const int cx = (int)(p.x * 2), cz = (int)(p.z * 2);
    int best = -1;
    float d = 1e9f;
    for (int z = std::max(0, cz - reach); z <= std::min(World::H - 1, cz + reach); z++) for (int x = std::max(0, cx - reach); x <= std::min(World::W - 1, cx + reach); x++) {
        const int c = z * World::W + x;
        if (!spots_[c].walk) continue;
        const Vector3 q = center(c, spots_[c].h);
        const float e = hypotf(q.x - p.x, q.z - p.z) + fabsf(q.y - p.y) * 0.5f;
        if (e < d) { d = e; best = c; }
    }
    return best;
}

void Nav::spread(const World& w, int start) {
    cost_.assign(spots_.size(), 1e9f);
    from_.assign(spots_.size(), -1);
    leap_.assign(spots_.size(), 0);
    if (start < 0) return;
    using Node = std::pair<float, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> open;
    cost_[start] = 0;
    open.push({0, start});
    auto relax = [&](int c, int n, float step, bool jump) {
        const Spot& s = spots_[n];
        if (s.door >= 0 && w.doors[s.door].locked && w.doors[s.door].target < 0.5f) step += 200;
        if (s.crouch) step += 0.4f;
        if (cost_[c] + step >= cost_[n]) return;
        cost_[n] = cost_[c] + step;
        from_[n] = c;
        leap_[n] = jump;
        open.push({cost_[n], n});
    };
    while (!open.empty()) {
        const auto [d, c] = open.top();
        open.pop();
        if (d > cost_[c]) continue;
        const int x = c % World::W, z = c / World::W;
        const float h = spots_[c].h;
        auto good = [&](int nx, int nz) { return nx > 0 && nz > 0 && nx < World::W && nz < World::H && spots_[nz * World::W + nx].walk; };
        for (int k = 0; k < 8; k++) {
            static const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1}, dz[8] = {0, 0, 1, -1, 1, -1, 1, -1};
            const int nx = x + dx[k], nz = z + dz[k], n = nz * World::W + nx;
            if (!good(nx, nz)) {
                // قفزة فوق حفرة في خط مستقيم
                if (k > 3 || nx < 1 || nz < 1 || nx >= World::W - 1 || nz >= World::H - 1 || !spots_[n].pit) continue;
                for (int j = 2; j <= 7; j++) {
                    const int m = (z + dz[k] * j) * World::W + x + dx[k] * j;
                    if (m < 0 || m >= (int)spots_.size()) break;
                    if (spots_[m].pit) continue;
                    if (spots_[m].walk && fabsf(spots_[m].h - h) < 0.4f) relax(c, m, j * 0.5f + 4, true);
                    break;
                }
                continue;
            }
            if (k > 3 && (!good(nx, z) || !good(x, nz) || fabsf(spots_[z * World::W + nx].h - h) > 0.35f || fabsf(spots_[nz * World::W + x].h - h) > 0.35f)) continue;
            const float up = spots_[n].h - h;
            if (up > 0.90f || up < -2.6f || (k > 3 && fabsf(up) > 0.35f)) continue;
            float step = k > 3 ? 0.707f : 0.5f;
            for (int j = 0; j < 4; j++) if (!good(nx + dx[j], nz + dz[j])) step += 0.12f;
            const bool jump = up > 0.35f;
            if (jump && spots_[n].crouch) continue;
            relax(c, n, step + (jump ? 3 : up < -0.5f ? 1 : 0), jump);
        }
    }
}

std::vector<NavStep> Nav::trace(int to) const {
    std::vector<NavStep> p;
    if (to < 0 || cost_[to] > 1e8f) return p;
    for (int c = to; c >= 0; c = from_[c]) p.push_back({center(c, spots_[c].h), leap_[c] != 0, spots_[c].crouch, spots_[c].door});
    std::reverse(p.begin(), p.end());
    return p;
}

std::vector<NavStep> Nav::path(const World& w, Vector3 from, Vector3 to) {
    build(w);
    spread(w, nearest(from, 3));
    const int reach = 5, cx = (int)(to.x * 2), cz = (int)(to.z * 2);
    int best = -1;
    float d = 1e9f;
    for (int z = std::max(0, cz - reach); z <= std::min(World::H - 1, cz + reach); z++) for (int x = std::max(0, cx - reach); x <= std::min(World::W - 1, cx + reach); x++) {
        const int c = z * World::W + x;
        if (cost_[c] > 1e8f) continue;
        const float e = hypotf((x + 0.5f) / 2 - to.x, (z + 0.5f) / 2 - to.z) + (cost_[c] > 190 ? 1.0f : 0);
        if (e < d) { d = e; best = c; }
    }
    return trace(best);
}

std::vector<NavStep> Nav::stand(const World& w, Vector3 from, Vector3 at, float lo, float hi) {
    build(w);
    spread(w, nearest(from, 3));
    const int reach = (int)ceilf(hi * 2), cx = (int)(at.x * 2), cz = (int)(at.z * 2);
    int best = -1;
    float score = 1e9f;
    const float want = (lo + hi) / 2;
    for (int z = std::max(0, cz - reach); z <= std::min(World::H - 1, cz + reach); z++) for (int x = std::max(0, cx - reach); x <= std::min(World::W - 1, cx + reach); x++) {
        const int c = z * World::W + x;
        if (cost_[c] > 1e8f || spots_[c].crouch) continue;
        const Vector3 eye = center(c, spots_[c].h + 1.62f), v = at - eye;
        const float flat = hypotf(v.x, v.z), len = Vector3Length(v);
        if (flat < lo || len > hi) continue;
        const float e = fabsf(flat - want) + cost_[c] * 0.03f;
        if (e >= score || w.raycast(eye, v / len, len - 0.2f, World::RaySight).hit) continue;
        score = e;
        best = c;
    }
    return trace(best);
}

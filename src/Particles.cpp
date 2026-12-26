#include "Particles.h"
#include <algorithm>
#include <cmath>

void Particles::burst(Vector3 at, Vector3 dir, int n, float speed, Color c) {
    for (int k = 0; k < n && live_.size() < 900; k++) {
        const Vector3 v = Vector3Normalize(dir + Vector3{rnd(-1, 1), rnd(-0.7f, 1), rnd(-1, 1)} * 0.8f) * (speed * rnd(0.3f, 1.2f));
        live_.push_back({Spark, at, v, 0, rnd(0.25f, 0.9f), rnd(0.005f, 0.011f), 0, c});
    }
}
void Particles::puff(Vector3 at, float size, int n) {
    for (int k = 0; k < n && live_.size() < 900; k++)
        live_.push_back({Smoke, at + Vector3{rnd(-1, 1), rnd(-0.3f, 0.5f), rnd(-1, 1)} * (size * 0.4f), Vector3{rnd(-1, 1), rnd(0.1f, 0.8f), rnd(-1, 1)} * (size * 0.6f), 0, rnd(0.8f, 1.8f), size * rnd(0.6f, 1.2f), rnd(0, 6), {170, 162, 150, 60}});
}

void Particles::spores(Vector3 at, float radius, float n, Color c) {
    for (owed_ += n; owed_ >= 1; owed_ -= 1) {
        if (live_.size() >= 900) continue;
        const float a = rnd(0, 2 * PI), r = radius * sqrtf(rnd(0, 1));
        const Vector3 p = at + Vector3{cosf(a) * r, rnd(-0.6f, 0.8f), sinf(a) * r};
        if (rnd(0, 1) < 0.12f) live_.push_back({Smoke, p, {rnd(-0.1f, 0.1f), 0.05f, rnd(-0.1f, 0.1f)}, 0, rnd(2, 3), radius * rnd(0.35f, 0.6f), rnd(0, 6), {(unsigned char)(c.r * 0.8f), (unsigned char)(c.g * 0.75f), (unsigned char)(c.b * 0.75f), 58}});
        else live_.push_back({Mote, p, {rnd(-0.14f, 0.14f), rnd(-0.05f, 0.14f), rnd(-0.14f, 0.14f)}, 0, rnd(1.6f, 3.2f), rnd(0.006f, 0.016f), rnd(0, 6), c});
    }
}

void Particles::update(float dt, World& w, Vector3 eye, Audio& audio) {
    const std::vector<Vector3>* src[3] = {&w.sparks, &w.steam, &w.drips};
    for (int s = 0; s < 3; s++) {
        while (next_[s].size() < src[s]->size()) next_[s].push_back(rnd(0.2f, 3));
        for (size_t i = 0; i < src[s]->size(); i++) {
            const Vector3 at = (*src[s])[i];
            next_[s][i] -= dt;
            if (next_[s][i] > 0 || Vector3Distance(at, eye) > 20) continue;
            if (s == 0) {
                next_[s][i] = rnd(0, 1) < 0.45f ? rnd(0.05f, 0.3f) : rnd(1.5f, 5.5f);
                burst(at, {0, -0.4f, 0}, 14 + (int)rnd(0, 16), 2.4f, {255, 190, 110, 255});
                flash_.resize(src[s]->size());
                flash_[i] = 1;
                audio.playAt("zap", at, 0.45f, rnd(0.9f, 1.2f), 14);
            } else if (s == 1) {
                next_[s][i] = 0.07f;
                live_.push_back({Smoke, at, {rnd(-0.12f, 0.12f), rnd(0.7f, 1.2f), rnd(-0.12f, 0.12f)}, 0, rnd(1.4f, 2.2f), rnd(0.10f, 0.16f), rnd(0, 6), {205, 212, 214, 46}});
            } else {
                next_[s][i] = rnd(0.7f, 2.2f);
                live_.push_back({Drop, at, {0, 0, 0}, 0, 3, 0.007f, 0, {170, 200, 210, 200}});
            }
        }
    }
    for (float& x : flash_) x = std::max(0.0f, x - dt * 9);
    for (P& p : live_) {
        p.age += dt;
        if (p.kind == Mote) p.vel = p.vel + Vector3{sinf(p.age * 2 + p.spin), 0.3f * cosf(p.age * 1.3f + p.spin), cosf(p.age * 1.7f + p.spin)} * (0.10f * dt);
        else if (p.kind == Smoke) { p.vel = p.vel * expf(-0.7f * dt); p.size += dt * 0.22f; }
        else p.vel.y -= (p.kind == Drop ? 9.8f : 7.5f) * dt;
        p.pos = p.pos + p.vel * dt;
        if (p.kind == Smoke || p.kind == Mote) continue;
        const float floor = std::max(-4.5f, w.cell(p.pos.x, p.pos.z).floor);
        if (p.pos.y > floor) continue;
        if (p.kind == Drop) {
            p.age = p.life;
            audio.playAt("drip", {p.pos.x, floor, p.pos.z}, 0.35f, rnd(0.85f, 1.2f), 12);
        } else { p.pos.y = floor + 0.004f; p.vel = {p.vel.x * 0.5f, -p.vel.y * 0.35f, p.vel.z * 0.5f}; }
    }
    live_.erase(std::remove_if(live_.begin(), live_.end(), [](const P& p) { return p.age >= p.life; }), live_.end());
}

void Particles::draw(Frame& f, const World& w, float time) {
    const Vector3 fw = Vector3Normalize(f.cam.target - f.cam.position), right = Vector3Normalize(Vector3CrossProduct(fw, {0, 1, 0})), up = Vector3CrossProduct(right, fw);
    auto quad = [&](Vector3 c, Vector3 x, Vector3 y, Color col, float power, bool glow, float soft) {
        const unsigned n = (unsigned)f.sprites.v.size();
        const Vector3 info = {power, glow ? 1.0f : 0.0f, soft};
        f.sprites.v.push_back({c - x - y, info, {0, 0}, col});
        f.sprites.v.push_back({c + x - y, info, {1, 0}, col});
        f.sprites.v.push_back({c + x + y, info, {1, 1}, col});
        f.sprites.v.push_back({c - x + y, info, {0, 1}, col});
        for (unsigned i : {0u, 1u, 2u, 0u, 2u, 3u}) f.sprites.i.push_back(n + i);
    };
    // غبار معلّق يملأ صندوقًا حول العين، ويعود من الجهة الأخرى إذا خرج
    const float box = 5;
    for (int k = 0; k < 420; k++) {
        const float a = k * 12.9898f, h1 = fmodf(fabsf(sinf(a) * 43758.5f), 1), h2 = fmodf(fabsf(sinf(a + 1.7f) * 43758.5f), 1), h3 = fmodf(fabsf(sinf(a + 3.1f) * 43758.5f), 1);
        Vector3 p = {h1 * box + time * 0.05f * (h2 - 0.4f) + 0.1f * sinf(time * 0.4f + k), h2 * box - time * 0.03f * h3, h3 * box + time * 0.05f * (h1 - 0.5f)};
        const Vector3 o = f.cam.position - Vector3{box / 2, box / 2, box / 2};
        auto wrap = [&](float x, float base) { return base + fmodf(fmodf(x - base, box) + box, box); };
        p = {wrap(p.x, o.x), wrap(p.y, o.y), wrap(p.z, o.z)};
        const float d = Vector3Distance(p, f.cam.position), s = 0.0016f + 0.0026f * h2;
        if (d < 0.35f || d > box / 2) continue;
        quad(p, right * s, up * s, {255, 246, 228, (unsigned char)(170 * smooth(0.35f, 0.7f, d) * (1 - d / (box / 2)))}, 1.5f, false, 0.02f);
    }
    auto wetRoom = [&](int r) { return r >= 0 && (r == w.yard || r == w.porch); };
    // المطر بلا ذاكرة: كل خيط له عمود يسقط فيه ويعود من أعلى الصندوق
    for (int k = 0; k < (int)(1500 * rain); k++) {
        const float a = k * 7.233f, h1 = fmodf(fabsf(sinf(a) * 43758.5f), 1), h2 = fmodf(fabsf(sinf(a + 1.7f) * 43758.5f), 1), h3 = fmodf(fabsf(sinf(a + 3.1f) * 43758.5f), 1);
        const float wide = k % 3 ? 11.0f : 5.0f, tall = 9, speed = 8.5f + 2.5f * h2;
        const Vector3 o = f.cam.position + fw * (wide * 0.38f) - Vector3{wide / 2, 0, wide / 2}, fall = {0.9f, -speed, 0.35f};
        auto wrap = [](float x, float base, float size) { return base + fmodf(fmodf(x - base, size) + size, size); };
        const float y = wrap(h3 * tall - time * speed, f.cam.position.y - 3.5f, tall);
        const Vector3 p = {wrap(h1 * wide + y * -0.09f, o.x, wide), y, wrap(h2 * wide * 7.7f, o.z, wide)};
        const float d = Vector3Distance(p, f.cam.position);
        if (p.y < 0.02f || d < 0.7f || !wetRoom(w.roomAt(p))) continue;
        const Vector3 dir = Vector3Normalize(fall), side = Vector3Normalize(Vector3CrossProduct(dir, fw));
        quad(p, side * (0.0016f + 0.00045f * d), dir * (0.10f + 0.07f * h1), {176, 192, 214, (unsigned char)(120 * smooth(0.7f, 1.6f, d))}, 2.4f + 9 * w.skyFlash, false, 0.02f);
    }
    // قطرات تنزلق على زجاج نافذة البيت
    if (w.pane >= 0 && w.lamps[w.pane].room == w.roomAt(f.cam.position)) {
        const Vector3 c = w.marks.at("pane");
        const float cold = 0.9f + 7 * w.skyFlash;
        for (int k = 0; k < 260; k++) {
            const float a = k * 5.177f, h1 = fmodf(fabsf(sinf(a) * 43758.5f), 1), h2 = fmodf(fabsf(sinf(a + 1.7f) * 43758.5f), 1), h3 = fmodf(fabsf(sinf(a + 3.1f) * 43758.5f), 1);
            const bool runs = k % 5 == 0;                              // أكثرها عالق، وبعضها ينزلق
            const float u = runs ? fmodf(h3 + time * (0.10f + 0.22f * h2), 1) : h3, size = runs ? 0.0030f : 0.0016f + 0.0022f * h2;
            const Vector3 p = c + Vector3{(h1 - 0.5f) * 1.80f + (runs ? 0.012f * sinf(u * 17 + a) : 0), 0.62f - u * 1.24f, 0.006f};
            quad(p, {size, 0, 0}, {0, runs ? size * 7 : size * 1.25f, 0}, {176, 194, 214, (unsigned char)(runs ? 95 : 120)}, cold, false, 0.001f);
        }
    }
    // رذاذ ارتطام القطرات بالأرض
    for (int k = 0; k < (int)(420 * rain); k++) {
        const float life = 0.22f, clock = time / life + k * 0.377f, u = clock - floorf(clock), s = floorf(clock) * 3.17f + k * 11.3f;
        const float h1 = fmodf(fabsf(sinf(s) * 43758.5f), 1), h2 = fmodf(fabsf(sinf(s + 2.1f) * 43758.5f), 1);
        const Vector3 p = {f.cam.position.x + fw.x * 4 + (h1 - 0.5f) * 11, 0.012f + 0.05f * u, f.cam.position.z + fw.z * 4 + (h2 - 0.5f) * 11};
        if (!wetRoom(w.roomAt(p))) continue;
        quad(p, right * (0.012f + 0.035f * u), Vector3{0, 0.006f + 0.028f * u * (1 - u) * 4, 0}, {190, 205, 225, (unsigned char)(120 * (1 - u))}, 2.2f + 8 * w.skyFlash, false, 0.01f);
    }
    for (const P& p : live_) {
        const float t = p.age / p.life;
        if (p.kind == Smoke) {
            const float a = p.spin + p.age * 0.4f, s = p.size;
            Color c = p.color;
            c.a = (unsigned char)(c.a * smooth(0, 0.15f, t) * (1 - t));
            quad(p.pos, right * (cosf(a) * s) + up * (sinf(a) * s), up * (cosf(a) * s) - right * (sinf(a) * s), c, 1, false, 0.25f);
        } else if (p.kind == Mote) {
            quad(p.pos, right * p.size, up * p.size, p.color, 3.2f * sinf(PI * t), true, 0.03f);
        } else {
            // الشرر خط يمتد مع سرعته
            const float speed = Vector3Length(p.vel);
            const Vector3 dir = speed > 0.01f ? p.vel / speed : up, side = Vector3Normalize(Vector3CrossProduct(dir, fw));
            const float len = p.size + speed * (p.kind == Drop ? 0.008f : 0.012f);
            if (p.kind == Drop) quad(p.pos, side * p.size * 0.6f, dir * len, p.color, 1.6f, false, 0.01f);
            else quad(p.pos, side * p.size, dir * len, p.color, 26 * (1 - t) * (1 - t), true, 0.02f);
        }
    }
    for (size_t i = 0; i < flash_.size() && i < w.sparks.size(); i++) if (flash_[i] > 0.02f) {
        Lamp l;
        l.pos = w.sparks[i] - Vector3{0, 0.15f, 0};
        l.color = {1, 0.72f, 0.42f};
        l.power = 9 * flash_[i];
        l.range = 6;
        f.extra.push_back(l);
    }
    // قوس كهربائي متعرج يتغير كل لحظة
    for (const Arc& a : arcs_) {
        const int n = std::max(4, (int)(Vector3Distance(a.a, a.b) * 9));
        for (int strand = 0; strand < 2; strand++) {
            Vector3 last = a.a;
            for (int k = 1; k <= n; k++) {
                const float t = (float)k / n, amp = 0.09f * sinf(PI * t) + 0.004f;
                const Vector3 p = Vector3Lerp(a.a, a.b, t) + (k == n ? Vector3{0, 0, 0} : Vector3{rnd(-1, 1), rnd(-1, 1), rnd(-1, 1)} * amp), d = p - last;
                const Vector3 side = Vector3Normalize(Vector3CrossProduct(d, fw));
                quad((p + last) * 0.5f, side * (0.012f * a.power), d * 0.62f, {120, 190, 255, 255}, 30 * a.power, true, 0.02f);
                last = p;
            }
        }
    }
    arcs_.clear();
}

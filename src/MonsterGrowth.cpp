// ما ينبت على الوحش في كل جناح: صفات من مخلوقات فصله فوق الجسد نفسه.
// إطار الفقرة: +Y نحو الرأس، و+Z نحو الظهر، و+X جانبه.
#include <algorithm>
#include <cmath>
#include <functional>
#include "Monster.h"
#include "Sculptor.h"

namespace {
const float kR[9] = {0.33f, 0.375f, 0.375f, 0.35f, 0.315f, 0.28f, 0.255f, 0.20f, 0.12f};
struct Dice {
    std::mt19937 r;
    float operator()(float a, float b) { return std::uniform_real_distribution<float>(a, b)(r); }
};
Vector3 skin(int seg, float angle, float along, float k = 0.95f) { return {sinf(angle) * kR[seg] * k, along, cosf(angle) * kR[seg] * k}; }
Vector3 away(float angle) { return {sinf(angle), 0, cosf(angle)}; }
Material3 slick(Vector3 c, float glow, float rough = 0.28f) { Material3 m = matte(c, rough); m.emissive = c * glow; m.twoSided = true; m.rim = 0.4f; return m; }
}  // namespace

void Monster::addGrowth(int seg, const Geo& g, int mat, float sway, Vector3 pivot) {
    Growth n;
    n.seg = seg; n.mat = mat; n.sway = sway; n.pivot = pivot; n.phase = (float)growth_.size() * 1.7f;
    n.mesh = std::make_unique<Mesh3>();
    n.mesh->upload(g);
    growth_.push_back(std::move(n));
}

void Monster::grow(int wing) {
    for (Growth& g : growth_) g.mesh->unload();
    growth_.clear();
    Dice u{std::mt19937(wing * 97)};
    if (wing == 3) {
        // عناقيد بكتيريا كروية، وأهداب صلبة، وأسواط حلزونية في مؤخرته، وفيروسات آكلة عالقة بظهره
        growMat_[0] = slick({0.36f, 0.14f, 0.66f}, 0.22f);
        growMat_[1] = slick({0.66f, 0.72f, 0.60f}, 0.05f, 0.5f);
        growMat_[2] = slick({0.16f, 0.62f, 0.74f}, 0.55f);
        for (int k = 1; k < 8; k++) {
            std::vector<Vector4> b;
            for (int c = 0; c < 3; c++) {
                const float a = u(-1.2f, 1.2f), y = u(-0.10f, 0.10f);
                const Vector3 o = skin(k, a, y, 1.02f), n = away(a);
                for (int j = 0; j < 9; j++) { const float s = u(0.024f, 0.046f); b.push_back({o.x + u(-0.07f, 0.07f) + n.x * u(0, 0.06f), o.y + u(-0.07f, 0.07f), o.z + u(-0.05f, 0.05f) + n.z * u(0, 0.06f), s}); }
            }
            addGrowth(k, balls(b), 0);
            Geo p;
            for (int j = 0; j < 34; j++) { const float a = u(-2.0f, 2.0f); const Vector3 o = skin(k, a, u(-0.12f, 0.12f)), n = Vector3Normalize(away(a) + Vector3{u(-0.2f, 0.2f), u(-0.3f, 0.1f), u(-0.2f, 0.2f)}); p.cylinder(o, o + n * u(0.20f, 0.34f), 0.0065f, 0.0022f, 5); }
            addGrowth(k, p, 1, 0.04f);
        }
        for (int j = 0; j < 6; j++) {
            const float a = j * PI / 3;
            std::vector<Vector3> q;
            for (int i = 0; i <= 60; i++) { const float t = i / 60.0f, h = t * 22 + j, r = 0.055f * sat(t * 5); q.push_back({sinf(a) * (0.05f + 0.34f * t) + cosf(h) * r, -0.05f - 1.25f * t, cosf(a) * (0.05f + 0.34f * t) + sinf(h) * r}); }
            Geo g;
            g.tube(q, 0.011f, 7);
            addGrowth(8, g, 1, 0.30f);
        }
        for (int j = 0; j < 5; j++) {
            const int k = 1 + j;
            const float a = j % 2 ? 0.45f : -0.5f;
            const Vector3 o = skin(k, a, 0, 1.0f), n = away(a);
            Geo g;
            g.cylinder(o + n * 0.05f, o + n * 0.19f, 0.017f, 0.017f, 10);
            for (int i = 0; i < 6; i++) { const float b = i * PI / 3; const Vector3 d = Vector3{cosf(a), 0, -sinf(a)} * cosf(b) + Vector3{0, 1, 0} * sinf(b); g.tube({o + n * 0.055f, o + n * 0.12f + d * 0.09f, o - n * 0.01f + d * 0.15f}, 0.0055f, 6); }
            for (int i = 0; i < 42; i++) { const float y = 1 - 2 * (i + 0.5f) / 42, r = sqrtf(1 - y * y), b = i * 2.39996f; g.sphere(o + n * 0.255f + Vector3{cosf(b) * r, y, sinf(b) * r} * 0.062f, 0.0175f, 8, 6); }
            addGrowth(k, g, 2, 0.05f);
        }
        Geo crown;      // أهداب حول الرأس
        for (int j = 0; j < 40; j++) { const float a = u(-1.9f, 1.9f), t = u(0.0f, 0.3f); const Vector3 n = Vector3Normalize({sinf(a), cosf(a), t}); crown.cylinder(n * 0.40f, n * u(0.56f, 0.70f), 0.0065f, 0.002f, 5); }
        addGrowth(-1, crown, 1, 0.03f);
    }
    if (wing == 8) {
        // درع كايتين كامل: صفائح متراكبة، وكلابان، وذيل عقرب، وعيون مركبة، وقرون استشعار، وأجنحة شفافة
        growMat_[0] = slick({0.115f, 0.060f, 0.030f}, 0.0f, 0.20f);
        growMat_[1] = slick({0.44f, 0.13f, 0.04f}, 0.0f, 0.18f);
        growMat_[2] = slick({0.95f, 0.34f, 0.06f}, 0.55f, 0.10f);
        growMat_[3] = slick({0.62f, 0.48f, 0.28f}, 0.05f, 0.12f);
        for (int k = 0; k < 9; k++) {
            Geo plate, spike;
            const float rr = kR[k] * 1.13f;
            auto at = [&](float a, float v) { const float r = rr * (1.0f + 0.13f * (1 - v)) + 0.012f * cosf(a * 6); return Vector3{sinf(a) * r, -0.17f + 0.33f * v, cosf(a) * r}; };
            for (int i = 0; i < 22; i++) { const float a = -1.95f + 3.9f * i / 22, b = -1.95f + 3.9f * (i + 1) / 22; for (int j = 0; j < 3; j++) plate.quad(at(a, j / 3.0f), at(b, j / 3.0f), at(b, (j + 1) / 3.0f), at(a, (j + 1) / 3.0f), {1, 1}); }
            std::vector<Vector3> rim;
            for (int i = 0; i <= 26; i++) rim.push_back(at(-1.95f + 3.9f * i / 26, 0));
            plate.tube(rim, 0.017f, 7);
            for (int i = 0; i < 7; i++) { const float a = -1.5f + 0.5f * i; const Vector3 o = at(a, 0.12f); spike.cylinder(o, o + away(a) * u(0.10f, 0.20f) + Vector3{0, -0.10f, 0}, 0.024f, 0.001f, 8); }
            addGrowth(k, plate, 0);
            addGrowth(k, spike, 1);
        }
        for (float q : {-1.0f, 1.0f}) {      // كلابان أمام الصدر
            Geo arm, claw;
            const Vector3 a = {q * 0.30f, 0.02f, -0.10f}, b = {q * 0.74f, 0.26f, 0.02f}, c = {q * 0.62f, 0.74f, -0.16f};
            arm.cylinder(a, b, 0.085f, 0.070f, 14); arm.sphere(b, 0.092f, 14, 10); arm.cylinder(b, c, 0.076f, 0.066f, 14); arm.sphere(c, 0.086f, 14, 10); arm.sphere(a, 0.10f, 14, 10);
            for (int i = 1; i < 5; i++) { const Vector3 o = Vector3Lerp(b, c, i / 5.0f); arm.cylinder(o, o + Vector3{q * 0.12f, 0, 0.03f}, 0.022f, 0.001f, 7); }
            auto f = [q, c](Vector3 p) {
                p = p - c; p.x *= q;
                float d = sdf::ellipsoid(p, {-0.03f, 0.19f, -0.02f}, {0.150f, 0.225f, 0.095f});
                d = sdf::smin(d, sdf::capsule(p, {0.05f, 0.34f, -0.02f}, {0.09f, 0.52f, -0.03f}, 0.072f, 0.056f), 0.05f); d = sdf::smin(d, sdf::capsule(p, {0.09f, 0.52f, -0.03f}, {-0.04f, 0.72f, -0.04f}, 0.056f, 0.008f), 0.02f);
                d = sdf::smin(d, sdf::capsule(p, {-0.12f, 0.32f, -0.02f}, {-0.21f, 0.46f, -0.03f}, 0.052f, 0.042f), 0.03f); d = sdf::smin(d, sdf::capsule(p, {-0.21f, 0.46f, -0.03f}, {-0.12f, 0.66f, -0.04f}, 0.042f, 0.007f), 0.02f);
                return d + 0.010f * noise(p * 14) + 0.006f * sinf(p.y * 90) * (p.y > 0.36f ? 1.0f : 0.0f);
            };
            claw.add(sdf::mesh(f, c + Vector3{-0.34f, -0.08f, -0.16f}, c + Vector3{0.34f, 0.80f, 0.12f}, 0.020f), MatrixIdentity());
            addGrowth(1, arm, 0, 0.05f, a);
            addGrowth(1, claw, 1, 0.05f, a);
        }
        {                                    // ذيل عقرب يلتف فوق الظهر
            Geo tail, sting, bulb;
            Vector3 last = {0, -0.05f, 0};
            for (int i = 0; i < 9; i++) { const float t = i / 8.0f, a = -0.5f + t * 3.0f, r = 0.118f - 0.045f * t; const Vector3 p = {0, -0.12f - 0.62f * sinf(std::min(PI * 0.5f, t * 1.9f)) + 1.05f * std::max(0.0f, t - 0.55f), 0.10f + 1.25f * (1 - cosf(std::max(0.0f, a) * 0.55f)) + 0.10f * t}; tail.sphere(p, r, 16, 12); tail.cylinder(last, p, r * 0.7f, r * 0.7f, 12); for (float q : {-1.0f, 1.0f}) tail.cylinder(p, p + Vector3{q * r * 1.5f, -0.05f, 0.05f}, r * 0.22f, 0.001f, 6); last = p; }
            bulb.sphere(last + Vector3{0, 0.10f, 0.02f}, 0.105f, 18, 12);
            sting.tube({last + Vector3{0, 0.18f, 0.03f}, last + Vector3{0, 0.30f, 0.02f}, last + Vector3{0, 0.40f, -0.05f}, last + Vector3{0, 0.44f, -0.16f}}, 0.022f, 8);
            sting.cylinder(last + Vector3{0, 0.44f, -0.16f}, last + Vector3{0, 0.43f, -0.28f}, 0.022f, 0.001f, 8);
            addGrowth(8, tail, 0, 0.10f); addGrowth(8, bulb, 2, 0.10f); addGrowth(8, sting, 1, 0.10f);
        }
        for (float q : {-1.0f, 1.0f}) {
            Geo eye, horn, jaw, wing;        // عين مركبة من سطوح، وقرن استشعار، وفقيم
            const Vector3 o = {q * 0.215f, 0.150f, -0.10f};
            for (int i = 0; i < 150; i++) { const float y = 1 - 2 * (i + 0.5f) / 150, r = sqrtf(1 - y * y), a = i * 2.39996f; const Vector3 n = {cosf(a) * r, y, sinf(a) * r}; if (n.x * q < -0.3f) continue; const Vector3 p = o + Vector3{n.x * 0.085f, n.y * 0.120f, n.z * 0.105f}; eye.cylinder(p - n * 0.02f, p + n * 0.006f, 0.0125f, 0.0085f, 6); }
            std::vector<Vector3> h;
            for (int i = 0; i <= 22; i++) { const float t = i / 22.0f; h.push_back({q * (0.09f + 0.42f * t), 0.24f + 0.58f * sinf(t * 2.0f), -0.10f - 0.40f * t}); }
            horn.tube(h, 0.012f, 7);
            for (int i = 2; i < 22; i += 2) horn.sphere(h[i], 0.019f, 8, 6);
            jaw.tube({{q * 0.27f, -0.06f, -0.12f}, {q * 0.40f, -0.18f, -0.28f}, {q * 0.30f, -0.32f, -0.42f}, {q * 0.12f, -0.36f, -0.46f}}, 0.040f, 10);
            for (int i = 0; i < 4; i++) jaw.cylinder({q * (0.36f - i * 0.06f), -0.24f - i * 0.03f, -0.34f - i * 0.03f}, {q * (0.26f - i * 0.05f), -0.20f - i * 0.03f, -0.36f - i * 0.03f}, 0.020f, 0.001f, 7);
            addGrowth(-1, eye, 2);
            addGrowth(-1, horn, 0, 0.10f, {q * 0.09f, 0.24f, -0.10f});
            addGrowth(-1, jaw, 1, 0.05f, {q * 0.27f, -0.06f, -0.12f});
            const Vector3 root = skin(2, q * 0.35f, 0.05f, 1.15f);
            std::vector<Vector3> edge;
            for (int i = 0; i <= 14; i++) { const float t = i / 14.0f, a = -0.15f + t * 0.62f; edge.push_back(root + Vector3{q * sinf(a) * 1.15f * (0.75f + 0.25f * sinf(t * 3)), -cosf(a) * 1.35f * (0.80f + 0.20f * sinf(t * PI)), 0.14f + 0.22f * t}); }
            for (int i = 0; i <= 14; i += 2) wing.tube({root, Vector3Lerp(root, edge[i], 0.5f) + Vector3{0, 0, 0.03f}, edge[i]}, 0.0060f, 5);
            for (int i = 0; i < 14; i++) { wing.cylinder(edge[i], edge[i + 1], 0.0065f, 0.0065f, 5); for (float t : {0.35f, 0.6f, 0.82f}) wing.cylinder(Vector3Lerp(root, edge[i], t), Vector3Lerp(root, edge[i + 1], t + (i % 2 ? 0.05f : -0.05f)), 0.0035f, 0.0035f, 4); }
            addGrowth(2, wing, 3, 0.07f, root);
        }
    }
    if (wing == 7) {
        // صدفة حلزونية تغطي ظهره، وحلقات دودة عليها هلب، وأذرع بممصات، ومخاط يتدلى
        growMat_[0] = slick({0.74f, 0.60f, 0.44f}, 0.02f, 0.45f);
        growMat_[1] = slick({0.70f, 0.30f, 0.32f}, 0.04f, 0.10f);
        growMat_[2] = slick({0.92f, 0.74f, 0.66f}, 0.05f, 0.25f);
        growMat_[3] = slick({0.12f, 0.08f, 0.06f}, 0.0f, 0.5f);
        {
            std::vector<Vector4> s;      // لفات الصدفة تضيق نحو المركز
            const Vector3 o = skin(3, 0, 0, 1.0f) + Vector3{0, 0.30f, 0};
            for (int i = 0; i < 46; i++) { const float t = i / 45.0f, a = t * 5.4f * PI, r = 0.42f * expf(-1.55f * t); s.push_back({o.x + 0.24f * t * (1 - 0.3f * t), o.y - cosf(a) * r + 0.02f, o.z + sinf(a) * r, 0.165f * expf(-1.35f * t)}); }
            addGrowth(3, sdf::mesh([s](Vector3 p) { float d = 9; for (size_t i = 0; i < s.size(); i++) d = sdf::smin(d, Vector3Distance(p, {s[i].x, s[i].y, s[i].z}) - s[i].w * (1 + 0.07f * sinf(i * 3.14159f)), 0.006f); return d + noise(p * 40) * 0.004f; }, o - Vector3{0.45f, 0.75f, 0.75f}, o + Vector3{0.75f, 0.75f, 0.75f}, 0.024f), 0);
        }
        for (int k = 0; k < 9; k++) {
            for (float dz : {-0.10f, 0.0f, 0.10f}) { Geo ring; std::vector<Vector3> q; for (int i = 0; i <= 30; i++) { const float a = -2.7f + 5.4f * i / 30; q.push_back(skin(k, a, dz, 1.0f)); } ring.tube(q, 0.042f, 8); addGrowth(k, ring, 1); }
            Geo hair;
            for (int j = 0; j < 26; j++) { const float a = u(-2.4f, 2.4f); const Vector3 o = skin(k, a, u(-0.14f, 0.14f), 1.0f); hair.cylinder(o, o + away(a) * u(0.10f, 0.22f) + Vector3{0, 0, u(-0.05f, 0.05f)}, 0.0075f, 0.0012f, 5); }
            addGrowth(k, hair, 3);
        }
        for (int j = 0; j < 8; j++) {        // أذرع أخطبوط
            const int k = 1 + j % 7;
            const float a = (j % 2 ? 1 : -1) * u(1.3f, 2.0f), len = u(0.7f, 1.05f);
            const Vector3 o = skin(k, a, 0, 0.9f), n = away(a);
            Geo arm, cups;
            Vector3 last = o;
            for (int i = 1; i <= 22; i++) {
                const float s = i / 22.0f, r = 0.062f * (1 - 0.86f * s);
                const Vector3 p = o + n * (0.34f * sinf(s * 2.6f)) + Vector3{0.05f * sinf(s * 8 + j), -len * s * (0.45f + 0.45f * s), 0.10f * sinf(s * 6 + j * 1.7f)};
                arm.cylinder(last, p, r + 0.003f, r, 10); arm.sphere(p, r, 10, 6);
                if (i % 2) for (float sd : {-1.0f, 1.0f}) cups.sphere(p + n * (r * 0.75f) + Vector3{0, 0, sd * r * 0.5f}, r * 0.36f, 8, 6);
                last = p;
            }
            addGrowth(k, arm, 1, 0.12f);
            addGrowth(k, cups, 2, 0.12f);
        }
        std::vector<Vector4> drops;          // مخاط
        Geo mucus;
        for (int j = 0; j < 12; j++) { const float a = -1.3f + 2.6f * j / 11, l = u(0.12f, 0.38f); const Vector3 p = {sinf(a) * 0.33f, -cosf(a) * 0.30f, -0.12f}; mucus.cylinder(p, p + Vector3{0, -l, 0}, 0.010f, 0.003f, 6); drops.push_back({p.x, p.y - l, p.z, 0.014f}); }
        addGrowth(-1, mucus, 2, 0.03f);
        addGrowth(-1, balls(drops), 2, 0.03f);
    }
    if (wing == 6) {
        // لوامس لاسعة من جانبيه وتحت فكه، وفوهات إسفنج، ومرجان على ظهره، وحلقات تقسيم
        growMat_[0] = slick({0.95f, 0.42f, 0.52f}, 0.12f, 0.35f);
        growMat_[1] = slick({0.42f, 0.34f, 0.78f}, 0.07f, 0.12f);
        growMat_[2] = slick({0.20f, 0.62f, 1.0f}, 0.55f);
        growMat_[3] = slick({0.82f, 0.62f, 0.30f}, 0.03f, 0.8f);
        for (int k = 0; k < 9; k++) {
            Geo ring;      // حلقة عند كل فقرة
            std::vector<Vector3> q;
            for (int i = 0; i <= 28; i++) { const float a = -2.4f + 4.8f * i / 28; q.push_back(skin(k, a, -0.02f + 0.012f * sinf(i * 1.3f), 1.0f)); }
            ring.tube(q, 0.024f, 8);
            addGrowth(k, ring, 0);
            Geo t;
            std::vector<Vector4> tips;
            for (int j = 0; j < 8; j++) {
                const float side = j % 2 ? 1.0f : -1.0f, a = side * u(1.2f, 2.1f), len = u(0.30f, 0.75f);
                const Vector3 o = skin(k, a, u(-0.12f, 0.12f), 0.92f), n = away(a);
                std::vector<Vector3> p;
                for (int i = 0; i <= 14; i++) { const float s = i / 14.0f; p.push_back(o + n * (0.22f * sinf(s * 1.6f)) + Vector3{0.03f * sinf(s * 9 + j), 0.05f * sinf(s * 7 + j * 2), -len * s * s}); }
                t.tube(p, 0.0085f, 6);
                tips.push_back({p.back().x, p.back().y, p.back().z, 0.019f});
            }
            addGrowth(k, t, 1, 0.16f);
            addGrowth(k, balls(tips), 2, 0.16f);
        }
        for (int j = 0; j < 11; j++) {       // أنابيب إسفنج
            const int k = 1 + j % 7;
            const float a = u(-0.9f, 0.9f), h = u(0.10f, 0.26f), r = u(0.035f, 0.07f);
            const Vector3 o = skin(k, a, u(-0.1f, 0.1f), 0.9f), n = Vector3Normalize(away(a) + Vector3{0, u(-0.3f, 0.3f), 0});
            addGrowth(k, sdf::mesh([&](Vector3 p) { float d = capsule(p, o, o + n * h, r * 1.05f, r * 0.8f); d = sdf::smax(d, r * 0.5f - Vector3Distance(p, o + n * (h + r * 0.75f)), 0.015f); return d + noise(p * 55) * 0.008f; }, o - Vector3{0.34f, 0.34f, 0.34f}, o + Vector3{0.34f, 0.34f, 0.34f}, 0.016f), 3);
        }
        for (int j = 0; j < 8; j++) {        // مرجان متفرع
            const int k = 1 + (j * 3) % 7;
            const float a = u(-0.7f, 0.7f);
            Geo g;
            std::function<void(Vector3, Vector3, float, float, int)> twig = [&](Vector3 p, Vector3 d, float len, float r, int depth) { const Vector3 e = p + d * len; g.cylinder(p, e, r, r * 0.8f, 8); g.sphere(e, r * 0.86f, 8, 6); if (depth) for (int i = 0; i < 3; i++) twig(e, Vector3Normalize(d + Vector3{u(-0.8f, 0.8f), u(-0.8f, 0.8f), u(-0.2f, 0.6f)}), len * 0.75f, r * 0.76f, depth - 1); };
            twig(skin(k, a, 0, 0.9f), away(a), 0.10f, 0.020f, 2);
            addGrowth(k, g, 0);
        }
        Geo beard;
        std::vector<Vector4> bt;
        for (int j = 0; j < 14; j++) { const float a = -1.5f + 3.0f * j / 13; std::vector<Vector3> p; for (int i = 0; i <= 12; i++) { const float s = i / 12.0f; p.push_back({sinf(a) * (0.34f + 0.05f * s) + 0.02f * sinf(s * 9 + j), -cosf(a) * 0.30f - 0.42f * s * u(0.9f, 1.0f), -0.10f + 0.03f * cosf(s * 8 + j)}); } beard.tube(p, 0.0085f, 6); bt.push_back({p.back().x, p.back().y, p.back().z, 0.018f}); }
        addGrowth(-1, beard, 1, 0.05f);
        addGrowth(-1, balls(bt), 2, 0.05f);
    }
    if (wing == 5) {
        // فطر رفّي على ظهره، ومشروم صغير، وغزل أبيض يلف جسده، وأكياس أبواغ متوهجة
        growMat_[0] = slick({0.50f, 0.22f, 0.09f}, 0.04f, 0.35f);
        growMat_[1] = slick({0.80f, 0.74f, 0.60f}, 0.05f, 0.7f);
        growMat_[2] = slick({1.0f, 0.52f, 0.12f}, 0.9f);
        growMat_[3] = slick({0.70f, 0.60f, 0.42f}, 0.03f, 0.6f);
        for (int k = 0; k < 9; k++) {
            Geo web;
            for (int j = 0; j < 16; j++) {
                std::vector<Vector3> q;
                const float a0 = u(-2.2f, 2.2f), da = u(-0.9f, 0.9f), y0 = u(-0.15f, 0.0f), dy = u(0.08f, 0.24f);
                for (int i = 0; i <= 9; i++) { const float t = i / 9.0f; q.push_back(skin(k, a0 + da * t + 0.10f * sinf(t * 13 + j), y0 + dy * t, 1.0f + 0.03f * sinf(t * 9))); }
                web.tube(q, u(0.0035f, 0.0085f), 5);
            }
            addGrowth(k, web, 1);
        }
        for (int j = 0; j < 15; j++) {       // أرفف
            const int k = 1 + j % 7;
            const float a = (j % 2 ? 1 : -1) * u(0.35f, 1.25f), r = u(0.09f, 0.19f), y = u(-0.12f, 0.12f);
            const Vector3 o = skin(k, a, y, 0.92f), n = away(a), s = {n.z, 0, -n.x};
            Geo g, rim;
            std::vector<Vector3> edge;
            const int c = 14;
            for (int i = 0; i < c; i++) {
                const float b0 = PI * i / c, b1 = PI * (i + 1) / c;
                auto at = [&](float b, float q, float up) { return o + s * (cosf(b) * r * q) + n * (sinf(b) * r * 1.25f * q) + Vector3{0, up, 0}; };
                g.quad(at(b0, 0.05f, 0.035f), at(b0, 1, 0), at(b1, 1, 0), at(b1, 0.05f, 0.035f), {1, 1});
                rim.quad(at(b0, 1, 0), at(b0, 0.05f, -0.03f), at(b1, 0.05f, -0.03f), at(b1, 1, 0), {1, 1});
                edge.push_back(at(b0, 1, 0));
            }
            edge.push_back(o - s * r);
            rim.tube(edge, 0.010f, 6);
            addGrowth(k, g, 0);
            addGrowth(k, rim, 3);
        }
        for (int j = 0; j < 9; j++) {        // مشروم منتصب
            const int k = 1 + j % 6;
            const float a = u(-0.5f, 0.5f), h = u(0.12f, 0.30f), r = u(0.045f, 0.10f);
            const Vector3 o = skin(k, a, u(-0.1f, 0.1f), 0.93f), n = Vector3Normalize(away(a) + Vector3{0, u(-0.25f, 0.25f), 0}), t = o + n * h;
            Geo st, cp;
            st.cylinder(o, t, r * 0.24f, r * 0.17f, 8);
            for (int i = 0; i < 6; i++) { const float q0 = i / 6.0f, q1 = (i + 1) / 6.0f; cp.cylinder(t + n * (r * 0.75f * sinf(q0 * PI / 2) - r * 0.1f), t + n * (r * 0.75f * sinf(q1 * PI / 2) - r * 0.1f), r * cosf(q0 * PI / 2), r * cosf(q1 * PI / 2), 16, i == 0); }
            addGrowth(k, st, 1, 0.05f, o);
            addGrowth(k, cp, 0, 0.05f, o);
        }
        for (int k = 0; k < 9; k++) {        // أكياس أبواغ
            std::vector<Vector4> b;
            for (int j = 0; j < 9; j++) { const float a = u(-1.5f, 1.5f); const Vector3 o = skin(k, a, u(-0.12f, 0.12f), 1.02f); b.push_back({o.x, o.y, o.z, u(0.010f, 0.026f)}); }
            addGrowth(k, balls(b), 2);
        }
        Geo crown;
        for (int j = 0; j < 7; j++) {        // قبعات حول الرأس
            const float a = -1.2f + j * 0.4f, r = u(0.06f, 0.11f);
            const Vector3 n = Vector3Normalize({sinf(a), cosf(a), -0.25f}), o = n * 0.36f, t = n * u(0.48f, 0.60f);
            crown.cylinder(o, t, 0.018f, 0.013f, 8);
            for (int i = 0; i < 6; i++) { const float q0 = i / 6.0f, q1 = (i + 1) / 6.0f; crown.cylinder(t + n * (r * 0.7f * sinf(q0 * PI / 2)), t + n * (r * 0.7f * sinf(q1 * PI / 2)), r * cosf(q0 * PI / 2), r * cosf(q1 * PI / 2), 16, i == 0); }
        }
        addGrowth(-1, crown, 0, 0.02f);
    }
    if (wing == 4) {
        // أقدام كاذبة هلامية، وأهداب على جانبيه، وبقع عينية تتوهج، وسوطان عند الذيل
        growMat_[0] = slick({0.20f, 0.42f, 0.34f}, 0.10f, 0.12f);
        growMat_[1] = slick({0.40f, 0.62f, 0.50f}, 0.10f, 0.4f);
        growMat_[2] = slick({0.10f, 0.85f, 0.75f}, 1.5f);
        growMat_[3] = slick({0.90f, 0.20f, 0.08f}, 1.0f);
        for (int k = 0; k < 9; k++) {
            Geo c;
            for (int j = 0; j < 70; j++) {
                const float side = j % 2 ? 1.0f : -1.0f, a = side * u(1.0f, 1.9f), y = -0.13f + 0.26f * (j / 70.0f);
                const Vector3 o = skin(k, a, y), n = away(a);
                c.tube({o, o + n * 0.09f + Vector3{0, 0.02f, 0}, o + n * 0.17f + Vector3{0, -0.03f + 0.03f * sinf(j * 0.6f), 0}}, 0.0045f, 4);
            }
            addGrowth(k, c, 1, 0.10f);
            std::vector<Vector4> dots;
            for (int j = 0; j < 10; j++) { const float a = u(-1.3f, 1.3f); const Vector3 o = skin(k, a, u(-0.12f, 0.12f), 1.04f); dots.push_back({o.x, o.y, o.z, u(0.008f, 0.022f)}); }
            addGrowth(k, balls(dots), 2);
        }
        for (int j = 0; j < 9; j++) {
            const int k = 1 + j % 6;
            const float a = u(-1.0f, 1.0f), len = u(0.24f, 0.46f);
            const Vector3 o = skin(k, a, u(-0.1f, 0.1f), 0.85f), n = Vector3Normalize(away(a) + Vector3{u(-0.4f, 0.4f), u(-0.5f, 0.3f), 0});
            Geo g = sdf::mesh([&](Vector3 p) { float d = capsule(p, o, o + n * len * 0.6f, 0.095f, 0.055f); d = sdf::smin(d, capsule(p, o + n * len * 0.6f, o + n * len + Vector3{0.06f, 0.05f, 0}, 0.055f, 0.026f), 0.04f); return d + noise(p * 17) * 0.008f; }, o - Vector3{0.6f, 0.6f, 0.6f}, o + Vector3{0.6f, 0.6f, 0.6f}, 0.024f);
            addGrowth(k, g, 0, 0.16f, o);
        }
        for (int j = 0; j < 2; j++) {
            std::vector<Vector3> q;
            for (int i = 0; i <= 40; i++) { const float t = i / 40.0f; q.push_back({(j ? 0.5f : -0.5f) * t * t + 0.10f * sinf(t * 12 + j * 2) * t, -0.05f - 1.5f * t, 0.05f + 0.35f * t + 0.10f * cosf(t * 11) * t}); }
            Geo g;
            g.tube(q, 0.017f, 8);
            addGrowth(8, g, 1, 0.28f);
        }
        addGrowth(-1, balls({{-0.30f, 0.33f, -0.14f, 0.055f}, {0.31f, 0.32f, -0.13f, 0.050f}, {0.02f, 0.44f, -0.06f, 0.042f}}), 3);
    }
}

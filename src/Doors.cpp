// أشكال الأبواب وحركاتها. كل نوع له مجسمه وطريقة فتحه، فلا يتكرر باب في الجناح.
#include <cmath>
#include <functional>
#include "World.h"

namespace {
// أجزاء الباب في إحداثياته: X على عرضه، وZ خارج منه، والأرض عند Y=0
enum Kind { Fixed, LeafA, LeafB, Wheel, LeafC, LeafD, Many = 10 };   // من Many: قطع كثيرة لكل واحدة حركتها

struct Parts {
    std::map<std::pair<int, int>, Geo> geo;
    Geo& at(int kind, int mat) { return geo[{kind, mat}]; }

    void frame(float w, float h, float t, float depth, int mat) {
        Geo& g = at(Fixed, mat);
        g.box({-w / 2 - t / 2 + 0.03f, h / 2, 0}, {t, h, depth}, 0.012f);
        g.box({w / 2 + t / 2 - 0.03f, h / 2, 0}, {t, h, depth}, 0.012f);
        g.box({0, h - t / 2 + 0.03f, 0}, {w + t, t, depth}, 0.012f);
    }
    void rivets(int kind, int mat, float x0, float x1, float y0, float y1, float z, float step) {
        Geo& g = at(kind, mat);
        auto one = [&](float x, float y) { for (float s : {-1.0f, 1.0f}) g.cylinder({x, y, s * z}, {x, y, s * (z + 0.012f)}, 0.016f, 0.010f, 8); };
        for (float x = x0; x <= x1 + 0.01f; x += step) { one(x, y0); one(x, y1); }
        for (float y = y0 + step; y < y1 - 0.05f; y += step) { one(x0, y); one(x1, y); }
    }
    // خطوط تحذير مائلة على شريط أفقي
    void stripes(int kind, float x0, float x1, float y, float height, float z) {
        const float step = 0.16f;
        for (int k = 0; x0 + k * step < x1; k++) {
            Geo& g = at(kind, k % 2 ? M_BLACK : M_YELLOW);
            const float a = x0 + k * step, b = std::min(x1, a + step), s = 0.08f;
            for (float d : {-1.0f, 1.0f}) {
                const Vector3 p[4] = {{a, y, d * z}, {b, y, d * z}, {std::min(x1, b + s), y + height, d * z}, {std::min(x1, a + s), y + height, d * z}};
                if (d > 0) g.quad(p[0], p[1], p[2], p[3], {step, height}); else g.quad(p[1], p[0], p[3], p[2], {step, height});
            }
        }
    }
    void handle(int kind, float x, float y, float z, float dir, int mat) {
        Geo& g = at(kind, mat);
        for (float s : {-1.0f, 1.0f}) {
            g.cylinder({x, y, s * (z - 0.01f)}, {x, y, s * (z + 0.05f)}, 0.013f, 0.013f, 10);
            g.tube({{x, y, s * (z + 0.05f)}, {x + dir * 0.03f, y, s * (z + 0.055f)}, {x + dir * 0.12f, y, s * (z + 0.052f)}}, 0.011f, 8);
            g.cylinder({x, y, s * (z - 0.002f)}, {x, y, s * (z + 0.006f)}, 0.03f, 0.03f, 16);
        }
    }
    // إطار دائري لنافذة
    void porthole(int kind, float x, float y, float r, float z, int mat) {
        for (float s : {-1.0f, 1.0f}) {
            Geo t;
            t.torus(r, 0.018f, 8, 28);
            at(kind, mat).add(t, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(x, y, s * z)));
        }
        Geo g;
        g.cylinder({x, y, -0.006f}, {x, y, 0.006f}, r, r, 28);
        at(kind, -2).add(g, MatrixIdentity());
    }
    // لوح بفتحة دائرية: أشرطة حول الفتحة
    void plateWithHole(int kind, int mat, float x0, float x1, float y0, float y1, float cx, float cy, float r, float t) {
        Geo& g = at(kind, mat);
        const int n = 32;
        auto rim = [&](float a) {
            const float c = cosf(a), s = sinf(a);
            float k = 1e9f;
            if (c > 1e-5f) k = std::min(k, (x1 - cx) / c);
            if (c < -1e-5f) k = std::min(k, (x0 - cx) / c);
            if (s > 1e-5f) k = std::min(k, (y1 - cy) / s);
            if (s < -1e-5f) k = std::min(k, (y0 - cy) / s);
            return Vector2{cx + c * k, cy + s * k};
        };
        std::vector<float> as;
        for (int i = 0; i < n; i++) as.push_back(2 * PI * i / n);
        for (float x : {x0, x1}) for (float y : {y0, y1}) { float a = atan2f(y - cy, x - cx); as.push_back(a < 0 ? a + 2 * PI : a); }
        std::sort(as.begin(), as.end());
        as.push_back(as[0] + 2 * PI);
        for (size_t i = 0; i + 1 < as.size(); i++) {
            const float a = as[i], b = as[i + 1];
            if (b - a < 1e-4f) continue;
            const Vector2 A = rim(a), B = rim(b), a2 = {cx + cosf(a) * r, cy + sinf(a) * r}, b2 = {cx + cosf(b) * r, cy + sinf(b) * r};
            for (float s : {-1.0f, 1.0f}) {
                const float z = s * t / 2;
                const unsigned k = (unsigned)g.v.size();
                for (Vector2 p : {a2, A, B, b2}) g.v.push_back({{p.x, p.y, z}, {0, 0, s}, {p.x, p.y}});
                if (s > 0) for (unsigned o : {0u, 1u, 2u, 0u, 2u, 3u}) g.i.push_back(k + o);
                else for (unsigned o : {0u, 2u, 1u, 0u, 3u, 2u}) g.i.push_back(k + o);
            }
            g.quad({b2.x, b2.y, -t / 2}, {a2.x, a2.y, -t / 2}, {a2.x, a2.y, t / 2}, {b2.x, b2.y, t / 2}, {0.1f, t});
        }
    }
};

void makeDoor(const Door& d, Parts& p) {
    const float w = d.w, h = d.h;
    switch (d.type) {
        case DoorType::Locker: {
            // خزانة كاملة: الهيكل ثابت والباب له فتحات تهوية تنظر منها
            Geo& g = p.at(Fixed, M_GREENRUST);
            const float dp = 0.62f;
            for (float s : {-1.0f, 1.0f}) g.box({s * w / 2, h / 2, -dp / 2}, {0.02f, h, dp}, 0.003f);
            g.box({0, h / 2, -dp}, {w, h, 0.02f}, 0.003f);
            g.box({0, h, -dp / 2}, {w + 0.03f, 0.03f, dp + 0.02f}, 0.004f);
            g.box({0, 0.05f, -dp / 2}, {w, 0.1f, dp}, 0.004f);
            p.at(Fixed, M_METAL).cylinder({-w / 2 + 0.02f, h - 0.22f, -dp / 2}, {w / 2 - 0.02f, h - 0.22f, -dp / 2}, 0.012f, 0.012f, 8);
            Geo& l = p.at(LeafA, M_GREENRUST);
            const float a = h - 0.52f, b = h - 0.2f;
            l.box({w / 2, a / 2 + 0.05f, 0}, {w - 0.02f, a - 0.1f, 0.018f}, 0.003f);
            l.box({w / 2, (b + h) / 2 - 0.01f, 0}, {w - 0.02f, h - b - 0.02f, 0.018f}, 0.003f);
            for (float x : {0.05f, w - 0.05f}) l.box({x, (a + b) / 2, 0}, {0.08f, b - a, 0.018f}, 0.003f);
            for (int k = 0; k < 6; k++) {
                Geo s;
                s.box({0, 0, 0}, {w - 0.16f, 0.042f, 0.004f});
                l.add(s, MatrixMultiply(MatrixRotateX(0.6f), MatrixTranslate(w / 2, a + (k + 0.5f) * (b - a) / 6, 0)));
            }
            p.at(LeafA, M_CHROME).box({w - 0.09f, 1.0f, 0.022f}, {0.03f, 0.14f, 0.03f}, 0.006f);
            break;
        }
        case DoorType::Iron: {
            p.frame(w, h, 0.22f, 0.56f, M_RUST_PLATE);
            p.rivets(Fixed, M_RUST, -w / 2 - 0.1f, w / 2 + 0.1f, 0.15f, h + 0.05f, 0.28f, 0.3f);
            Geo& g = p.at(LeafA, M_GREENRUST);
            g.box({0, h / 2, 0}, {w, h, 0.14f}, 0.015f);
            for (float y : {0.12f, h * 0.36f, h * 0.68f, h - 0.12f}) p.at(LeafA, M_RUST_PLATE).box({0, y, 0}, {w, 0.16f, 0.22f}, 0.02f);
            for (float x : {-w / 2 + 0.09f, w / 2 - 0.09f}) p.at(LeafA, M_RUST_PLATE).box({x, h / 2, 0}, {0.16f, h, 0.21f}, 0.02f);
            p.rivets(LeafA, M_RUST, -w / 2 + 0.09f, w / 2 - 0.09f, 0.12f, h - 0.12f, 0.108f, 0.26f);
            p.stripes(LeafA, -w / 2 + 0.18f, w / 2 - 0.18f, h * 0.36f + 0.09f, 0.14f, 0.0725f);
            Geo wheel;
            wheel.torus(0.27f, 0.024f, 10, 36);
            wheel.cylinder({0, -0.04f, 0}, {0, 0.05f, 0}, 0.07f, 0.05f, 16);
            for (int k = 0; k < 5; k++) wheel.cylinder({0, 0, 0}, {cosf(k * PI * 0.4f) * 0.27f, 0, sinf(k * PI * 0.4f) * 0.27f}, 0.015f, 0.013f, 8);
            for (float s : {-1.0f, 1.0f}) p.at(Wheel, M_RUST).add(wheel, MatrixMultiply(MatrixRotateX(s * PI / 2), MatrixTranslate(0, 0, s * 0.17f)));
            break;
        }
        case DoorType::Office: {
            p.frame(w, h, 0.10f, 0.54f, M_WOOD);
            Geo& g = p.at(LeafA, M_WOOD);
            g.box({w / 2, h / 2, 0}, {w - 0.02f, h - 0.02f, 0.045f}, 0.004f);
            for (float s : {-1.0f, 1.0f})
                for (int r = 0; r < 2; r++) for (int c = 0; c < 2; c++) {
                    const float x = w * (0.28f + 0.44f * c), y = r ? h * 0.68f : h * 0.24f, ph = r ? h * 0.44f : h * 0.30f;
                    g.box({x, y, s * 0.024f}, {w * 0.32f, ph, 0.018f}, 0.008f);
                }
            p.handle(LeafA, w - 0.07f, 1.02f, 0.024f, -1, M_BRASS);
            for (float s : {-1.0f, 1.0f}) p.at(LeafA, M_BRASS).box({w / 2, 1.62f, s * 0.026f}, {0.34f, 0.10f, 0.008f}, 0.002f);
            break;
        }
        case DoorType::Steel: {
            p.frame(w, h, 0.08f, 0.54f, M_METAL2);
            p.plateWithHole(LeafA, M_BLUEPAINT, 0.01f, w - 0.01f, 0.01f, h - 0.01f, w / 2, 1.55f, 0.17f, 0.05f);
            p.at(LeafA, M_BLUEPAINT).box({w / 2, h - 0.01f, 0}, {w - 0.02f, 0.01f, 0.05f});
            p.at(LeafA, M_METAL).box({w - 0.012f, h / 2, 0}, {0.02f, h - 0.04f, 0.056f});
            p.porthole(LeafA, w / 2, 1.55f, 0.17f, 0.027f, M_METAL);
            for (float s : {-1.0f, 1.0f}) {
                p.at(LeafA, M_METAL).box({w / 2, 0.15f, s * 0.027f}, {w - 0.1f, 0.24f, 0.004f});
                p.at(LeafA, M_CHROME).tube({{0.1f, 1.0f, s * 0.03f}, {0.1f, 1.0f, s * 0.09f}, {w - 0.12f, 1.0f, s * 0.09f}, {w - 0.12f, 1.0f, s * 0.03f}}, 0.015f, 10);
            }
            break;
        }
        case DoorType::Double: {
            p.frame(w, h, 0.10f, 0.54f, M_RUST_PLATE);
            for (int leaf = 0; leaf < 2; leaf++) {
                const int k = leaf ? LeafB : LeafA;
                const float lw = w / 2, s0 = leaf ? -lw : 0, c = s0 + lw / 2;
                p.plateWithHole(k, M_PAINTMETAL, s0 + 0.01f, s0 + lw - 0.01f, 0.02f, h - 0.02f, c, 1.52f, 0.2f, 0.045f);
                p.porthole(k, c, 1.52f, 0.2f, 0.024f, M_RUBBER);
                for (float s : {-1.0f, 1.0f}) {
                    p.at(k, M_METAL).box({c, 0.2f, s * 0.025f}, {lw - 0.08f, 0.34f, 0.004f});
                    p.at(k, M_METAL).box({leaf ? s0 + 0.12f : s0 + lw - 0.12f, 1.05f, s * 0.025f}, {0.1f, 0.3f, 0.005f});
                }
                p.at(k, M_RUBBER).box({leaf ? s0 + 0.008f : s0 + lw - 0.008f, h / 2, 0}, {0.016f, h - 0.04f, 0.055f});
            }
            break;
        }
        case DoorType::Glass: {
            p.frame(w, h, 0.07f, 0.54f, M_CHROME);
            p.at(Fixed, M_METAL).box({0, h + 0.09f, 0}, {w + 0.3f, 0.2f, 0.2f}, 0.01f);
            for (int leaf = 0; leaf < 2; leaf++) {
                const int k = leaf ? LeafB : LeafA;
                const float c = (leaf ? 1 : -1) * w / 4, lw = w / 2;
                p.at(k, -2).box({c, h / 2, 0}, {lw - 0.05f, h - 0.06f, 0.012f});
                Geo& g = p.at(k, M_CHROME);
                g.box({c, 0.05f, 0}, {lw, 0.1f, 0.04f}, 0.004f);
                g.box({c, h - 0.03f, 0}, {lw, 0.06f, 0.04f}, 0.004f);
                for (float x : {c - lw / 2 + 0.02f, c + lw / 2 - 0.02f}) g.box({x, h / 2, 0}, {0.035f, h, 0.04f}, 0.004f);
                for (float s : {-1.0f, 1.0f}) g.cylinder({(leaf ? 0.09f : -0.09f), 0.9f, s * 0.05f}, {(leaf ? 0.09f : -0.09f), 1.3f, s * 0.05f}, 0.012f, 0.012f, 10);
            }
            break;
        }
        case DoorType::Shutter: {
            for (float s : {-1.0f, 1.0f}) p.at(Fixed, M_METAL2).box({s * (w / 2 - 0.02f), h / 2, 0}, {0.1f, h, 0.16f}, 0.008f);
            Geo& g = p.at(LeafA, M_CORRUGATED);
            const int n = (int)(h / 0.1f);
            for (int k = 0; k < n; k++) {  // شرائح مقوسة
                const float y = k * h / n, s = h / n;
                std::vector<Vector2> arc = {{0.012f, 0}, {0.028f, s * 0.25f}, {0.03f, s * 0.5f}, {0.028f, s * 0.75f}, {0.012f, s}};
                for (size_t a = 0; a + 1 < arc.size(); a++) {
                    g.quad({-w / 2, y + arc[a].y, arc[a].x}, {w / 2, y + arc[a].y, arc[a].x}, {w / 2, y + arc[a + 1].y, arc[a + 1].x}, {-w / 2, y + arc[a + 1].y, arc[a + 1].x}, {w, s / 4}, {0, -y});
                    g.quad({w / 2, y + arc[a].y, -arc[a].x}, {-w / 2, y + arc[a].y, -arc[a].x}, {-w / 2, y + arc[a + 1].y, -arc[a + 1].x}, {w / 2, y + arc[a + 1].y, -arc[a + 1].x}, {w, s / 4}, {0, -y});
                }
            }
            p.at(LeafA, M_YELLOW).box({0, 0.04f, 0}, {w, 0.08f, 0.09f}, 0.01f);
            break;
        }
        case DoorType::Keypad: {
            p.frame(w, h, 0.16f, 0.56f, M_BLUEMETAL);
            for (int half = 0; half < 2; half++) {
                const int k = half ? LeafB : LeafA;
                const float y0 = half ? h * 0.46f : 0, y1 = half ? h : h * 0.46f, c = (y0 + y1) / 2;
                p.at(k, M_BLUEMETAL).box({0, c, 0}, {w, y1 - y0, 0.12f}, 0.012f);
                for (float s : {-1.0f, 1.0f}) {
                    p.at(k, M_METAL).box({0, half ? y0 + 0.07f : y1 - 0.07f, s * 0.062f}, {w - 0.04f, 0.12f, 0.02f}, 0.006f);
                    for (float x : {-w * 0.28f, w * 0.28f}) p.at(k, M_METAL).box({x, c, s * 0.062f}, {0.16f, (y1 - y0) * 0.5f, 0.024f}, 0.008f);
                }
                p.stripes(k, -w / 2 + 0.02f, w / 2 - 0.02f, half ? y0 + 0.15f : y1 - 0.29f, 0.12f, 0.0615f);
                p.at(k, M_RUBBER).box({0, half ? y0 + 0.006f : y1 - 0.006f, 0}, {w, 0.012f, 0.125f});
            }
            break;
        }
        case DoorType::White: {
            p.frame(w, h, 0.12f, 0.54f, M_WHITE);
            const float wx = 0.0f, wy = h * 0.66f;
            Geo& g = p.at(LeafA, M_WHITE);
            g.box({0, h * 0.24f, 0}, {w, h * 0.48f, 0.07f}, 0.006f);
            g.box({0, h * 0.92f, 0}, {w, h * 0.16f, 0.07f}, 0.006f);
            for (float s : {-1.0f, 1.0f}) g.box({s * w * 0.36f, h * 0.66f, 0}, {w * 0.28f, h * 0.36f, 0.07f}, 0.006f);
            p.at(LeafA, -2).box({wx, wy, 0}, {w * 0.44f, h * 0.36f, 0.012f});
            for (float s : {-1.0f, 1.0f}) p.at(LeafA, M_GREEN).box({0, h * 0.44f, s * 0.036f}, {w - 0.03f, 0.035f, 0.004f});
            p.at(LeafA, M_RUBBER).box({0, 0.015f, 0}, {w, 0.03f, 0.075f});
            break;
        }
        case DoorType::Bars: {
            for (float s : {-1.0f, 1.0f}) p.at(Fixed, M_RUST_PLATE).box({s * (w / 2 - 0.02f), h / 2, 0}, {0.12f, h, 0.2f}, 0.01f);
            Geo& g = p.at(LeafA, M_RUST);
            const int n = (int)(w / 0.14f);
            for (int k = 1; k < n; k++) g.cylinder({-w / 2 + k * w / n, 0.0f, 0}, {-w / 2 + k * w / n, h, 0}, 0.016f, 0.016f, 8);
            for (float y : {0.12f, h * 0.5f, h - 0.1f}) g.box({0, y, 0}, {w - 0.1f, 0.06f, 0.05f}, 0.006f);
            break;
        }
        case DoorType::Round: {
            const float r = h * 0.44f, cy = h * 0.5f;
            p.plateWithHole(Fixed, M_RUST_PLATE, -w / 2, w / 2, 0, h, 0, cy, r, 0.36f);
            for (float s : {-1.0f, 1.0f}) {
                Geo ring;
                ring.torus(r + 0.05f, 0.05f, 10, 48);
                p.at(Fixed, M_BRASS).add(ring, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, cy, s * 0.19f)));
                for (int k = 0; k < 16; k++) {
                    const float a = 2 * PI * k / 16;
                    p.at(Fixed, M_METAL).cylinder({cosf(a) * (r + 0.14f), cy + sinf(a) * (r + 0.14f), s * 0.18f}, {cosf(a) * (r + 0.14f), cy + sinf(a) * (r + 0.14f), s * 0.215f}, 0.03f, 0.026f, 6);
                }
            }
            // القرص يدور حول مركزه، لذلك نبنيه حول الصفر
            Geo& g = p.at(LeafA, M_METAL2);
            g.cylinder({0, 0, -0.12f}, {0, 0, 0.12f}, r - 0.01f, r - 0.01f, 48);
            for (int k = 0; k < 12; k++) {
                Geo t;
                t.box({0, r - 0.16f, 0}, {0.2f, 0.26f, 0.3f}, 0.02f);
                p.at(LeafA, M_RUST_PLATE).add(t, MatrixRotateZ(2 * PI * k / 12));
            }
            for (float s : {-1.0f, 1.0f}) {
                Geo a, b;
                a.torus(r * 0.55f, 0.04f, 10, 40);
                p.at(LeafA, M_BRASS).add(a, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, 0, s * 0.13f)));
                b.cylinder({0, 0, 0}, {0, 0, s * 0.24f}, 0.2f, 0.12f, 24);
                p.at(LeafA, M_BRASS).add(b, MatrixIdentity());
                for (int k = 0; k < 3; k++) {
                    Geo bar;
                    bar.box({0, r * 0.32f, s * 0.15f}, {0.1f, r * 0.5f, 0.07f}, 0.012f);
                    p.at(LeafA, M_RED).add(bar, MatrixRotateZ(2 * PI * k / 3));
                }
            }
            break;
        }
        case DoorType::Vent: {
            p.frame(w, h, 0.05f, 0.08f, M_METAL2);
            Geo& g = p.at(LeafA, M_METAL);
            for (float x : {-w / 2 + 0.04f, w / 2 - 0.04f}) g.box({x, h / 2, 0}, {0.06f, h - 0.02f, 0.03f}, 0.004f);
            for (float y : {0.04f, h - 0.04f}) g.box({0, y, 0}, {w - 0.02f, 0.06f, 0.03f}, 0.004f);
            for (int k = 1; k < 9; k++) {
                Geo s;
                s.box({0, 0, 0}, {w - 0.1f, 0.075f, 0.006f});
                g.add(s, MatrixMultiply(MatrixRotateX(0.7f), MatrixTranslate(0, k * h / 9, 0)));
            }
            for (float x : {-w / 2 + 0.05f, w / 2 - 0.05f}) for (float y : {0.05f, h - 0.05f}) p.at(LeafA, M_BRASS).cylinder({x, y, -0.024f}, {x, y, 0.024f}, 0.012f, 0.012f, 8);
            break;
        }
        case DoorType::Jammed: {
            p.frame(w, h, 0.12f, 0.24f, M_RUST_PLATE);
            Geo leaf;
            leaf.box({0, h / 2, 0}, {w, h, 0.06f}, 0.006f);
            for (float y : {h * 0.3f, h * 0.7f}) leaf.box({0, y, 0.02f}, {w * 0.8f, 0.5f, 0.06f}, 0.02f);
            // انبعاج كأن شيئًا ضخمًا ضربه من الداخل
            Geo fine;
            for (Vertex v : leaf.v) fine.v.push_back(v);
            fine.i = leaf.i;
            const int n = 14;
            Geo dent;
            for (int y = 0; y <= n; y++) for (int x = 0; x <= n; x++) {
                const float u = (float)x / n, v = (float)y / n, dx = (u - 0.55f) * 1.8f, dy = (v - 0.55f) * 2.2f;
                dent.v.push_back({{(u - 0.5f) * (w - 0.06f), v * (h - 0.06f) + 0.03f, 0.05f + 0.22f * expf(-(dx * dx + dy * dy) * 6) * (0.8f + 0.2f * sinf(u * 19) * sinf(v * 23))}, {0, 0, 1}, {u * w, v * h}});
            }
            for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) {
                const unsigned a = y * (n + 1) + x;
                for (unsigned o : {a, a + 1, a + n + 2, a, a + n + 2, a + n + 1}) dent.i.push_back(o);
            }
            dent.recomputeNormals();
            p.at(LeafA, M_BLUEMETAL).add(leaf, MatrixIdentity());
            p.at(LeafA, M_BLUEMETAL).add(dent, MatrixIdentity());
            break;
        }
        // ------------------------------------------------ أبواب الأرشيف
        case DoorType::Scissor: {
            // بوابة قابلة للطي مثل أبواب المصاعد القديمة: ينكمش المشبك نحو الجهة اليسرى
            p.frame(w, h, 0.12f, 0.5f, M_GREENRUST);
            p.at(Fixed, M_BRASS).box({0, h - 0.04f, 0}, {w, 0.05f, 0.08f}, 0.006f);
            p.at(Fixed, M_BRASS).box({0, 0.015f, 0}, {w, 0.03f, 0.06f}, 0.004f);
            const int n = 8;
            const float s = w / n;
            for (int k = 0; k <= n; k++) p.at(LeafA, M_BRASS).box({k * s, h / 2, 0}, {0.026f, h - 0.1f, 0.022f}, 0.005f);
            Geo& g = p.at(LeafA, M_METAL2);
            for (int k = 0; k < n; k++) for (int r = 0; r < 5; r++) {
                const float y0 = 0.14f + r * (h - 0.28f) / 5, y1 = y0 + (h - 0.28f) / 5, x0 = k * s, x1 = x0 + s;
                g.cylinder({x0, y0, 0.016f}, {x1, y1, 0.016f}, 0.009f, 0.009f, 6);
                g.cylinder({x0, y1, -0.016f}, {x1, y0, -0.016f}, 0.009f, 0.009f, 6);
                g.cylinder({(x0 + x1) / 2, (y0 + y1) / 2, -0.026f}, {(x0 + x1) / 2, (y0 + y1) / 2, 0.026f}, 0.014f, 0.014f, 8);
            }
            p.at(LeafA, M_BRASS).box({w - 0.05f, 1.05f, 0}, {0.06f, 0.36f, 0.12f}, 0.014f);
            break;
        }
        case DoorType::Oak: {
            // درفتان من البلوط بلوح زجاجي مقسم، وإطار عريض بتاج
            p.frame(w, h, 0.16f, 0.56f, M_WOOD);
            p.at(Fixed, M_WOOD).box({0, h + 0.16f, 0}, {w + 0.5f, 0.12f, 0.66f}, 0.03f);
            p.at(Fixed, M_WOOD).box({0, h + 0.26f, 0}, {w + 0.34f, 0.10f, 0.60f}, 0.03f);
            for (int leaf = 0; leaf < 2; leaf++) {
                const int k = leaf ? LeafB : LeafA;
                const float lw = w / 2, s0 = leaf ? -lw : 0, c = s0 + lw / 2, t = 0.055f;
                Geo& g = p.at(k, M_WOOD);
                g.box({c, h * 0.21f, 0}, {lw - 0.02f, h * 0.42f - 0.02f, t}, 0.006f);
                for (float x : {s0 + 0.07f, s0 + lw - 0.07f}) g.box({x, h * 0.70f, 0}, {0.13f, h * 0.58f, t}, 0.006f);
                g.box({c, h - 0.09f, 0}, {lw - 0.02f, 0.16f, t}, 0.006f);
                for (float y : {h * 0.60f, h * 0.76f}) g.box({c, y, 0}, {lw - 0.2f, 0.03f, t * 0.8f}, 0.004f);
                g.box({c, h * 0.69f, 0}, {0.03f, h * 0.5f, t * 0.8f}, 0.004f);
                for (float s : {-1.0f, 1.0f}) g.box({c, h * 0.21f, s * 0.03f}, {lw * 0.62f, h * 0.27f, 0.02f}, 0.009f);
                p.at(k, -2).box({c, h * 0.69f, 0}, {lw - 0.22f, h * 0.5f, 0.008f});
                const float hx = leaf ? s0 + 0.075f : s0 + lw - 0.075f;
                for (float s : {-1.0f, 1.0f}) p.at(k, M_BRASS).tube({{hx, 0.92f, s * 0.03f}, {hx, 0.94f, s * 0.085f}, {hx, 1.26f, s * 0.085f}, {hx, 1.28f, s * 0.03f}}, 0.013f, 10);
                p.at(k, M_BRASS).box({c, 0.10f, 0}, {lw - 0.06f, 0.16f, t + 0.008f}, 0.003f);
            }
            break;
        }
        case DoorType::Shelf: {
            // خزانة كتب هي الباب نفسه: تتقدم قليلًا ثم تنزلق
            const float dp = 0.30f;
            Geo& g = p.at(LeafA, M_WOOD);
            for (float s : {-1.0f, 1.0f}) g.box({s * (w / 2 - 0.025f), h / 2, 0}, {0.05f, h, dp}, 0.006f);
            g.box({0, h / 2, -dp / 2 + 0.01f}, {w, h, 0.02f}, 0.003f);
            const int rows = 6;
            for (int r = 0; r <= rows; r++) g.box({0, 0.03f + r * (h - 0.06f) / rows, 0}, {w - 0.04f, 0.035f, dp}, 0.004f);
            unsigned z = 77;
            auto rnd = [&] { z ^= z << 13; z ^= z >> 17; z ^= z << 5; return (z & 0xffff) / 65535.0f; };
            Geo& b = p.at(LeafA, M_BOOKS);
            Geo& pg = p.at(LeafA, M_PAPER);
            for (int r = 0; r < rows; r++) {
                const float y = 0.05f + r * (h - 0.06f) / rows, room = (h - 0.06f) / rows - 0.05f;
                for (float x = -w / 2 + 0.06f; x < w / 2 - 0.09f;) {
                    const float t = 0.022f + rnd() * 0.034f, bh = room * (0.68f + 0.30f * rnd()), d = 0.20f + rnd() * 0.03f;
                    const int c = (int)(rnd() * 15.99f);
                    const size_t n = b.v.size();
                    b.box({x + t / 2, y + bh / 2, 0.13f - d / 2}, {t - 0.002f, bh, d}, 0.003f);
                    for (size_t i = n; i < b.v.size(); i++) {
                        const Vector3 q = b.v[i].pos;
                        b.v[i].uv = {(c % 8 + 0.06f + 0.88f * sat((q.x - x) / t)) / 8, (c / 8 + 0.03f + 0.94f * (1 - sat((q.y - y) / bh))) / 2};
                    }
                    pg.box({x + t / 2, y + bh - 0.001f, 0.12f - d / 2}, {t - 0.008f, 0.006f, d - 0.02f});
                    x += t;
                    if (rnd() < 0.06f) x += 0.05f;
                }
            }
            break;
        }
        case DoorType::Push: {
            // باب طوارئ أحمر بمقبض دفع عريض
            p.frame(w, h, 0.10f, 0.54f, M_METAL2);
            p.at(LeafA, M_RED).box({w / 2, h / 2, 0}, {w - 0.02f, h - 0.02f, 0.05f}, 0.006f);
            for (float y : {h * 0.28f, h * 0.78f}) for (float s : {-1.0f, 1.0f}) p.at(LeafA, M_RED).box({w / 2, y, s * 0.028f}, {w * 0.74f, h * 0.32f, 0.012f}, 0.006f);
            p.at(LeafA, M_CHROME).box({w / 2, 1.03f, -0.075f}, {w * 0.82f, 0.075f, 0.045f}, 0.016f);
            for (float x : {w * 0.12f, w * 0.88f}) p.at(LeafA, M_BLACK).box({x, 1.03f, -0.05f}, {0.10f, 0.13f, 0.07f}, 0.012f);
            p.at(LeafA, M_METAL).box({w / 2, 0.14f, 0}, {w - 0.06f, 0.24f, 0.058f}, 0.003f);
            break;
        }
        case DoorType::Frost: {
            // باب مكتب قديم بنصف زجاجي معتم
            p.frame(w, h, 0.10f, 0.54f, M_WOODPANEL);
            Geo& g = p.at(LeafA, M_WOODPANEL);
            g.box({w / 2, h * 0.23f, 0}, {w - 0.02f, h * 0.46f - 0.02f, 0.045f}, 0.005f);
            for (float x : {0.075f, w - 0.075f}) g.box({x, h * 0.72f, 0}, {0.13f, h * 0.54f, 0.045f}, 0.005f);
            g.box({w / 2, h - 0.08f, 0}, {w - 0.02f, 0.14f, 0.045f}, 0.005f);
            p.at(LeafA, M_WHITE).box({w / 2, h * 0.70f, 0}, {w - 0.26f, h * 0.48f, 0.014f});
            for (float s : {-1.0f, 1.0f}) g.box({w / 2, h * 0.23f, s * 0.024f}, {w * 0.6f, h * 0.30f, 0.016f}, 0.008f);
            p.handle(LeafA, w - 0.075f, 1.0f, 0.024f, -1, M_BRASS);
            break;
        }
        case DoorType::Bronze: {
            // باب متحف برونزي عالٍ، على كل درفة ست لوحات بارزة
            p.frame(w, h, 0.22f, 0.58f, M_CONCRETE);
            p.at(Fixed, M_CONCRETE).box({0, h + 0.28f, 0}, {w + 0.8f, 0.22f, 0.7f}, 0.03f);
            for (int leaf = 0; leaf < 2; leaf++) {
                const int k = leaf ? LeafB : LeafA;
                const float lw = w / 2, s0 = leaf ? -lw : 0, c = s0 + lw / 2;
                p.at(k, M_BRASS).box({c, h / 2, 0}, {lw - 0.015f, h - 0.02f, 0.10f}, 0.010f);
                for (float s : {-1.0f, 1.0f}) for (int r = 0; r < 3; r++) for (int q = 0; q < 2; q++) {
                    const Vector3 at = {s0 + lw * (0.28f + 0.44f * q), h * (0.19f + 0.31f * r), s * 0.052f};
                    p.at(k, M_BRASS).box(at, {lw * 0.36f, h * 0.25f, 0.022f}, 0.010f);
                    Geo ring;
                    ring.torus(lw * 0.115f, 0.011f, 8, 28);
                    p.at(k, M_RUST).add(ring, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(at.x, at.y, s * 0.066f)));
                    for (int j = 0; j < 2 + r; j++) {
                        const float a = 2 * PI * j / (2 + r) + q;
                        p.at(k, M_RUST).sphere({at.x + cosf(a) * lw * 0.055f, at.y + sinf(a) * lw * 0.055f, s * 0.066f}, 0.016f, 10, 8);
                    }
                }
                const float hx = leaf ? s0 + 0.09f : s0 + lw - 0.09f;
                for (float s : {-1.0f, 1.0f}) {
                    Geo ring;
                    ring.torus(0.075f, 0.012f, 8, 26);
                    p.at(k, M_CHROME).add(ring, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(hx, 1.08f, s * 0.075f)));
                }
            }
            break;
        }
        case DoorType::Vault: {
            // باب خزنة سميك بعجلة ومزاليج
            p.frame(w, h, 0.26f, 0.60f, M_BLUEMETAL);
            p.rivets(Fixed, M_METAL, -w / 2 - 0.13f, w / 2 + 0.13f, 0.12f, h + 0.10f, 0.30f, 0.34f);
            Geo& g = p.at(LeafA, M_METAL);
            g.box({w / 2, h / 2, 0}, {w - 0.02f, h - 0.02f, 0.30f}, 0.030f);
            p.at(LeafA, M_BLUEMETAL).box({w / 2, h / 2, 0}, {w - 0.34f, h - 0.34f, 0.35f}, 0.030f);
            for (float y : {h * 0.18f, h * 0.5f, h * 0.82f}) p.at(LeafA, M_CHROME).cylinder({w - 0.22f, y, 0}, {w + 0.035f, y, 0}, 0.045f, 0.045f, 18);
            for (float s : {-1.0f, 1.0f}) for (float y : {h * 0.2f, h * 0.8f}) p.at(LeafA, M_RUST_PLATE).cylinder({-0.03f, y - 0.16f, s * 0.17f}, {-0.03f, y + 0.16f, s * 0.17f}, 0.055f, 0.055f, 16);
            p.stripes(LeafA, 0.24f, w - 0.24f, h * 0.15f, 0.12f, 0.1765f);
            Geo wheel;
            wheel.torus(0.24f, 0.020f, 10, 34);
            wheel.cylinder({0, -0.05f, 0}, {0, 0.06f, 0}, 0.075f, 0.055f, 18);
            for (int k = 0; k < 3; k++) wheel.cylinder({cosf(k * PI / 3) * -0.30f, 0, sinf(k * PI / 3) * -0.30f}, {cosf(k * PI / 3) * 0.30f, 0, sinf(k * PI / 3) * 0.30f}, 0.014f, 0.014f, 8);
            for (float s : {-1.0f, 1.0f}) p.at(Wheel, M_CHROME).add(wheel, MatrixMultiply(MatrixRotateX(s * PI / 2), MatrixTranslate(0, 0, s * 0.25f)));
            break;
        }
        case DoorType::Grid: {
            // شبك فتحة بمسامير صدئة، يسقط إلى الخارج
            p.frame(w, h, 0.06f, 0.10f, M_RUST_PLATE);
            Geo& g = p.at(LeafA, M_RUST);
            for (int k = 0; k <= 9; k++) g.cylinder({-w / 2 + 0.03f + k * (w - 0.06f) / 9, 0.02f, 0}, {-w / 2 + 0.03f + k * (w - 0.06f) / 9, h - 0.02f, 0}, 0.008f, 0.008f, 6);
            for (int k = 0; k <= 8; k++) g.cylinder({-w / 2 + 0.03f, 0.02f + k * (h - 0.04f) / 8, 0.01f}, {w / 2 - 0.03f, 0.02f + k * (h - 0.04f) / 8, 0.01f}, 0.008f, 0.008f, 6);
            for (float x : {-w / 2 + 0.03f, w / 2 - 0.03f}) p.at(LeafA, M_RUST_PLATE).box({x, h / 2, 0}, {0.05f, h, 0.03f}, 0.005f);
            for (float y : {0.025f, h - 0.025f}) p.at(LeafA, M_RUST_PLATE).box({0, y, 0}, {w, 0.05f, 0.03f}, 0.005f);
            break;
        }
        case DoorType::Tilt: {
            // لوح ينقلب إلى أعلى مثل باب المرآب، من ألواح معدنية أفقية
            for (float s : {-1.0f, 1.0f}) p.at(Fixed, M_YELLOW).box({s * (w / 2 + 0.03f), h / 2, 0}, {0.12f, h, 0.2f}, 0.01f);
            p.at(Fixed, M_YELLOW).box({0, h + 0.03f, 0}, {w + 0.18f, 0.12f, 0.2f}, 0.01f);
            const int n = 5;
            for (int k = 0; k < n; k++) {
                p.at(LeafA, k % 2 ? M_METAL2 : M_GREENRUST).box({0, (k + 0.5f) * h / n - h, 0}, {w - 0.03f, h / n - 0.018f, 0.06f}, 0.012f);
                p.at(LeafA, M_METAL2).box({0, k * h / n - h + 0.01f, 0}, {w - 0.05f, 0.03f, 0.045f}, 0.003f);
            }
            for (float x : {-w * 0.3f, w * 0.3f}) for (float s : {-1.0f, 1.0f}) p.at(LeafA, M_BLACK).box({x, -h + 0.32f, s * 0.05f}, {0.22f, 0.05f, 0.05f}, 0.012f);
            break;
        }
        case DoorType::Slab: {
            // كتلة خرسانية معلقة بسلسلتين، تسقط بثقلها
            for (float s : {-1.0f, 1.0f}) p.at(Fixed, M_RUST_PLATE).box({s * (w / 2 + 0.05f), h / 2, 0}, {0.18f, h, 0.44f}, 0.012f);
            p.at(Fixed, M_RUST_PLATE).box({0, h + 0.05f, 0}, {w + 0.28f, 0.16f, 0.48f}, 0.012f);
            p.at(LeafA, M_CONCRETE_ROUGH).box({0, h / 2, 0}, {w, h, 0.26f}, 0.02f);
            p.at(LeafA, M_RUST).box({0, 0.05f, 0}, {w, 0.12f, 0.30f}, 0.012f);
            p.stripes(LeafA, -w / 2 + 0.03f, w / 2 - 0.03f, 0.16f, 0.18f, 0.133f);
            for (float x : {-w * 0.32f, w * 0.32f}) for (int k = 0; k < 12; k++) {
                Geo link;
                link.torus(0.034f, 0.009f, 6, 14);
                p.at(LeafA, M_METAL).add(link, MatrixMultiply(MatrixMultiply(MatrixRotateX(PI / 2), MatrixRotateY(k % 2 ? PI / 2 : 0)), MatrixTranslate(x, h + 0.03f + k * 0.052f, 0)));
            }
            break;
        }
        case DoorType::Petal: {
            // أربع قطع مثلثة تنسحب كل واحدة نحو زاويتها
            p.frame(w, h, 0.30f, 0.60f, M_GREENRUST);
            p.rivets(Fixed, M_BRASS, -w / 2 - 0.15f, w / 2 + 0.15f, 0.12f, h + 0.13f, 0.30f, 0.38f);
            const int kinds[4] = {LeafA, LeafB, LeafC, LeafD};
            const Vector2 corner[5] = {{-w / 2, 0}, {w / 2, 0}, {w / 2, h}, {-w / 2, h}, {-w / 2, 0}}, mid = {0, h / 2};
            for (int k = 0; k < 4; k++) {
                const Vector2 a = corner[k], b = corner[k + 1];
                Geo& g = p.at(kinds[k], M_METAL2);
                const float t = 0.09f;
                for (float s : {-1.0f, 1.0f}) {
                    const Vector3 p0 = {a.x, a.y, s * t}, p1 = {b.x, b.y, s * t}, p2 = {mid.x, mid.y, s * t};
                    const unsigned n = (unsigned)g.v.size();
                    for (Vector3 q : {p0, p1, p2}) g.v.push_back({q, {0, 0, s}, {q.x, q.y}});
                    if (s > 0) for (unsigned o : {0u, 1u, 2u}) g.i.push_back(n + o); else for (unsigned o : {0u, 2u, 1u}) g.i.push_back(n + o);
                }
                g.quad({b.x, b.y, -t}, {mid.x, mid.y, -t}, {mid.x, mid.y, t}, {b.x, b.y, t}, {1, 0.18f});
                g.quad({mid.x, mid.y, -t}, {a.x, a.y, -t}, {a.x, a.y, t}, {mid.x, mid.y, t}, {1, 0.18f});
                // أضلاع بارزة وحافة مضيئة اللون
                for (float s : {-1.0f, 1.0f}) {
                    auto at = [&](Vector2 q) { const Vector2 c = {(a.x + b.x + mid.x) / 3, (a.y + b.y + mid.y) / 3}; return Vector3{mixf(c.x, q.x, 0.90f), mixf(c.y, q.y, 0.90f), s * (t + 0.012f)}; };
                    p.at(kinds[k], M_YELLOW).tube({at(a), at(mid), at(b)}, 0.022f, 8);
                    p.at(kinds[k], M_RUST).tube({at({(a.x + mid.x) / 2, (a.y + mid.y) / 2}), at({(b.x + mid.x) / 2, (b.y + mid.y) / 2})}, 0.030f, 8);
                }
            }
            break;
        }
        case DoorType::Iris: {
            // شفرات تلتف حول المركز كفتحة عدسة، داخل إطار مصمت
            const float r = w * 0.5f, cy = h * 0.5f;
            p.frame(w, h, 0.16f, 0.52f, M_WHITE);
            Geo& f = p.at(Fixed, M_WHITE);
            for (int k = 0; k < 40; k++) {          // الزوايا بين الدائرة والمستطيل
                const float a = (k + 0.5f) * 2 * PI / 40, cx = cosf(a), sy = sinf(a);
                const float edge = std::min(w / 2 / std::max(0.001f, fabsf(cx)), h / 2 / std::max(0.001f, fabsf(sy)));
                if (edge - r > 0.02f) { Geo b; b.box({(r + edge) / 2 + 0.02f, 0, 0}, {edge - r + 0.06f, 2 * PI * edge / 40 + 0.05f, 0.34f}, 0.004f); f.add(b, MatrixMultiply(MatrixRotateZ(a), MatrixTranslate(0, cy, 0))); }
            }
            Geo ring;
            ring.torus(r, 0.05f, 10, 48);
            for (float s : {-1.0f, 1.0f}) p.at(Fixed, M_CHROME).add(ring, MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(0, cy, s * 0.17f)));
            for (int k = 0; k < 8; k++) {           // كل شفرة تدور حول مفصل على الحافة
                Geo b;
                const float t = k % 2 ? 0.02f : -0.02f;
                std::vector<Vector3> a = {{0, -0.04f, 0}, {-r * 0.55f, r * 0.10f, 0}, {-r * 1.04f, -r * 0.02f, 0}, {-r * 0.80f, -r * 0.50f, 0}, {-r * 0.25f, -r * 0.62f, 0}};
                for (float s : {-1.0f, 1.0f}) {
                    const unsigned n = (unsigned)b.v.size();
                    for (const Vector3& q : a) b.v.push_back({{q.x, q.y, t + s * 0.012f}, {0, 0, s}, {q.x, q.y}});
                    for (unsigned j = 1; j + 1 < a.size(); j++) { b.i.push_back(n); b.i.push_back(n + (s > 0 ? j : j + 1)); b.i.push_back(n + (s > 0 ? j + 1 : j)); }
                }
                b.tube({a[0] + Vector3{0, 0, t}, a[1] + Vector3{0, 0, t}, a[2] + Vector3{0, 0, t}}, 0.018f, 6);
                p.at(Many + k, k % 2 ? M_METAL : M_CHROME).add(b, MatrixIdentity());
            }
            break;
        }
        case DoorType::Strips: {
            // شرائط بلاستيكية ثقيلة تنزاح جانبًا
            p.frame(w, h, 0.08f, 0.5f, M_CHROME);
            p.at(Fixed, M_METAL).cylinder({-w / 2, h - 0.05f, 0}, {w / 2, h - 0.05f, 0}, 0.022f, 0.022f, 10);
            const int n = (int)(w / 0.2f);
            for (int k = 0; k < n; k++) {
                const float x = -w / 2 + (k + 0.5f) * w / n;
                p.at(Many + k, -2).box({0, -(h - 0.08f) / 2, (k % 2 ? 0.016f : -0.016f)}, {w / n + 0.05f, h - 0.10f, 0.006f});
                p.at(Many + k, M_YELLOW).box({0, -0.05f, (k % 2 ? 0.016f : -0.016f)}, {w / n - 0.02f, 0.07f, 0.012f}, 0.003f);
                (void)x;
            }
            break;
        }
        case DoorType::Airlock: {
            // ثلاثة ألواح سميكة: الأوسط يصعد والجانبيان ينزلقان
            p.frame(w, h, 0.20f, 0.56f, M_YELLOW);
            p.stripes(Fixed, -w / 2 - 0.1f, w / 2 + 0.1f, h + 0.02f, 0.10f, 0.285f);
            for (float s : {-1.0f, 1.0f}) {
                const int k = s < 0 ? LeafA : LeafB;
                p.at(k, M_WHITE).box({s * w * 0.34f, h / 2, 0}, {w * 0.32f, h - 0.02f, 0.13f}, 0.02f);
                p.at(k, M_RUBBER).box({s * w * 0.185f, h / 2, 0}, {0.03f, h - 0.04f, 0.15f}, 0.008f);
                for (float y : {h * 0.2f, h * 0.8f}) for (float z : {-1.0f, 1.0f}) p.at(k, M_CHROME).cylinder({s * w * 0.34f, y, z * 0.06f}, {s * w * 0.34f, y, z * 0.095f}, 0.06f, 0.05f, 18);
            }
            p.plateWithHole(LeafC, M_METAL, -w * 0.18f, w * 0.18f, 0.01f, h - 0.01f, 0, 1.5f, std::min(0.16f, w * 0.12f), 0.10f);
            p.porthole(LeafC, 0, 1.5f, std::min(0.16f, w * 0.12f), 0.055f, M_YELLOW);
            break;
        }
        case DoorType::Sluice: {
            // بوابة ماء: لوح مضلع يصعد على مسننين، وعجلته فوقه
            p.frame(w, h, 0.18f, 0.56f, M_RUST_PLATE);
            for (float s : {-1.0f, 1.0f}) p.at(Fixed, M_RUST).box({s * (w / 2 - 0.03f), h / 2, 0}, {0.10f, h, 0.24f}, 0.01f);
            p.at(LeafA, M_GREENRUST).box({0, h / 2, 0}, {w - 0.04f, h, 0.10f}, 0.012f);
            for (int k = 0; k < 5; k++) p.at(LeafA, M_RUST_PLATE).box({0, h * (k + 0.5f) / 5, 0}, {w - 0.08f, 0.12f, 0.19f}, 0.015f);
            for (float x : {-w * 0.27f, w * 0.27f}) { p.at(LeafA, M_BRASS).box({x, h / 2, 0.12f}, {0.07f, h, 0.05f}, 0.004f); for (int k = 0; k < (int)(h / 0.09f); k++) p.at(LeafA, M_BRASS).box({x, 0.05f + k * 0.09f, 0.155f}, {0.07f, 0.04f, 0.03f}, 0.004f); }
            p.rivets(LeafA, M_RUST, -w / 2 + 0.10f, w / 2 - 0.10f, 0.1f, h - 0.1f, 0.055f, 0.3f);
            break;
        }
        case DoorType::Hatch: {
            // باب غواصة: لوح مستدير الزوايا بعجلة وستة مزاليج، وله عتبة
            p.frame(w, h, 0.24f, 0.52f, M_BLUEPAINT);
            p.rivets(Fixed, M_METAL, -w / 2 - 0.12f, w / 2 + 0.12f, 0.14f, h + 0.08f, 0.26f, 0.24f);
            p.at(LeafA, M_BLUEPAINT).box({w / 2, h / 2, 0}, {w - 0.02f, h - 0.02f, 0.10f}, 0.045f);
            p.at(LeafA, M_BLUEPAINT).box({w / 2, h / 2, 0}, {w - 0.26f, h - 0.26f, 0.16f}, 0.045f);
            for (float y : {h * 0.15f, h * 0.5f, h * 0.85f}) for (float s : {-1.0f, 1.0f}) p.at(LeafA, M_CHROME).box({w - 0.12f, y, s * 0.075f}, {0.20f, 0.05f, 0.05f}, 0.012f);
            for (float s : {-1.0f, 1.0f}) for (float y : {h * 0.25f, h * 0.75f}) p.at(LeafA, M_METAL).cylinder({-0.01f, y - 0.1f, s * 0.06f}, {-0.01f, y + 0.1f, s * 0.06f}, 0.04f, 0.04f, 14);
            Geo wheel;
            wheel.torus(0.20f, 0.018f, 10, 34);
            for (int k = 0; k < 4; k++) wheel.cylinder({0, 0, 0}, {cosf(k * PI / 2) * 0.2f, 0, sinf(k * PI / 2) * 0.2f}, 0.012f, 0.012f, 8);
            wheel.cylinder({0, -0.03f, 0}, {0, 0.05f, 0}, 0.05f, 0.04f, 16);
            for (float s : {-1.0f, 1.0f}) p.at(Wheel, M_RED).add(wheel, MatrixMultiply(MatrixRotateX(s * PI / 2), MatrixTranslate(0, 0, s * 0.14f)));
            break;
        }
        case DoorType::Vines: case DoorType::Roots: {
            // أغصان متشابكة: كل غصن ينسحب نحو طرفه
            const bool root = d.type == DoorType::Roots;
            p.frame(w, h, root ? 0.2f : 0.12f, 0.5f, root ? M_CONCRETE_ROUGH : M_WOOD);
            const int n = 14;
            for (int k = 0; k < n; k++) {
                const bool left = k % 2;
                const float y0 = h * (k + 0.4f) / n, y1 = h * (0.10f + 0.80f * fmodf(k * 0.618f + 0.2f, 1.0f)), dir = left ? 1.0f : -1.0f;
                std::vector<Vector3> path;
                for (int j = 0; j <= 16; j++) {
                    const float t = j / 16.0f;
                    path.push_back({dir * (-w / 2 - 0.05f + (w + 0.06f) * t), mixf(y0, y1, t) + 0.10f * sinf(t * 9 + k * 1.7f), 0.08f * sinf(t * 7 + k * 2.3f)});
                }
                p.at(Many + k, root ? M_WOOD : M_GREENRUST).tube(path, root ? 0.045f + 0.02f * (k % 3) : 0.022f + 0.01f * (k % 3), 9);
                for (int j = 2; j < 16; j += 2) {
                    const Vector3 q = path[j];
                    if (root) p.at(Many + k, M_WOOD).tube({q, q + Vector3{0.05f * dir, -0.10f, 0.03f}, q + Vector3{0.06f * dir, -0.20f, 0.01f}}, 0.008f, 5);
                    else { Geo leaf; leaf.quad({-0.05f, 0, 0}, {0, -0.028f, 0.01f}, {0.075f, 0, 0}, {0, 0.028f, 0.01f}, {1, 1}); leaf.quad({0, 0.028f, 0.01f}, {0.075f, 0, 0}, {0, -0.028f, 0.01f}, {-0.05f, 0, 0}, {1, 1}); p.at(Many + k, M_GREEN).add(leaf, MatrixMultiply(MatrixMultiply(MatrixScale(1.5f, 1.5f, 1.5f), MatrixRotateZ(k * 1.3f + j)), MatrixTranslate(q.x, q.y + 0.03f, q.z + (j % 4 ? 0.045f : -0.045f)))); }
                }
            }
            break;
        }
        case DoorType::Mirror: {
            // درفة واحدة تدور حول محورها الأوسط، ونصفاها متماثلان
            p.frame(w, h, 0.12f, 0.54f, M_BRASS);
            p.at(LeafA, M_WOODPANEL).box({0, h / 2, 0}, {w - 0.03f, h - 0.03f, 0.07f}, 0.01f);
            for (float s : {-1.0f, 1.0f}) for (float z : {-1.0f, 1.0f}) {
                p.at(LeafA, M_CHROME).box({s * w * 0.25f, h * 0.56f, z * 0.037f}, {w * 0.36f, h * 0.66f, 0.008f}, 0.003f);
                for (int k = 0; k < 4; k++) p.at(LeafA, M_BRASS).tube({{s * 0.05f, 0.18f + 0.03f * k, z * 0.045f}, {s * w * 0.2f, 0.10f + 0.10f * k, z * 0.05f}, {s * w * 0.44f, 0.20f + 0.10f * k, z * 0.045f}}, 0.008f, 6);
            }
            p.at(LeafA, M_BRASS).cylinder({0, 0, 0}, {0, h, 0}, 0.055f, 0.055f, 18);
            break;
        }
        case DoorType::Disc: {
            // قرص حجري يتدحرج داخل الجدار
            p.frame(w, h, 0.22f, 0.60f, M_CONCRETE_ROUGH);
            const float r = std::max(w, h) * 0.56f;
            Geo g;
            g.lathe({{0, -0.12f}, {r * 0.96f, -0.12f}, {r, -0.08f}, {r, 0.08f}, {r * 0.96f, 0.12f}, {0, 0.12f}}, 52);
            p.at(LeafA, M_CONCRETE_ROUGH).add(g, MatrixRotateX(PI / 2));
            // حلزون محفور كصدفة
            for (float s : {-1.0f, 1.0f}) {
                std::vector<Vector3> q;
                for (int k = 0; k <= 90; k++) { const float a = k * 0.17f, rr = r * 0.05f * expf(a * 0.185f); if (rr > r * 0.92f) break; q.push_back({cosf(a) * rr, sinf(a) * rr, s * 0.125f}); }
                p.at(LeafA, M_BRASS).tube(q, 0.022f, 8);
            }
            break;
        }
        case DoorType::Rings: {
            // حلقات جسم الدودة: قطع متراكبة تهبط الواحدة بعد الأخرى
            p.frame(w, h, 0.16f, 0.54f, M_RUST_PLATE);
            const int n = 7;
            for (int k = 0; k < n; k++) {
                Geo g;
                const float bh = h / n;
                g.box({0, bh / 2, 0}, {w - 0.02f, bh + 0.02f, 0.10f + 0.02f * (k % 2)}, 0.03f);
                p.at(Many + k, k % 2 ? M_RUST_PLATE : M_BRASS).add(g, MatrixTranslate(0, k * bh, 0));
                for (float x = -w / 2 + 0.12f; x < w / 2; x += 0.24f) for (float s : {-1.0f, 1.0f}) p.at(Many + k, M_BLACK).cylinder({x, (k + 0.5f) * bh, s * 0.05f}, {x, (k + 0.5f) * bh, s * 0.075f}, 0.02f, 0.014f, 8);
            }
            break;
        }
        case DoorType::Hex: {
            // خلايا نحل سداسية تنكمش كل واحدة في مكانها
            p.frame(w, h, 0.14f, 0.54f, M_BRASS);
            const float r = 0.27f, dx = r * 1.5f, dy = r * 1.732f;
            int k = 0;
            for (int i = 0; i * dx < w + r; i++) for (int j = 0; j * dy < h + dy; j++) {
                const float x = -w / 2 + i * dx, y = j * dy + (i % 2 ? dy / 2 : 0);
                if (x > w / 2 + 0.05f || y > h + 0.05f) continue;
                Geo g;
                g.cylinder({0, 0, -0.05f}, {0, 0, 0.05f}, r * 0.985f, r * 0.985f, 6);
                p.at(Many + k, k % 3 ? M_YELLOW : M_BRASS).add(g, MatrixIdentity());
                g = {};
                g.cylinder({0, 0, -0.062f}, {0, 0, 0.062f}, r * 0.62f, r * 0.62f, 6);
                p.at(Many + k, M_BLACK).add(g, MatrixIdentity());
                k++;
            }
            break;
        }
        case DoorType::Silk: {
            // نسيج عنكبوت: خيوط شعاعية وحلقات، ينسحب إلى أعلى
            p.frame(w, h, 0.10f, 0.5f, M_RUST_PLATE);
            Geo& g = p.at(LeafA, M_WHITE);
            const Vector2 c = {0.08f, h * 0.55f};
            const int n = 16;
            auto rim = [&](int k) { const float a = k * 2 * PI / n + 0.1f; const float e = std::min((w / 2 + (cosf(a) > 0 ? -c.x : c.x)) / std::max(0.01f, fabsf(cosf(a))), (sinf(a) > 0 ? h - c.y : c.y) / std::max(0.01f, fabsf(sinf(a)))); return Vector2{cosf(a) * e, sinf(a) * e}; };
            for (int k = 0; k < n; k++) {
                const Vector2 a = rim(k), b = rim((k + 1) % n);
                g.cylinder({c.x, c.y, 0}, {c.x + a.x, c.y + a.y, 0}, 0.006f, 0.006f, 5);
                for (int j = 1; j < 11; j++) { const float t = j / 11.0f; g.tube({{c.x + a.x * t, c.y + a.y * t, 0}, {c.x + (a.x + b.x) * 0.47f * t, c.y + (a.y + b.y) * 0.47f * t, 0.01f}, {c.x + b.x * t, c.y + b.y * t, 0}}, 0.0035f, 4); }
            }
            break;
        }
        case DoorType::Blast: {
            // باب غرفة التحكم: درفتان مسننتان متداخلتان
            p.frame(w, h, 0.26f, 0.60f, M_METAL2);
            p.rivets(Fixed, M_METAL, -w / 2 - 0.13f, w / 2 + 0.13f, 0.12f, h + 0.10f, 0.30f, 0.3f);
            const int n = 6;
            for (int k = 0; k < n; k++) {
                const float bite = k % 2 ? 0.14f : -0.14f, y = h * (k + 0.5f) / n;
                p.at(LeafA, M_BLUEMETAL).box({(-w / 2 + bite) / 2, y, 0}, {w / 2 + bite - 0.01f, h / n - 0.012f, 0.22f}, 0.012f);
                p.at(LeafB, M_METAL2).box({(w / 2 + bite) / 2, y, 0}, {w / 2 - bite - 0.01f, h / n - 0.012f, 0.22f}, 0.012f);
            }
            p.stripes(LeafA, -w / 2 + 0.04f, -0.18f, h * 0.42f, 0.16f, 0.114f);
            p.stripes(LeafB, 0.18f, w / 2 - 0.04f, h * 0.42f, 0.16f, 0.114f);
            break;
        }
    }
}
}  // namespace

void World::buildDoors() {
    for (size_t i = 0; i < doors.size(); i++) {
        Parts p;
        makeDoor(doors[i], p);
        for (auto& [key, g] : p.geo) {
            if (g.i.empty()) continue;
            for (Vertex& v : g.v) v.color = {255, 40, 0, 0};
            DoorPart part;
            part.kind = key.first;
            part.mat = key.second;
            part.mesh.upload(g);
            doorParts_[(int)i].push_back(part);
        }
    }
}

void World::drawDoor(const Door& d, const std::function<void(const Mesh3&, int, const Matrix&)>& emit) const {
    const auto it = doorParts_.find((int)(&d - doors.data()));
    if (it == doorParts_.end()) return;
    const Matrix base = trs(d.pos, d.yaw);
    const float o = d.open, e = o * o * (3 - 2 * o), shake = d.rattle > 0 ? sinf(d.rattle * 60) * 0.012f * d.rattle : 0;
    for (const DoorPart& p : it->second) {
        Matrix m = MatrixIdentity();
        if (p.kind != Fixed) switch (d.type) {
            case DoorType::Iron: {
                // العجلة تدور أولًا ثم ينزلق الباب داخل الجدار
                const float slide = smooth(0.35f, 1, o) * d.w * 0.98f;
                if (p.kind == Wheel) m = MatrixMultiply(MatrixRotateZ(smooth(0, 0.4f, o) * 5), MatrixTranslate(slide, d.h * 0.52f, 0));
                else m = MatrixTranslate(slide + shake, 0, 0);
                break;
            }
            case DoorType::Office: case DoorType::Steel: case DoorType::Locker:
                m = MatrixMultiply(MatrixRotateY(-e * 1.75f * d.swing + shake), MatrixTranslate(-d.w / 2, 0, 0));
                break;
            case DoorType::Double: {
                const float s = p.kind == LeafA ? -1.0f : 1.0f;
                m = MatrixMultiply(MatrixRotateY(s * e * 1.6f * d.swing), MatrixTranslate(s * d.w / 2, 0, 0));
                break;
            }
            case DoorType::Glass: m = MatrixTranslate((p.kind == LeafA ? -1 : 1) * e * d.w * 0.48f, 0, 0); break;
            case DoorType::Shutter: case DoorType::Bars: m = MatrixTranslate(shake, e * (d.h - 0.06f), 0); break;
            case DoorType::Keypad: m = MatrixTranslate(shake, (p.kind == LeafA ? -0.46f : 0.55f) * d.h * e, 0); break;
            case DoorType::White: m = MatrixTranslate(e * d.w * 0.97f + shake, 0, 0); break;
            case DoorType::Round: m = MatrixMultiply(MatrixRotateZ(-e * 3.4f), MatrixTranslate(e * d.h * 0.92f, d.h * 0.5f, 0)); break;
            case DoorType::Vent: m = MatrixMultiply(MatrixRotateX(-e * 1.5f), MatrixTranslate(0, 0.02f, -e * 0.14f)); break;
            case DoorType::Scissor: m = MatrixMultiply(MatrixScale(1 - 0.86f * e, 1, 1), MatrixTranslate(-d.w / 2, 0, 0)); break;
            case DoorType::Oak: case DoorType::Bronze: {
                const float s = p.kind == LeafA ? -1.0f : 1.0f;
                m = MatrixMultiply(MatrixRotateY(s * e * 1.55f * d.swing), MatrixTranslate(s * d.w / 2, 0, 0));
                break;
            }
            case DoorType::Shelf: m = MatrixTranslate(smooth(0.25f, 1, o) * d.w * 1.02f, 0, smooth(0, 0.3f, o) * 0.42f + shake); break;
            case DoorType::Push: case DoorType::Frost: m = MatrixMultiply(MatrixRotateY(-e * 1.7f * d.swing + shake), MatrixTranslate(-d.w / 2, 0, 0)); break;
            case DoorType::Vault: {
                const Matrix hinge = MatrixMultiply(MatrixRotateY(-smooth(0.3f, 1, o) * 1.6f * d.swing), MatrixTranslate(-d.w / 2, 0, 0));
                m = p.kind == Wheel ? MatrixMultiply(MatrixMultiply(MatrixRotateZ(smooth(0, 0.4f, o) * 6), MatrixTranslate(d.w * 0.5f, d.h * 0.5f, 0)), hinge) : hinge;
                break;
            }
            case DoorType::Grid: m = MatrixMultiply(MatrixRotateX(-e * 1.5f), MatrixTranslate(shake, 0.02f, -e * 0.06f)); break;
            case DoorType::Tilt: m = MatrixMultiply(MatrixRotateX(-e * 1.50f), MatrixTranslate(0, d.h, shake)); break;
            case DoorType::Slab: m = MatrixTranslate(shake, o * d.h * 0.97f, 0); break;
            case DoorType::Petal: {
                const float s = e * 0.92f;
                const Vector2 way = p.kind == LeafA ? Vector2{0, -d.h / 2} : p.kind == LeafB ? Vector2{d.w / 2, 0} : p.kind == LeafC ? Vector2{0, d.h / 2} : Vector2{-d.w / 2, 0};
                m = MatrixTranslate(way.x * s, way.y * s, 0);
                break;
            }
            case DoorType::Iris: {
                const float a = (p.kind - Many) * PI / 4, r = d.w * 0.5f;
                const float k = 1 - 0.84f * e;
                m = MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixScale(k, k, 1), MatrixRotateZ(-e * 1.15f)), MatrixTranslate(r, 0, 0)), MatrixRotateZ(a + e * 0.5f)), MatrixTranslate(0, d.h * 0.5f, 0));
                break;
            }
            case DoorType::Strips: {
                const int k = p.kind - Many, n = (int)(d.w / 0.2f);
                const float side = k * 2 < n ? -1.0f : 1.0f, x = -d.w / 2 + (k + 0.5f) * d.w / n, end = side * (d.w / 2 - 0.03f - 0.012f * (k * 2 < n ? k : n - 1 - k));
                m = MatrixMultiply(MatrixMultiply(MatrixRotateY(e * 1.2f), MatrixRotateX(sinf(o * 9 + k) * 0.10f * (1 - fabsf(2 * o - 1)) + shake)), MatrixTranslate(mixf(x, end, e), d.h - 0.05f, 0));
                break;
            }
            case DoorType::Airlock:
                m = p.kind == LeafC ? MatrixTranslate(0, smooth(0, 0.6f, o) * d.h * 0.97f, 0) : MatrixTranslate((p.kind == LeafA ? -1 : 1) * smooth(0.4f, 1, o) * d.w * 0.34f, 0, shake);
                break;
            case DoorType::Sluice: case DoorType::Silk: m = p.kind == LeafA && d.type == DoorType::Silk ? MatrixMultiply(MatrixScale(1, 1 - 0.9f * e, 1), MatrixTranslate(shake, e * d.h * 0.9f, 0)) : MatrixTranslate(shake, o * (d.h - 0.05f), 0); break;
            case DoorType::Hatch: {
                const Matrix hinge = MatrixMultiply(MatrixRotateY(-smooth(0.3f, 1, o) * 1.7f * d.swing + shake), MatrixTranslate(-d.w / 2, 0, 0));
                m = p.kind == Wheel ? MatrixMultiply(MatrixMultiply(MatrixRotateZ(smooth(0, 0.4f, o) * 6), MatrixTranslate(d.w * 0.5f, d.h * 0.5f, 0)), hinge) : hinge;
                break;
            }
            case DoorType::Vines: case DoorType::Roots: {
                const int k = p.kind - Many;
                const float t = smooth(k * 0.03f, 0.6f + k * 0.028f, o);
                m = MatrixTranslate((k % 2 ? -1 : 1) * t * (d.w + 0.02f), t * 0.1f * sinf(k * 2.0f) + shake, 0);
                break;
            }
            case DoorType::Mirror: m = MatrixRotateY(e * PI / 2 + shake); break;
            case DoorType::Disc: m = MatrixMultiply(MatrixRotateZ(-e * 2.2f + shake), MatrixTranslate(e * std::max(d.w, d.h) * 1.12f, d.h * 0.5f, 0)); break;
            case DoorType::Rings: {
                const int k = p.kind - Many;
                m = MatrixTranslate(shake, -d.h / 7 * k * smooth(0, 1, o) - smooth(0.2f, 1, o) * d.h / 7 * 1.02f, 0);
                break;
            }
            case DoorType::Hex: {
                const float r = 0.27f, dx = r * 1.5f, dy = r * 1.732f;
                int k = 0;
                Vector2 c{};
                for (int i = 0; i * dx < d.w + r; i++) for (int j = 0; j * dy < d.h + dy; j++) {
                    const float x = -d.w / 2 + i * dx, y = j * dy + (i % 2 ? dy / 2 : 0);
                    if (x > d.w / 2 + 0.05f || y > d.h + 0.05f) continue;
                    if (k++ == p.kind - Many) c = {x, y};
                }
                const float t = smooth(0, 0.45f, o * 1.45f - 0.45f * sat(c.y / d.h)), s = std::max(0.02f, 1 - t);
                m = MatrixMultiply(MatrixMultiply(MatrixScale(s, s, s), MatrixRotateZ(t * 2 + shake)), MatrixTranslate(c.x, c.y, 0));
                break;
            }
            case DoorType::Blast: m = MatrixTranslate((p.kind == LeafA ? -1 : 1) * e * (d.w * 0.5f + 0.12f) + shake, 0, 0); break;
            case DoorType::Jammed: m = MatrixMultiply(MatrixRotateZ(0.035f), MatrixTranslate(0.02f, 0, 0)); break;
        }
        emit(p.mesh, p.mat, MatrixMultiply(m, base));
    }
}

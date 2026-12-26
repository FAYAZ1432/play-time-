// نحت جسد الوحش: رأس طويل بستة عيون وفك متدل، وظهر محدب بأشواك، وأطراف عضلية بأيد ذات مخالب.
// لون الرأس: r ظل التلامس، وg جلد عارٍ محمر، وa طول الوبر.
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include "Monster.h"
#include "Sdf.h"

namespace {
using sdf::smin;
using sdf::smax;
float n3(Vector3 p) { return sdf::noise(p); }
// ألياف عضلية ممتدة على المحور Y
float fibre(Vector3 p, float around) { return n3({p.x * around, p.y * around * 0.16f, p.z * around}); }

// ناب منحنٍ طوله وحدة واحدة على +Y ويميل نحو -Z
Geo hook(float r0, float bend, int sides, int rings = 14) {
    std::vector<Vector3> c;
    for (int k = 0; k <= rings; k++) { const float t = k / (float)rings; c.push_back({0, t, -bend * t * t}); }
    Geo g;
    for (int k = 0; k <= rings; k++) {
        const float t = k / (float)rings, r = r0 * powf(1 - t, 0.72f) + 0.004f;
        const Vector3 d = Vector3Normalize(c[std::min(rings, k + 1)] - c[std::max(0, k - 1)]), x = {1, 0, 0}, z = Vector3CrossProduct(x, d);
        for (int j = 0; j <= sides; j++) {
            const float a = 2 * PI * j / sides;
            const Vector3 o = x * cosf(a) + z * sinf(a);
            g.v.push_back({c[k] + o * r, o, {j / (float)sides, t}, {(unsigned char)(80 + 175 * sat(t * 2.2f)), 0, 0, 0}});
        }
    }
    for (int k = 0; k < rings; k++) for (int j = 0; j < sides; j++) { const unsigned q = k * (sides + 1) + j, n = q + sides + 1; for (unsigned i : {q, q + 1, n, q + 1, n + 1, n}) g.i.push_back(i); }
    return g;
}

// يلوّن الجلد والوبر: hair من 0 (جلد عارٍ) إلى 1 (فرو كثيف)
template <class F> Geo coat(Geo g, F hair) {
    for (Vertex& v : g.v) {
        const float a = sat(hair(v.pos, v.normal));
        v.color.g = (unsigned char)(255 * (1 - smooth(0.25f, 0.8f, a)));
        v.color.a = (unsigned char)(255 * a);
    }
    return g;
}

// يرفع شبكة مكسوة بعد أن يقدّم مثلثات الوبر على الجلد العاري، فلا تُكرر القشور إلا حيث يوجد شعر
void dress(Mesh3& m, Geo g) {
    std::vector<unsigned> hair, bare;
    for (size_t k = 0; k + 2 < g.i.size(); k += 3) {
        const int a = std::max({(int)g.v[g.i[k]].color.a, (int)g.v[g.i[k + 1]].color.a, (int)g.v[g.i[k + 2]].color.a});
        for (int j = 0; j < 3; j++) (a > 20 ? hair : bare).push_back(g.i[k + j]);
    }
    const int n = (int)hair.size();
    hair.insert(hair.end(), bare.begin(), bare.end());
    g.i = hair;
    m.upload(g);
    m.hairy = std::max(n, 3);
}

// نسخة خشنة للظلال: تُجمع الرؤوس المتقاربة في رأس واحد وتسقط المثلثات المنطبقة
Geo coarse(const Geo& g, float cell) {
    Geo o;
    std::map<std::array<int, 3>, unsigned> at;
    std::vector<unsigned> to(g.v.size());
    std::vector<int> n;
    for (size_t k = 0; k < g.v.size(); k++) {
        const Vector3 p = g.v[k].pos;
        const auto [it, fresh] = at.insert({{(int)floorf(p.x / cell), (int)floorf(p.y / cell), (int)floorf(p.z / cell)}, (unsigned)o.v.size()});
        if (fresh) { o.v.push_back(g.v[k]); n.push_back(1); } else { o.v[it->second].pos = o.v[it->second].pos + p; n[it->second]++; }
        to[k] = it->second;
    }
    for (size_t k = 0; k < o.v.size(); k++) o.v[k].pos = o.v[k].pos / (float)n[k];
    for (size_t k = 0; k + 2 < g.i.size(); k += 3) {
        const unsigned a = to[g.i[k]], b = to[g.i[k + 1]], c = to[g.i[k + 2]];
        if (a != b && b != c && a != c) for (unsigned i : {a, b, c}) o.i.push_back(i);
    }
    return o;
}

// ---- الرأس يواجه -Z
float upperMouth(Vector3 p) { return sdf::ellipsoid(p, {0, -0.13f, -0.19f}, {0.148f, 0.135f, 0.215f}); }
float skullBase(Vector3 p) {
    float d = sdf::ellipsoid(p, {0, 0.085f, 0.03f}, {0.235f, 0.195f, 0.27f});
    d = smin(d, sdf::ellipsoid(p, {0, 0.045f, -0.24f}, {0.185f, 0.135f, 0.225f}), 0.09f);          // خطم عريض قصير
    d = smin(d, sdf::capsule(p, {0, 0.20f, -0.04f}, {0, 0.115f, -0.38f}, 0.060f, 0.040f), 0.07f);    // عرف الجمجمة
    for (float s : {-1.0f, 1.0f}) {
        d = smin(d, sdf::capsule(p, {s * 0.215f, 0.02f, 0.02f}, {s * 0.155f, -0.015f, -0.33f}, 0.062f, 0.040f), 0.05f);   // عظم الوجنة
        d = smin(d, sdf::capsule(p, {s * 0.075f, 0.185f, -0.30f}, {s * 0.215f, 0.165f, -0.12f}, 0.032f, 0.036f), 0.045f); // حاجب
        d = smax(d, -(Vector3Distance(p, {s * 0.040f, 0.070f, -0.462f}) - 0.013f), 0.014f);        // منخر
    }
    return d;
}
// نقطة على سطح الرأس من جهة معلومة
Vector3 onFace(Vector3 from, Vector3 dir) {
    dir = Vector3Normalize(dir);
    for (int k = 0; k < 80; k++) { const float d = skullBase(from); if (d < 0.0008f) break; from = from + dir * (d * 0.7f); }
    return from;
}
struct Rim { Vector3 at, out; };
Rim upperRim(float t) {                 // t من -1 إلى 1 حول الفك العلوي
    const float a = t * 1.95f;
    return {{sinf(a) * 0.158f, -0.052f, -0.215f - cosf(a) * 0.222f}, {sinf(a), 0, -cosf(a)}};
}
Rim lowerRim(float t) {
    const float s = t < 0 ? -1.0f : 1.0f, u = 1 - fabsf(t);        // 0 عند المفصل، 1 عند الذقن
    const Vector3 a = {s * 0.150f, -0.070f, 0.0f}, b = {s * 0.115f, -0.095f, -0.27f}, c = {0, -0.105f, -0.435f};
    const Vector3 q = u < 0.6f ? Vector3Lerp(a, b, u / 0.6f) : Vector3Lerp(b, c, (u - 0.6f) / 0.4f);
    return {q, Vector3Normalize({s * (1 - u * u), 0, -u * u})};
}
}  // namespace

void Monster::sculpt() {
    auto dress = [this](Mesh3& m, const Geo& g) {
        ::dress(m, g);
        shade_.emplace_back(&m, std::make_unique<Mesh3>());
        shade_.back().second->upload(coarse(g, 0.045f));
    };
    // ---------------- الجمجمة
    for (float s : {-1.0f, 1.0f}) for (const Vector3 q : {Vector3{0.074f, 0.078f, 0.0270f}, Vector3{0.150f, 0.052f, 0.0225f}, Vector3{0.140f, 0.143f, 0.0215f}}) {
        const Vector3 out = Vector3Normalize({s * q.x * 2.2f, q.y * 0.9f, -0.62f});
        const Vector3 at = onFace(Vector3{s * q.x, q.y, -0.20f} + out * 0.5f, out * -1.0f);
        eyes_.push_back({at.x - out.x * q.z * 0.12f, at.y - out.y * q.z * 0.12f, at.z - out.z * q.z * 0.12f, q.z});
    }
    const std::vector<Vector4> eyes = eyes_;
    auto skull = [eyes](Vector3 p) {
        float d = skullBase(p);
        for (const Vector4& e : eyes) {
            const float r = Vector3Distance(p, {e.x, e.y, e.z});
            d = smin(d, fabsf(r - e.w * 1.22f) + 0.004f + 0.5f * std::max(0.0f, r - e.w * 1.3f), 0.016f);       // جفن حول كل عين
            d = smax(d, -(r - e.w * 1.08f), 0.008f);
        }
        d = smax(d, -upperMouth(p), 0.02f);
        d = smax(d, -(p.y + 0.055f + 1.25f * std::max(0.0f, p.z + 0.03f)), 0.03f);
        const float face = smooth(0.10f, -0.15f, p.z);
        d += (0.007f * n3(p * 13) + 0.0085f * n3(p * 31) + 0.0060f * (0.5f - fabsf(n3(p * 47)))) * (0.5f + 0.5f * face);
        d += 0.0055f * sinf(p.y * 95 + 4 * n3(p * 9)) * smooth(0.10f, 0.02f, p.y) * face;                      // تجاعيد الشفة
        return d;
    };
    auto faceHair = [eyes](Vector3 p, Vector3) {
        float a = smooth(-0.16f, 0.10f, p.z) * smooth(-0.06f, 0.10f, p.y + 0.12f * n3(p * 8));
        a = std::max(a, 0.62f * smooth(0.17f, 0.23f, p.y + 0.03f * n3(p * 16)) * smooth(-0.42f, -0.10f, p.z));
        for (const Vector4& e : eyes) a *= smooth(e.w * 1.2f, e.w * 2.3f, Vector3Distance(p, {e.x, e.y, e.z}));
        return a;
    };
    Geo bone = coat(sdf::mesh(skull, {-0.36f, -0.36f, -0.56f}, {0.36f, 0.36f, 0.38f}, 0.0112f), faceHair);
    for (Vertex& v : bone.v) for (const Vector4& e : eyes) v.color.r = (unsigned char)(v.color.r * mixf(0.12f, 1, smooth(e.w * 1.05f, e.w * 1.9f, Vector3Distance(v.pos, {e.x, e.y, e.z}))));      // محاجر داكنة تفصل العيون
    dress(skull_, bone);

    // ---------------- الفك السفلي: عظم طويل ينتهي بذقن مدبب
    auto jaw = [](Vector3 p) {
        const Vector3 q = {fabsf(p.x), p.y, p.z};
        float d = sdf::capsule(q, {0.165f, -0.085f, 0.09f}, {0.122f, -0.130f, -0.27f}, 0.050f, 0.038f);
        d = smin(d, sdf::capsule(q, {0.122f, -0.130f, -0.27f}, {0.0f, -0.140f, -0.44f}, 0.038f, 0.034f), 0.03f);
        d = smin(d, sdf::capsule(p, {0, -0.150f, -0.43f}, {0, -0.265f, -0.52f}, 0.040f, 0.007f), 0.035f);
        d = smin(d, sdf::ellipsoid(p, {0, -0.165f, -0.14f}, {0.150f, 0.036f, 0.30f}), 0.035f);
        for (int k = 0; k < 5; k++) d = smin(d, sdf::capsule(q, {0.05f + 0.018f * k, -0.185f, -0.36f + k * 0.085f}, {0.052f + 0.018f * k, -0.215f - 0.02f * (k % 2), -0.37f + k * 0.085f}, 0.014f, 0.003f), 0.02f);
        return d + 0.009f * n3(p * 14) + 0.004f * n3(p * 36);
    };
    dress(jaw_, coat(sdf::mesh(jaw, {-0.26f, -0.32f, -0.58f}, {0.26f, 0.02f, 0.20f}, 0.0115f), [](Vector3 p, Vector3 n) { return 0.8f * smooth(-0.12f, 0.06f, p.z) * smooth(0.2f, -0.4f, n.y); }));

    // جوف الفم والحلق، واللسان
    Geo gum = sdf::mesh([](Vector3 p) {
        float d = fabsf(upperMouth(p) + 0.004f) - 0.007f;
        d = smax(d, -(p.y + 0.062f), 0.01f);
        return d + 0.004f * sinf(p.z * 130 + 3 * n3(p * 12));
    }, {-0.2f, -0.10f, -0.45f}, {0.2f, 0.05f, 0.08f}, 0.012f);
    for (Vertex& v : gum.v) v.color.r = (unsigned char)(v.color.r * mixf(0.10f, 1, smooth(-0.06f, -0.36f, v.pos.z)));
    flesh_.upload(gum);
    Geo throat;
    throat.sphere({0, 0, 0}, 1, 22, 16);
    for (Vertex& v : throat.v) v.color.r = 26;
    maw_.upload(throat);
    Geo tongue = sdf::mesh([](Vector3 p) {
        float d = sdf::capsule(p, {0, -0.125f, 0.02f}, {0, -0.108f, -0.22f}, 0.060f, 0.045f);
        d = smin(d, sdf::capsule(p, {0, -0.108f, -0.22f}, {0.015f, -0.075f, -0.37f}, 0.042f, 0.012f), 0.03f);
        d = smax(d, -sdf::capsule(p, {0, -0.060f, 0.0f}, {0, -0.058f, -0.30f}, 0.012f, 0.008f), 0.02f);
        return d + 0.0035f * n3(p * 55);
    }, {-0.1f, -0.21f, -0.42f}, {0.1f, 0.0f, 0.1f}, 0.012f);
    for (Vertex& v : tongue.v) v.color.r = (unsigned char)(v.color.r * mixf(0.15f, 1, smooth(0.0f, -0.28f, v.pos.z)));
    tongue_.upload(tongue);

    auto teeth = [&](bool lower, int n, float lo, float hi, float inward) {
        for (int k = 0; k < n; k++) {
            const float t = -0.97f + 1.94f * (k + 0.5f) / n, h = 0.5f + 0.5f * sinf(k * 2.71f + (lower ? 1.9f : 0.4f));
            const Rim r = lower ? lowerRim(t) : upperRim(t);
            Tooth q;
            q.out = r.out;
            q.base = r.at - r.out * inward + Vector3{0, lower ? -0.012f : 0.012f, 0};
            q.axis = {0.10f * sinf(k * 5.3f), 0, 0.10f * cosf(k * 3.7f)};
            q.len = mixf(lo, hi, h * h) * mixf(0.62f, 1.0f, smooth(1.0f, 0.55f, fabsf(t)));
            q.lower = lower;
            q.row = inward > 0.02f;
            teeth_.push_back(q);
        }
    };
    teeth(false, 21, 0.060f, 0.185f, 0.004f);
    teeth(false, 13, 0.045f, 0.085f, 0.032f);
    teeth(true, 23, 0.055f, 0.135f, 0.0f);
    teeth(true, 12, 0.035f, 0.070f, 0.024f);
    {
        Geo rows[2], one = hook(0.066f, 0.26f, 9, 8);
        for (const Tooth& t : teeth_) {
            const Vector3 tip = Vector3Normalize(Vector3{0, t.lower ? 1.0f : -1.0f, 0} + t.out * (t.lower ? 0.16f : 0.10f) + t.axis);
            const Vector3 x = Vector3Normalize(Vector3CrossProduct(tip, t.out)), z = Vector3CrossProduct(x, tip);
            rows[t.lower].add(one, basis(x * t.len, tip * t.len, z * t.len, t.base));
        }
        for (int k = 0; k < 2; k++) tooth_[k].upload(rows[k]);
    }

    Geo eye;
    eye.sphere({0, 0, 0}, 1, 24, 18);
    eye_.upload(eye);
    // أذن خفاشية طويلة مجوفة من الأمام
    auto ear = [](Vector3 p) {
        const float bend = 0.10f * p.y * p.y / 0.2f;
        p.z -= bend;
        const float t = sat(p.y / 0.46f), w = mixf(0.088f, 0.013f, powf(t, 0.8f));
        const Vector3 q = {p.x, 0, p.z * 1.9f};
        float d = (Vector3Length(q) - w) * 0.6f;
        const Vector3 c = {p.x, 0, (p.z + w * 0.42f) * 1.6f};
        d = smax(d, -(Vector3Length(c) - w * 0.74f) * 0.6f, 0.010f);
        d = smax(d, std::max(p.y - 0.46f, -p.y - 0.06f), 0.01f);
        return d + 0.0035f * n3(p * 30);
    };
    dress(ear_, coat(sdf::mesh(ear, {-0.12f, -0.09f, -0.12f}, {0.12f, 0.50f, 0.20f}, 0.0115f), [](Vector3 p, Vector3 n) { return 0.55f * smooth(0.1f, 0.7f, n.z) * smooth(0.34f, 0.0f, p.y); }));

    // ---------------- الرقبة: عرف كثيف بين الرأس والكتفين، +Y نحو الرأس و+Z نحو الظهر
    dress(neck_, coat(sdf::mesh([](Vector3 p) {
        float d = sdf::capsule(p, {0, 0, 0}, {0, 0.50f, 0}, 0.255f, 0.185f);
        for (float s : {-1.0f, 1.0f}) d = smin(d, sdf::capsule(p, {s * 0.17f, 0.0f, -0.08f}, {s * 0.12f, 0.50f, -0.04f}, 0.080f, 0.055f), 0.05f);
        return d + 0.012f * fibre(p, 26);
    }, {-0.34f, -0.32f, -0.34f}, {0.34f, 0.74f, 0.34f}, 0.034f), [](Vector3 p, Vector3 n) { return smooth(-0.75f, 0.05f, n.z + 0.35f * n3(p * 7)); }));

    // ---------------- فقرات الجسد: صدر عميق وأضلاع، وظهر مكسو، وجنبان عاريان
    for (int k = 0; k < kSegments; k++) {
        const float g = kGirth[k];
        Geo b = sdf::mesh([g, k](Vector3 p) {
            float d = sdf::ellipsoid(p, {0, 0, 0}, {g * 0.94f, 0.235f, g * 1.06f});
            d = smin(d, sdf::ellipsoid(p, {0, 0, g * 0.62f}, {g * 0.34f, 0.20f, g * 0.50f}), 0.08f);       // سلسلة الظهر
            if (k < 3) for (float s : {-1.0f, 1.0f}) d = smin(d, sdf::ellipsoid(p, {s * g * 0.72f, 0, g * 0.20f}, {g * 0.42f, 0.20f, g * 0.60f}), 0.07f);   // الكتفان
            d += 0.016f * sinf(p.y * 52 + p.z * 6) * smooth(g * 0.25f, g * 0.75f, fabsf(p.x));            // أضلاع
            return d + 0.014f * n3(p * 9) + 0.006f * n3(p * 27);
        }, {-g * 1.35f - 0.05f, -0.30f, -g * 1.35f - 0.05f}, {g * 1.35f + 0.05f, 0.30f, g * 1.35f + 0.05f}, 0.035f);
        const float shift = k * 3.7f;
        dress(segment_[k], coat(b, [g, shift](Vector3 p, Vector3 n) { return smooth(-0.30f, 0.50f, n.z + 0.85f * n3(Vector3{p.x * 6, p.y * 5 + shift, p.z * 6})); }));
    }
    {   // أشواك الظهر
        Geo g, h = hook(0.20f, 0.45f, 9, 8);
        for (int k = 0; k < 7; k++) {
            const float a = (k - 3) * 0.34f, s = (k == 3 ? 0.36f : 0.13f + 0.10f * (k % 2));
            const Matrix tip = MatrixMultiply(MatrixMultiply(MatrixScale(s, s, s), MatrixRotateX(PI / 2 - 0.35f)), MatrixRotateY(a));
            g.add(h, MatrixMultiply(tip, MatrixTranslate(sinf(a) * 0.94f, k % 2 ? 0.25f : -0.15f, cosf(a) * (k == 3 ? 1.10f : 1.0f))));
        }
        spikes_.upload(g);
    }

    // ---------------- الأطراف: كل عظمة على +Y، و+Z نحو أعلى الطرف وخارجه
    for (int k = 0; k < 4; k++) {
        const float a = kLegR[k], b = kLegR[k + 1], len = kBone[k];
        Geo g = sdf::mesh([=](Vector3 p) {
            float d = sdf::capsule(p, {0, 0, 0}, {0, len, 0}, a, b);
            if (k == 0) d = smin(d, sdf::ellipsoid(p, {0, len * 0.6f, 0.02f}, {a * 1.35f, len * 0.95f, a * 1.45f}), 0.05f);             // الكتف
            if (k == 1) {
                d = smin(d, sdf::ellipsoid(p, {0, len * 0.36f, a * 0.62f}, {a * 0.86f, len * 0.36f, a * 0.80f}), 0.035f);
                d = smin(d, sdf::ellipsoid(p, {0, len * 0.44f, -a * 0.58f}, {a * 0.74f, len * 0.34f, a * 0.70f}), 0.035f);
            }
            if (k == 2) {
                for (float s : {-1.0f, 1.0f}) d = smin(d, sdf::ellipsoid(p, {s * a * 0.50f, len * 0.27f, a * 0.24f}, {a * 0.62f, len * 0.33f, a * 0.80f}), 0.03f);
                d = smin(d, sdf::capsule(p, {0, len * 0.2f, -a * 0.7f}, {0, len, -b * 0.7f}, 0.030f, 0.018f), 0.03f);                     // وتر
            }
            return d + 0.019f * fibre(p, 36) + 0.008f * fibre(p, 80) + 0.004f * n3(p * 34);
        }, {-a * 1.9f - 0.04f, -a * 1.4f - 0.06f, -a * 1.9f - 0.04f}, {a * 1.9f + 0.04f, len + a * 1.4f + 0.06f, a * 1.9f + 0.04f}, 0.0235f);
        const float shift = k * 5.1f, more = k == 0 ? 0.55f : k == 3 ? -0.45f : 0;
        dress(limb_[k], coat(g, [shift, more, len, k](Vector3 p, Vector3 n) {
            const float elbow = k == 1 ? smooth(len * 0.62f, len, p.y) : k == 2 ? smooth(len * 0.35f, 0, p.y) : 0;
            return smooth(0.30f, 0.95f, n.z * 0.80f + more + 0.40f * elbow + 0.7f * n3(Vector3{p.x * 8, p.y * 5 + shift, p.z * 8}));
        }));
    }
    {   // يد: راحة وأربعة أصابع وإبهام، الأصابع نحو -Z والأرض عند y=0
        struct Finger { Vector3 a, b, c; float r; };
        const Finger f[5] = {{{-0.055f, 0.085f, -0.05f}, {-0.135f, 0.120f, -0.165f}, {-0.185f, 0.062f, -0.265f}, 0.031f},
                             {{-0.020f, 0.090f, -0.08f}, {-0.048f, 0.135f, -0.215f}, {-0.062f, 0.066f, -0.335f}, 0.034f},
                             {{0.022f, 0.090f, -0.08f}, {0.050f, 0.132f, -0.210f}, {0.070f, 0.064f, -0.325f}, 0.034f},
                             {{0.055f, 0.085f, -0.05f}, {0.138f, 0.116f, -0.150f}, {0.195f, 0.060f, -0.240f}, 0.030f},
                             {{0.050f, 0.080f, 0.02f}, {0.125f, 0.085f, 0.045f}, {0.175f, 0.050f, -0.015f}, 0.027f}};
        std::vector<Finger> fs(f, f + 5);
        Geo hand = sdf::mesh([fs](Vector3 p) {
            float d = sdf::ellipsoid(p, {0, 0.080f, -0.015f}, {0.092f, 0.046f, 0.098f});
            d = smin(d, sdf::capsule(p, {0, 0.17f, 0.03f}, {0, 0.09f, 0.0f}, 0.056f, 0.056f), 0.04f);
            for (const Finger& q : fs) {
                float e = std::min(sdf::capsule(p, q.a, q.b, q.r, q.r * 0.86f), sdf::capsule(p, q.b, q.c, q.r * 0.90f, q.r * 0.68f));
                e = smin(e, Vector3Distance(p, q.b) - q.r * 1.12f, 0.012f);
                d = smin(d, e, 0.016f);
            }
            return d + 0.0055f * n3(p * 32) + 0.003f * n3(p * 70);
        }, {-0.26f, -0.01f, -0.42f}, {0.26f, 0.26f, 0.16f}, 0.0120f);
        dress(hand_, coat(hand, [](Vector3 p, Vector3 n) { return 0.6f * smooth(0.1f, 0.8f, n.y + 0.5f * n3(p * 14)) * smooth(-0.20f, 0.03f, p.z); }));
        Geo claws, h = hook(0.135f, 0.42f, 12);
        for (const Finger& q : fs) {
            const Vector3 d = Vector3Normalize(Vector3{q.c.x - q.b.x, 0, q.c.z - q.b.z});
            const float s = q.r * 5.6f, yaw = atan2f(-d.x, -d.z);
            // الناب على +Y يميل نحو -Z؛ نلقيه إلى الأمام ثم ينحني نحو الأرض
            const Matrix m = MatrixMultiply(MatrixMultiply(MatrixScale(s, s, s), MatrixMultiply(MatrixRotateY(PI), MatrixRotateX(-PI / 2 + 0.05f))), MatrixMultiply(MatrixRotateY(yaw), MatrixTranslate(q.c.x - d.x * 0.012f, q.c.y + 0.008f, q.c.z - d.z * 0.012f)));
            claws.add(h, m);
        }
        claw_.upload(claws);
    }
    Geo strand;
    strand.lathe({{0.0f, 0.0f}, {1.0f, 0.02f}, {0.62f, 0.3f}, {0.5f, 0.55f}, {0.66f, 0.8f}, {1.0f, 0.98f}, {0.0f, 1.0f}}, 8);
    strand_.upload(strand);
}

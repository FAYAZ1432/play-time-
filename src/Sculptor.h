// أدوات نحت العينات، تشترك فيها ملفات الأجنحة.
#pragma once
#include <cmath>
#include "Sdf.h"
#include "World.h"

using sdf::capsule;
using sdf::ellipsoid;
using sdf::noise;
using sdf::smax;
using sdf::smin;

inline Material3 matte(Vector3 c, float rough = 0.6f, float rim = 0) {
    Material3 m;
    m.tint = c;
    m.rough = rough;
    m.metal = 0;
    m.rim = rim;
    return m;
}

struct Sculptor {
    World& w;
    Model3 m;

    ModelPart& part(const Geo& g, const Material3& mat) {
        ModelPart p;
        p.mesh.upload(g);
        p.mat = mat;
        m.parts.push_back(std::move(p));
        return m.parts.back();
    }
    void fur(const Geo& g, float length, float density, Vector3 root, Vector3 tip, Vector3 high) {
        ModelPart& p = part(g, matte(Vector3Lerp(root, tip, 0.45f), 0.8f));
        p.fur = length;
        p.furDensity = density;
        p.look.root = root;
        p.look.tip = tip;
        p.look.highlight = high;
    }
    void done(const char* name) { w.addModel(name, std::move(m)); m = Model3(); }
};

inline Geo hairy(Geo g, const std::function<float(Vector3)>& amount) {
    for (Vertex& v : g.v) v.color.a = (unsigned char)(255 * sat(amount(v.pos)));
    return g;
}
inline Geo balls(const std::vector<Vector4>& at) {
    Geo g;
    for (const Vector4& b : at) g.sphere({b.x, b.y, b.z}, b.w, 16, 12);
    return g;
}

inline Material3 jelly(Vector3 c, float glow = 0.02f) {
    Material3 m = matte(c, 0.16f, 0.9f);
    m.emissive = c * glow;
    return m;
}
inline Geo flagella(Vector3 from, Vector3 dir, int n, float len, float r, float spread) {
    Geo g;
    for (int k = 0; k < n; k++) {
        std::vector<Vector3> p;
        const float a = 2 * PI * k / n;
        for (int i = 0; i <= 22; i++) {
            const float t = i / 22.0f, w = sinf(t * 11 + k) * 0.018f * t;
            p.push_back(from + dir * (t * len) + Vector3{cosf(a) * spread * t + w, sinf(a) * spread * t + w * 0.7f + (dir.y == 0 ? 0 : 0), dir.x ? cosf(a * 2) * spread * t : 0});
        }
        g.tube(p, r, 6);
    }
    return g;
}

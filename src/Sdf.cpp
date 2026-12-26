#include "Sdf.h"
#include <algorithm>
#include <cmath>
#include <thread>

namespace sdf {
float capsule(Vector3 p, Vector3 a, Vector3 b, float ra, float rb) {
    const Vector3 pa = p - a, ba = b - a;
    const float h = sat(Vector3DotProduct(pa, ba) / std::max(1e-9f, Vector3DotProduct(ba, ba)));
    return Vector3Length(pa - ba * h) - mixf(ra, rb, h);
}
float ellipsoid(Vector3 p, Vector3 c, Vector3 r) {
    const Vector3 q = p - c;
    const float k0 = Vector3Length(q / r), k1 = Vector3Length(q / (r * r));
    return k1 < 1e-6f ? -std::min({r.x, r.y, r.z}) : k0 * (k0 - 1) / k1;
}
float box(Vector3 p, Vector3 c, Vector3 h, float round) {
    const Vector3 q = {fabsf(p.x - c.x) - h.x + round, fabsf(p.y - c.y) - h.y + round, fabsf(p.z - c.z) - h.z + round};
    return Vector3Length({std::max(q.x, 0.0f), std::max(q.y, 0.0f), std::max(q.z, 0.0f)}) + std::min(0.0f, std::max({q.x, q.y, q.z})) - round;
}
float noise(Vector3 p) {
    auto hash = [](int x, int y, int z) { unsigned h = x * 374761393u + y * 668265263u + z * 2147483647u; h = (h ^ (h >> 13)) * 1274126177u; return ((h ^ (h >> 16)) & 0xffff) / 32767.5f - 1; };
    const int x = (int)floorf(p.x), y = (int)floorf(p.y), z = (int)floorf(p.z);
    auto f = [](float t) { return t * t * (3 - 2 * t); };
    const float u = f(p.x - x), v = f(p.y - y), w = f(p.z - z);
    float r[2];
    for (int k = 0; k < 2; k++) r[k] = mixf(mixf(hash(x, y, z + k), hash(x + 1, y, z + k), u), mixf(hash(x, y + 1, z + k), hash(x + 1, y + 1, z + k), u), v);
    return mixf(r[0], r[1], w);
}

Geo mesh(const Field& f, Vector3 lo, Vector3 hi, float cell) {
    const int nx = (int)ceilf((hi.x - lo.x) / cell) + 1, ny = (int)ceilf((hi.y - lo.y) / cell) + 1, nz = (int)ceilf((hi.z - lo.z) / cell) + 1;
    std::vector<float> d((size_t)nx * ny * nz);
    auto id = [&](int x, int y, int z) { return ((size_t)z * ny + y) * nx + x; };
    std::vector<std::thread> pool;
    const int threads = 8;
    for (int t = 0; t < threads; t++)
        pool.emplace_back([&, t] {
            for (int z = t; z < nz; z += threads)
                for (int y = 0; y < ny; y++)
                    for (int x = 0; x < nx; x++) d[id(x, y, z)] = f({lo.x + x * cell, lo.y + y * cell, lo.z + z * cell});
        });
    for (std::thread& t : pool) t.join();

    // شبكة سطحية: رأس واحد لكل خلية يقطعها السطح
    Geo g;
    std::vector<int> vert((size_t)nx * ny * nz, -1);
    for (int z = 0; z + 1 < nz; z++)
        for (int y = 0; y + 1 < ny; y++)
            for (int x = 0; x + 1 < nx; x++) {
                Vector3 sum = {0, 0, 0};
                int n = 0;
                for (int e = 0; e < 12; e++) {
                    static const int a[12][6] = {{0,0,0,1,0,0},{0,1,0,1,1,0},{0,0,1,1,0,1},{0,1,1,1,1,1},{0,0,0,0,1,0},{1,0,0,1,1,0},{0,0,1,0,1,1},{1,0,1,1,1,1},{0,0,0,0,0,1},{1,0,0,1,0,1},{0,1,0,0,1,1},{1,1,0,1,1,1}};
                    const float p = d[id(x + a[e][0], y + a[e][1], z + a[e][2])], q = d[id(x + a[e][3], y + a[e][4], z + a[e][5])];
                    if ((p < 0) == (q < 0)) continue;
                    const float t = p / (p - q);
                    sum = sum + Vector3{mixf(a[e][0], a[e][3], t), mixf(a[e][1], a[e][4], t), mixf(a[e][2], a[e][5], t)};
                    n++;
                }
                if (!n) continue;
                Vertex v;
                v.pos = lo + (Vector3{(float)x, (float)y, (float)z} + sum / (float)n) * cell;
                vert[id(x, y, z)] = (int)g.v.size();
                g.v.push_back(v);
            }
    const float e = cell * 0.6f;
    for (Vertex& v : g.v) {
        const Vector3 p = v.pos;
        const Vector3 n = {f({p.x + e, p.y, p.z}) - f({p.x - e, p.y, p.z}), f({p.x, p.y + e, p.z}) - f({p.x, p.y - e, p.z}), f({p.x, p.y, p.z + e}) - f({p.x, p.y, p.z - e})};
        v.normal = Vector3Normalize(n);
        float ao = 1;
        for (float r : {4.0f, 9.0f}) ao = std::min(ao, 0.25f + 0.75f * sat(f(p + v.normal * (cell * r)) / (cell * r * 0.85f)));
        v.color = {(unsigned char)(ao * 255), 0, 0, 0};
        const Vector3 q = {fabsf(v.normal.x), fabsf(v.normal.y), fabsf(v.normal.z)};
        v.uv = q.y > q.x && q.y > q.z ? Vector2{p.x, p.z} : q.x > q.z ? Vector2{p.z, p.y} : Vector2{p.x, p.y};
    }
    auto face = [&](int a, int b, int c, int e2, bool flip) {
        if (a < 0 || b < 0 || c < 0 || e2 < 0) return;
        if (flip) for (int k : {a, c, b, a, e2, c}) g.i.push_back(k);
        else for (int k : {a, b, c, a, c, e2}) g.i.push_back(k);
    };
    for (int z = 1; z + 1 < nz; z++)
        for (int y = 1; y + 1 < ny; y++)
            for (int x = 1; x + 1 < nx; x++) {
                const bool in = d[id(x, y, z)] < 0;
                if (in != (d[id(x + 1, y, z)] < 0)) face(vert[id(x, y - 1, z - 1)], vert[id(x, y, z - 1)], vert[id(x, y, z)], vert[id(x, y - 1, z)], !in);
                if (in != (d[id(x, y + 1, z)] < 0)) face(vert[id(x - 1, y, z - 1)], vert[id(x - 1, y, z)], vert[id(x, y, z)], vert[id(x, y, z - 1)], !in);
                if (in != (d[id(x, y, z + 1)] < 0)) face(vert[id(x - 1, y - 1, z)], vert[id(x, y - 1, z)], vert[id(x, y, z)], vert[id(x - 1, y, z)], !in);
            }
    return g;
}
}

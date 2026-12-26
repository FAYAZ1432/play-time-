// نحت الأشكال العضوية (القفاز والوحش) من دوال مسافة، ثم تحويلها إلى شبكة مثلثات.
#pragma once
#include <functional>
#include "Gfx.h"

namespace sdf {
using Field = std::function<float(Vector3)>;
inline float smin(float a, float b, float k) { const float h = sat(0.5f + 0.5f * (b - a) / k); return mixf(b, a, h) - k * h * (1 - h); }
inline float smax(float a, float b, float k) { return -smin(-a, -b, k); }
// كبسولة نصف قطرها يتغير بين الطرفين
float capsule(Vector3 p, Vector3 a, Vector3 b, float ra, float rb);
float ellipsoid(Vector3 p, Vector3 c, Vector3 r);
float box(Vector3 p, Vector3 c, Vector3 half, float round);
float noise(Vector3 p);  // -1..1
// lo..hi حدود النحت، وcell حجم الخلية. لون الرأس: r ظل التلامس المحسوب من الشكل نفسه
Geo mesh(const Field& f, Vector3 lo, Vector3 hi, float cell);
}

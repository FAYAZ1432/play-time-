// تصميم الجناح الرابع: الطلائعيات. محطة مياه غارقة، وضوؤها من مخلوقاتها.
#include "Builder.h"
#include "Specimens.h"

void Builder::rooms4() {
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_CONCRETE_ROUGH, {0.34f, 0.50f, 0.50f});
    copy(M_GREEN2, M_PANEL, {0.16f, 0.36f, 0.36f});
    copy(M_BOX, M_WHITE_TILE, {0.50f, 0.74f, 0.70f});
    copy(M_RUG, M_RUBBER, {0.10f, 0.17f, 0.05f});
    w.mats[M_RUG].rough = 0.35f;
    w.mats[M_RUG].twoSided = true;
    const Skin pump = {M_CONC_BROKEN, M_MUSEUM, M_CONCRETE, M_GREENRUST, 1.3f, Surface::Concrete, {0.26f, 0.32f, 0.32f}};
    const Skin duct = {M_GRATE, M_GREENRUST, M_CORRUGATED, -1, 0, Surface::Water, {0.20f, 0.26f, 0.25f}};
    const Skin lab = {M_TILE, M_BOX, M_CEILTILE, M_GREEN2, 1.2f, Surface::Tile, {0.50f, 0.60f, 0.58f}};
    const Skin hall = {M_CONC_FLOOR, M_MUSEUM, M_CONCRETE_ROUGH, M_GREEN2, 1.5f, Surface::Concrete, {0.24f, 0.34f, 0.34f}};
    const Skin glass = {M_CHECK, M_GREENRUST, M_CORRUGATED, M_CONCRETE, 1.0f, Surface::Tile, {0.36f, 0.46f, 0.34f}};
    const Skin red = {M_CONC_BROKEN, M_FACTORY, M_CORRUGATED, M_RUST, 1.2f, Surface::Water, {0.32f, 0.18f, 0.16f}};

    area("lock4", "محطة المياه", 84, 50, 95, 62, 0, 4.4f, pump, Safe, 0.5f, 0.7f);
    area("pipe4", "نفق الأنابيب", 60, 53.5f, 83.5f, 58, 0, 3.2f, duct, Quiet, 0.9f, 1.5f);
    area("proto4", "مختبر الأوليات", 38.5f, 46, 59.5f, 62, 0, 4.2f, lab, Safe, 0.5f, 0.5f);
    area("basin4", "الحوض العظيم", 30, 18, 70, 45.5f, 0, 9.0f, hall, Roam, 1.3f, 1.8f);
    area("algae4", "بيت الطحالب", 4, 18, 29.5f, 44, 0, 6.2f, glass, Safe, 0.7f, 0.8f);
    area("red4", "نفق المد الأحمر", 4, 44.5f, 24, 62, 0, 3.6f, red, Roam, 0.9f, 2.0f);
    area("office4", "غرفة المراقبة", 24.5f, 48, 38, 62, 0, 3.0f, pump, Safe, 0.3f, 0.6f);
    area("quiz4", "غرفة التقويم الرابعة", 70.5f, 36, 86, 49, 0, 3.6f, lab, Safe, 0.3f, 0.5f);
    area("cage4r", "ممر الصرف", 87, 36, 94, 49, 0, 3.6f, red, Arena, 0.9f, 1.6f);
    area("gate5", "قاعة البوابة الخامسة", 72, 16, 94, 35, 0, 7.0f, hall, Safe, 1.1f, 1.4f);

    gap("lock4", 83.5f, 55, 84, 57, 2.3f, M_METAL);
    gap("proto4", 59.5f, 55, 60, 57, 2.4f, M_METAL);
    gap("proto4", 49, 45.5f, 51, 46, 2.5f, M_METAL);
    gap("algae4", 29.5f, 30, 30, 33, 2.8f, M_METAL);
    gap("algae4", 12, 44, 14, 44.5f, 2.4f, M_METAL);
    gap("office4", 24, 54, 24.5f, 56, 2.2f, M_METAL);
    gap("office4", 38, 52, 38.5f, 53.5f, 2.3f, M_METAL);
    gap("quiz4", 70, 40, 70.5f, 42, 2.4f, M_METAL);
    gap("quiz4", 78, 35, 80, 36, 2.4f, M_METAL);
    gap("gate5", 88.5f, 35, 91.5f, 36, 2.4f, M_METAL);
    gap("gate5", 94, 22, 94.5f, 26, 3.4f, M_METAL);

    // الحوض: ماء عميق يقطع الضفة الغربية، وأعمدة يُقفز عليها إلى الجزيرة
    auto deep = [&](Cell& c, float, float) { c.floor = -4; c.surface = Surface::Water; };
    auto dry = [&](Cell& c, float, float) { c.floor = 0; c.surface = Surface::Concrete; };
    each(36, 23, 63, 40, deep);
    each(36, 18, 43, 23, deep);
    each(36, 40, 43, 45.5f, deep);
    each(47, 29, 53, 34.5f, dry);
    each(49, 36.5f, 51, 38, dry);
    each(55, 31, 56.5f, 33, dry);
    each(58.5f, 30, 60.5f, 32, dry);
    patch(44, 41, 52, 45, Surface::Water, -1);
    patch(7, 21, 13, 27, Surface::Water, -1);

    door("hatch4", DoorType::Hatch, 83.75f, 56, 90, 2, 2.3f, "lock4", true, 0.45f);
    door("disc4", DoorType::Disc, 50, 45.75f, 0, 2, 2.5f, "proto4", true, 0.35f);
    door("vines4", DoorType::Vines, 29.75f, 31.5f, 90, 3, 2.8f, "algae4", true, 0.4f);
    door("mirror4", DoorType::Mirror, 13, 44.25f, 0, 2, 2.4f, "algae4", true, 0.6f);
    door("office4d", DoorType::Round, 24.25f, 55, 90, 2, 2.2f, "office4", true, 0.4f);
    door("back4", DoorType::Push, 38.25f, 52.75f, 90, 1.5f, 2.3f, "office4", true, 0.8f);
    door("hex4", DoorType::Hex, 70.25f, 41, 90, 2, 2.4f, "quiz4", true, 0.5f);
    door("tilt4", DoorType::Shutter, 79, 35.5f, 0, 2, 2.4f, "quiz4", true, 0.7f);
    door("cage4", DoorType::Grid, 90, 35.4f, 0, 3, 2.4f, "gate5", false, 0.5f);
    door("roots5", DoorType::Roots, 94.25f, 24, 90, 4, 3.4f, "gate5", true, 0.3f);
}

void Builder::content4() {
    addSpecimens(w);
    addProtists(w);
    const Vector3 teal = {0.10f, 0.85f, 0.75f}, green = {0.30f, 0.95f, 0.30f}, cool = {0.78f, 0.96f, 0.95f}, red = {1.0f, 0.10f, 0.05f}, old = {1.0f, 0.66f, 0.32f}, tide = {1.0f, 0.16f, 0.06f};
    const Color cream = {226, 232, 210, 255}, sea = {10, 52, 58, 255}, redc = {130, 28, 22, 255};

    // ---------------- محطة المياه
    spawn("lock4", 92.4f, 56, 270);
    hanging(90.4f, 53.6f, 1.2f, 80, old, Flicker::Steady, false, 10, 70);
    fluoro(87.0f, 59.4f, true, 24, Flicker::Buzz, false, cool);
    savePoint("save1", 94.2f, 51.0f, 300);
    spot("pump0", {86.6f, 1.3f, 50.12f}, 0);
    title({89.6f, 2.9f, 50.05f}, 0, 4.4f, 0.8f, "الجناح 4   الطلائعيات", sea, cream, {0.5f, 1.0f, 1.0f});
    idea({94.94f, 1.95f, 57.4f}, 270, 3.6f, 1.9f, "*الطلائعيات* مجموعة متنوعة من المخلوقات الحية *حقيقية النواة* تختلف في طرائق التغذي والتكاثر.");
    for (float z : {59.6f, 61.2f}) for (float x : {88.4f, 91.6f}) { at({x, 1, z}, M_BLUEMETAL).cylinder({x, 0, z}, {x, 1.7f, z}, 0.62f, 0.62f, 28); Geo t; t.torus(0.63f, 0.035f, 8, 32); for (float y : {0.4f, 1.0f, 1.55f}) at({x, 1, z}, M_METAL2).add(t, MatrixTranslate(x, y, z)); w.addSolid({{x - 0.6f, 0, z - 0.6f}, {x + 0.6f, 1.75f, z + 0.6f}}, false, true); }
    pipe({{88.4f, 1.7f, 59.6f}, {88.4f, 3.6f, 59.6f}, {84.4f, 3.6f, 59.6f}}, 0.16f, M_GREENRUST, 1.2f);
    pipe({{91.6f, 1.7f, 59.6f}, {91.6f, 3.9f, 59.6f}, {91.6f, 3.9f, 50.3f}}, 0.16f, M_RUST_PLATE, 1.4f);
    overhead(84, 50, 95, 62, 2);
    glowMoss({84.05f, 1.0f, 60.6f}, 90, 1.6f, 1.6f, teal, 5, 3);
    locker(94.64f, 53.4f, 270, "lock4");
    stain(Leak, {84.0f, 2.6f, 53.0f}, 90, 2.6f, 3.4f, 0.8f, 4);
    prop("tool_cart", 88.4f, 51.0f, 10);
    w.drips.push_back({86.4f, 4.2f, 56.4f});
    clutter(84, 50, 95, 62, 5, 4);

    // ---------------- نفق الأنابيب
    for (float x : {79.0f, 65.2f}) caged({x, 2.5f, 53.5f}, {0, 0, 1}, teal, 13, 7, Flicker::Buzz, false);
    for (float z : {53.95f, 57.55f}) for (float y : {0.6f, 1.25f, 2.7f}) pipe({{60.3f, y, z}, {83.2f, y, z}}, y > 2 ? 0.20f : 0.14f, y > 1 && y < 2 ? M_RUST_PLATE : M_GREENRUST, 2.3f);
    // أنبوب ساقط يُعبر جلوسًا، وآخر على الأرض يُنط فوقه
    at({71, 1.5f, 56}, M_RUST_PLATE).cylinder({70.8f, 1.42f, 53.5f}, {71.2f, 1.42f, 58}, 0.30f, 0.30f, 24);
    w.addSolid({{70.7f, 1.10f, 53.5f}, {71.3f, 3.2f, 58}}, false, true);
    for (float z : {54.3f, 55.6f, 57.2f}) at({71, 2.4f, z}, M_BLACK).cylinder({71, 1.7f, z}, {71, 3.2f, z}, 0.02f, 0.02f, 6);
    at({76.6f, 0.4f, 56}, M_GREENRUST).cylinder({76.6f, 0.28f, 53.5f}, {76.6f, 0.28f, 58}, 0.28f, 0.28f, 24);
    w.addSolid({{76.34f, 0, 53.5f}, {76.86f, 0.55f, 58}}, false, true, true);
    w.steam.push_back({71.0f, 1.3f, 57.2f});
    glowMoss({74.0f, 0.02f, 56.8f}, -1, 2.2f, 1.4f, teal, 4, 8);
    glowMoss({64.0f, 0.02f, 54.8f}, -1, 2.4f, 1.2f, green * 0.8f, 4, 9);
    title({60.05f, 2.75f, 56}, 90, 2.4f, 0.42f, "مختبر الأوليات", sea, cream);
    w.hums.push_back({"water_loop", {72, 0.5f, 56}, 0.5f, 14});
    for (int k = 0; k < 4; k++) w.drips.push_back({63.0f + k * 5, 3.1f, 55.0f + (k % 2)});

    // ---------------- مختبر الأوليات
    spawn("proto4", 57.4f, 56, 270);
    for (float x : {43.2f, 49.0f, 54.8f}) { fluoro(x, 50.0f, true, 26, Flicker::Steady, false, cool); fluoro(x, 57.6f, true, 24, x < 45 ? Flicker::Buzz : Flicker::Steady, false, cool); }
    aquarium({49, 1.9f, 61.93f}, 180, 7.4f, 2.4f, teal, 26, 4);
    station("p4_what", "ما الطلائعيات؟", 56.0f, 52.4f, 0, "t_desmid", 1.2f, M_WHITE, M_CHROME);
    station("p4_home", "أين تعيش؟", 52.8f, 59.6f, 180, "t_foram", 1.3f, M_WHITE, M_CHROME);
    station("p4_para", "البراميسيوم", 48.8f, 58.4f, 180, "paramecium", 1.5f, M_WHITE, M_CHROME, 0, 0.42f);
    station("p4_amoeba", "الأميبا", 44.8f, 59.6f, 180, "amoeba", 1.5f, M_WHITE, M_CHROME, 0, 0.42f);
    station("p4_malaria", "الملاريا", 40.6f, 57.4f, 90, "t_rbc", 1.4f, M_WHITE, M_CHROME);
    station("p4_flag", "السوطيات", 40.8f, 49.0f, 90, "t_tryp", 1.5f, M_WHITE, M_CHROME, 0, 0.42f);
    screen("para", {44.6f, 2.15f, 46.08f}, 0, 4.8f, 2.72f, 1408, 800);
    screen("malaria", {55.4f, 2.15f, 46.08f}, 0, 4.4f, 2.5f, 1408, 800);
    idea({59.44f, 2.1f, 51.2f}, 270, 3.0f, 1.8f, "*الأوليات* طلائعيات *غير ذاتية التغذي* شبيهة بالحيوانات.");
    title({50, 2.95f, 46.05f}, 0, 2.2f, 0.4f, "الحوض العظيم", redc, cream, {0.6f, 0.4f, 0.4f});
    savePoint("save2", 58.6f, 61.0f, 220);
    bench(46.4f, 52.4f, 52.6f, 53.4f);
    prop("industrial_microscope", 47.4f, 52.9f, 180, 1, false, 0.86f);
    prop("vintage_microscope", 49.0f, 52.9f, 200, 1.1f, false, 0.86f);
    prop("chemistry_set", 51.4f, 52.9f, 180, 1, false, 0.86f);
    prop("metal_stool_01", 45.6f, 52.9f, 0);
    tank(39.4f, 61.0f, 0.5f, 2.8f, teal, 6, 4);
    overhead(38.5f, 46, 59.5f, 62, 3);
    for (float x : {45.2f, 53.6f}) pillar(x, 55.6f, 0.28f, M_BOX, M_GREEN2);
    title({38.55f, 2.7f, 52.75f}, 90, 1.7f, 0.34f, "غرفة المراقبة", sea, cream);

    // ---------------- الحوض العظيم
    for (auto [x, z] : std::vector<Vector2>{{33.0f, 26.0f}, {33.0f, 38.5f}, {66.6f, 24.0f}, {66.6f, 37.0f}}) hanging(x, z, 4.6f, 130, x < 40 ? cool : old, z > 30 ? Flicker::Buzz : Flicker::Steady, true, 15, 74);
    hanging(50, 31.6f, 4.0f, 190, cool, Flicker::Steady, false, 17, 70);
    caged({50.0f, 3.1f, 45.5f}, {0, 0, -1}, red, 12, 7, Flicker::Pulse, false);
    for (int k = 0; k < 7; k++) glowMoss({38.5f + k * 3.8f, -1.0f, k % 2 ? 23.03f : 39.97f}, k % 2 ? 0 : 180, 2.6f, 1.6f, k % 3 ? teal : green, 34, 20 + k);
    for (const Vector4 q : {Vector4{47.0f, 31.6f, 270, 1}, {53.0f, 31.6f, 90, 2}, {50.0f, 29.0f, 180, 3}, {50.0f, 38.0f, 0, 4}}) glowMoss({q.x, -0.55f, q.y}, q.z, 2.0f, 0.8f, teal, 18, 40 + (int)q.w);
    // حواف صفراء للأعمدة والضفاف
    auto rim = [&](float x0, float z0, float x1, float z1) { for (float z : {z0, z1}) block({x0, -0.02f, z - 0.05f}, {x1, 0.025f, z + 0.05f}, M_YELLOW, 0.006f, false); for (float x : {x0, x1}) block({x - 0.05f, -0.02f, z0}, {x + 0.05f, 0.025f, z1}, M_YELLOW, 0.006f, false); };
    rim(47, 29, 53, 34.5f);
    rim(49, 36.5f, 51, 38);
    rim(55, 31, 56.5f, 33);
    rim(58.5f, 30, 60.5f, 32);
    // المضخات بأرقامها
    block({49.2f, 0, 29.5f}, {50.8f, 1.9f, 30.3f}, M_BLUEMETAL, 0.03f);
    const struct { const char* k; Vector3 p; float yaw; const char* n; } pumps[] = {{"pumpA", {50, 1.25f, 30.42f}, 0, "1"}, {"pumpB", {58.0f, 1.35f, 18.12f}, 0, "2"}, {"pumpC", {69.88f, 1.35f, 30.0f}, 270, "3"}};
    for (const auto& f : pumps) {
        spot(f.k, f.p, f.yaw);
        const Vector3 n = {sinf(f.yaw * DEG2RAD), 0, cosf(f.yaw * DEG2RAD)};
        sign(f.p + Vector3{0, 0.52f, 0} - n * 0.03f, f.yaw, 0.44f, 0.44f, sea, {{f.n, 96, cream}}, {0.7f, 1.3f, 1.3f});
    }
    for (float s : {-1.0f, 1.0f}) pipe({{50 + s * 1.0f, 0.5f, 29.9f}, {50 + s * 2.4f, 0.5f, 29.9f}, {50 + s * 2.4f, -3.9f, 29.9f}}, 0.18f, M_GREENRUST, 1.6f);
    {   // الجسر الغارق
        std::map<int, Geo> p;
        p[M_GRATE].box({41.5f, -3.56f, 32}, {11.0f, 0.10f, 1.9f}, 0.01f);
        for (float z : {31.05f, 32.95f}) p[M_YELLOW].box({41.5f, -3.52f, z}, {11.0f, 0.14f, 0.08f}, 0.01f);
        for (float x = 36.6f; x < 47; x += 1.6f) p[M_RUST_PLATE].box({x, -3.70f, 32}, {0.14f, 0.18f, 1.9f}, 0.01f);
        mover("bridge4", {0, 3.53f, 0}, 0.16f, 41.5f, 32, p, {{{{36.0f, -3.72f, 31.0f}, {47.0f, -3.51f, 33.0f}}, false}});
        w.movers.back().loud = true;
    }
    for (int k = 0; k < 9; k++) kelp(37.5f + k * 2.9f + (k % 2), 24.6f + (k * 5 % 14), -4, 3.2f + (k % 3) * 0.5f, 60 + k);
    for (int k = 0; k < 8; k++) { const float x = 31.0f + k * 5.2f; kelp(x, k % 2 ? 18.5f : 45.0f, 5.2f, 3.6f, 90 + k); }
    for (float x : {33.0f, 45.6f, 57.0f, 66.6f}) for (float z : {23.4f, 42.6f}) pillar(x, z, 0.45f, M_MUSEUM, M_GREEN2);
    railing({63.1f, 0, 24.0f}, {63.1f, 0, 28.8f});
    railing({63.1f, 0, 33.6f}, {63.1f, 0, 39.4f});
    railing({43.6f, 0, 40.1f}, {48.0f, 0, 40.1f});
    railing({52.0f, 0, 40.1f}, {60.6f, 0, 40.1f});
    overhead(30, 18, 70, 45.5f, 5);
    pipe({{30.4f, 7.6f, 44.8f}, {69.6f, 7.6f, 44.8f}}, 0.34f, M_GREENRUST, 3.2f);
    pipe({{69.5f, 0.2f, 20.6f}, {69.5f, 7.0f, 20.6f}, {31.0f, 7.0f, 20.6f}}, 0.26f, M_RUST_PLATE, 3.0f);
    aquarium({69.93f, 2.6f, 25.0f}, 270, 4.4f, 3.0f, green * 0.8f, 50, 7);
    locker(65.0f, 45.14f, 180, "basin4");
    locker(69.64f, 34.6f, 270, "basin4");
    spot("volt4A", {69.94f, 1.45f, 38.6f}, 270);
    spot("volt4B", {69.94f, 1.45f, 43.8f}, 270);
    title({69.95f, 2.75f, 41}, 270, 2.6f, 0.45f, "غرفة التقويم الرابعة", {20, 70, 62, 255}, cream, {0.5f, 0.6f, 0.5f});
    title({30.05f, 3.3f, 31.5f}, 90, 3.0f, 0.55f, "بيت الطحالب  4-2", sea, cream, {0.4f, 0.8f, 0.6f});
    w.lairs = {{66.5f, 0, 28.0f}, {56.0f, 0, 20.4f}, {8.0f, 0, 58.0f}, {33.0f, 0, 24.0f}};
    w.hums.push_back({"water_loop", {50, -3, 32}, 0.6f, 20});
    w.hums.push_back({"motor_loop", {50, 1, 30}, 0.25f, 12});
    stain(Claws, {30.0f, 2.0f, 27.4f}, 90, 1.6f, 2.4f, 0.95f, 2);
    stain(Leak, {60.0f, 6.0f, 45.5f}, 180, 4.0f, 5.0f, 0.8f, 5);
    stain(Leak, {47.0f, 6.0f, 18.0f}, 0, 4.0f, 5.0f, 0.8f, 6);

    // ---------------- بيت الطحالب
    spawn("algae4", 27.4f, 31.5f, 270);
    for (float x : {8.6f, 16.8f, 25.0f}) for (float z : {23.0f, 30.4f, 38.0f}) fluoro(x, z, false, 52, x < 10 && z < 25 ? Flicker::Buzz : Flicker::Steady, false, (int)(x + z) % 2 ? Vector3{0.90f, 0.72f, 1.0f} : Vector3{0.74f, 1.0f, 0.78f}, 1.4f);
    for (float x = 4.4f; x < 29.4f; x += 3.1f) for (float z = 18.2f; z < 44; z += 25.7f) at({x + 0.2f, 3, 31}, M_PAINTMETAL).box({x, 3.1f, z}, {0.12f, 6.2f, 0.12f}, 0.01f);
    for (float z = 20; z < 44; z += 4) at({17, 5, z}, M_PAINTMETAL).box({16.75f, 5.95f, z}, {25.4f, 0.16f, 0.12f}, 0.01f);
    station("a4_algae", "الطحالب", 24.6f, 27.0f, 90, "t_volvox", 1.3f, M_GREENRUST, M_CHROME);
    station("a4_diatom", "الدياتومات", 20.6f, 24.0f, 0, "t_diatom", 1.5f, M_GREENRUST, M_CHROME);
    station("a4_dino", "السوطيات الدوارة", 15.6f, 22.2f, 0, "t_dino", 1.2f, M_GREENRUST, M_CHROME);
    station("a4_euglena", "اليوجلينا", 9.8f, 28.4f, 90, "t_euglena", 1.2f, M_GREENRUST, M_CHROME);
    station("a4_kelp", "عشب البحر", 6.6f, 33.0f, 90, "t_kelp", 1.2f, M_GREENRUST, M_CHROME);
    station("a4_gen", "تعاقب الأجيال", 9.4f, 38.4f, 90, "t_ulva", 1.3f, M_GREENRUST, M_CHROME);
    station("f4_slime", "الفطريات الغروية", 18.6f, 40.6f, 180, "t_slime", 1.5f, M_GREENRUST, M_CHROME);
    station("f4_water", "الفطر المائي", 23.0f, 38.6f, 180, "t_mold", 1.6f, M_GREENRUST, M_CHROME);
    bench(14.2f, 32.2f, 19.0f, 33.0f);
    spot("sortTable", {16.6f, 0.86f, 32.6f}, 0);
    const char* names[3] = {"شبيه بالحيوان", "شبيه بالنبات", "شبيه بالفطر"};
    for (int k = 0; k < 3; k++) {
        const float x = 13.4f + k * 3.2f, z = 28.2f;
        Geo dish;
        dish.lathe({{0.38f, 0}, {0.40f, 0.10f}, {0.30f, 0.64f}, {0.46f, 0.74f}, {0.48f, 0.84f}, {0.44f, 0.84f}, {0.40f, 0.79f}, {0, 0.78f}}, 40);
        at({x, 1, z}, M_GREENRUST).add(dish, MatrixTranslate(x, 0, z));
        w.addSolid({{x - 0.34f, 0, z - 0.34f}, {x + 0.34f, 0.78f, z + 0.34f}}, false, true, true);
        spot(("bin" + std::to_string(k)).c_str(), {x, 0.79f, z}, 0);
        for (float s : {-0.75f, 0.75f}) at({x, 1, z}, M_PAINTMETAL).cylinder({x + s, 0, z - 0.6f}, {x + s, 2.0f, z - 0.6f}, 0.02f, 0.02f, 8);
        title({x, 1.8f, z - 0.58f}, 0, 1.6f, 0.44f, names[k], sea, cream, {0.5f, 0.8f, 0.7f});
    }
    keypadBox("pad4", {14.7f, 1.42f, 43.97f}, 180);
    title({13, 2.75f, 43.95f}, 180, 2.6f, 0.45f, "نفق المد الأحمر", redc, cream, {0.8f, 0.4f, 0.4f});
    idea({4.06f, 2.3f, 26.0f}, 90, 3.6f, 1.9f, "*الطحالب* طلائعيات *ذاتية التغذي* شبيهة بالنباتات، وتعد من *المنتجات* في الأنظمة البيئية المائية.");
    idea({24.6f, 2.3f, 43.94f}, 180, 3.8f, 1.9f, "الطلائعيات الشبيهة بالفطريات تحصل على غذائها عن طريق *امتصاص الغذاء* من المخلوقات الميتة.");
    savePoint("save3", 28.6f, 42.8f, 220);
    for (auto [x, z, k] : std::vector<Vector3>{{27.6f, 20.0f, 1}, {5.6f, 20.0f, 2}, {5.6f, 42.4f, 4}, {24.4f, 20.0f, 5}, {27.8f, 37.0f, 7}}) { tank(x, z, 0.85f, 4.2f, green * 0.8f, 10, (int)k); }
    for (int k = 0; k < 9; k++) kelp(7.6f + (k * 7 % 20), 19.4f + (k % 2) * 0.8f, 0, 2.4f + (k % 3) * 0.7f, 120 + k);
    for (int k = 0; k < 7; k++) kelp(6.0f + k * 3.6f, 42.9f, 3.6f, 2.4f, 140 + k);
    for (int k = 0; k < 4; k++) prop(k % 2 ? "fern_02" : "anthurium_botany_01", 11.4f + k * 4.4f, 35.6f + (k % 2), k * 70, 1.1f, false);

    // ---------------- نفق المد الأحمر
    caged({14.0f, 2.6f, 62.0f}, {0, 0, -1}, tide, 40, 11, Flicker::Pulse, true);
    caged({4.0f, 2.6f, 50.0f}, {1, 0, 0}, tide, 36, 11, Flicker::Buzz, true);
    aquarium({4.07f, 1.7f, 57.0f}, 90, 4.6f, 2.2f, tide, 14, 9);
    for (int k = 0; k < 5; k++) glowMoss({7.0f + k * 3.6f, 0.02f, 47.6f + (k * 5 % 12)}, -1, 2.0f, 1.6f, tide, 5, 200 + k);
    // جدران قصيرة تصنع متاهة، وأنبوب يُعبر تحته جلوسًا
    block({9.0f, 0, 48.6f}, {9.5f, 3.6f, 56.0f}, M_FACTORY, 0.02f);
    block({14.0f, 0, 51.0f}, {14.5f, 3.6f, 62.0f}, M_FACTORY, 0.02f);
    block({14.5f, 0, 51.0f}, {19.0f, 3.6f, 51.5f}, M_FACTORY, 0.02f);
    at({7, 1.5f, 52}, M_RUST).cylinder({4, 1.40f, 52.6f}, {9, 1.46f, 52.4f}, 0.28f, 0.28f, 22);
    w.addSolid({{4, 1.12f, 52.2f}, {9, 3.6f, 52.8f}}, false, true);
    at({11.7f, 0.3f, 57}, M_RUST_PLATE).cylinder({9.5f, 0.27f, 57.4f}, {14, 0.27f, 57.4f}, 0.27f, 0.27f, 22);
    const Color dust = {210, 60, 40, 255};
    w.clouds.push_back({{11.8f, 1.2f, 53.6f}, 1.4f, dust, "roots5"});
    w.clouds.push_back({{18.0f, 1.2f, 47.6f}, 1.5f, dust, "roots5"});
    bench(4.6f, 60.4f, 7.6f, 61.5f, M_METAL2, M_METAL);
    thing("card4", "magnifying_glass_01", 6.0f, 0.87f, 60.9f, 60, 1.3f);
    locker(12.0f, 61.64f, 180, "red4");
    locker(23.64f, 47.0f, 270, "red4");
    pipe({{4.3f, 3.2f, 45.2f}, {23.7f, 3.2f, 45.2f}}, 0.18f, M_RUST, 2.4f);
    stain(Claws, {24.0f, 1.8f, 59.0f}, 270, 1.5f, 2.2f, 0.95f, 7);
    title({23.95f, 2.6f, 55}, 270, 2.0f, 0.4f, "غرفة المراقبة", sea, cream, {0.4f, 0.6f, 0.6f});
    w.hums.push_back({"water_loop", {8, 0, 55}, 0.5f, 12});

    // ---------------- غرفة المراقبة: جدار شاشات
    spawn("office4", 26.6f, 55, 90);
    fluoro(31.0f, 57.0f, true, 30, Flicker::Buzz, false, old);
    for (int k = 0; k < 10; k++) {      // عشر شاشات مراقبة، واحدة منها حمراء واثنتان مطفأتان
        const float x = 27.4f + (k % 5) * 2.0f, y = k < 5 ? 1.42f : 2.12f;
        const Vector3 glow = k == 7 ? Vector3{1.0f, 0.12f, 0.06f} : Vector3{0.45f, 0.80f, 0.90f};
        at({x, y, 48.3f}, M_BLACK).box({x, y, 48.10f}, {1.24f, 0.62f, 0.16f}, 0.03f);
        if (k == 2 || k == 8) continue;
        const int id = lamp({x, y, 48.5f}, {0, -0.3f, 1}, glow, 12, 6, 74, 0.5f, k % 3 ? Flicker::Steady : Flicker::Buzz, false, false, 50);
        for (int r = 0; r < 7; r++) {   // خطوط المسح وظل ممر فارغ
            Geo q;
            const float y0 = y - 0.25f + r * 0.072f, in = 0.55f;
            q.quad({x - in, y0, 48.19f}, {x + in, y0, 48.19f}, {x + in, y0 + 0.055f, 48.19f}, {x - in, y0 + 0.055f, 48.19f}, {1, 1});
            fixture(q, glow * (0.35f + 0.22f * ((r * 3 + k) % 4)), id, w.roomAt({x, 1, 49}));
        }
    }
    bench(26.4f, 48.5f, 36.6f, 49.5f, M_METAL2, M_METAL);
    bench(29.0f, 53.4f, 33.4f, 54.4f, M_WOOD, M_WOOD, 0.8f);
    paper("s4_cam", "vintage_radio_transceiver", 30.2f, 0.81f, 53.9f, 0);
    paper("s4_msg", "classic_laptop", 32.4f, 0.81f, 53.9f, 0);
    prop("SchoolChair_01", 31.2f, 55.4f, 170);
    prop("security_camera_01", 37.5f, 50.0f, 300, 1, false, 2.3f);
    prop("Sofa_01", 28.0f, 60.8f, 180);
    for (int k = 0; k < 3; k++) prop("worn_metal_rack", 33.6f + k * 1.3f, 61.5f, 180);
    title({31.2f, 2.65f, 48.05f}, 0, 3.6f, 0.42f, "كاميرات المصنع", sea, cream, {0.3f, 0.5f, 0.5f});
    clutter(24.5f, 48, 38, 62, 44, 4);

    // ---------------- التقويم
    spawn("quiz4", 72.6f, 41, 90);
    fluoro(75.6f, 42.4f, false, 27, Flicker::Steady, false, cool);
    fluoro(81.6f, 42.4f, false, 27, Flicker::Steady, false, cool);
    quizDesk(84.8f, 43, 270, {68.6f, 0, 41});
    title({85.95f, 2.7f, 43}, 270, 4.2f, 0.7f, "تقويم الفصل الرابع", {20, 70, 62, 255}, cream, {0.5f, 0.6f, 0.5f});
    aquarium({78.4f, 1.9f, 48.93f}, 180, 5.6f, 2.0f, teal, 16, 11);
    prop("wall_clock", 74.0f, 36.04f, 0, 1.4f, false, 2.5f);
    savePoint("save4", 71.4f, 47.8f, 130);
    title({79, 2.75f, 36.05f}, 0, 2.4f, 0.4f, "البوابة الخامسة", redc, cream, {0.6f, 0.4f, 0.4f});

    // ---------------- ممر الصرف خلف القضبان
    caged({94.0f, 2.6f, 41.0f}, {-1, 0, 0}, red, 60, 11, Flicker::Pulse, false);
    caged({87.0f, 3.0f, 38.0f}, {1, 0, 0}, old, 50, 10, Flicker::Buzz, false);
    w.marks["holdSee"] = {89.0f, 0, 30.4f};
    w.marks["holdLair"] = {90.4f, 0, 46.0f};
    w.marks["holdDoor"] = {90.0f, 1.2f, 37.0f};
    w.steam.push_back({93.2f, 0.3f, 38.6f});

    // ---------------- البوابة الخامسة
    hanging(89.4f, 30.0f, 3.0f, 80, old, Flicker::Buzz, false, 12, 70);
    spawn("gate5", 79, 32.8f, 0);
    lamp({90.4f, 6.6f, 24}, {0.28f, -1, 0}, {0.80f, 0.90f, 0.45f}, 330, 13, 40, 0.3f, Flicker::Steady, false, true, 14);
    hanging(78.0f, 24.0f, 2.6f, 150, cool, Flicker::Buzz, false, 11, 72);
    title({93.94f, 5.0f, 24}, 270, 5.4f, 0.9f, "الجناح 5   الفطريات", {58, 44, 20, 255}, cream, {1.2f, 1.0f, 0.5f});
    spot("palm4", {93.94f, 1.35f, 20.6f}, 270);
    for (int k = 0; k < 5; k++) glowMoss({74.0f + k * 3.4f, 0.02f, 18.6f + (k * 7 % 9)}, -1, 2.6f, 2.0f, k % 2 ? teal : green, 7, 300 + k);
    aquarium({78.6f, 2.4f, 16.07f}, 0, 7.0f, 3.0f, teal, 60, 13);
    overhead(72, 16, 94, 35, 4);
    for (float x : {77.4f, 88.0f}) pillar(x, 27.6f, 0.42f, M_MUSEUM, M_GREEN2);
    clutter(72, 16, 94, 35, 71, 6);


    // أثاث الغرف الواسعة
    furnish(84, 50, 95, 62, Depot, 401, 1.2f);
    furnish(38.5f, 46, 59.5f, 62, Lab, 402, 1.6f);
    furnish(4, 18, 29.5f, 44, Lab, 403, 2.4f);
    furnish(24.5f, 48, 38, 62, Office, 404, 0.8f);
    furnish(70.5f, 36, 86, 49, Office, 405, 2.0f);
    pupils(73.6f, 38.4f, 81.0f, 47.4f, 90, 406);
    furnish(72, 16, 94, 35, Depot, 407, 1.2f);

    const std::pair<Vector3, Vector3> views[] = {{{50, 0.05f, 43.4f}, {48, 0.2f, 30}}, {{33.2f, 0.05f, 32}, {50, 0.6f, 31.6f}}, {{27.6f, 0.05f, 33.6f}, {12, 1.4f, 27}}, {{31.2f, 0.05f, 56.4f}, {31.2f, 1.6f, 48}}, {{21, 0.05f, 47.4f}, {8, 1.4f, 55}}, {{73.6f, 0.05f, 33.4f}, {90, 2.4f, 23}}};
    for (int k = 0; k < 6; k++) { w.marks["view" + std::to_string(k + 1)] = views[k].first; w.marks["view" + std::to_string(k + 1) + "@"] = views[k].second; }
}

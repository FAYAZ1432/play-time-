// تصميم الجناح السابع: الديدان والرخويات. جحور طينية تحت الأرض، ومجارٍ، وقاعة صدف لؤلؤية، وحوض سيفون.
#include "Builder.h"
#include "Specimens.h"

void Builder::rooms7() {
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_PLASTER, {0.86f, 0.70f, 0.74f});
    copy(M_GREEN2, M_PANEL, {0.34f, 0.12f, 0.18f});
    copy(M_BOX, M_CONCRETE_ROUGH, {0.84f, 0.60f, 0.44f});
    copy(M_BOX2, M_CONCRETE_ROUGH, {0.96f, 0.46f, 0.40f});
    copy(M_RUG, M_RUBBER, {0.40f, 0.10f, 0.12f});
    const Skin clay = {M_SOIL, M_BOX, M_BOX, M_SOIL, 0.7f, Surface::Soil, {0.34f, 0.22f, 0.17f}};
    const Skin lab = {M_TILE, M_WHITE_TILE, M_CEILTILE, M_GREEN2, 1.3f, Surface::Tile, {0.60f, 0.52f, 0.52f}};
    const Skin sewer = {M_CONC_BROKEN, M_RUST, M_CONCRETE_ROUGH, M_GREENRUST, 1.0f, Surface::Water, {0.28f, 0.26f, 0.22f}};
    const Skin pearl = {M_CHECK, M_MUSEUM, M_PLASTER, M_GREEN2, 1.1f, Surface::Tile, {0.66f, 0.56f, 0.60f}};
    const Skin pool = {M_GRATE, M_WHITE_TILE, M_CORRUGATED, M_RUST, 0.8f, Surface::Metal, {0.36f, 0.36f, 0.38f}};
    const Skin hut = {M_WOOD, M_PLANKS, M_PLANKS, M_WOOD, 0.8f, Surface::Wood, {0.34f, 0.26f, 0.18f}};

    area("start7", "مدخل الجحور", 84, 53, 98, 65, -0.0f, 3.8f, sewer, Safe, 0.6f, 0.9f);
    area("flat7", "مختبر الديدان المفلطحة", 72, 53, 83.5f, 65, 0, 3.4f, lab, Safe, 0.4f, 0.3f);
    area("drain7", "مجاري المصنع", 50, 53, 71.5f, 66, 0, 4.2f, sewer, Roam, 1.0f, 1.8f);
    area("round7", "غرفة الديدان الأسطوانية", 50, 33, 61.5f, 52.5f, 0, 3.6f, lab, Safe, 0.4f, 0.4f);
    area("burrow7", "الجحر", 62, 34, 98, 52.5f, 0, 3.6f, clay, Roam, 0.7f, 2.0f);
    area("shell7", "قاعة الصدف", 63, 6, 98, 33.5f, 0, 8.0f, pearl, Safe, 1.1f, 0.7f);
    area("siphon7", "حوض السيفون", 36, 6, 62.5f, 30, 0, 6.6f, pool, Roam, 1.2f, 1.4f);
    area("farm7", "مزرعة الديدان", 8, 6, 35.5f, 24, 0, 4.6f, clay, Safe, 0.5f, 0.8f);
    area("phone7", "المخبأ", 8, 24.5f, 19, 34, 0, 2.7f, hut, Safe, 0.2f, 0.7f);
    area("quiz7", "غرفة التقويم السابعة", 4, 34.5f, 20, 46, 0, 3.6f, lab, Safe, 0.3f, 0.3f);
    area("run7", "الجحر الكبير", 20.5f, 31, 49.5f, 47.5f, 0, 3.8f, clay, Arena, 0.8f, 2.0f);
    area("gate8", "قاعة البوابة الثامنة", 22, 48, 48, 60, 0, 6.0f, sewer, Safe, 1.0f, 1.2f);
    solidCells(20.5f, 38.5f, 44.5f, 41.5f);

    gap("flat7", 83.5f, 58, 84, 60, 2.4f, M_METAL);
    gap("drain7", 71.5f, 57, 72, 59, 2.4f, M_METAL);
    gap("round7", 55, 52.5f, 57, 53, 2.4f, M_METAL);
    gap("burrow7", 61.5f, 45, 62, 47, 2.4f, M_METAL);
    gap("shell7", 79, 33.5f, 81, 34, 2.6f, M_WOOD);
    gap("siphon7", 62.5f, 13, 63, 15.5f, 2.6f, M_METAL);
    gap("farm7", 35.5f, 11, 36, 13, 2.5f, M_METAL);
    gap("phone7", 13, 24, 14.5f, 24.5f, 2.2f, M_WOOD);
    gap("quiz7", 11, 34, 13, 34.5f, 2.3f, M_METAL);
    gap("run7", 20, 36, 20.5f, 38, 2.4f, M_METAL);
    gap("gate8", 26, 47.5f, 28.5f, 48, 2.6f, M_METAL);
    gap("gate8", 21.5f, 52, 22, 55.5f, 3.2f, M_METAL);

    each(42, 6, 56, 30, [&](Cell& c, float, float) { c.floor = -4; });

    door("round7d", DoorType::Round, 83.75f, 59, 90, 2, 2.4f, "flat7", true, 0.5f);
    door("airlock7", DoorType::Airlock, 71.75f, 58, 90, 2, 2.4f, "drain7", true, 0.5f);
    door("tilt7", DoorType::Tilt, 56, 52.75f, 0, 2, 2.4f, "round7", true, 0.6f);
    door("hex7", DoorType::Hex, 61.75f, 46, 90, 2, 2.4f, "burrow7", true, 0.5f);
    door("oak7", DoorType::Oak, 80, 33.75f, 0, 2, 2.6f, "shell7", true, 0.6f);
    door("petal7", DoorType::Petal, 62.75f, 14.25f, 90, 2.5f, 2.6f, "siphon7", true, 0.5f);
    door("strips7", DoorType::Strips, 35.75f, 12, 90, 2, 2.5f, "farm7", false, 0.7f);
    door("push7", DoorType::Shelf, 13.75f, 24.25f, 0, 1.5f, 2.2f, "phone7", true, 0.5f);
    door("frost7", DoorType::Frost, 12, 34.25f, 0, 2, 2.3f, "quiz7", true, 0.6f);
    door("vines7", DoorType::Vines, 20.25f, 37, 90, 2, 2.4f, "run7", true, 0.6f);
    door("slab7", DoorType::Slab, 27.25f, 47.75f, 0, 2.5f, 2.6f, "gate8", true, 1.4f);
    door("disc8", DoorType::Disc, 21.75f, 53.75f, 90, 3.5f, 3.2f, "gate8", true, 0.35f);
}

void Builder::content7() {
    addSpecimens(w);
    addWorms(w);
    const Vector3 cool = {0.84f, 0.90f, 1.0f}, warm = {1.0f, 0.66f, 0.36f}, rose = {1.0f, 0.46f, 0.50f}, pearl = {0.96f, 0.84f, 0.92f}, red = {1.0f, 0.10f, 0.05f}, teal = {0.20f, 0.80f, 0.72f};
    const Color cream = {240, 230, 222, 255}, wine = {86, 24, 40, 255}, redc = {130, 28, 22, 255};
    // أضلاع طينية تجعل الممر كأنه حفرة دودة
    auto rib = [&](Vector3 c, float yaw, float half, float h, int mat) {
        Geo g, q;
        std::vector<Vector3> p;
        for (int i = 0; i <= 22; i++) { const float a = PI * i / 22; p.push_back({cosf(a) * half, sinf(a) * h, 0.05f * sinf(i * 1.7f)}); }
        g.tube(p, 0.17f, 12);
        q.add(g, trs(c, yaw * DEG2RAD));
        at(c + Vector3{0, 1, 0}, mat).add(q, MatrixIdentity());
    };

    // ---------------- المدخل
    spawn("start7", 95.6f, 59, 270);
    hanging(94.0f, 57.0f, 0.9f, 80, warm, Flicker::Buzz, false, 11, 72);
    hanging(87.6f, 61.4f, 0.9f, 62, warm, Flicker::Steady, false, 10, 72);
    spot("pump7", {84.06f, 1.35f, 61.8f}, 90);
    savePoint("save1", 97.0f, 64.0f, 220);
    title({84.06f, 3.05f, 59}, 90, 5.0f, 0.75f, "الجناح 7   الديدان والرخويات", wine, cream, {1.0f, 0.6f, 0.7f});
    idea({91.0f, 1.95f, 53.06f}, 0, 3.8f, 1.9f, "للديدان والرخويات *تكيفات مختلفة* تساعدها على العيش في الماء أو التربة أو *متطفلة*.");
    for (int k = 0; k < 4; k++) roots({{86.0f + k * 3, 3.9f, 64.9f}, {86.4f + k * 3, 2.4f, 64.7f}, {85.8f + k * 3, 0.8f, 64.8f}, {86.6f + k * 3, -0.1f, 64.2f}}, 0.15f, 700 + k, M_BOX2);
    pipe({{98, 1.2f, 55.0f}, {95.0f, 1.2f, 55.0f}, {95.0f, 1.2f, 53.0f}}, 0.32f, M_GREENRUST, 1.4f);
    tank(97.0f, 55.2f, 0.7f, 2.8f, rose, 26, 7);
    floorStain({90, 0, 59}, 5, 0.9f, 4);
    overhead(84, 53, 98, 65, 3);
    w.drips.push_back({89.0f, 3.6f, 60.0f});

    // ---------------- مختبر الديدان المفلطحة
    spawn("flat7", 82.0f, 59, 270);
    for (float z : {55.8f, 62.2f}) for (float x : {75.0f, 80.4f}) fluoro(x, z, true, 32, x < 76 && z > 60 ? Flicker::Buzz : Flicker::Steady, false, cool);
    station("f7_shape", "الديدان المفلطحة", 81.6f, 54.6f, 0, "w_plan", 1.4f, M_WHITE, M_CHROME);
    station("f7_flame", "الخلايا اللهبية", 78.4f, 54.4f, 0, "w_flame", 1.3f, M_WHITE, M_CHROME);
    station("f7_regen", "التجديد", 75.2f, 54.4f, 0, "w_regen", 1.4f, M_WHITE, M_CHROME);
    station("f7_class", "التربلاريا والمثقبة", 73.4f, 61.6f, 90, "w_fluke", 1.4f, M_WHITE, M_CHROME);
    station("f7_tape", "الديدان الشريطية", 82.0f, 63.4f, 180, "w_tape", 1.3f, M_WHITE, M_CHROME);
    screen("planaria", {78.9f, 1.9f, 64.92f}, 180, 3.5f, 2.0f, 1408, 800);
    screen("schisto", {75.0f, 1.9f, 64.92f}, 180, 3.5f, 2.0f, 1408, 800);
    title({72.06f, 2.75f, 58}, 90, 2.4f, 0.42f, "مجاري المصنع", redc, cream, {0.7f, 0.4f, 0.4f});
    savePoint("save2", 73.0f, 55.4f, 60);

    // ---------------- المجاري: قناة ماء في الوسط، وأنابيب يُنحنى تحتها
    spawn("drain7", 70.0f, 58, 270);
    for (float x : {68.0f, 60.6f, 53.4f}) caged({x, 3.9f, 59.5f}, {0, -1, 0}, x < 60 ? red : warm, 84, 12, x < 60 ? Flicker::Pulse : Flicker::Buzz, true);
    w.addSolid({{65.7f, 1.10f, 53}, {66.3f, 4.2f, 66}}, false, true);
    pipe({{66.0f, 1.44f, 66}, {66.0f, 1.44f, 59.5f}, {66.0f, 1.44f, 53}}, 0.32f, M_GREENRUST, 1.4f);
    pipe({{66.0f, 2.2f, 66}, {66.0f, 2.2f, 59.5f}, {66.0f, 2.2f, 53}}, 0.42f, M_RUST_PLATE, 1.8f);
    pipe({{66.0f, 3.2f, 66}, {66.0f, 3.2f, 59.5f}, {66.0f, 3.2f, 53}}, 0.55f, M_GREENRUST, 2.0f);
    block({61.6f, 0, 53}, {62.4f, 3.2f, 61.4f}, M_RUST, 0.03f);
    block({57.6f, 0, 57.6f}, {58.4f, 3.2f, 66}, M_RUST, 0.03f);
    w.addSolid({{59.6f, 0, 53}, {59.9f, 0.48f, 66}}, false, true, true);
    pipe({{59.75f, 0.24f, 66}, {59.75f, 0.24f, 59.5f}, {59.75f, 0.24f, 53}}, 0.24f, M_RUST_PLATE, 1.6f);
    // سبعة خطوط محفورة على الجدار
    {
        Geo& g = at({64, 1.5f, 65.9f}, M_BONE);
        for (int k = 0; k < 7; k++) g.box({63.4f + k * 0.16f, 1.55f, 65.97f}, {0.022f, 0.42f + 0.03f * (k % 3), 0.02f}, 0.003f);
        lamp({64.9f, 2.4f, 65.6f}, {0, -1, 0}, warm, 40, 5, 80, 0.1f, Flicker::Pulse, false, false, 40);
    }
    locker(70.8f, 64.6f, 270, "drain7");
    locker(50.6f, 63.4f, 90, "drain7");
    title({56, 2.8f, 53.06f}, 0, 3.0f, 0.42f, "الديدان الأسطوانية", wine, cream, {0.8f, 0.5f, 0.6f});
    w.drips.push_back({64.0f, 4.0f, 58.0f});
    w.drips.push_back({55.0f, 4.0f, 60.0f});
    w.steam.push_back({62.9f, 0.3f, 64.6f});
    w.hums.push_back({"water_loop", {60, 0, 60}, 0.5f, 18});
    stain(Leak, {53.0f, 2.6f, 66.0f}, 180, 4, 3.2f, 0.9f, 4);
    floorStain({68.6f, 0, 60}, 5, 0.9f, 9);
    floorStain({54.6f, 0, 60}, 6, 0.9f, 10);

    // ---------------- الديدان الأسطوانية
    spawn("round7", 56, 50.6f, 0);
    for (float z : {48.6f, 42.4f, 36.4f}) fluoro(55.8f, z, true, 36, z < 40 ? Flicker::Buzz : Flicker::Steady, false, cool);
    station("r7_shape", "الديدان الأسطوانية", 51.6f, 47.6f, 90, "w_asc", 1.4f, M_WHITE, M_CHROME);
    station("r7_hydro", "الهيكل المائي", 51.6f, 42.4f, 90, "w_asc", 1.2f, M_WHITE, M_CHROME);
    station("r7_disease", "الديدان والأمراض", 54.0f, 34.6f, 0, "w_asc", 1.0f, M_WHITE, M_CHROME);
    station("r7_rotifer", "الدوارات", 58.4f, 34.6f, 0, "w_rot", 1.3f, M_WHITE, M_CHROME);
    bench(59.6f, 36.8f, 60.6f, 42.6f);
    for (int k = 0; k < 3; k++) prop(k % 2 ? "industrial_microscope" : "vintage_microscope", 60.1f, 37.6f + k * 1.9f, 270, 1, false, 0.86f);
    keypadBox("pad7", {61.47f, 1.42f, 48.2f}, 270);
    title({61.44f, 2.8f, 46}, 270, 2.0f, 0.42f, "الجحر", redc, cream, {0.7f, 0.4f, 0.4f});
    idea({50.06f, 2.0f, 38.0f}, 90, 3.6f, 1.8f, "للديدان الأسطوانية والدوارات *قناة هضمية* أكثر تعقيدًا مما في الديدان المفلطحة.");
    savePoint("save3", 60.6f, 51.4f, 220);

    // ---------------- الجحر: متاهة طينية
    spawn("burrow7", 64.0f, 46, 90);
    auto clayWall = [&](float x0, float z0, float x1, float z1) { block({x0, 0, z0}, {x1, 3.7f, z1}, M_BOX, 0.12f); };
    clayWall(66.0f, 41.0f, 67.0f, 52.5f);
    clayWall(71.0f, 34.0f, 72.0f, 46.0f);
    clayWall(76.0f, 40.0f, 77.0f, 52.5f);
    clayWall(81.6f, 38.0f, 82.6f, 47.0f);
    clayWall(82.6f, 42.0f, 90.0f, 43.0f);
    clayWall(87.0f, 46.6f, 88.0f, 52.5f);
    clayWall(92.4f, 38.0f, 93.4f, 48.0f);
    for (auto [x, z] : std::vector<Vector2>{{69.0f, 37.6f}, {74.0f, 49.6f}, {84.6f, 50.0f}, {95.6f, 44.0f}, {87.0f, 38.0f}}) {
        Geo lump;
        lump.sphere({x, 3.45f, z}, 0.26f, 18, 12);
        const int id = lamp({x, 3.0f, z}, {0, -1, 0}, x > 80 ? rose : warm, 190, 13, 84, 0.4f, x > 90 ? Flicker::Pulse : Flicker::Buzz, true, false, 30);
        fixture(lump, (x > 80 ? rose : warm) * 1.6f, id, w.roomAt({x, 1, z}));
    }
    rib({64.0f, 0, 43.0f}, 0, 1.9f, 3.4f, M_BOX2);
    rib({69.0f, 0, 44.0f}, 0, 1.9f, 3.4f, M_BOX2);
    rib({74.0f, 0, 44.0f}, 0, 1.9f, 3.4f, M_BOX2);
    rib({79.3f, 0, 44.0f}, 0, 2.2f, 3.4f, M_BOX2);
    rib({79.3f, 0, 36.0f}, 90, 1.9f, 3.4f, M_BOX2);
    rib({87.0f, 0, 36.0f}, 90, 1.9f, 3.4f, M_BOX2);
    for (int k = 0; k < 9; k++) prop("earthworm", 64.5f + (k * 13 % 31), 36.0f + (k * 7 % 15), k * 57, 3.4f + k % 3, false);
    for (int k = 0; k < 6; k++) { const float x = 65.0f + k * 5.8f; roots({{x, 3.8f, 34.4f}, {x + 0.4f, 2.6f, 34.2f}, {x - 0.2f, 1.4f, 34.3f}, {x + 0.3f, 0.2f, 34.5f}}, 0.13f, 740 + k, M_SOIL); }
    prop("wooden_crate_02", 96.4f, 50.6f, 20, 1.0f);
    thing("key7", "magnifying_glass_01", 96.4f, 0.82f, 50.6f, 40, 1.3f);
    lamp({96.4f, 1.9f, 50.6f}, {0, -1, 0}, teal, 90, 5, 80, 0.1f, Flicker::Pulse, false, false, 40);
    locker(62.6f, 36.0f, 90, "burrow7");
    locker(97.3f, 36.4f, 270, "burrow7");
    locker(79.4f, 51.9f, 180, "burrow7");
    title({80, 3.0f, 34.06f}, 0, 2.6f, 0.45f, "قاعة الصدف", wine, cream, {1.0f, 0.7f, 0.8f});
    w.lairs = {{95.6f, 0, 40.0f}, {69.0f, 0, 36.4f}, {53.0f, 0, 64.0f}, {38.6f, 0, 26.0f}, {59.0f, 0, 27.0f}};
    w.hums.push_back({"hum_loop", {84, 1, 44}, 0.3f, 16});

    // ---------------- قاعة الصدف
    spawn("shell7", 80, 31.6f, 0);
    for (auto [x, z] : std::vector<Vector2>{{71.0f, 13.0f}, {89.6f, 13.0f}, {71.0f, 26.6f}, {89.6f, 26.6f}}) hanging(x, z, 3.0f, 150, pearl, Flicker::Steady, false, 15, 74);
    {   // صدفة عملاقة في الوسط
        block({77.6f, 0, 17.4f}, {83.0f, 0.5f, 22.6f}, M_MUSEUM, 0.08f);
        prop("w_shell", 80.3f, 20.0f, 68, 1.0f, false, 0.5f);
        w.addSolid({{78.4f, 0.4f, 18.2f}, {82.2f, 4.2f, 21.8f}}, true, true);
        lamp({80.3f, 6.6f, 20}, {0, -1, 0}, pearl, 230, 10, 36, 0.4f, Flicker::Steady, false, true, 16);
        lamp({76.8f, 0.9f, 23.6f}, {0.7f, 0.4f, -0.7f}, rose, 60, 7, 60, 0.3f, Flicker::Pulse, false, false, 40);
    }
    station("m7_body", "جسم الرخويات", 71.0f, 30.4f, 90, "w_clam", 1.2f, M_WOODPANEL, M_BRASS);
    station("m7_radula", "الطاحنة والخياشيم", 66.4f, 22.0f, 90, "w_radula", 1.3f, M_WOODPANEL, M_BRASS);
    station("m7_circ", "الدوران", 73.4f, 8.6f, 0, "w_squid", 1.4f, M_WOODPANEL, M_BRASS);
    station("m7_class", "طوائف الرخويات", 80.4f, 8.6f, 0, "w_snail", 1.2f, M_WOODPANEL, M_BRASS);
    station("m7_smart", "السيفون والحبر", 88.0f, 8.6f, 0, "w_ink", 1.4f, M_WOODPANEL, M_BRASS);
    bench(88.6f, 21.6f, 94.0f, 22.4f, M_WOOD, M_WOOD);
    spot("sortTable", {91.3f, 0.86f, 22.0f}, 0);
    const char* names[4] = {"مفلطحة", "أسطوانية", "رخويات", "حلقية"};
    for (int k = 0; k < 4; k++) {
        const float x = 87.6f + k * 2.5f, z = 17.0f;
        Geo dish;
        dish.lathe({{0.36f, 0}, {0.40f, 0.10f}, {0.20f, 0.20f}, {0.18f, 0.60f}, {0.46f, 0.72f}, {0.50f, 0.86f}, {0.46f, 0.86f}, {0.40f, 0.79f}, {0, 0.78f}}, 40);
        at({x, 1, z}, M_BRASS).add(dish, MatrixTranslate(x, 0, z));
        w.addSolid({{x - 0.34f, 0, z - 0.34f}, {x + 0.34f, 0.78f, z + 0.34f}}, false, true, true);
        spot(("bin" + std::to_string(k)).c_str(), {x, 0.79f, z}, 0);
        for (float s : {-0.7f, 0.7f}) at({x, 1, z}, M_BRASS).cylinder({x + s, 0, z - 0.6f}, {x + s, 2.0f, z - 0.6f}, 0.02f, 0.02f, 8);
        title({x, 1.8f, z - 0.58f}, 0, 1.5f, 0.44f, names[k], wine, cream, {0.8f, 0.6f, 0.7f});
    }
    for (int k = 0; k < 8; k++) {       // محار مضيء على الجدران
        const float x = 66.0f + k * 4.2f;
        prop("w_clam", x, k % 2 ? 7.4f : 32.2f, k % 2 ? 0 : 180, 4.2f, k > 0 && k < 7 && k != 3 && k != 4, 0);
        if (k % 2) lamp({x, 0.8f, 8.0f}, {0, 0.6f, 0.4f}, pearl, 26, 5, 85, 0.2f, Flicker::Pulse, false, false, 60);
    }
    for (float x : {68.4f, 92.0f}) for (float z : {12.0f, 28.0f}) pillar(x, z, 0.4f, M_MUSEUM, M_BRASS);
    title({63.06f, 3.1f, 14.25f}, 90, 2.8f, 0.45f, "حوض السيفون", redc, cream, {0.7f, 0.4f, 0.4f});
    idea({63.06f, 2.4f, 27.0f}, 90, 4.0f, 1.9f, "للرخويات *تجويف جسمي حقيقي*، وقدم عضلية، و*عباءة*، وقناة هضمية بفتحتين.");
    savePoint("save4", 97.0f, 31.0f, 230);

    // ---------------- حوض السيفون
    spawn("siphon7", 60.6f, 14.25f, 270);
    for (float x : {59.4f, 39.0f}) for (float z : {11.0f, 23.4f}) hanging(x, z, 2.2f, 120, x > 50 ? cool : warm, z > 20 ? Flicker::Buzz : Flicker::Steady, true, 13, 72);
    lamp({49.0f, 5.6f, 12}, {0, -1, 0}, teal, 150, 13, 66, 0.4f, Flicker::Pulse, false, false, 16);
    for (int k = 0; k < 4; k++) {
        std::map<int, Geo> p;
        const float x = 44.05f + k * 3.3f;
        p[M_GRATE].box({x, -3.56f, 12}, {2.5f, 0.12f, 3.0f}, 0.01f);
        for (float s : {-1.0f, 1.0f}) { p[M_YELLOW].box({x, -3.52f, 12 + s * 1.46f}, {2.5f, 0.15f, 0.08f}, 0.01f); p[M_YELLOW].box({x + s * 1.21f, -3.52f, 12}, {0.08f, 0.15f, 3.0f}, 0.01f); }
        p[M_CHROME].cylinder({x, -7.2f, 12}, {x, -3.6f, 12}, 0.16f, 0.16f, 20);
        mover((std::string("pad7") + char('a' + k)).c_str(), {0, 3.53f, 0}, 0.4f, x, 12, p, {{{{x - 1.25f, -3.72f, 10.5f}, {x + 1.25f, -3.50f, 13.5f}}, false}});
        w.movers.back().loud = true;
    }
    spot("siphA", {57.0f, 1.35f, 6.12f}, 0);
    spot("siphB", {57.0f, 1.35f, 29.88f}, 180);
    for (int k = 0; k < 2; k++) for (float s : {-0.9f, 0.9f}) pipe({{57.0f + s, 0.5f, k ? 29.7f : 6.3f}, {57.0f + s, 2.6f, k ? 29.7f : 6.3f}, {57.0f + s, 6.0f, k ? 29.7f : 6.3f}}, 0.16f, M_GREENRUST, 1.4f);
    railing({56.1f, 0, 15.0f}, {56.1f, 0, 29.0f});
    railing({41.9f, 0, 15.0f}, {41.9f, 0, 29.0f});
    railing({56.1f, 0, 6.6f}, {56.1f, 0, 9.4f});
    railing({41.9f, 0, 6.6f}, {41.9f, 0, 9.4f});
    for (int k = 0; k < 7; k++) prop(k % 2 ? "w_clam" : "coral", 43.5f + k * 1.8f, 17.5f + (k * 5 % 11), k * 50, 5.0f + k % 3, false, -4);
    for (int k = 0; k < 4; k++) glowMoss({43.5f + k * 3.6f, -1.8f, k % 2 ? 29.96f : 6.04f}, k % 2 ? 180 : 0, 2.8f, 2.4f, teal, 24, 760 + k);
    prop("w_octo", 49.0f, 24.0f, 200, 11.0f, false, -4);
    lamp({49.0f, -1.0f, 21.0f}, {0, -0.7f, 0.6f}, rose, 60, 8, 70, 0.3f, Flicker::Pulse, false, false, 40);
    spot("volt7A", {38.0f, 1.45f, 29.94f}, 180);
    spot("volt7B", {36.06f, 1.45f, 21.0f}, 90);
    locker(36.7f, 7.4f, 90, "siphon7");
    locker(61.8f, 22.0f, 270, "siphon7");
    title({36.06f, 3.0f, 12}, 90, 2.6f, 0.45f, "مزرعة الديدان", wine, cream, {0.8f, 0.6f, 0.6f});
    overhead(36, 6, 62.5f, 30, 5);
    w.hums.push_back({"water_loop", {49, -3, 18}, 0.7f, 20});

    // ---------------- مزرعة الديدان
    spawn("farm7", 33.8f, 12, 270);
    for (float x : {30.0f, 21.6f, 13.0f}) hanging(x, 14.0f, 0.8f, 190, warm, x > 28 ? Flicker::Buzz : Flicker::Steady, false, 12, 74);
    for (int k = 0; k < 6; k++) {       // أحواض تربة
        const float x = 13.6f + (k % 3) * 6.2f, z = k < 3 ? 11.4f : 17.6f;
        block({x - 1.9f, 0, z - 0.8f}, {x + 1.9f, 0.62f, z + 0.8f}, M_PLANKS, 0.03f);
        block({x - 1.78f, 0.60f, z - 0.68f}, {x + 1.78f, 0.70f, z + 0.68f}, M_SOIL, 0.03f, false);
        for (int j = 0; j < 4; j++) prop("earthworm", x - 1.3f + j * 0.85f, z + 0.3f * (j % 2 ? 1 : -1), j * 70 + k * 31, 1.7f, false, 0.69f);
        prop(k % 2 ? "fern_02" : "moss", x + 1.1f, z, k * 60, k % 2 ? 0.7f : 1.6f, false, 0.68f);
    }
    station("a7_seg", "الديدان الحلقية", 31.6f, 8.0f, 0, "earthworm", 1.0f, M_PLANKS, M_BRASS);
    station("a7_food", "الغذاء والقلوب", 25.0f, 7.8f, 0, "w_cut", 1.3f, M_PLANKS, M_BRASS);
    station("a7_move", "الهلب والسرج", 18.4f, 7.8f, 0, "w_poly", 1.2f, M_PLANKS, M_BRASS);
    station("a7_class", "طوائف الحلقية", 11.0f, 7.8f, 0, "w_leech", 1.3f, M_PLANKS, M_BRASS);
    screen("food", {24.6f, 2.2f, 23.92f}, 180, 4.6f, 2.6f, 1408, 800);
    for (float x : {17.0f, 26.6f}) rib({x, 0, 15}, 90, 8.6f, 4.4f, M_BOX2);
    savePoint("save5", 34.4f, 22.6f, 300);
    locker(8.6f, 21.0f, 90, "farm7");

    // ---------------- المخبأ
    spawn("phone7", 13.75f, 26.2f, 180);
    hanging(13.4f, 29.4f, 0.4f, 60, warm, Flicker::Buzz, false, 9, 74);
    bench(9.4f, 28.4f, 10.4f, 32.0f, M_WOOD, M_WOOD);
    paper("s7_names", "clipboard", 9.9f, 0.87f, 29.4f, 90);
    paper("s7_msg", "classic_laptop", 9.9f, 0.87f, 31.0f, 90);
    prop("SchoolChair_01", 11.4f, 30.2f, 270);
    for (int k = 0; k < 7; k++) prop("Lantern_01", 18.4f, 26.0f + k * 1.0f, k * 40, 0.8f, false, 1.2f);       // سبعة فوانيس، واحد منها مضاء
    block({18.1f, 1.12f, 25.5f}, {19.0f, 1.2f, 32.6f}, M_WOOD, 0.01f);
    lamp({18.2f, 1.5f, 29.0f}, {-1, 0, 0}, warm, 14, 5, 85, 0.1f, Flicker::Pulse, false, false, 60);
    prop("potted_plant_04", 9.0f, 25.4f, 0, 0.8f);

    // ---------------- التقويم
    spawn("quiz7", 12, 36.4f, 180);
    fluoro(8.6f, 40.4f, false, 32, Flicker::Steady, false, cool);
    fluoro(15.4f, 40.4f, false, 32, Flicker::Steady, false, cool);
    quizDesk(5.2f, 40.4f, 90, {12, 0, 31.8f});
    title({4.05f, 2.7f, 40.4f}, 90, 4.2f, 0.7f, "تقويم الفصل السابع", wine, cream, {0.8f, 0.6f, 0.7f});
    savePoint("save6", 18.8f, 45.0f, 310);
    title({19.95f, 2.75f, 37}, 270, 2.2f, 0.4f, "الجحر الكبير", redc, cream, {0.7f, 0.4f, 0.4f});
    tank(18.9f, 40.6f, 0.5f, 2.8f, rose, 12, 8);

    // ---------------- الجحر الكبير: ممر يلتف عائدًا
    w.marks["burst7"] = {22.2f, 0, 34.4f};
    for (float x : {25.0f, 33.0f, 41.0f}) { caged({x, 3.4f, 31.0f}, {0, 0, 1}, red, 120, 13, Flicker::Pulse, false); caged({x, 3.4f, 47.5f}, {0, 0, -1}, red, 120, 12, Flicker::Pulse, false); }
    lamp({47.4f, 3.4f, 39.6f}, {0, -1, 0}, warm, 90, 10, 80, 0.3f, Flicker::Buzz, false, false, 30);
    for (float x : {28.6f, 36.4f, 44.6f}) hanging(x, 34.6f, 0.4f, 74, warm, Flicker::Buzz, false, 10, 76);
    for (float x : {24.0f, 29.0f, 36.0f, 42.5f}) rib({x, 0, 34.7f}, 90, 3.8f, 3.6f, M_BOX2);
    for (float x : {41.0f, 34.6f, 29.8f}) rib({x, 0, 44.5f}, 90, 3.1f, 3.6f, M_BOX2);
    roots({{32.0f, 1.7f, 30.8f}, {32.2f, 1.40f, 33.6f}, {32.0f, 1.42f, 36.4f}, {32.2f, 1.7f, 38.7f}}, 0.24f, 771, M_BOX2);
    w.addSolid({{31.8f, 1.10f, 31}, {32.4f, 3.8f, 38.5f}}, false, true);
    for (float z : {31.8f, 34.4f, 37.2f}) roots({{32.0f, 1.5f, z}, {32.1f, 2.6f, z + 0.15f}, {32.0f, 3.9f, z}}, 0.18f, (int)(z * 7), M_BOX2);
    roots({{39.2f, 0.35f, 30.8f}, {39.3f, 0.24f, 33.6f}, {39.2f, 0.26f, 36.4f}, {39.3f, 0.4f, 38.7f}}, 0.26f, 772, M_BOX2);
    w.addSolid({{39.1f, 0, 31}, {39.4f, 0.50f, 38.5f}}, false, true, true);
    block({37.6f, 0, 41.5f}, {38.4f, 2.2f, 44.4f}, M_BOX, 0.08f);
    for (int k = 0; k < 5; k++) prop("earthworm", 24.0f + k * 5, k % 2 ? 37.4f : 32.4f, k * 70, 5.0f, false);
    title({27.25f, 3.1f, 47.44f}, 180, 2.0f, 0.4f, "المخرج", {20, 80, 40, 255}, cream, {0.4f, 1.2f, 0.6f});

    // ---------------- البوابة الثامنة
    spawn("gate8", 27.25f, 50.2f, 180);
    lamp({25.4f, 5.7f, 53.75f}, {-0.30f, -1, 0}, {1.0f, 0.56f, 0.24f}, 300, 13, 42, 0.3f, Flicker::Steady, false, true, 14);
    hanging(38.0f, 54.0f, 2.0f, 180, warm, Flicker::Buzz, false, 13, 72);
    title({22.06f, 4.5f, 53.75f}, 90, 5.4f, 0.9f, "الجناح 8   المفصليات", {96, 50, 14, 255}, cream, {1.3f, 0.9f, 0.5f});
    spot("palm7", {22.06f, 1.35f, 57.0f}, 90);
    stain(Claws, {22.0f, 2.2f, 50.2f}, 90, 2.2f, 2.8f, 1.0f, 41);
    clutter(22, 48, 48, 60, 81, 6);
    overhead(22, 48, 48, 60, 4);


    // أثاث الغرف الواسعة
    furnish(84, 53, 98, 65, Depot, 701, 1.4f);
    furnish(72, 53, 83.5f, 65, Lab, 702, 1.2f);
    furnish(50, 33, 61.5f, 52.5f, Lab, 703, 1.4f);
    furnish(8, 24.5f, 19, 34, Office, 704, 0.7f);
    furnish(4, 34.5f, 20, 46, Office, 705, 2.0f);
    pupils(9.0f, 36.6f, 17.6f, 44.6f, 270, 706);
    furnish(22, 48, 48, 60, Depot, 707, 1.0f);

    const std::pair<Vector3, Vector3> views[] = {{{94.6f, 0.05f, 62.6f}, {85, 1.6f, 57}}, {{82.4f, 0.05f, 58.0f}, {74, 1.4f, 60}}, {{70.6f, 0.05f, 56.0f}, {58, 1.4f, 62}}, {{79.3f, 0.05f, 50.2f}, {79.3f, 1.5f, 38}}, {{88.0f, 0.05f, 30.6f}, {78, 2.2f, 16}}, {{59.6f, 0.05f, 9.0f}, {46, -0.6f, 14}}, {{34.4f, 0.05f, 9.8f}, {18, 0.9f, 15}}, {{27.4f, 0.05f, 36.2f}, {38, 1.2f, 34}}};
    for (int k = 0; k < 8; k++) { w.marks["view" + std::to_string(k + 1)] = views[k].first; w.marks["view" + std::to_string(k + 1) + "@"] = views[k].second; }
}

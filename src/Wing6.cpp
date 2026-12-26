// تصميم الجناح السادس: الحيوانات. بيت أقفاص، ومختبر أجنة، وقاعة متناظرة، ونفق مرجان زجاجي.
#include "Builder.h"
#include "Specimens.h"

void Builder::rooms6() {
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_CONCRETE, {0.34f, 0.42f, 0.62f});
    copy(M_GREEN2, M_PANEL, {0.10f, 0.18f, 0.36f});
    copy(M_BOX, M_WHITE_TILE, {0.46f, 0.62f, 0.92f});
    copy(M_BOX2, M_WHITE, {0.90f, 0.40f, 0.42f});
    copy(M_RUG, M_RUBBER, {0.34f, 0.06f, 0.16f});
    w.mats[M_RUG].twoSided = true;
    const Skin zoo = {M_CONC_BROKEN, M_FACTORY, M_CORRUGATED, M_GREEN2, 1.4f, Surface::Concrete, {0.34f, 0.32f, 0.30f}};
    const Skin white = {M_TILE, M_WHITE_TILE, M_CEILTILE, M_BOX, 1.3f, Surface::Tile, {0.70f, 0.74f, 0.80f}};
    const Skin hall = {M_CHECK, M_MUSEUM, M_PLASTER, M_WOODPANEL, 1.6f, Surface::Tile, {0.40f, 0.42f, 0.52f}};
    const Skin show = {M_PARQUET, M_MUSEUM, M_CEILTILE, M_WOODPANEL, 1.2f, Surface::Wood, {0.46f, 0.44f, 0.48f}};
    const Skin deep = {M_GRATE, M_BOX, M_CORRUGATED, M_GREEN2, 0.9f, Surface::Water, {0.20f, 0.30f, 0.46f}};
    const Skin sea = {M_TILE, M_BOX, M_CEILTILE, M_GREEN2, 1.1f, Surface::Tile, {0.36f, 0.48f, 0.68f}};
    const Skin raw = {M_CONC_FLOOR, M_CONCRETE_ROUGH, M_CONCRETE_ROUGH, M_RUST, 1.5f, Surface::Concrete, {0.34f, 0.32f, 0.34f}};

    area("start6", "مدخل المملكة", 42, 53, 58, 65, 0, 4.0f, zoo, Safe, 0.6f, 0.7f);
    area("zoo6", "بيت الأقفاص", 58.5f, 46, 84, 65, 0, 5.6f, zoo, Safe, 0.8f, 0.9f);
    area("embryo6", "مختبر الأجنة", 84.5f, 34, 96, 65, 0, 3.8f, white, Safe, 0.5f, 0.3f);
    area("hall6", "قاعة التناظر", 50, 24, 84, 45.5f, 0, 8.0f, hall, Roam, 1.2f, 1.2f);
    area("body6", "معرض بناء الجسم", 50, 4, 84, 23.5f, 0, 4.6f, show, Safe, 0.5f, 0.6f);
    area("reef6", "نفق المرجان", 4, 4, 49.5f, 30, 0, 5.4f, deep, Roam, 1.0f, 1.6f);
    area("sponge6", "قاعة الإسفنج واللاسعات", 4, 30.5f, 30, 48, 0, 5.0f, sea, Safe, 0.6f, 0.6f);
    area("office6", "غرفة النداء", 30.5f, 34, 41.5f, 48, 0, 3.0f, zoo, Safe, 0.3f, 0.7f);
    area("quiz6", "غرفة التقويم السادسة", 4, 48.5f, 22, 58, 0, 3.6f, white, Safe, 0.3f, 0.3f);
    area("arena6", "الحلبة القديمة", 22.5f, 48.5f, 41.5f, 66, 0, 6.6f, raw, Arena, 1.2f, 1.6f);
    area("gate7", "قاعة البوابة السابعة", 4, 58.5f, 22, 66, 0, 5.4f, raw, Safe, 0.8f, 1.0f);

    gap("start6", 58, 57, 58.5f, 59, 2.6f, M_METAL);
    gap("embryo6", 84, 54, 84.5f, 56, 2.4f, M_METAL);
    gap("embryo6", 84, 37, 84.5f, 39, 2.4f, M_METAL);
    gap("body6", 66, 23.5f, 68, 24, 2.6f, M_METAL);
    gap("reef6", 49.5f, 12, 50, 14, 2.5f, M_METAL);
    gap("sponge6", 14, 30, 16, 30.5f, 2.6f, M_METAL);
    gap("sponge6", 30, 39, 30.5f, 40.5f, 2.3f, M_METAL);
    gap("quiz6", 10, 48, 12, 48.5f, 2.4f, M_METAL);
    gap("quiz6", 22, 52, 22.5f, 54.5f, 2.6f, M_METAL);
    gap("gate7", 22, 61, 22.5f, 63, 2.4f, M_METAL);
    gap("gate7", 3.5f, 60.5f, 4, 64, 3.2f, M_METAL);

    // نفق المرجان: قناة ماء عميقة تقطع المنتصف، وصخور يُقفز عليها. والممر الجنوبي يابس
    each(22, 4, 34, 23, [&](Cell& c, float, float) { c.floor = -4; });
    each(26.5f, 8, 30, 12, [&](Cell& c, float, float) { c.floor = 0; });

    door("bars6", DoorType::Bars, 58.25f, 58, 90, 2, 2.6f, "start6", false, 0.6f);
    door("glass6", DoorType::Glass, 84.25f, 55, 90, 2, 2.4f, "embryo6", false, 0.7f);
    door("white6", DoorType::White, 84.25f, 38, 90, 2, 2.4f, "embryo6", true, 0.7f);
    door("double6", DoorType::Double, 67, 23.75f, 0, 2, 2.6f, "body6", true, 0.6f);
    door("vault6", DoorType::Vault, 49.75f, 13, 90, 2, 2.5f, "reef6", true, 0.35f);
    door("iris6", DoorType::Iris, 15, 30.25f, 0, 2, 2.6f, "sponge6", true, 0.5f);
    door("scissor6", DoorType::Scissor, 30.25f, 39.75f, 90, 1.5f, 2.3f, "sponge6", false, 0.7f);
    door("disc6", DoorType::Disc, 11, 48.25f, 0, 2, 2.4f, "quiz6", true, 0.4f);
    door("sluice6", DoorType::Sluice, 22.25f, 53.25f, 90, 2.5f, 2.6f, "quiz6", true, 0.5f);
    door("hatch6", DoorType::Hatch, 22.25f, 62, 90, 2, 2.4f, "gate7", true, 0.6f);
    door("mirror7", DoorType::Mirror, 3.75f, 62.25f, 90, 3.5f, 3.2f, "gate7", true, 0.35f);
}

void Builder::content6() {
    addSpecimens(w);
    addAnimals(w);
    const Vector3 cool = {0.80f, 0.90f, 1.0f}, blue = {0.16f, 0.50f, 1.0f}, coralc = {1.0f, 0.40f, 0.42f}, warm = {1.0f, 0.70f, 0.38f}, red = {1.0f, 0.10f, 0.05f}, violet = {0.62f, 0.42f, 1.0f};
    const Color cream = {230, 232, 240, 255}, navy = {14, 30, 70, 255}, redc = {130, 28, 22, 255};

    // ---------------- المدخل
    spawn("start6", 46.0f, 59, 90);
    hanging(48.6f, 57.0f, 1.0f, 80, warm, Flicker::Buzz, false, 11, 72);
    hanging(54.4f, 61.6f, 1.0f, 60, warm, Flicker::Steady, false, 10, 72);
    spot("main6", {54.6f, 1.35f, 53.12f}, 0);
    savePoint("save1", 43.0f, 64.0f, 140);
    title({57.94f, 3.35f, 58}, 270, 4.6f, 0.75f, "الجناح 6   الحيوانات", navy, cream, {0.6f, 0.8f, 1.2f});
    idea({48.4f, 1.95f, 53.06f}, 0, 3.8f, 1.9f, "الحيوانات مخلوقات *متعددة الخلايا*، *حقيقية النوى*، *غير ذاتية التغذي*، تكيفت للعيش في بيئات مختلفة.");
    prop("bear", 50.6f, 63.4f, 200, 1.0f);
    for (int k = 0; k < 3; k++) cage(43.0f + k * 1.9f, 53.3f, 44.5f + k * 1.9f, 54.6f, 1.3f, 0, k == 1);
    overhead(42, 53, 58, 65, 3);
    stain(Claws, {42.0f, 1.9f, 59.4f}, 90, 1.8f, 2.4f, 0.95f, 3);
    locker(42.4f, 57.0f, 90, "start6");
    clutter(42, 53, 58, 65, 7, 4);

    // ---------------- بيت الأقفاص
    spawn("zoo6", 60.4f, 58, 90);
    for (auto [x, z] : std::vector<Vector2>{{63.4f, 52.0f}, {71.4f, 58.4f}, {79.4f, 52.0f}, {63.4f, 62.0f}, {79.4f, 62.0f}}) hanging(x, z, 1.8f, 105, warm, x > 70 && z < 55 ? Flicker::Buzz : Flicker::Steady, false, 12, 72);
    for (int k = 0; k < 5; k++) cage(59.4f + k * 4.6f, 46.3f, 62.8f + k * 4.6f, 49.4f, 3.0f, 0, k == 2);
    for (int k = 0; k < 3; k++) { const float x = 60.4f + k * 7.6f; cage(x, 63.0f, x + 3.4f, 64.8f, 2.4f); }
    // القفص الأول: مكسور وفي داخله آثار
    stain(Claws, {70.3f, 1.5f, 46.0f}, 0, 2.4f, 2.2f, 1.0f, 9);
    title({70.3f, 3.5f, 46.05f}, 0, 2.4f, 0.4f, "العينة 1", redc, cream, {0.8f, 0.4f, 0.4f});
    prop("owl", 61.0f, 47.6f, 0, 1.2f, false);
    prop("bear", 79.8f, 47.8f, 10, 0.9f, false);
    prop("skull_bear", 66.0f, 47.8f, 30, 1.2f, false);
    // قفص معلق يتأرجح ظله
    cage(74.0f, 56.6f, 75.8f, 58.4f, 1.5f, 2.6f);
    at({74.9f, 4.6f, 57.5f}, M_BLACK).cylinder({74.9f, 4.1f, 57.5f}, {74.9f, 5.6f, 57.5f}, 0.018f, 0.018f, 6);
    station("c6_what", "ما الحيوان؟", 64.0f, 55.4f, 90, "bear", 0.55f, M_GREEN2, M_BRASS);
    station("c6_support", "الهيكل", 69.0f, 60.8f, 180, "z_molt", 1.4f, M_GREEN2, M_BRASS);
    station("c6_cell", "الخلية والحركة", 76.6f, 61.0f, 180, "z_cell", 1.3f, M_GREEN2, M_BRASS);
    station("c6_repro", "التكاثر", 81.0f, 57.6f, 270, "fish", 1.0f, M_GREEN2, M_BRASS, 0.10f);
    title({83.94f, 2.85f, 55}, 270, 2.6f, 0.42f, "مختبر الأجنة", navy, cream, {0.6f, 0.8f, 1.0f});
    idea({58.56f, 2.3f, 53.2f}, 90, 3.6f, 1.8f, "بين *95% و99%* من أنواع الحيوانات *لافقاريات*: ليس لها عمود فقري.");
    savePoint("save2", 83.0f, 50.6f, 270);
    overhead(58.5f, 46, 84, 65, 5);
    stain(Leak, {58.5f, 3.6f, 62.0f}, 90, 3, 4, 0.8f, 4);

    // ---------------- مختبر الأجنة
    spawn("embryo6", 86.4f, 55, 90);
    for (float z : {61.0f, 54.4f, 47.6f, 40.6f}) fluoro(90.2f, z, true, 34, z < 42 ? Flicker::Buzz : Flicker::Steady, false, cool);
    station("e6_early", "من اللاقحة إلى الجاسترولا", 90.6f, 61.6f, 180, "z_stages", 1.3f, M_WHITE, M_CHROME);
    station("e6_tissue", "الطبقات الثلاث", 93.8f, 52.0f, 270, "z_gast", 1.4f, M_WHITE, M_CHROME);
    screen("stages", {95.92f, 2.15f, 46.4f}, 270, 4.4f, 2.5f, 1408, 800);
    screen("gastrula", {95.92f, 2.15f, 40.0f}, 270, 4.6f, 2.6f, 1408, 800);
    for (int k = 0; k < 5; k++) {       // حاضنات مضيئة
        const float z = 42.0f + k * 2.3f;
        block({84.6f, 0, z - 0.7f}, {85.6f, 0.95f, z + 0.7f}, M_WHITE, 0.03f);
        Geo dome, egg;
        dome.lathe({{0.34f, 0}, {0.34f, 0.12f}, {0.30f, 0.26f}, {0.18f, 0.36f}, {0, 0.40f}}, 28);
        at({85.1f, 1.2f, z}, -2).add(dome, MatrixTranslate(85.1f, 0.95f, z));
        const int id = lamp({85.1f, 1.3f, z}, {0.4f, 0.3f, 0}, k == 3 ? coralc : warm, 7, 3.5f, 85, 0.2f, k % 2 ? Flicker::Pulse : Flicker::Steady, false, false, 60);
        for (int j = 0; j < 7; j++) egg.sphere({85.1f + 0.15f * cosf(j * 0.9f) * (j ? 1 : 0), 1.02f, z + 0.15f * sinf(j * 0.9f) * (j ? 1 : 0)}, 0.062f, 14, 10);
        fixture(egg, (k == 3 ? coralc : warm) * 0.8f, id, w.roomAt({85.1f, 1, z}));
    }
    bench(87.6f, 34.6f, 94.0f, 35.4f);
    for (int k = 0; k < 4; k++) prop(k % 2 ? "industrial_microscope" : "vintage_microscope", 88.6f + k * 1.5f, 35.0f, 180 + k * 9, 1, false, 0.86f);
    idea({90.4f, 2.1f, 64.94f}, 180, 3.8f, 1.8f, "تكوّن الخلايا في أثناء *التكوين الجنيني* طبقات من الأنسجة، تكوّن بدورها أعضاء وأجهزة.");
    title({84.56f, 2.8f, 38}, 90, 2.4f, 0.42f, "قاعة التناظر", redc, cream, {0.7f, 0.5f, 0.5f});
    savePoint("save3", 95.0f, 36.6f, 270);
    overhead(84.5f, 34, 96, 65, 6);

    // ---------------- قاعة التناظر: كل شيء مكرر حول محور x=67
    auto twin = [&](const std::function<void(float, float)>& f, float dx, float z) { f(67 - dx, z); f(67 + dx, z); };
    for (float dx : {5.0f, 12.0f}) for (float z : {28.6f, 34.6f, 40.8f}) twin([&](float x, float zz) { pillar(x, zz, 0.42f, M_PLASTER, M_BRASS); }, dx, z);
    for (float dx : {8.5f}) for (float z : {31.6f, 38.0f}) twin([&](float x, float zz) { hanging(x, zz, 3.0f, 120, zz > 35 ? warm : cool, zz > 35 ? Flicker::Buzz : Flicker::Steady, true, 14, 72); }, dx, z);
    twin([&](float x, float zz) { prop("bear", x, zz, x < 67 ? 120 : 240, 1.35f); }, 14.6f, 26.4f);
    twin([&](float x, float zz) { locker(x, zz, x < 67 ? 90 : 270, "hall6"); }, 16.6f, 42.6f);
    twin([&](float x, float zz) { prop("potted_plant_04", x, zz, 0, 1.3f, false); }, 2.0f, 25.0f);
    twin([&](float x, float zz) { stain(Leak, {x, 5.0f, zz}, 180, 3, 5, 0.7f, 4); }, 8.0f, 45.5f);
    {   // خط التناظر على الأرض، وفي السقف فتحة ضوء
        Geo line;
        for (float z = 25; z < 45; z += 0.6f) line.box({67, 0.008f, z}, {0.10f, 0.012f, 0.36f}, 0);
        const int id = lamp({67, 7.4f, 35}, {0, -1, 0}, blue, 110, 11, 60, 0.4f, Flicker::Pulse, false, true, 20);
        fixture(line, blue * 1.3f, id, w.findRoom("hall6"));
        Geo rose;
        for (int k = 0; k < 3; k++) { Geo r; r.torus(0.8f + k * 0.5f, 0.05f, 8, 48); rose.add(r, MatrixTranslate(67, 7.9f, 35)); }
        fixture(rose, blue * 1.6f, id, w.findRoom("hall6"));
    }
    const struct { const char* k; Vector3 p; float yaw; const char* n; } sym[] = {{"symA", {50.12f, 1.35f, 31.6f}, 90, "1"}, {"symB", {83.88f, 1.35f, 31.6f}, 270, "2"}, {"symC", {67.0f, 1.35f, 45.38f}, 180, "3"}};
    for (const auto& f : sym) {
        spot(f.k, f.p, f.yaw);
        const Vector3 n = {sinf(f.yaw * DEG2RAD), 0, cosf(f.yaw * DEG2RAD)};
        sign(f.p + Vector3{0, 0.52f, 0} - n * 0.03f, f.yaw, 0.44f, 0.44f, navy, {{f.n, 96, cream}}, {0.7f, 0.9f, 1.4f});
    }
    title({67, 3.0f, 24.05f}, 0, 3.6f, 0.5f, "معرض بناء الجسم", navy, cream, {0.6f, 0.8f, 1.0f});
    w.lairs = {{54.0f, 0, 38.0f}, {80.0f, 0, 28.0f}, {40.0f, 0, 26.6f}, {8.0f, 0, 9.0f}};
    overhead(50, 24, 84, 45.5f, 9);

    // ---------------- معرض بناء الجسم
    spawn("body6", 67, 21.6f, 0);
    for (float x : {56.0f, 67.0f, 78.0f}) for (float z : {8.6f, 17.6f}) hanging(x, z, 1.4f, 95, warm, x > 70 && z > 10 ? Flicker::Buzz : Flicker::Steady, false, 12, 72);
    station("b6_sym", "التناظر", 76.6f, 18.6f, 270, "z_jelly", 1.2f, M_WOODPANEL, M_BRASS);
    station("b6_head", "تميز الرأس", 81.4f, 13.6f, 270, "z_bird", 1.3f, M_WOODPANEL, M_BRASS);
    station("b6_cavity", "تجاويف الجسم", 77.0f, 6.4f, 0, "z_cavity", 1.4f, M_WOODPANEL, M_BRASS);
    station("b6_proto", "بدائية وثانوية الفم", 70.0f, 6.4f, 0, "z_eight", 1.5f, M_WOODPANEL, M_BRASS);
    station("b6_seg", "التقسيم", 63.6f, 6.4f, 0, "z_scorp", 1.3f, M_WOODPANEL, M_BRASS);
    bench(55.4f, 18.4f, 60.4f, 19.2f, M_WOOD, M_WOOD);
    spot("sortTable", {57.9f, 0.86f, 18.8f}, 0);
    const char* names[3] = {"عديم التناظر", "تناظر شعاعي", "تناظر جانبي"};
    for (int k = 0; k < 3; k++) {
        const float x = 54.8f + k * 3.1f, z = 14.2f;
        Geo dish;
        dish.lathe({{0.40f, 0}, {0.42f, 0.10f}, {0.22f, 0.20f}, {0.20f, 0.60f}, {0.46f, 0.72f}, {0.48f, 0.84f}, {0.44f, 0.84f}, {0.40f, 0.79f}, {0, 0.78f}}, 40);
        at({x, 1, z}, M_BRASS).add(dish, MatrixTranslate(x, 0, z));
        w.addSolid({{x - 0.34f, 0, z - 0.34f}, {x + 0.34f, 0.78f, z + 0.34f}}, false, true, true);
        spot(("bin" + std::to_string(k)).c_str(), {x, 0.79f, z}, 0);
        for (float s : {-0.75f, 0.75f}) at({x, 1, z}, M_BRASS).cylinder({x + s, 0, z - 0.6f}, {x + s, 2.0f, z - 0.6f}, 0.02f, 0.02f, 8);
        title({x, 1.8f, z - 0.58f}, 0, 1.6f, 0.44f, names[k], navy, cream, {0.6f, 0.8f, 1.0f});
    }
    keypadBox("pad6", {50.03f, 1.42f, 14.7f}, 90);
    title({50.05f, 2.85f, 13}, 90, 2.4f, 0.42f, "نفق المرجان", redc, cream, {0.7f, 0.4f, 0.4f});
    idea({56.4f, 2.2f, 4.06f}, 0, 4.0f, 1.9f, "يمكن تحديد العلاقات بين الحيوانات بالاعتماد على *مستويات بناء أجسامها* وطرائق نموها.");
    savePoint("save4", 83.0f, 22.4f, 270);
    prop("Sofa_01", 67, 12.6f, 0);
    for (float x : {61.4f, 72.6f}) for (float z : {12.6f}) pillar(x, z, 0.3f, M_MUSEUM, M_WOODPANEL);
    overhead(50, 4, 84, 23.5f, 2);

    // ---------------- نفق المرجان
    spawn("reef6", 47.6f, 13, 270);
    aquarium({40.6f, 2.4f, 4.07f}, 0, 13.0f, 3.6f, blue, 90, 31);
    aquarium({12.6f, 2.4f, 4.07f}, 0, 14.0f, 3.6f, blue, 90, 32);
    aquarium({4.07f, 2.4f, 18.0f}, 90, 16.0f, 3.6f, blue * 0.9f, 80, 33);
    aquarium({39.0f, 2.4f, 29.93f}, 180, 17.0f, 3.6f, blue, 80, 34);
    for (int k = 0; k < 7; k++) glowMoss({23.4f + (k * 5 % 10), -1.4f, k % 2 ? 22.96f : 4.04f}, k % 2 ? 180 : 0, 2.6f, 2.0f, k % 3 ? coralc : violet, 26, 320 + k);
    for (const Vector4 q : {Vector4{26.5f, 10.0f, 270, 1}, {30.0f, 10.0f, 90, 2}, {28.2f, 12.0f, 0, 3}}) glowMoss({q.x + sinf(q.z * DEG2RAD) * 0.03f, -0.8f, q.y + cosf(q.z * DEG2RAD) * 0.03f}, q.z, 2.4f, 1.0f, coralc, 14, 340 + (int)q.w);
    // صخور مسطحة تعبر الماء
    for (const Vector3 q : {Vector3{24.2f, 10.0f, 1.0f}, {32.0f, 10.0f, 1.0f}}) {
        Geo r;
        r.lathe({{1.3f, -4.0f}, {0.9f, -2.4f}, {0.75f, -1.0f}, {1.0f, -0.25f}, {1.02f, -0.06f}, {0.9f, 0.0f}, {0, 0.0f}}, 18);
        at({q.x, 1, q.y}, M_CONCRETE_ROUGH).add(r, MatrixTranslate(q.x, 0, q.y));
        w.addSolid({{q.x - 0.98f, -4, q.y - 0.98f}, {q.x + 0.98f, 0, q.y + 0.98f}}, false, true);
    }
    for (int k = 0; k < 20; k++) { const float x = 22.8f + (k * 7 % 23) * 0.48f, z = 5.0f + (k * 11 % 17); if (x > 25.4f && x < 31 && z > 7 && z < 13) continue; prop(k % 3 == 1 ? "z_anemone" : k % 3 ? "z_sponge" : "coral", x, z, k * 51, 3.0f + (k % 4), false, -4); }
    for (int k = 0; k < 14; k++) { const float x = 6.0f + (k * 13 % 41), z = k % 2 ? 28.8f : 5.4f; if (x > 21 && x < 35 && z < 23) continue; prop(k % 2 ? "coral" : "z_sponge", x, z, k * 77, 2.4f + (k % 3) * 0.7f, false); }
    lamp({24.2f, 3.4f, 10}, {0, -1, 0}, coralc, 60, 9, 75, 0.4f, Flicker::Pulse, false, false, 30);
    lamp({32.0f, 3.4f, 10}, {0, -1, 0}, blue, 70, 9, 75, 0.4f, Flicker::Steady, false, false, 30);
    // قوس زجاجي مضيء فوق الممر، وحيد مرجاني على جانبيه
    for (float x : {38.0f, 43.0f, 47.4f, 15.0f, 8.4f}) {
        Geo arch;
        std::vector<Vector3> p;
        for (int i = 0; i <= 16; i++) { const float a = PI * i / 16; p.push_back({x, 0.02f + 4.9f * sinf(a), 13.0f + 7.6f * cosf(a)}); }
        arch.tube(p, 0.055f, 8);
        const int id = lamp({x, 4.6f, 13}, {0, -1, 0}, x > 30 ? blue : violet, 62, 11, 80, 0.4f, x == 43.0f ? Flicker::Buzz : Flicker::Steady, true, false, 40);
        fixture(arch, (x > 30 ? blue : violet) * 0.9f, id, w.findRoom("reef6"));
    }
    hanging(28.2f, 26.4f, 1.2f, 70, cool, Flicker::Buzz, true, 11, 74);
    hanging(43.0f, 26.4f, 1.2f, 70, cool, Flicker::Steady, true, 11, 74);
    for (int k = 0; k < 11; k++) {
        const float x = k < 6 ? 36.6f + k * 2.0f : 5.6f + (k - 6) * 1.3f, z = k < 6 ? (k % 2 ? 19.6f : 7.0f) : 24.2f;
        prop(k % 3 == 0 ? "coral" : k % 3 == 1 ? "z_anemone" : "z_sponge", x, z, k * 63, 4.6f + (k % 3) * 1.5f, true);
    }
    // قناديل معلقة في الهواء الرطب
    for (int k = 0; k < 9; k++) { const float x = 8.0f + (k * 11 % 38), z = 7.5f + (k * 7 % 18), y = 2.5f + 0.4f * (k % 3); prop("z_jelly", x, z, k * 40, 2.2f + 0.5f * (k % 3), false, y); lamp({x, y + 0.6f, z}, {0, -1, 0}, k % 2 ? violet : blue, 13, 6, 85, 0.3f, Flicker::Pulse, false, false, 60); }
    spot("valveA", {28.3f, 1.3f, 8.14f}, 0);
    block({27.7f, 0, 8.0f}, {28.9f, 1.8f, 8.1f}, M_BLUEMETAL, 0.02f);
    spot("valveB", {7.0f, 1.35f, 29.88f}, 180);
    // جدران المتاهة: أنابيب مرجانية وحاجزان يُعبران جلوسًا ونطًا
    block({12.0f, 0, 9.0f}, {12.6f, 3.4f, 22.0f}, M_BOX, 0.03f);
    block({17.0f, 0, 14.0f}, {17.6f, 3.4f, 30.0f}, M_BOX, 0.03f);
    at({19.8f, 1.5f, 24}, M_RUST_PLATE).cylinder({17.6f, 1.42f, 24.6f}, {22.0f, 1.42f, 24.6f}, 0.30f, 0.30f, 24);
    at({19.8f, 1.5f, 24}, M_RUST_PLATE).cylinder({22.0f, -0.2f, 24.6f}, {22.0f, 5.4f, 24.6f}, 0.34f, 0.34f, 24);
    for (float z : {23.6f, 24.6f, 25.6f, 26.6f, 27.6f, 28.6f, 29.6f}) at({22, 1.5f, z}, M_BLUEMETAL).cylinder({22.0f, 1.42f, z}, {22.0f, 1.42f, z + 1.0f}, 0.30f, 0.30f, 20);
    w.addSolid({{21.7f, 1.10f, 23.0f}, {22.3f, 5.4f, 30.0f}}, false, true);
    at({37, 0.3f, 26}, M_GREENRUST).cylinder({37.0f, 0.24f, 23.0f}, {37.0f, 0.24f, 30.0f}, 0.24f, 0.24f, 20);
    w.addSolid({{37.1f, 0, 23.0f}, {37.4f, 0.48f, 30.0f}}, false, true, true);
    for (float z : {23.1f}) railing({34.1f, 0, 14.0f}, {34.1f, 0, z});
    railing({21.9f, 0, 13.0f}, {21.9f, 0, 22.6f});
    spot("volt6A", {13.4f, 1.45f, 29.94f}, 180);
    spot("volt6B", {16.4f, 1.45f, 29.94f}, 180);
    title({15, 2.95f, 29.93f}, 180, 3.0f, 0.45f, "الإسفنج واللاسعات", navy, cream, {0.6f, 0.8f, 1.2f});
    locker(48.9f, 24.0f, 270, "reef6");
    locker(5.4f, 27.0f, 90, "reef6");
    w.drips.push_back({30.0f, 5.2f, 26.0f});
    w.hums.push_back({"water_loop", {28, -3, 14}, 0.6f, 20});

    // ---------------- قاعة الإسفنج واللاسعات
    spawn("sponge6", 15, 32.4f, 180);
    for (float x : {9.0f, 17.0f, 25.0f}) hanging(x, 39.4f, 1.6f, 95, cool, Flicker::Steady, false, 12, 74);
    station("r6_sponge", "الإسفنج", 21.6f, 33.6f, 0, "z_sponge", 1.2f, M_BOX, M_CHROME);
    station("r6_filter", "التغذي الترشيحي", 26.6f, 34.4f, 270, "z_sponge", 1.2f, M_BOX, M_CHROME);
    station("r6_cnid", "اللاسعات", 26.8f, 44.4f, 270, "z_anemone", 1.3f, M_BOX, M_CHROME);
    station("r6_sting", "الخلية اللاسعة", 21.2f, 45.4f, 180, "z_sting", 1.4f, M_BOX, M_CHROME);
    station("r6_gut", "الهضم والأعصاب", 15.4f, 45.4f, 180, "z_hydra", 1.3f, M_BOX, M_CHROME);
    station("r6_polyp", "البوليبي والميدوزي", 6.6f, 44.4f, 90, "z_forms", 1.3f, M_BOX, M_CHROME);
    station("r6_coral", "المرجان", 6.6f, 38.6f, 90, "coral", 1.3f, M_BOX, M_CHROME);
    screen("jelly", {8.4f, 2.2f, 30.58f}, 0, 4.4f, 2.5f, 1408, 800);
    // حوض مركزي كبير فيه قنديل
    tank(16.4f, 39.6f, 1.5f, 4.2f, blue, 60, 5);
    for (int k = 0; k < 6; k++) { const float a = k * 1.05f; prop("z_jelly", 16.4f + cosf(a) * 4.6f, 39.6f + sinf(a) * 3.6f, k * 60, 2.4f, false, 2.8f + 0.3f * (k % 2)); }
    aquarium({29.93f, 2.3f, 44.6f}, 270, 4.4f, 2.6f, blue, 34, 36);
    aquarium({4.07f, 2.3f, 34.4f}, 90, 5.0f, 2.6f, violet, 34, 37);
    title({29.95f, 2.7f, 39.75f}, 270, 2.0f, 0.38f, "غرفة النداء", redc, cream, {0.6f, 0.4f, 0.4f});
    title({11, 2.8f, 47.95f}, 180, 2.8f, 0.42f, "غرفة التقويم السادسة", navy, cream, {0.6f, 0.8f, 1.0f});
    savePoint("save5", 28.8f, 31.6f, 230);

    // ---------------- غرفة النداء
    spawn("office6", 32.0f, 39.75f, 90);
    hanging(36.4f, 41.0f, 0.7f, 70, warm, Flicker::Buzz, false, 10, 72);
    bench(34.4f, 40.4f, 38.6f, 41.4f, M_WOOD, M_WOOD);
    paper("s6_log", "vintage_radio_transceiver", 35.6f, 0.87f, 40.9f, 0);
    paper("s6_msg", "classic_laptop", 37.6f, 0.87f, 40.9f, 0);
    prop("SchoolChair_01", 36.6f, 42.4f, 180);
    for (int k = 0; k < 4; k++) prop("worn_metal_rack", 33.0f + k * 1.5f, 34.4f, 0);
    prop("wall_clock", 36.4f, 47.95f, 180, 1.4f, false, 2.1f);
    for (int k = 0; k < 6; k++) at({41, 1.5f, 38.0f + k}, M_BLACK).box({41.42f, 1.7f + 0.5f * (k % 2), 37.5f + k * 0.8f}, {0.12f, 0.34f, 0.5f}, 0.04f);      // سماعات
    title({41.44f, 2.65f, 39.6f}, 270, 2.6f, 0.36f, "نداء العنابر", navy, cream, {0.4f, 0.5f, 0.6f});
    clutter(30.5f, 34, 41.5f, 48, 61, 4);

    // ---------------- التقويم
    spawn("quiz6", 11, 50.4f, 180);
    fluoro(9.0f, 53.4f, false, 32, Flicker::Steady, false, cool);
    fluoro(17.0f, 53.4f, false, 32, Flicker::Steady, false, cool);
    quizDesk(5.2f, 53.4f, 90, {11, 0, 46.0f});
    title({4.05f, 2.7f, 53.4f}, 90, 4.2f, 0.7f, "تقويم الفصل السادس", navy, cream, {0.6f, 0.8f, 1.0f});
    aquarium({14.6f, 1.9f, 57.93f}, 180, 5.6f, 2.0f, blue, 22, 38);
    savePoint("save6", 21.0f, 49.6f, 230);
    title({21.95f, 2.95f, 53.25f}, 270, 2.2f, 0.4f, "الحلبة القديمة", redc, cream, {0.7f, 0.4f, 0.4f});

    // ---------------- الحلبة: مدرّجات وقفص مكسور يخرج منه
    spawn("arena6", 24.4f, 53.25f, 90);
    w.marks["burst6"] = {38.6f, 0, 62.0f};
    for (auto [x, z] : std::vector<Vector2>{{27.0f, 53.0f}, {36.0f, 53.0f}, {27.0f, 61.6f}, {36.0f, 61.6f}}) hanging(x, z, 2.2f, 130, z > 58 ? warm : cool, Flicker::Steady, false, 14, 72);
    caged({32.0f, 4.6f, 48.5f}, {0, 0, 1}, red, 60, 13, Flicker::Pulse, false);
    for (int k = 0; k < 3; k++) block({24.5f, k * 0.42f, 64.4f + k * 0.5f}, {35.5f, 0.42f + k * 0.42f, 66.0f}, M_PLANKS, 0.02f);
    block({31.0f, 0, 55.6f}, {33.0f, 1.0f, 57.6f}, M_CONCRETE_ROUGH, 0.05f);       // كتلة يُلتف حولها
    cage(39.0f, 49.0f, 41.2f, 53.0f, 2.8f);
    for (int k = 0; k < 5; k++) stain(Claws, {41.5f, 1.8f, 55.0f + k * 2.2f}, 270, 1.8f, 2.4f, 1.0f, k + 20);
    floorStain({32, 0, 59.6f}, 5, 0.9f, 3);
    stencil({32.0f, 3.4f, 48.55f}, 0, 4.0f, 1.0f, {190, 40, 30, 255}, {{"خطر: لا تدخل وحدك", 110, WHITE}}, 0.8f);
    overhead(22.5f, 48.5f, 41.5f, 66, 8);
    title({22.55f, 2.8f, 62}, 90, 2.2f, 0.4f, "المخرج", {20, 80, 40, 255}, cream, {0.4f, 1.2f, 0.6f});

    // ---------------- البوابة السابعة
    spawn("gate7", 20.4f, 62, 270);
    lamp({7.0f, 5.2f, 62.25f}, {-0.28f, -1, 0}, {0.90f, 0.62f, 0.72f}, 260, 12, 42, 0.3f, Flicker::Steady, false, true, 14);
    hanging(15.0f, 62.0f, 1.8f, 100, warm, Flicker::Buzz, false, 12, 72);
    title({4.06f, 4.2f, 62.25f}, 90, 5.0f, 0.8f, "الجناح 7   الديدان والرخويات", {86, 40, 56, 255}, cream, {1.2f, 0.7f, 0.8f});
    spot("palm6", {4.06f, 1.35f, 59.4f}, 90);
    clutter(4, 58.5f, 22, 66, 71, 5);
    overhead(4, 58.5f, 22, 66, 4);


    // أثاث الغرف الواسعة
    furnish(42, 53, 58, 65, Depot, 601, 0.8f);
    furnish(84.5f, 34, 96, 65, Lab, 602, 2.4f);
    furnish(50, 4, 84, 23.5f, Office, 603, 2.4f);
    furnish(30.5f, 34, 41.5f, 48, Office, 604, 0.7f);
    furnish(4, 48.5f, 22, 58, Office, 605, 2.0f);
    pupils(9.0f, 50.2f, 19.4f, 56.8f, 270, 606);
    furnish(4, 58.5f, 22, 66, Depot, 607, 0.8f);

    const std::pair<Vector3, Vector3> views[] = {{{60.6f, 0.05f, 60.4f}, {74, 1.8f, 52}}, {{87.6f, 0.05f, 58.6f}, {92, 1.3f, 44}}, {{67, 0.05f, 43.4f}, {67, 2.4f, 28}}, {{47.0f, 0.05f, 15.6f}, {30, 1.0f, 9.4f}}, {{35.2f, 0.05f, 10.0f}, {24, 0.6f, 10}}, {{26.8f, 0.05f, 32.6f}, {13, 1.6f, 42}}, {{36.4f, 0.05f, 44.4f}, {36.6f, 1.1f, 40}}, {{25.2f, 0.05f, 51.0f}, {38, 1.8f, 62}}};
    for (int k = 0; k < 8; k++) { w.marks["view" + std::to_string(k + 1)] = views[k].first; w.marks["view" + std::to_string(k + 1) + "@"] = views[k].second; }
}

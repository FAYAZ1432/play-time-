// تصميم الجناح الثالث: الفيروسات والبكتيريا. مختبر معقم أبيض وبنفسجي، انكسرت مزارعه.
#include "Builder.h"
#include "Specimens.h"

void Builder::rooms3() {
    // خامات الجناح: بلاط أبيض بارد، ودهان بنفسجي مائل إلى الرمادي
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_PANEL, {0.62f, 0.72f, 0.80f});
    copy(M_GREEN2, M_PANEL, {0.36f, 0.30f, 0.56f});
    const Skin lab = {M_TILE, M_WHITE_TILE, M_CEILTILE, M_GREEN2, 1.1f, Surface::Tile, {0.60f, 0.62f, 0.68f}};
    const Skin hall = {M_FLOOR_TILE, M_MUSEUM, M_CONCRETE, M_GREEN2, 1.4f, Surface::Tile, {0.42f, 0.44f, 0.50f}};
    const Skin steel = {M_METAL, M_BLUEMETAL, M_METAL2, -1, 0, Surface::Metal, {0.30f, 0.33f, 0.40f}};
    const Skin cold = {M_FLOOR_TILE, M_WHITE_TILE, M_METAL2, -1, 0, Surface::Tile, {0.44f, 0.50f, 0.56f}};
    const Skin raw = {M_CONC_BROKEN, M_FACTORY, M_CORRUGATED, M_RUST_PLATE, 1.1f, Surface::Concrete, {0.27f, 0.26f, 0.28f}};

    area("decon3r", "غرفة التعقيم", 4, 28, 12, 36, 0, 3.4f, lab, Safe, 0.35f, 0.5f);
    area("spine3", "ممر الحجر الصحي", 12.5f, 30, 34, 34, 0, 3.4f, hall, Quiet, 0.6f, 1.3f);
    area("viro3", "مختبر الفيروسات", 15, 14, 33, 29.5f, 0, 4.8f, lab, Safe, 0.5f, 0.5f);
    area("uv3", "ممر الأشعة", 34.5f, 30.5f, 48, 33.5f, 0, 3.0f, steel, Quiet, 0.7f, 1.0f);
    area("culture3", "قاعة المزارع", 48.5f, 20, 71, 42, 0, 7.6f, hall, Roam, 1.0f, 1.6f);
    area("bact3", "مختبر البكتيريا", 50, 42.5f, 69, 57, 0, 4.0f, lab, Safe, 0.5f, 0.5f);
    area("cold3", "مخزن التبريد", 69.5f, 45, 90, 59, 0, 3.0f, cold, Roam, 0.8f, 1.8f);
    area("ward3", "عنبر العزل", 78, 32, 92, 44.5f, 0, 3.6f, lab, Safe, 0.4f, 0.8f);
    area("quiz3", "غرفة التقويم الثالثة", 78, 20, 90, 31.5f, 0, 3.4f, lab, Safe, 0.3f, 0.5f);
    area("run3", "ممر الإخلاء", 92.5f, 4, 96.5f, 36, 0, 3.8f, raw, Arena, 0.9f, 1.8f);
    area("gate4", "قاعة البوابة الرابعة", 74, 4, 92, 13, 0, 6.6f, raw, Safe, 1.0f, 1.3f);

    gap("decon3r", 12, 31, 12.5f, 33, 2.4f, M_METAL);
    gap("viro3", 22, 29.5f, 24, 30, 2.4f, M_METAL);
    gap("uv3", 34, 31, 34.5f, 33, 2.4f, M_METAL);
    gap("uv3", 48, 31, 48.5f, 33, 2.4f, M_METAL);
    gap("bact3", 59, 42, 61, 42.5f, 2.4f, M_METAL);
    gap("bact3", 69, 49, 69.5f, 51, 2.4f, M_METAL);
    gap("ward3", 84, 44.5f, 85.5f, 45, 2.3f, M_METAL);
    gap("quiz3", 83, 31.5f, 85, 32, 2.4f, M_METAL);
    gap("quiz3", 90, 24, 92.5f, 26, 2.4f, M_METAL);
    gap("gate4", 92, 6, 92.5f, 8.5f, 2.7f, M_METAL);
    gap("gate4", 73.5f, 7, 74, 10, 3.2f, M_METAL);
    // حفرة تصريف تقسم قاعة المزارع، وممرها الضيق
    each(58, 20, 60.5f, 33, [&](Cell& c, float, float) { c.floor = -4; c.surface = Surface::Water; });
    patch(74, 53, 80, 58, Surface::Water, -1);

    door("iris3", DoorType::Iris, 12.25f, 32, 90, 2, 2.4f, "decon3r", true, 0.6f);
    door("door3", DoorType::Steel, 23, 29.75f, 0, 2, 2.4f, "viro3", true, 1.2f);
    door("air3", DoorType::Airlock, 34.25f, 32, 90, 2, 2.4f, "spine3", true, 0.45f);
    door("steel3", DoorType::Vault, 60, 42.25f, 0, 2, 2.4f, "bact3", true, 0.35f);
    door("strips3", DoorType::Strips, 69.25f, 50, 90, 2, 2.4f, "bact3", false, 0.8f);
    door("grid3", DoorType::Bars, 84.75f, 44.75f, 0, 1.5f, 2.3f, "cold3", false, 0.5f);
    door("glass3", DoorType::Glass, 84, 31.75f, 0, 2, 2.4f, "quiz3", false, 0.8f);
    door("bars3", DoorType::Tilt, 90.4f, 25, 90, 2, 2.4f, "quiz3", true, 0.7f);
    door("slab3", DoorType::Slab, 92.25f, 7.25f, 90, 2.5f, 2.7f, "gate4", true, 1.6f);
    door("sluice4", DoorType::Sluice, 73.8f, 8.5f, 90, 3, 3.2f, "gate4", true, 0.35f);
}

void Builder::content3() {
    addSpecimens(w);
    addMicrobes(w);
    const Vector3 cool = {0.80f, 0.92f, 1.0f}, violet = {0.52f, 0.26f, 1.0f}, sick = {0.86f, 0.90f, 0.30f}, red = {1.0f, 0.10f, 0.05f}, old = {1.0f, 0.62f, 0.28f}, ice = {0.52f, 0.78f, 1.0f};
    const Color cream = {232, 224, 200, 255}, purple = {58, 40, 96, 255}, dark = {18, 26, 38, 255}, redc = {140, 30, 22, 255};

    // ---------------- غرفة التعقيم
    spawn("decon3r", 6.4f, 32, 90);
    fluoro(6.4f, 30.4f, true, 26, Flicker::Steady, false, cool);
    fluoro(8.8f, 34.0f, true, 24, Flicker::Buzz, false, cool);
    savePoint("save1", 4.6f, 29.0f, 60);
    buttonPost("decon3", 10.6f, 34.6f, 180, M_WHITE, "زر التعقيم");
    title({4.06f, 2.4f, 32}, 90, 4.6f, 0.8f, "الجناح 3   الفيروسات والبكتيريا", purple, cream, {0.8f, 0.7f, 1.1f});
    idea({8, 1.95f, 28.06f}, 0, 3.8f, 1.9f, "*البكتيريا* مخلوقات حية مجهرية، أما *الفيروسات* و *البريونات* فتراكيب مجهرية غير حية تهاجم الخلايا.");
    for (float x : {9.4f, 10.6f, 11.4f}) for (float z : {31.4f, 32.0f, 32.6f}) at({x, 3, z}, M_CHROME).cylinder({x, 3.34f, z}, {x, 3.24f, z}, 0.05f, 0.09f, 14);
    pipe({{9.0f, 3.3f, 31.4f}, {11.8f, 3.3f, 31.4f}}, 0.03f, M_CHROME, 3);
    pipe({{9.0f, 3.3f, 32.6f}, {11.8f, 3.3f, 32.6f}}, 0.03f, M_CHROME, 3);
    w.steam.push_back({11.3f, 3.1f, 32.0f});
    bench(4.2f, 34.9f, 7.6f, 35.8f);
    prop("medical_box", 5.0f, 35.3f, 180, 1, false, 0.86f);
    prop("chemistry_set", 6.5f, 35.3f, 170, 1, false, 0.86f);
    locker(8.6f, 35.64f, 180, "decon3r");
    locker(9.4f, 35.64f, 180, "decon3r");
    stencil({12.0f, 1.8f, 34.9f}, 270, 1.8f, 1.1f, {110, 60, 190, 255}, {{"خطر حيوي", 90, WHITE}}, 0.8f);

    // ---------------- ممر الحجر الصحي
    fluoro(16.4f, 32, true, 13, Flicker::Broken, true, cool);
    fluoro(29.6f, 32, true, 14, Flicker::Buzz, true, cool);
    caged({24.6f, 2.6f, 34.0f}, {0, 0, -1}, violet, 12, 7, Flicker::Pulse, false);
    pipe({{12.7f, 3.1f, 33.7f}, {33.8f, 3.1f, 33.7f}}, 0.13f, M_PAINTMETAL, 2.4f);
    pipe({{12.7f, 2.7f, 33.8f}, {33.8f, 2.7f, 33.8f}}, 0.05f, M_RED, 2.4f);
    title({25.6f, 2.0f, 30.05f}, 0, 2.8f, 0.55f, "مختبر الفيروسات  3-1", purple, cream);
    title({33.95f, 2.72f, 32}, 270, 2.4f, 0.4f, "ممر الأشعة", redc, cream, {0.7f, 0.4f, 0.4f});
    stencil({18.0f, 1.7f, 34.0f}, 180, 3.0f, 1.0f, {110, 60, 190, 255}, {{"لا تلمس الزجاج", 90, WHITE}}, 0.75f);
    stain(Claws, {30.8f, 1.7f, 34.0f}, 180, 1.4f, 1.9f, 0.95f, 3);
    locker(14.2f, 30.36f, 0, "spine3");
    locker(32.6f, 33.64f, 180, "spine3");
    clutter(12.5f, 30, 34, 34, 31, 6);

    // ---------------- مختبر الفيروسات
    spawn("viro3", 23, 27.6f, 0);
    for (float x : {18.4f, 24.0f, 29.6f}) { fluoro(x, 18.4f, true, 30, Flicker::Steady, false, cool); fluoro(x, 25.2f, true, 26, x < 20 ? Flicker::Buzz : Flicker::Steady, false, cool); }
    station("v3_virus", "ما الفيروس؟", 18.0f, 26.2f, 0, "virus", 1.7f, M_WHITE, M_CHROME);
    station("v3_parts", "تركيب الفيروس", 21.0f, 23.4f, 0, "phage", 1.5f, M_WHITE, M_CHROME);
    station("v3_lytic", "دورة التحلل", 24.6f, 22.8f, 0, "lysis", 1.0f, M_WHITE, M_CHROME, 0, 0.42f);
    station("v3_lyso", "الدورة الاندماجية", 28.0f, 23.8f, 0, "provirus", 1.0f, M_WHITE, M_CHROME);
    station("v3_retro", "الفيروسات الارتجاعية", 30.6f, 26.4f, 270, "retro", 1.5f, M_WHITE, M_CHROME);
    station("v3_prion", "البريونات", 30.6f, 20.0f, 270, "prion", 1.4f, M_WHITE, M_CHROME);
    screen("phage", {24.0f, 2.35f, 14.08f}, 0, 5.0f, 2.84f, 1440, 800);
    screen("lytic", {15.08f, 2.2f, 19.4f}, 90, 3.8f, 2.16f, 1408, 800);
    idea({32.94f, 2.3f, 23.2f}, 270, 3.4f, 1.9f, "*الفيروسات* و *البريونات* أصغر وأقل تعقيدًا من البكتيريا في تركيبها، وهي تهاجم الخلايا.");
    savePoint("save2", 15.6f, 28.6f, 120);
    bench(16.0f, 14.2f, 20.2f, 15.1f);
    bench(28.0f, 14.2f, 32.6f, 15.1f);
    prop("industrial_microscope", 17.0f, 14.7f, 0, 1, false, 0.86f);
    prop("vintage_microscope", 18.6f, 14.7f, 20, 1.1f, false, 0.86f);
    prop("chemistry_set", 29.4f, 14.7f, 0, 1, false, 0.86f);
    prop("bunsen_burner", 31.2f, 14.7f, 0, 1, false, 0.86f);
    tank(32.0f, 17.4f, 0.5f, 2.6f, violet * 0.9f, 7, 4);
    tank(16.2f, 23.0f, 0.5f, 2.6f, ice, 7, 5);

    overhead(15, 14, 33, 29.5f, 1);
    overhead(12.5f, 30, 34, 34, 2);
    overhead(50, 42.5f, 69, 57, 3);
    overhead(78, 32, 92, 44.5f, 4);
    overhead(74, 4, 92, 13, 5);
    overhead(69.5f, 45, 80, 59, 6);
    for (float x : {18.6f, 29.4f}) pillar(x, 21.4f, 0.28f, M_WHITE, M_GREEN2);
    for (float x : {54.6f, 65.4f}) pillar(x, 50.4f, 0.28f, M_WHITE, M_GREEN2);
    for (float z : {28.0f, 36.6f}) { pillar(56.4f, z, 0.42f, M_CONCRETE); pillar(66.8f, z + 0.6f, 0.42f, M_CONCRETE); }
    // طاولة تشريح وسط المختبر عليها أجهزة متروكة
    bench(22.2f, 18.0f, 26.0f, 19.0f);
    prop("industrial_microscope", 23.0f, 18.5f, 200, 1, false, 0.86f);
    prop("chemistry_set", 24.4f, 18.5f, 180, 1, false, 0.86f);
    prop("clipboard", 25.4f, 18.5f, 30, 1, false, 0.86f);
    prop("metal_stool_01", 21.7f, 18.6f, 0);
    prop("Shelf_01", 32.7f, 28.4f, 270);
    prop("standing_chalkboard_01", 20.2f, 28.4f, 160);
    floorStain({19.6f, 0, 16.8f}, 2.2f, 0.6f, 9);
    floorStain({62.0f, 0, 53.4f}, 2.4f, 0.6f, 4);
    stain(Leak, {33.0f, 2.6f, 17.0f}, 270, 2.4f, 2.8f, 0.7f, 8);
    stain(Cracks, {15.0f, 2.8f, 26.0f}, 90, 2.4f, 2.4f, 0.8f, 3);

    // ---------------- ممر الأشعة: ثلاث مناطق
    const char* why = "لسعتك الأشعة فوق البنفسجية. انتظر حتى تنطفئ ثم اعبر.";
    beams("", 37.0f, 30.5f, 39.5f, 33.5f, 4.6f, 2.0f, 0.0f, violet, {35.4f, 0, 32}, 90, why);
    beams("", 40.8f, 30.5f, 43.3f, 33.5f, 4.6f, 2.0f, 2.3f, violet, {35.4f, 0, 32}, 90, why);
    beams("", 44.6f, 30.5f, 46.9f, 33.5f, 3.8f, 1.6f, 1.0f, violet, {44.0f, 0, 32}, 90, why);
    glowDot({35.4f, 2.8f, 32}, red, 4, 5, 0.03f, Flicker::Pulse);
    stencil({35.8f, 1.7f, 30.5f}, 0, 1.6f, 0.9f, {180, 140, 40, 255}, {{"انتظر الضوء", 62, WHITE}}, 0.9f);

    // ---------------- قاعة المزارع
    for (auto [x, z, k] : std::vector<Vector3>{{52.0f, 24.0f, 1}, {52.0f, 38.4f, 2}, {64.4f, 25.0f, 4}, {68.0f, 30.0f, 5}, {64.4f, 37.0f, 7}}) tank(x, z, 1.1f, 4.4f, sick * 0.9f, 11, (int)k);
    hanging(55.4f, 30.4f, 3.6f, 40, cool, Flicker::Buzz, true, 9, 70);
    hanging(66.0f, 33.4f, 3.6f, 36, cool, Flicker::Broken, true, 9, 70);
    caged({60.0f, 3.0f, 42.0f}, {0, 0, -1}, red, 14, 8, Flicker::Pulse, false);
    caged({71.0f, 3.0f, 24.0f}, {-1, 0, 0}, old, 13, 8, Flicker::Buzz, true);
    // رصيف علوي يمتد فوق الحفرة، يُصعد إليه على درجات من الصناديق
    block({48.5f, 1.55f, 20}, {58.0f, 1.7f, 22.6f}, M_GRATE, 0.01f, true, false);
    block({60.5f, 1.55f, 20}, {71, 1.7f, 22.6f}, M_GRATE, 0.01f, true, false);
    for (float x : {49.0f, 53.0f, 57.2f, 61.3f, 65.6f, 70.4f}) block({x - 0.08f, 0, 22.3f}, {x + 0.08f, 1.55f, 22.5f}, M_YELLOW, 0.01f, true, false);
    railing({49.6f, 1.7f, 22.55f}, {54.4f, 1.7f, 22.55f});
    railing({62.2f, 1.7f, 22.55f}, {68.0f, 1.7f, 22.55f});
    block({55.0f, 0, 22.6f}, {56.6f, 0.85f, 23.8f}, M_YELLOW, 0.02f, true, false);
    block({68.6f, 0, 22.6f}, {70.2f, 0.85f, 23.8f}, M_YELLOW, 0.02f, true, false);
    // جسر ضيق فوق الحفرة جنوبًا
    for (float x : {57.96f, 60.54f}) for (float z = 24; z < 33; z += 1.6f) at({x < 59 ? x - 0.5f : x + 0.5f, 0.1f, z}, M_YELLOW).box({x, 0.02f, z}, {0.10f, 0.05f, 1.55f}, 0.008f);
    // الصمامات بالترتيب: أرض القاعة، ثم الرصيف البعيد، ثم الجدار الشرقي
    const struct { const char* k; Vector3 p; float yaw; const char* n; } fans[] = {{"fan1", {48.62f, 1.35f, 27.4f}, 90, "1"}, {"fan2", {63.6f, 3.05f, 20.1f}, 0, "2"}, {"fan3", {70.9f, 1.35f, 36.6f}, 270, "3"}};
    for (const auto& f : fans) {
        spot(f.k, f.p, f.yaw);
        const Vector3 n = {sinf(f.yaw * DEG2RAD), 0, cosf(f.yaw * DEG2RAD)};
        sign(f.p + Vector3{0, 0.62f, 0} - n * 0.02f, f.yaw, 0.5f, 0.5f, purple, {{f.n, 110, cream}}, {0.9f, 0.8f, 1.2f});
        pipe({f.p + Vector3{0, 0.95f, 0} + n * 0.1f, f.p + Vector3{0, 3.2f, 0} + n * 0.1f}, 0.09f, M_PAINTMETAL, 1.2f);
    }
    const Color dust = {214, 206, 90, 255};
    w.clouds.push_back({{53.2f, 1.2f, 31.2f}, 1.5f, dust, "steel3"});
    w.clouds.push_back({{63.6f, 1.2f, 30.0f}, 1.6f, dust, "steel3"});
    w.clouds.push_back({{67.6f, 1.2f, 40.0f}, 1.4f, dust, "steel3"});
    w.lairs = {{66.5f, 0, 27.6f}, {51.0f, 0, 34.6f}, {86.0f, 0, 56.0f}, {73.0f, 0, 47.6f}};
    w.hums.push_back({"hum_loop", {60, 3, 31}, 0.5f, 18});
    w.hums.push_back({"water_loop", {59.2f, -3, 26}, 0.4f, 12});
    title({60.0f, 3.1f, 41.95f}, 180, 3.6f, 0.6f, "مختبر البكتيريا  3-2", purple, cream);
    title({48.56f, 3.4f, 32}, 90, 3.4f, 0.6f, "قاعة المزارع", dark, cream);
    stain(Claws, {71.0f, 1.8f, 29.6f}, 270, 1.6f, 2.2f, 0.95f, 2);
    stain(Leak, {54.0f, 5.4f, 42.0f}, 180, 3.0f, 3.4f, 0.8f, 5);
    pipe({{48.8f, 6.6f, 40.6f}, {70.7f, 6.6f, 40.6f}}, 0.2f, M_RUST_PLATE, 2.8f);
    pipe({{50.4f, 6.9f, 20.3f}, {50.4f, 6.9f, 41.8f}}, 0.14f, M_PAINTMETAL, 2.8f);
    locker(48.9f, 36.0f, 90, "culture3");
    locker(65.4f, 41.64f, 180, "culture3");
    prop("tool_cart", 54.6f, 41.2f, 170);
    prop("Barrel_02", 70.3f, 41.2f, 0);
    prop("plastic_crate_02", 62.6f, 41.2f, 12);
    floorStain({53.4f, 0, 31.4f}, 3.2f, 0.7f, 5);
    floorStain({64.2f, 0, 30.4f}, 3.4f, 0.7f, 8);

    // ---------------- مختبر البكتيريا
    spawn("bact3", 60, 44.4f, 180);
    for (float x : {53.6f, 59.6f, 65.6f}) for (float z : {46.4f, 53.0f}) fluoro(x, z, true, 27, Flicker::Steady, false, cool);
    station("b3_arch", "البدائيات", 53.0f, 45.4f, 180, "methanopyrus", 1.5f, M_WHITE, M_CHROME);
    station("b3_cell", "الخلية البكتيرية", 56.2f, 47.4f, 180, "b_cell", 1.25f, M_WHITE, M_CHROME, 0, 0.42f);
    station("b3_shape", "أشكال البكتيريا", 60.0f, 48.2f, 180, "b_gram", 1.2f, M_WHITE, M_CHROME, 0, 0.42f);
    station("b3_fission", "تكاثر البكتيريا", 63.8f, 47.4f, 180, "b_split", 1.2f, M_WHITE, M_CHROME, 0, 0.42f);
    station("b3_spore", "البوغ الداخلي", 66.8f, 45.4f, 180, "b_spore", 1.4f, M_WHITE, M_CHROME);
    station("b3_good", "نافعة وضارة", 52.0f, 48.6f, 90, "b_node", 1.2f, M_WHITE, M_CHROME);
    bench(57.6f, 50.7f, 62.4f, 51.5f);
    spot("sortTable", {60, 0.86f, 51.1f}, 0);
    const char* names[3] = {"كروية", "عصوية", "حلزونية"};
    for (int k = 0; k < 3; k++) {
        const float x = 56.4f + k * 3.6f, z = 55.6f;
        Geo dish, rim;
        dish.lathe({{0.36f, 0}, {0.36f, 0.06f}, {0.12f, 0.12f}, {0.10f, 0.66f}, {0.44f, 0.76f}, {0.46f, 0.84f}, {0.43f, 0.84f}, {0.40f, 0.79f}, {0, 0.78f}}, 40);
        rim.torus(0.45f, 0.014f, 10, 44);
        at({x, 1, z}, M_WHITE).add(dish, MatrixTranslate(x, 0, z));
        at({x, 1, z}, M_CHROME).add(rim, MatrixTranslate(x, 0.84f, z));
        w.addSolid({{x - 0.34f, 0, z - 0.34f}, {x + 0.34f, 0.78f, z + 0.34f}}, false, true, true);
        spot(("bin" + std::to_string(k)).c_str(), {x, 0.79f, z}, 180);
        title({x, 1.7f, 56.94f}, 180, 1.7f, 0.5f, names[k], purple, cream, {0.7f, 0.6f, 0.9f});
    }
    screen("fission", {50.08f, 2.1f, 52.6f}, 90, 3.8f, 2.16f, 1408, 800);
    idea({66.8f, 2.1f, 56.94f}, 180, 3.0f, 1.8f, "*بدائية النوى* مخلوقات حية تعيش في جميع البيئات.");
    keypadBox("pad3", {68.97f, 1.42f, 52.0f}, 270);
    title({68.94f, 2.7f, 50}, 270, 2.0f, 0.4f, "مخزن التبريد", {20, 54, 84, 255}, cream, {0.4f, 0.7f, 1.0f});
    savePoint("save3", 68.4f, 56.3f, 230);

    // ---------------- مخزن التبريد: ممر ساقط يُعبر جلوسًا، ورفوف عينات
    for (auto [x, z] : std::vector<Vector2>{{72.6f, 47.6f}, {80.4f, 52.6f}, {87.4f, 48.4f}}) fluoro(x, z, true, 12, x < 75 ? Flicker::Buzz : Flicker::Broken, true, ice);
    caged({90.0f, 2.4f, 56.0f}, {-1, 0, 0}, ice, 13, 8, Flicker::Pulse, true);
    jarRack(73.4f, 58.5f, 180, 5.6f, 5);
    jarRack(75.6f, 50.4f, 0, 4.6f, 8);
    jarRack(75.6f, 51.0f, 180, 4.6f, 11);
    jarRack(82.0f, 48.2f, 90, 5.0f, 14);
    jarRack(87.0f, 53.2f, 0, 5.4f, 17);
    jarRack(89.6f, 50.0f, 270, 5.0f, 20);
    // مجرى هواء ساقط يقطع الممر شرق الرفوف
    {
        Geo d;
        d.box({0, 0, 0}, {0.7f, 0.7f, 7.4f}, 0.02f);
        for (float z : {-2.6f, 0.0f, 2.6f}) d.box({0, 0, z}, {0.76f, 0.76f, 0.07f}, 0.006f);
        at({80.4f, 1.5f, 55.6f}, M_METAL2).add(d, MatrixMultiply(MatrixRotateX(0.02f), MatrixTranslate(80.4f, 1.55f, 55.3f)));
        w.addSolid({{80.05f, 1.12f, 51.6f}, {80.75f, 3.0f, 59}}, false, true);
        for (float z : {52.4f, 55.0f, 57.8f}) at({80.4f, 2.5f, z}, M_BLACK).tube({{80.4f, 1.9f, z}, {80.46f, 2.5f, z + 0.05f}, {80.4f, 3.0f, z}}, 0.018f, 6);
        w.addSolid({{80.0f, 0, 50.7f}, {80.8f, 3, 51.6f}}, true, true);
        block({80.0f, 0, 50.7f}, {80.8f, 3, 51.6f}, M_METAL2, 0.01f, false);
        block({80.0f, 0, 45.0f}, {80.3f, 3, 50.7f}, M_METAL2, 0.01f);
    }
    bench(84.0f, 57.9f, 88.6f, 58.8f, M_METAL2, M_METAL);
    thing("card3", "clipboard", 86.4f, 0.87f, 58.3f, 175, 1);
    prop("medical_box", 85.2f, 58.4f, 190, 1, false, 0.86f);
    locker(77.6f, 45.36f, 0, "cold3");
    locker(83.0f, 45.36f, 0, "cold3");
    title({84.75f, 2.65f, 45.05f}, 0, 2.2f, 0.4f, "عنبر العزل", redc, cream, {0.6f, 0.3f, 0.3f});
    w.steam.push_back({70.2f, 0.3f, 57.6f});
    w.steam.push_back({88.8f, 0.3f, 46.2f});
    w.drips.push_back({77.2f, 2.9f, 55.4f});
    stain(Claws, {90.0f, 1.6f, 47.2f}, 270, 1.4f, 1.9f, 0.95f, 6);

    // ---------------- عنبر العزل: سبعة أسرّة خلف ستائر
    spawn("ward3", 84.7f, 42.8f, 0);
    fluoro(81.2f, 38.0f, false, 20, Flicker::Buzz, false, {1.0f, 0.93f, 0.80f});
    fluoro(88.6f, 38.0f, false, 20, Flicker::Steady, false, {1.0f, 0.93f, 0.80f});
    int bed = 0;
    for (auto [x, z] : std::vector<Vector2>{{79.1f, 34.2f}, {79.1f, 37.0f}, {79.1f, 39.8f}, {90.9f, 34.2f}, {90.9f, 37.0f}, {90.9f, 39.8f}, {90.9f, 42.8f}}) {
        const float s = x < 85 ? 1.0f : -1.0f;
        block({x - 1.0f, 0.35f, z - 0.45f}, {x + 1.0f, 0.52f, z + 0.45f}, M_WHITE, 0.05f, true, false);
        at({x, 0.5f, z}, M_PAPER).box({x - s * 0.7f, 0.57f, z}, {0.42f, 0.11f, 0.66f}, 0.04f);
        for (float a : {-0.92f, 0.92f}) for (float b : {-0.4f, 0.4f}) at({x, 0.5f, z}, M_CHROME).cylinder({x + a, 0, z + b}, {x + a, a * s < 0 ? 1.0f : 0.7f, z + b}, 0.018f, 0.018f, 8);
        at({x, 0.5f, z}, M_CHROME).box({x - s * 0.92f, 0.95f, z}, {0.02f, 0.03f, 0.82f}, 0.004f);
        if (bed++ % 2) at({x, 0.5f, z}, M_PAPER).box({x + s * 0.3f, 0.56f, z}, {1.1f, 0.05f, 0.92f}, 0.03f);
    }
    bench(83.6f, 32.2f, 85.0f, 32.9f, M_METAL2, M_METAL);
    w.marks["s3_log"] = {80.6f, 1.0f, 41.9f};
    bench(79.9f, 41.5f, 81.5f, 42.4f, M_METAL2, M_METAL);
    paper("s3_log", "binder_notebook", 80.6f, 0.87f, 41.95f, 10);
    prop("desk_lamp_arm_01", 81.2f, 42.1f, 200, 0.7f, false, 0.87f);
    bench(88.0f, 43.4f, 89.6f, 44.2f, M_METAL2, M_METAL);
    paper("s3_msg", "classic_laptop", 88.8f, 0.87f, 43.8f, 180);
    stencil({78.0f, 2.3f, 37.0f}, 90, 3.4f, 1.0f, {60, 60, 80, 255}, {{"افتحوا الباب", 110, WHITE}}, 0.75f);
    stain(Claws, {82.6f, 1.6f, 44.5f}, 180, 1.4f, 1.8f, 0.7f, 9);
    spot("volt3A", {79.9f, 1.45f, 32.06f}, 0);
    spot("volt3B", {86.9f, 1.45f, 32.06f}, 0);
    title({84, 2.75f, 32.05f}, 0, 2.6f, 0.45f, "غرفة التقويم الثالثة", {20, 70, 62, 255}, cream, {0.5f, 0.6f, 0.5f});

    // ---------------- التقويم
    spawn("quiz3", 84, 29.6f, 0);
    fluoro(81.4f, 25.6f, false, 27, Flicker::Steady, false, cool);
    fluoro(86.6f, 25.6f, false, 27, Flicker::Steady, false, cool);
    quizDesk(84, 21.2f, 0, {92.0f, 0, 25});
    title({84, 2.5f, 20.05f}, 0, 4.2f, 0.7f, "تقويم الفصل الثالث", {20, 70, 62, 255}, cream, {0.5f, 0.6f, 0.5f});
    prop("wall_clock", 78.04f, 25.6f, 90, 1.4f, false, 2.5f);
    savePoint("save4", 78.8f, 30.6f, 120);
    title({89.95f, 2.75f, 25}, 270, 1.8f, 0.36f, "مخرج الطوارئ", redc, cream, {0.7f, 0.4f, 0.4f});

    // ---------------- ممر الإخلاء
    for (int k = 0; k < 4; k++) caged({k % 2 ? 96.5f : 92.5f, 2.8f, 31.0f - k * 7.0f}, {k % 2 ? -1.0f : 1.0f, 0, 0}, red, 16, 9, Flicker::Pulse, false);
    w.lampLogic[beacon({94.5f, 3.8f, 20.0f})].group = 9;
    w.marks["burst3"] = {94.5f, 0, 33.6f};
    prop("wooden_crate_01", 93.3f, 17.8f, 88, 1.15f);
    prop("old_military_crate", 94.5f, 17.8f, 92, 1.05f);
    prop("wooden_crate_01", 95.8f, 17.8f, 93, 1.15f);
    w.addSolid({{92.5f, 0, 17.5f}, {96.5f, 0.60f, 18.1f}}, false, true, true);
    pipe({{92.7f, 3.4f, 4.2f}, {92.7f, 3.4f, 35.8f}}, 0.15f, M_RUST_PLATE, 2.4f);
    w.addSolid({{92.5f, 1.14f, 11.8f}, {96.5f, 3.8f, 12.3f}}, false, true);
    at({94.5f, 1.5f, 12}, M_RUST_PLATE).cylinder({92.5f, 1.45f, 12.05f}, {96.5f, 1.45f, 12.05f}, 0.30f, 0.30f, 22);
    for (float x : {93.0f, 94.3f, 95.8f}) at({94.5f, 1.5f, 12}, M_RUST).cylinder({x, 1.7f, 12.05f}, {x, 3.8f, 12.05f}, 0.03f, 0.03f, 8);
    for (int k = 0; k < 4; k++) stain(k % 2 ? Leak : Claws, {k % 2 ? 92.5f : 96.5f, 1.8f, 30.0f - k * 6.5f}, k % 2 ? 90 : 270, 1.6f, 2.2f, 0.9f, k + 2);
    stencil({96.5f, 1.9f, 22.6f}, 270, 3.0f, 1.0f, {190, 40, 30, 255}, {{"اركض", 150, WHITE}}, 0.8f);
    w.steam.push_back({96.2f, 0.7f, 25.0f});
    w.sparks.push_back({94.0f, 3.5f, 12.2f});

    // ---------------- البوابة الرابعة
    spawn("gate4", 89.4f, 7.4f, 270);
    lamp({77.4f, 6.3f, 8.5f}, {-0.28f, -1, 0}, {0.35f, 0.85f, 0.95f}, 210, 10, 30, 0.3f, Flicker::Steady, false, true, 14);
    hanging(85.6f, 8.4f, 3.0f, 60, old, Flicker::Buzz, false, 9, 72);
    title({74.06f, 4.4f, 8.5f}, 90, 5.4f, 0.9f, "الجناح 4   الطلائعيات", {10, 44, 56, 255}, cream, {0.5f, 1.0f, 1.2f});
    spot("palm3", {74.06f, 1.35f, 11.0f}, 90);
    prop("Barrel_01", 90.6f, 12.2f, 0);
    prop("wooden_crate_02", 80.4f, 12.2f, 12);
    prop("propane_tank", 78.6f, 4.9f, 90);
    clutter(74, 4, 92, 13, 12, 5);

    // أثاث الغرف الواسعة
    furnish(15, 14, 33, 29.5f, Lab, 301, 1.6f);
    furnish(50, 42.5f, 69, 57, Lab, 302, 1.6f);
    furnish(78, 32, 92, 44.5f, Office, 303, 1.8f);
    furnish(78, 20, 90, 31.5f, Office, 304, 2.0f);
    pupils(80.2f, 24.6f, 88.4f, 30.2f, 180, 305);
    furnish(74, 4, 92, 13, Depot, 306, 0.8f);

}

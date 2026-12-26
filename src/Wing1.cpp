// تصميم الجناح الأول: دراسة الحياة. الغرف والأبواب والمصابيح والأثاث واللوحات.
#include "Builder.h"

void Builder::rooms() {
    auto R = [&](const char* key, const char* name, float x0, float z0, float x1, float z1, float fl, float h, int fm, int wm, int cm, int dado, float dh, Surface s, bool safe, bool roam, float rev, float dust, Vector3 alb) {
        Room rm;
        rm.key = key; rm.name = name; rm.x0 = x0; rm.z0 = z0; rm.x1 = x1; rm.z1 = z1; rm.floor = fl; rm.ceil = fl + h;
        rm.floorMat = fm; rm.wallMat = wm; rm.ceilMat = cm; rm.dadoMat = dado; rm.dado = dh; rm.surface = s;
        rm.safe = safe; rm.roam = roam; rm.reverb = rev; rm.dust = dust; rm.albedo = alb;
        return room(rm);
    };
    R("start", "غرفة التجهيز", 4, 35, 13, 43.5f, 0, 3.4f, M_FLOOR_TILE, M_WORN_PLASTER, M_CEILTILE, M_WHITE_TILE, 1.5f, Surface::Tile, true, false, 0.35f, 0.5f, {0.6f, 0.6f, 0.56f});
    R("save", "غرفة الخزائن", 4, 30, 13, 34.5f, 0, 3.0f, M_LINO, M_CONCRETE, M_CEILTILE, M_BLUEPAINT, 1.2f, Surface::Tile, true, false, 0.3f, 0.5f, {0.45f, 0.48f, 0.5f});
    const int hall = R("hall", "قاعة الاستقبال", 13.5f, 30, 34, 44, 0, 6.6f, M_CHECK, M_YELLOWWALL, M_CONCRETE, M_WOODPANEL, 2.4f, Surface::Tile, false, false, 0.8f, 1.2f, {0.42f, 0.36f, 0.28f});
    R("office", "مكاتب الباحثين", 34.5f, 33, 47, 44, 0, 3.0f, M_LINO, M_PLASTER, M_CEILTILE, M_WOODPANEL, 1.0f, Surface::Wood, false, false, 0.25f, 0.7f, {0.5f, 0.47f, 0.4f});
    R("c1", "الممر الجنوبي", 4, 26.5f, 45.5f, 29.5f, 0, 3.2f, M_CONC_FLOOR, M_CONCRETE, M_CONCRETE_ROUGH, M_RUST_PLATE, 1.1f, Surface::Concrete, false, true, 0.7f, 1.6f, {0.32f, 0.32f, 0.31f});
    R("library", "مكتبة علوم الحياة", 4, 9, 19.5f, 26, 0, 5.6f, M_PARQUET, M_YELLOWWALL, M_PLANKS, M_WOODPANEL, 2.4f, Surface::Wood, true, false, 0.45f, 0.9f, {0.42f, 0.32f, 0.22f});
    R("c2", "ممر الحفرة", 20, 8, 23, 26.5f, 0, 3.6f, M_GRATE, M_FACTORY, M_CORRUGATED, -1, 0, Surface::Grate, false, true, 0.9f, 1.8f, {0.25f, 0.24f, 0.23f});
    R("c3", "الممر الشمالي", 20, 4.5f, 42.5f, 8, 0, 3.2f, M_CONC_BROKEN, M_WORN_PLASTER, M_CONCRETE_ROUGH, M_WHITE_TILE, 1.4f, Surface::Concrete, false, true, 0.7f, 1.8f, {0.36f, 0.35f, 0.32f});
    R("c4", "ممر الطوارئ", 42.5f, 4.5f, 45.5f, 26.5f, 0, 3.2f, M_METAL, M_FACTORY, M_METAL2, -1, 0, Surface::Metal, false, true, 0.8f, 1.4f, {0.3f, 0.3f, 0.3f});
    R("vent", "مجرى التهوية", 34, 9, 38, 10, 0.3f, 0.95f, M_METAL2, M_METAL2, M_METAL2, -1, 0, Surface::Metal, true, false, 0.5f, 1.2f, {0.35f, 0.35f, 0.36f});
    R("lab", "مختبر المجاهر", 24, 12, 42, 26, 0, 3.8f, M_TILE, M_WHITE_TILE, M_CEILTILE, -1, 0, Surface::Tile, true, false, 0.4f, 0.6f, {0.62f, 0.64f, 0.62f});
    R("quiz", "غرفة التقويم", 46, 11, 54.5f, 20, 0, 3.3f, M_LINO, M_PANEL, M_CEILTILE, M_WHITE, 1.1f, Surface::Tile, true, false, 0.3f, 0.5f, {0.62f, 0.63f, 0.62f});
    R("niche", "حجرة الرافعة", 55, 14, 57, 17, 0, 2.6f, M_CONC_FLOOR, M_CONCRETE, M_CONCRETE_ROUGH, -1, 0, Surface::Concrete, true, false, 0.4f, 1, {0.35f, 0.34f, 0.33f});
    R("gate", "قاعة البوابة", 46.5f, 20.5f, 60, 33, 0, 7.6f, M_CONC_FLOOR, M_FACTORY, M_CORRUGATED, M_RUST_PLATE, 1.8f, Surface::Concrete, false, false, 1.0f, 1.8f, {0.28f, 0.27f, 0.27f});
    R("wing2", "مدخل الأرشيف", 51, 34, 56, 38.5f, 0, 3.4f, M_TILE, M_GREENRUST, M_CORRUGATED, -1, 0, Surface::Tile, true, false, 0.7f, 1.6f, {0.3f, 0.35f, 0.3f});
    // الساحة الخارجية: للمشهد الافتتاحي فقط، ويبقى رقمها 15 حتى لا تتغير أرقام غيرها في الحفظ
    w.yard = R("yard", "ساحة المصنع", 8, 44.5f, 40, 66.5f, 0, 24, M_CONC_BROKEN, -1, -1, -1, 0, Surface::Concrete, true, false, 0.12f, 1.0f, {0.22f, 0.22f, 0.22f});

    // قاعة البوابة ومدخل الأرشيف مشتركان بين الجناحين
    w.rooms[w.findRoom("gate")].wing = w.rooms[w.findRoom("wing2")].wing = 0;
    w.rooms[w.findRoom("gate")].arena = true;

    // عتبات الأبواب
    gap("hall", 23, 44, 25, 44.5f, 2.6f, M_METAL);
    gap("start", 13, 39, 13.5f, 41, 2.6f, M_METAL);
    gap("save", 13, 31.5f, 13.5f, 32.5f, 2.1f);
    gap("hall", 34, 38, 34.5f, 39, 2.15f, M_WOOD);
    gap("hall", 23, 29.5f, 25, 30, 2.5f, M_METAL);
    gap("library", 10.5f, 26, 12.5f, 26.5f, 2.5f, M_CONC_FLOOR);
    gap("c3", 34, 8, 35, 9, 0.95f, M_METAL2, 0.3f);
    gap("lab", 37, 10, 38, 12, 0.95f, M_METAL2, 0.3f);
    gap("lab", 42, 18, 42.5f, 19.5f, 2.4f, M_METAL);
    gap("quiz", 45.5f, 14.5f, 46, 16, 2.4f);
    gap("quiz", 54.5f, 14.5f, 55, 16.5f, 1.4f, M_CONCRETE, 0.9f);
    gap("quiz", 49, 20, 51, 20.5f, 2.7f, M_METAL);
    gap("gate", 52, 33, 55, 34, 3.0f, M_METAL);

    patch(21, 46.5f, 27.5f, 50, Surface::Water, -1);
    patch(22.5f, 53, 29, 58.5f, Surface::Water, -1);
    patch(14, 55, 19, 62, Surface::Water, -1);

    // قاعة الاستقبال: منخفض للجلوس بدرجتين، وأعمدة
    each(20, 35, 28, 40, [](Cell& c, float x, float z) {
        const float d = std::min({x - 20, 28 - x, z - 35, 40 - z});
        c.floor = d < 0.5f ? -0.25f : -0.5f;
    });
    each(20.5f, 35.5f, 27.5f, 39.5f, [](Cell& c, float, float) { c.floorMat = M_PARQUET; c.surface = Surface::Wood; });
    (void)hall;
    // حفرة ممر C2
    each(20, 15, 23, 18, [](Cell& c, float, float) { c.floor = -4.5f; c.floorMat = M_SOIL; c.surface = Surface::Soil; });
    // تربة رطبة سقطت مع السقف في الممر الشمالي
    patch(25.5f, 4.5f, 29.5f, 8, Surface::Soil, M_SOIL);
    // ماء في الممر الجنوبي وممر الطوارئ
    patch(27, 26.5f, 32, 29.5f, Surface::Water, -1);
    patch(6, 27, 9, 29.5f, Surface::Water, -1);
    patch(50, 24, 57, 30, Surface::Water, -1);
    // قاعة البوابة: منصة وسطى للسيف
    each(51.5f, 25, 55.5f, 28.5f, [](Cell& c, float x, float z) {
        const float d = std::min({x - 51.5f, 55.5f - x, z - 25, 28.5f - z});
        c.floor = d < 0.5f ? 0.2f : 0.4f;
        c.floorMat = M_METAL;
        c.surface = Surface::Metal;
    });
    // حجرة المدير داخل المكاتب
    solidCells(41.5f, 33, 42, 38);
    solidCells(41.5f, 37.5f, 47, 38);
    gap("office", 41.5f, 35.5f, 42, 36.5f, 2.15f);

    door("start", DoorType::Iron, 13.25f, 40, 90, 2, 2.6f, "start", true, 0.45f);
    door("front", DoorType::Double, 24, 44.25f, 0, 2, 2.6f, "hall", true, 0.4f);
    door("save", DoorType::Steel, 13.25f, 32, 90, 1, 2.1f, "save", true, 1.4f);
    door("office", DoorType::Office, 34.25f, 38.5f, 90, 1, 2.15f, "hall", true, 1.2f);
    door("hall", DoorType::Double, 24, 29.75f, 0, 2, 2.5f, "hall", true, 1.3f);
    door("library", DoorType::Glass, 11.5f, 26.25f, 0, 2, 2.5f, "library", false, 1.0f);
    door("shutter", DoorType::Shutter, 21.5f, 25.5f, 0, 3, 3.5f, "c2", true, 0.35f);
    door("vent", DoorType::Vent, 34.5f, 8.06f, 0, 1, 0.95f, "c3", true, 1.6f);
    door("lab", DoorType::Keypad, 42.25f, 18.75f, 90, 1.5f, 2.4f, "lab", true, 0.6f);
    door("quiz", DoorType::White, 45.75f, 15.25f, 90, 1.5f, 2.4f, "quiz", false, 1.0f);
    door("bars", DoorType::Bars, 44, 26.6f, 0, 3, 3.15f, "c4", false, 0.5f);
    door("gate", DoorType::Shutter, 50, 20.25f, 0, 2, 2.7f, "quiz", true, 0.4f);
    door("round", DoorType::Round, 53.5f, 33.5f, 0, 3, 3.0f, "gate", true, 0.22f);
    door("jammed", DoorType::Jammed, 30.5f, 7.92f, 180, 1.4f, 2.2f, "c3");
    w.doors[w.doorKeys["save"]].locked = false;
    w.doors[w.doorKeys["office"]].locked = false;
    w.doors[w.doorKeys["office"]].swing = -1;
}

void Builder::lights() {
    const Vector3 cold = {0.80f, 0.93f, 1.0f}, warm = {1.0f, 0.77f, 0.52f}, old = {1.0f, 0.62f, 0.28f}, red = {1.0f, 0.10f, 0.05f}, moon = {0.45f, 0.62f, 1.0f};
    // غرفة البداية: بيضاء باردة؛ مصباحان يعملان بعد عودة التيار
    fluoro(7.4f, 39.5f, false, 62);
    const int a = fluoro(10.8f, 37.5f, true, 24, Flicker::Buzz), b = fluoro(10.8f, 41.5f, true, 24);
    w.lampLogic[a].group = w.lampLogic[b].group = 1;
    fluoro(6.5f, 32.2f, true, 24);
    fluoro(10.8f, 32.2f, true, 24, Flicker::Buzz);

    // الاستقبال: أصفر قديم، وضوء قمر من فتحتين في السقف
    for (float x : {17.0f, 31.0f}) hanging(x, 36.5f, 2.6f, 62, warm, x < 20 ? Flicker::Steady : Flicker::Broken, false, 12, 70);
    caged({13.5f, 3.0f, 36.2f}, {1, 0, 0}, old, 13, 8, Flicker::Steady, false);
    caged({34.0f, 2.7f, 41.4f}, {-1, 0, 0}, old, 13, 8, Flicker::Buzz, false);
    caged({28.4f, 2.7f, 30.0f}, {0, 0, 1}, red, 9, 7, Flicker::Pulse, false);
    for (float x : {21.0f, 27.0f}) {
        const float y = w.cell(x, 37.5f).ceil;
        Geo sky;
        sky.quad({x - 1.1f, y - 0.012f, 36.2f}, {x + 1.1f, y - 0.012f, 36.2f}, {x + 1.1f, y - 0.012f, 38.8f}, {x - 1.1f, y - 0.012f, 38.8f}, {1, 1});
        const int id = lamp({x, y - 0.05f, 37.5f}, {x < 24 ? 0.16f : -0.12f, -1, 0.05f}, moon, 210, 13, 24, 0.5f, Flicker::Steady, false, true, 12);
        fixture(sky, moon * 5, id, w.lamps[id].room);
        for (int k = 0; k < 4; k++) at({x, y - 0.2f, 37.5f}, M_BLACK).box({x - 1.1f + k * 0.733f, y - 0.03f, 37.5f}, {0.05f, 0.06f, 2.7f}, 0.005f);
        for (int k = 0; k < 4; k++) at({x, y - 0.2f, 37.5f}, M_BLACK).box({x, y - 0.03f, 36.2f + k * 0.866f}, {2.3f, 0.06f, 0.05f}, 0.005f);
    }
    // المكاتب
    fluoro(37.5f, 36.5f, true, 27, Flicker::Broken, false, {0.92f, 0.95f, 0.88f});
    fluoro(38.5f, 41.5f, true, 27, Flicker::Buzz, false, {1.0f, 0.93f, 0.80f});
    hanging(44.5f, 35.2f, 0.7f, 20, warm, Flicker::Steady, false, 7, 68);

    // الممر الجنوبي: ظلام، ومصابيح قليلة تنطفئ مع اقتراب الوحش
    caged({26.5f, 2.5f, 29.5f}, {0, 0, -1}, old, 11, 7.5f, Flicker::Buzz, true);
    caged({13.6f, 2.5f, 29.5f}, {0, 0, -1}, old, 10, 7, Flicker::Broken, true);
    caged({36.0f, 2.5f, 26.5f}, {0, 0, 1}, red, 11, 7.5f, Flicker::Pulse, true);
    beacon({24, 3.2f, 28});
    // المكتبة: دافئة ومضيئة
    for (float z : {13.0f, 18.0f, 23.0f}) hanging(9.0f, z, 1.6f, 62, {1.0f, 0.78f, 0.50f}, Flicker::Steady, false, 11, 72);
    hanging(15.5f, 23, 1.6f, 48, {1.0f, 0.78f, 0.50f}, Flicker::Steady, false, 10, 72);
    hanging(15.8f, 12.5f, 1.0f, 30, {1.0f, 0.78f, 0.50f}, Flicker::Steady, false, 8, 72);
    hanging(16.0f, 17.8f, 3.6f, 26, {1.0f, 0.78f, 0.50f}, Flicker::Steady, false, 7, 72);
    // ممر الحفرة
    caged({20.0f, 2.7f, 21.5f}, {1, 0, 0}, old, 11, 7, Flicker::Broken, true);
    caged({23.0f, 2.7f, 12.0f}, {-1, 0, 0}, red, 12, 8, Flicker::Pulse, true);
    lamp({21.5f, -3.0f, 16.5f}, {0, 1, 0.01f}, {0.25f, 1.0f, 0.55f}, 9, 7, 80, 0.4f, Flicker::Pulse, false);
    // الممر الشمالي
    fluoro(23.5f, 6.2f, true, 12, Flicker::Broken, true);
    caged({32.6f, 2.6f, 4.5f}, {0, 0, 1}, old, 11, 7, Flicker::Buzz, true);
    lamp({27.4f, 3.15f, 6.0f}, {0.05f, -1, 0}, moon, 60, 6, 26, 0.3f, Flicker::Steady, false, true, 14);
    fluoro(39.5f, 6.2f, true, 12, Flicker::Broken, true);
    lamp({36.6f, 1.1f, 9.5f}, {-0.4f, -1, 0}, warm, 1.2f, 3, 80, 0.1f, Flicker::Buzz, false);
    // ممر الطوارئ: أحمر
    caged({42.5f, 2.6f, 10.0f}, {1, 0, 0}, red, 14, 8, Flicker::Pulse, true);
    caged({45.5f, 2.6f, 22.0f}, {-1, 0, 0}, red, 14, 8, Flicker::Pulse, true);
    beacon({44, 3.2f, 15.2f});
    // المختبر: أبيض ساطع
    for (float x : {28.0f, 33.5f, 38.5f}) for (float z : {16.0f, 22.0f}) {
        const bool flick = x > 33 && x < 34 && z > 20;
        fluoro(x, z, true, 27, flick ? Flicker::Buzz : Flicker::Steady);
    }
    // غرفة التقويم
    fluoro(48.5f, 15.5f, false, 26);
    fluoro(52.0f, 15.5f, false, 26);
    beacon({50.2f, 3.3f, 12.2f});
    caged({55.6f, 2.2f, 14.0f}, {0, 0, 1}, old, 7, 4, Flicker::Steady, false);
    // قاعة البوابة
    for (float x : {49.0f, 57.8f}) caged({x, 3.6f, 33.0f}, {0, 0, -1}, red, 22, 11, Flicker::Pulse, false);
    lamp({53.5f, 7.0f, 26.75f}, {0, -1, 0.001f}, {0.55f, 0.80f, 1.0f}, 250, 10, 22, 0.3f, Flicker::Steady, false, true, 10);
    hanging(49.6f, 23.0f, 3.0f, 75, old, Flicker::Broken, false, 9, 70);
    beacon({57.6f, 7.55f, 24.0f});
    fluoro(53.5f, 36.2f, true, 26, Flicker::Buzz, false, {0.72f, 1.0f, 0.80f});
    lamp({21.45f, 3.4f, 31.3f}, {0, -1, -0.30f}, {1.0f, 0.86f, 0.62f}, 34, 6, 20, 0.12f, Flicker::Steady, false, true, 12);   // فوق قاعدة القفازين
    (void)cold;
}

void Builder::dressing() {
    bookCovers();
    for (ModelPart& p : w.models_[w.model("wooden_bookshelf_worn")].parts) p.mat.tint = {0.34f, 0.24f, 0.18f};
    for (ModelPart& p : w.models_[w.model("painted_wooden_chair_01")].parts) p.mat.tint = {0.62f, 0.56f, 0.46f};
    for (ModelPart& p : w.models_[w.model("WoodenTable_01")].parts) p.mat.tint = {0.60f, 0.52f, 0.46f};
    // ---------------- غرفة البداية
    prop("metal_office_desk", 7.2f, 42.4f, 180);
    prop("vintage_radio_transceiver", 6.6f, 42.55f, 180, 1, false, 0.79f);
    prop("clipboard", 7.7f, 42.3f, 200, 1, false, 0.79f);
    prop("SchoolChair_01", 7.3f, 41.4f, 10);
    prop("WoodenTable_01", 8.4f, 39.0f, 0, 1.25f);   // طاولة القفازين
    w.marks["gloves"] = {8.4f, 0.70f, 39.0f};
    prop("GothicCabinet_01", 4.75f, 41.6f, 90, 0.95f);
    prop("medical_box", 10.4f, 42.9f, 180, 1, false, 0.92f);
    block({9.8f, 0, 42.6f}, {11.2f, 0.92f, 43.5f}, M_WHITE, 0.012f);
    prop("korean_fire_extinguisher_01", 12.6f, 42.9f, 200);
    prop("security_camera_01", 12.75f, 35.35f, 225, 1, false, 2.75f);
    prop("wall_clock", 8.4f, 35.02f, 0, 1.3f, false, 2.45f);
    prop("cardboard_box_01", 11.9f, 35.6f, 20);
    prop("cardboard_box_01", 11.4f, 35.55f, 75, 0.9f);
    prop("Barrel_02", 4.5f, 39.4f, 0);
    // الرافعة خلف حاجز من القضبان
    for (int k = 0; k <= 14; k++) at({5, 1, 36.6f}, M_RUST).cylinder({4.1f + k * 0.16f, 0, 36.7f}, {4.1f + k * 0.16f, 2.3f, 36.7f}, 0.013f, 0.013f, 8);
    for (int k = 0; k <= 9; k++) at({5, 1, 36.0f}, M_RUST).cylinder({6.4f, 0, 35.1f + k * 0.17f}, {6.4f, 2.3f, 35.1f + k * 0.17f}, 0.013f, 0.013f, 8);
    for (float y : {0.06f, 1.15f, 2.3f}) {
        at({5, 1, 36.6f}, M_RUST_PLATE).box({5.2f, y, 36.7f}, {2.45f, 0.05f, 0.05f}, 0.005f);
        at({5, 1, 36.6f}, M_RUST_PLATE).box({6.4f, y, 35.9f}, {0.05f, 0.05f, 1.6f}, 0.005f);
    }
    w.addSolid({{4, 0, 36.65f}, {6.45f, 2.35f, 36.75f}}, false, false);
    w.addSolid({{6.35f, 0, 35}, {6.45f, 2.35f, 36.75f}}, false, false);
    prop("power_box_01", 5.9f, 35.06f, 0, 1.2f, false, 1.55f);
    w.marks["lever1"] = {4.95f, 1.35f, 35.08f};
    // مصدر الكهرباء والمقبس على جانبي الباب
    w.marks["source1"] = {12.95f, 1.45f, 37.6f};
    w.marks["sink1"] = {12.95f, 1.45f, 42.2f};
    pipe({{4.15f, 0.2f, 43.35f}, {4.15f, 3.1f, 43.35f}, {4.15f, 3.1f, 35.2f}}, 0.05f, M_PAINTMETAL);
    pipe({{4.3f, 3.22f, 43.2f}, {12.8f, 3.22f, 43.2f}}, 0.035f, M_RUST);
    stain(Leak, {4.0f, 2.3f, 38.2f}, 90, 1.6f, 2.0f);
    stain(Blob, {9.4f, 1.9f, 35.0f}, 0, 2.0f, 1.8f, 0.5f, 3);
    floorStain({9.8f, 0, 38}, 2.4f, 0.55f, 2);

    // ---------------- غرفة الخزائن (الحفظ)
    locker(5.0f, 30.36f, 0, "save");
    locker(5.8f, 30.36f, 0, "save");
    for (int k = 0; k < 3; k++) prop("worn_metal_rack", 7.4f + k * 1.0f, 30.36f, 0, 0.98f);
    prop("painted_wooden_bench", 7.5f, 33.6f, 180);
    prop("television_02", 11.6f, 33.9f, 215, 1, false, 0.81f);
    block({11.0f, 0, 33.55f}, {12.2f, 0.8f, 34.45f}, M_METAL2, 0.012f);
    w.marks["save1"] = {11.6f, 1.0f, 33.7f};
    prop("trashbag", 4.6f, 33.9f, 30);
    prop("medical_box", 9.4f, 34.2f, 180, 1, false, 0.42f);
    prop("WoodenTable_02", 9.4f, 34.15f, 0, 1.0f);
    stain(Blob, {4.0f, 1.8f, 32.4f}, 90, 1.8f, 1.6f, 0.5f, 9);

    // ---------------- قاعة الاستقبال
    for (float x : {18.4f, 29.6f}) for (float z : {33.4f, 41.6f}) {
        block({x - 0.4f, 0, z - 0.4f}, {x + 0.4f, 6.6f, z + 0.4f}, M_CONCRETE, 0.04f);
        at({x, 1, z + 0.6f}, M_WOODPANEL).box({x, 0.6f, z}, {0.9f, 1.2f, 0.9f}, 0.02f);
        at({x, 1, z + 0.6f}, M_BRASS).box({x, 1.23f, z}, {0.94f, 0.05f, 0.94f}, 0.01f);
        at({x, 1, z + 0.6f}, M_CONCRETE).box({x, 6.3f, z}, {1.1f, 0.6f, 1.1f}, 0.06f);
    }
    // منحوتة اللولب المزدوج في وسط المنخفض
    {
        const Vector3 c = {24, -0.5f, 37.5f};
        Geo& g = at(c + Vector3{0, 1, 0}, M_BRASS);
        Geo& s = at(c + Vector3{0, 1, 0}, M_GREENRUST);
        std::vector<Vector3> p[2];
        for (int k = 0; k <= 90; k++) {
            const float t = k / 90.0f, a = t * 2 * PI * 1.75f, y = 0.55f + t * 4.3f;
            for (int j = 0; j < 2; j++) p[j].push_back(c + Vector3{cosf(a + j * 2.5f) * 0.55f, y, sinf(a + j * 2.5f) * 0.55f});
        }
        for (auto& q : p) g.tube(q, 0.055f, 12);
        const int mats[4] = {M_RED, M_BLUEPAINT, M_YELLOW, M_GREEN};
        for (int k = 3; k < 90; k += 5) {
            const Vector3 a = p[0][k], b = p[1][k], m = (a + b) * 0.5f;
            at(c + Vector3{0, 1, 0}, mats[k / 5 % 4]).cylinder(a, m, 0.026f, 0.026f, 8);
            at(c + Vector3{0, 1, 0}, mats[(k / 5 + 2) % 4]).cylinder(m, b, 0.026f, 0.026f, 8);
        }
        Geo base;
        base.lathe({{0.95f, 0}, {0.95f, 0.22f}, {0.85f, 0.28f}, {0.8f, 0.42f}, {0.72f, 0.48f}, {0, 0.48f}}, 40);
        s.add(base, MatrixTranslate(c.x, c.y, c.z));
        w.addSolid({c - Vector3{0.75f, 0, 0.75f}, c + Vector3{0.75f, 5, 0.75f}}, false);
    }
    prop("Sofa_01", 21.6f, 37.5f, 90, 1.15f);
    prop("Sofa_01", 26.4f, 37.5f, 270, 1.15f);
    prop("round_wooden_table_01", 28.3f, 43.1f, 0, 0.9f);
    prop("potted_plant_04", 28.3f, 43.1f, 40, 1.7f, false, 0.90f);
    // منضدة الاستقبال
    block({15.6f, 0, 40.6f}, {16.3f, 1.12f, 43.2f}, M_WOODPANEL, 0.02f);
    block({15.5f, 1.12f, 40.5f}, {16.4f, 1.18f, 43.3f}, M_WOOD, 0.012f);
    block({13.9f, 0, 40.6f}, {15.6f, 1.12f, 41.0f}, M_WOODPANEL, 0.02f);
    prop("Television_01", 15.9f, 42.6f, 90, 0.95f, false, 1.18f);
    prop("vintage_radio_transceiver", 15.9f, 41.2f, 90, 0.9f, false, 1.18f);
    prop("SchoolChair_01", 14.8f, 42.3f, 95);
    prop("marble_bust_01", 14.3f, 35.0f, 90, 1.5f, false, 1.1f);
    block({13.9f, 0, 34.65f}, {14.7f, 1.1f, 35.35f}, M_CONCRETE, 0.03f);
    // قاعدة عرض خطف منها اللاعب القفازين في المشهد الافتتاحي
    block({20.95f, 0, 30.12f}, {21.95f, 1.0f, 30.84f}, M_CONCRETE, 0.03f);
    block({20.89f, 1.0f, 30.06f}, {22.01f, 1.06f, 30.90f}, M_BRASS, 0.012f);
    prop("WetFloorSign_01", 26.9f, 32.4f, 30);
    prop("wooden_crate_02", 32.9f, 31.2f, 5);
    prop("trashbag", 32.2f, 30.9f, 70);
    prop("barrel_03", 33.3f, 42.2f, 0);
    prop("painted_wooden_bench", 30.9f, 43.6f, 180);
    prop("painted_wooden_bench", 18.2f, 30.5f, 0);
    prop("marble_bust_01", 33.3f, 35.0f, 270, 1.5f, false, 1.1f);
    block({33.0f, 0, 34.65f}, {33.8f, 1.1f, 35.35f}, M_CONCRETE, 0.03f);
    locker(15.4f, 30.36f, 0, "hall");
    prop("fern_02#0", 19.4f, 35.4f, 0, 1.3f, false, 0.35f);
    // شرفة علوية على الجدار الجنوبي
    block({13.5f, 3.3f, 42.6f}, {34, 3.5f, 44}, M_WOODPANEL, 0.02f);
    railing({13.6f, 3.5f, 42.66f}, {33.9f, 3.5f, 42.66f}, false);
    for (float x : {16.5f, 21.0f, 27.0f, 31.5f}) at({x, 3, 43}, M_BRASS).cylinder({x, 0, 42.75f}, {x, 3.3f, 42.75f}, 0.06f, 0.06f, 14);
    for (float x : {17.0f, 23.0f, 29.0f}) bookcase(x, 43.7f, 180, 1, 3.5f);
    // أنابيب عالية في السقف
    pipe({{13.7f, 6.1f, 31.0f}, {33.8f, 6.1f, 31.0f}}, 0.14f, M_RUST_PLATE, 2.6f);
    pipe({{13.7f, 6.2f, 31.6f}, {33.8f, 6.2f, 31.6f}}, 0.07f, M_RUST, 2.6f);
    for (float x : {16.0f, 24.0f, 32.0f}) at({x, 6, 37}, M_RUST_PLATE).box({x, 6.42f, 37}, {0.24f, 0.32f, 13.9f}, 0.01f);
    stain(Leak, {13.5f, 4.6f, 38.6f}, 90, 2.4f, 3.2f, 0.8f, 1);
    stain(Leak, {34.0f, 4.6f, 32.4f}, 270, 2.0f, 3.2f, 0.8f, 4);
    stain(Cracks, {20.5f, 4.4f, 30.0f}, 0, 2.6f, 2.6f, 0.8f, 2);
    stain(Claws, {21.4f, 1.6f, 30.0f}, 0, 1.0f, 1.6f, 0.9f, 1);
    floorStain({31, 0, 33}, 3, 0.6f, 5);
    floorStain({17, 0, 38}, 2.6f, 0.5f, 6);
    prop("fire_alarm", 26.2f, 30.02f, 0, 1.4f, false, 1.5f);

    // ---------------- المكاتب
    prop("metal_office_desk", 37.0f, 34.3f, 0);
    prop("classic_laptop", 37.0f, 34.2f, 0, 0.75f, false, 0.79f);
    prop("SchoolChair_01", 37.1f, 35.5f, 190);
    prop("metal_office_desk", 37.6f, 42.6f, 180);
    prop("television_02", 37.2f, 42.8f, 180, 1, false, 0.79f);
    prop("binder_notebook", 38.1f, 42.5f, 170, 1, false, 0.79f);
    prop("SchoolChair_01", 37.6f, 41.3f, 30);
    bookcase(35.0f, 35.7f, 90);
    bookcase(46.6f, 40.0f, 270);
    bookcase(46.6f, 41.6f, 270);
    prop("worn_metal_rack", 40.8f, 43.6f, 180);
    prop("WoodenTable_01", 42.6f, 42.6f, 0, 1.2f);
    prop("medical_box", 42.4f, 42.6f, 10, 1, false, 0.66f);
    prop("concrete_cat_statue", 43.2f, 42.5f, 200, 1, false, 0.66f);
    prop("cardboard_box_01", 40.4f, 38.6f, 12, 1.1f);
    prop("cardboard_box_01", 40.5f, 39.2f, 40, 0.9f);
    prop("metal_office_desk", 44.6f, 34.3f, 0);
    prop("desk_lamp_arm_01", 45.3f, 34.3f, 200, 0.7f, false, 0.84f);
    prop("binder_notebook", 44.0f, 34.4f, 5, 1, false, 0.79f);
    prop("painted_wooden_chair_01", 44.6f, 35.4f, 175);
    prop("GothicCabinet_01", 46.3f, 36.6f, 270, 0.9f);
        w.marks["card"] = {44.75f, 0.80f, 34.45f};
    w.marks["officeFile"] = {44.1f, 0.84f, 34.4f};
    stain(Leak, {40.0f, 2.0f, 33.0f}, 0, 2, 1.8f, 0.6f, 5);
    stain(Claws, {41.5f, 1.4f, 34.4f}, 270, 0.9f, 1.4f, 0.9f, 2);
    floorStain({39, 0, 39}, 2.5f, 0.6f, 7);

    // ---------------- الممر الجنوبي
    pipe({{4.1f, 2.85f, 29.1f}, {45.3f, 2.85f, 29.1f}}, 0.13f, M_RUST_PLATE, 2.3f);
    pipe({{4.1f, 2.95f, 28.7f}, {45.3f, 2.95f, 28.7f}}, 0.06f, M_RUST, 2.3f);
    pipe({{4.1f, 2.6f, 29.32f}, {45.3f, 2.6f, 29.32f}}, 0.04f, M_PAINTMETAL, 2.3f);
    pipe({{33.2f, 2.85f, 26.65f}, {33.2f, 0.4f, 26.65f}}, 0.07f, M_RUST);
    // شبّاك معدني عالق: لا يُعبر إلا جلوسًا
    {
        Geo& g = at({17, 1.8f, 28}, M_CORRUGATED);
        for (int k = 0; k < 20; k++) g.box({17, 1.2f + k * 0.1f + 0.05f, 28}, {0.05f, 0.092f, 3}, 0.012f);
        at({17, 1.2f, 28}, M_YELLOW).box({17, 1.16f, 28}, {0.1f, 0.09f, 3}, 0.012f);
        for (float z : {26.56f, 29.44f}) at({17, 1, 28}, M_RUST_PLATE).box({17, 1.6f, z}, {0.2f, 3.2f, 0.12f}, 0.01f);
        w.addSolid({{16.93f, 1.12f, 26.5f}, {17.07f, 3.2f, 29.5f}});
    }
    prop("Barrel_01", 14.9f, 26.95f, 20);
    prop("Barrel_01", 15.5f, 27.0f, 80);
    prop("Barrel_02", 28.5f, 27.0f, 0);
    prop("hand_truck", 20.4f, 29.2f, 180);
    prop("tool_cart", 35.0f, 28.9f, 95);
    prop("wooden_crate_02", 30.5f, 29.0f, 85);
    prop("trashbag", 9.6f, 29.0f, 0);
    prop("utility_box_02", 38.8f, 26.75f, 0);
    prop("power_box_01", 25.9f, 26.56f, 0, 1.2f, false, 1.5f);
    prop("worn_metal_rack", 42.6f, 29.15f, 180);
    prop("propane_tank", 41.7f, 29.1f, 0);
    locker(18.6f, 26.88f, 0, "c1");
    locker(33.2f, 29.12f, 180, "c1");
    locker(8.0f, 26.88f, 0, "c1");
    for (auto [x, s] : std::vector<std::pair<float, int>>{{22.6f, 1}, {31.0f, 2}, {39.8f, 3}}) stain(Leak, {x, 1.9f, 29.5f}, 180, 2, 2.4f, 0.8f, s);
    stain(Claws, {28.0f, 1.7f, 26.5f}, 0, 1.4f, 1.9f, 0.95f, 5);
    stain(Cracks, {14.0f, 1.8f, 26.5f}, 0, 2.2f, 2.2f, 0.9f, 7);
    w.sparks.push_back({28.8f, 2.9f, 26.9f});
    at({28.8f, 3, 27}, M_BLACK).tube({{28.6f, 3.18f, 26.9f}, {28.7f, 3.0f, 26.85f}, {28.8f, 2.92f, 26.95f}}, 0.012f, 6);
    w.steam.push_back({33.2f, 1.1f, 26.8f});
    w.drips.push_back({29.6f, 3.15f, 28.0f});
    w.drips.push_back({7.4f, 3.15f, 28.4f});
    w.marks["monster0"] = {40, 0, 28};

    // ---------------- المكتبة
    for (float z : {11.6f, 13.6f, 15.6f}) for (float x : {4.75f, 6.4f}) {
        bookcase(x, z, 0, 1.1f);
        bookcase(x, z + 0.55f, 180, 1.1f);
    }
    for (float z : {18.8f, 20.4f, 22.0f, 23.6f}) bookcase(4.36f, z, 90, 1.15f);
    for (float x : {6.0f, 7.6f}) bookcase(x, 25.6f, 180, 1.15f);
    prop("WoodenTable_01", 8.6f, 20.4f, 0, 1.4f);
    prop("painted_wooden_chair_01", 8.2f, 21.3f, 175);
    prop("painted_wooden_chair_01", 9.3f, 19.5f, 10);
    prop("desk_lamp_arm_01", 9.6f, 20.3f, 120, 0.7f, false, 0.83f);
    prop("book_encyclopedia_set_01", 7.7f, 20.4f, 15, 1, false, 0.77f);
    prop("standing_chalkboard_01", 5.4f, 17.4f, 120, 1.15f);
    prop("GothicCabinet_01", 18.8f, 25.2f, 270, 0.95f);
    prop("marble_bust_01", 14.2f, 25.5f, 180, 1.4f, false, 1.1f);
    block({13.85f, 0, 25.2f}, {14.55f, 1.1f, 25.85f}, M_WOODPANEL, 0.02f);
    // السدّة العلوية مع درج
    block({13.5f, 2.6f, 9}, {19.5f, 2.8f, 16}, M_WOODPANEL, 0.02f);
    for (int k = 0; k < 11; k++) {
        const float y = (k + 1) * 0.2545f, z = 21.0f - k * 0.45f;
        block({18.1f, y - 0.06f, z - 0.45f}, {19.5f, y, z}, M_WOOD, 0.008f);
        w.addSolid({{18.1f, 0, z - 0.45f}, {19.5f, y - 0.06f, z}}, false, true);
    }
    block({18.02f, 0, 16.0f}, {18.12f, 0.02f, 21.0f}, M_WOOD, 0.004f, false);
    for (int k = 0; k < 12; k++) {
        const float t = k / 11.0f;
        at({18, 1, 18.5f}, M_BRASS).cylinder({18.12f, t * 2.8f * 0.95f, 21.0f - t * 5.0f}, {18.12f, t * 2.8f * 0.95f + 1.0f, 21.0f - t * 5.0f}, 0.015f, 0.015f, 8);
    }
    at({18, 1, 18.5f}, M_WOOD).tube({{18.12f, 1.0f, 21.0f}, {18.12f, 3.72f, 16.0f}}, 0.035f, 10);
    railing({13.55f, 2.8f, 9.1f}, {13.55f, 2.8f, 15.95f});
    railing({13.55f, 2.8f, 15.95f}, {18.0f, 2.8f, 15.95f});
    for (float x : {13.8f, 17.6f}) for (float z : {12.5f, 15.7f}) block({x - 0.11f, 0, z - 0.11f}, {x + 0.11f, 2.6f, z + 0.11f}, M_WOOD, 0.02f);
    for (float x : {14.6f, 16.2f, 17.8f}) bookcase(x, 9.4f, 0, 1.1f, 2.8f);
    prop("Sofa_01", 15.6f, 14.6f, 180, 1.1f, true, 2.8f);
    for (float x : {15.0f, 16.6f}) bookcase(x, 9.4f, 0, 1.1f);
    prop("potted_plant_04", 4.6f, 9.6f, 0, 2.4f, false);
    // سبع محطات لخصائص الحياة، على كل قاعدة مجسم يقرّبها
    const struct { const char* key; float x, z; } posts[] = {{"cell", 13.6f, 23.9f}, {"org", 15.6f, 23.9f}, {"grow", 9.7f, 23.7f}, {"energy", 8.2f, 17.7f}, {"respond", 10.5f, 16.0f}, {"homeo", 14.8f, 12.6f}, {"adapt", 16.7f, 12.6f}};
    for (const auto& s : posts) {
        block({s.x - 0.32f, 0, s.z - 0.32f}, {s.x + 0.32f, 0.92f, s.z + 0.32f}, M_WOODPANEL, 0.02f, true, false);
        block({s.x - 0.36f, 0.92f, s.z - 0.36f}, {s.x + 0.36f, 0.97f, s.z + 0.36f}, M_BRASS, 0.01f, false);
        w.marks[s.key] = {s.x, 0.97f, s.z};
    }
    prop("potted_plant_04", 9.52f, 23.75f, 0, 1.0f, false, 0.97f);
    prop("potted_plant_04", 9.88f, 23.65f, 90, 2.2f, false, 0.97f);
    prop("fern_02#0", 8.12f, 17.75f, 0, 0.6f, false, 0.97f);
    prop("desk_lamp_arm_01", 8.42f, 17.6f, 100, 0.55f, false, 0.97f);
    prop("bronze_shark_statue", 10.5f, 16.0f, 60, 0.9f, false, 0.97f);
    prop("marble_bust_01", 14.8f, 12.6f, 0, 1.25f, false, 0.97f);
    prop("anthurium_botany_01#1", 16.7f, 12.6f, 0, 0.8f, false, 0.97f);
    // طاولة الفرز وحاويتاها
    prop("WoodenTable_01", 14.4f, 20.2f, 0, 1.55f);
    w.marks["sortTable"] = {14.4f, 0.86f, 20.2f};
    w.marks["binLiving"] = {12.6f, 0, 17.6f};
    w.marks["binDead"] = {16.0f, 0, 17.6f};
    for (float x : {12.6f, 16.0f}) {
        Geo tub;
        tub.lathe({{0.36f, 0.02f}, {0.42f, 0.62f}, {0.45f, 0.64f}, {0.45f, 0.67f}, {0.40f, 0.67f}, {0.34f, 0.06f}, {0, 0.06f}}, 30);
        at({x, 1, 17.6f}, x < 14 ? M_GREENRUST : M_METAL2).add(tub, MatrixTranslate(x, 0, 17.6f));
        w.addSolid({{x - 0.36f, 0, 17.24f}, {x + 0.36f, 0.6f, 17.96f}}, false, true, true);
    }
    screen("match", {10.6f, 2.15f, 9.08f}, 0, 4.4f, 2.5f, 1408, 800);

    // ---------------- ممر الحفرة
    railing({20.15f, 0, 18.05f}, {21.0f, 0, 18.05f});
    railing({22.2f, 0, 14.95f}, {22.9f, 0, 14.95f});
    pipe({{20.18f, 3.2f, 26.3f}, {20.18f, 3.2f, 8.1f}}, 0.12f, M_RUST_PLATE, 2.2f);
    pipe({{22.85f, 0.5f, 26.3f}, {22.85f, 0.5f, 8.1f}}, 0.08f, M_RUST, 2.2f);
    pipe({{22.85f, 0.75f, 26.3f}, {22.85f, 0.75f, 8.1f}}, 0.05f, M_PAINTMETAL, 2.2f);
    for (float z : {15.0f, 18.0f}) for (float x : {20.4f, 21.3f, 22.3f}) at({x, 0.1f, z == 15 ? 14.5f : 18.5f}, M_RUST).box({x, -0.08f, z}, {0.12f, 0.14f, 0.7f}, 0.01f);
    prop("Barrel_01", 20.5f, 9.0f, 0);
    prop("moon_rock_02", 21.0f, 16.4f, 0, 4, false, -4.5f);
    prop("moon_rock_02", 22.4f, 17.2f, 90, 3, false, -4.5f);
    stain(Claws, {23.0f, 1.7f, 20.5f}, 270, 1.3f, 1.9f, 0.95f, 3);
    w.steam.push_back({22.7f, 0.6f, 22.8f});
    w.sparks.push_back({20.3f, 3.1f, 13.2f});

    // ---------------- الممر الشمالي
    pipe({{20.1f, 2.85f, 4.75f}, {42.4f, 2.85f, 4.75f}}, 0.11f, M_RUST_PLATE, 2.4f);
    pipe({{20.1f, 2.6f, 4.65f}, {42.4f, 2.6f, 4.65f}}, 0.05f, M_RUST, 2.4f);
    // كومة تراب وحجارة
    {
        Geo m;
        const int n = 30;
        for (int z = 0; z <= n; z++) for (int x = 0; x <= n; x++) {
            const float u = (float)x / n * 2 - 1, v = (float)z / n * 2 - 1, d = std::max(0.0f, 1 - u * u - v * v * 0.8f);
            const float h = 0.75f * powf(d, 1.4f) + 0.07f * sinf(u * 13 + v * 7) * sinf(v * 17) * d + 0.04f * sinf(u * 31) * d;
            m.v.push_back({{27.6f + u * 1.7f, h - 0.02f, 5.35f + v * 0.95f}, {0, 1, 0}, {u * 1.7f, v * 0.95f}, {255, 90, 120, 0}});
        }
        for (int z = 0; z < n; z++) for (int x = 0; x < n; x++) {
            const unsigned a = z * (n + 1) + x;
            for (unsigned o : {a, a + n + 1, a + 1, a + 1, a + n + 1, a + n + 2}) m.i.push_back(o);
        }
        m.recomputeNormals();
        at({27.6f, 1, 6}, M_SOIL).add(m, MatrixIdentity());
        w.addSolid({{26.5f, 0, 4.6f}, {28.7f, 0.35f, 6.1f}}, false, true, true);
        w.addSolid({{27.0f, 0, 4.8f}, {28.2f, 0.62f, 5.7f}}, false, true, true);
    }
    prop("moon_rock_02", 26.4f, 6.9f, 0, 1.6f, false);
    prop("moon_rock_02", 28.9f, 6.6f, 120, 2.0f, false);
    prop("fern_02#0", 27.2f, 5.2f, 20, 1.2f, false, 0.55f);
    // حاجز يُقفز فوقه
    prop("wooden_crate_01", 31.9f, 5.0f, 90, 1.2f);
    prop("old_military_crate", 32.0f, 6.0f, 88, 1.0f);
    prop("old_military_crate", 32.0f, 6.0f, 92, 0.95f, true, 0.30f);
    prop("wooden_crate_01", 31.95f, 7.4f, 92, 1.2f);
    prop("wooden_crate_01", 31.95f, 7.4f, 88, 1.1f, true, 0.42f);
    prop("wooden_crate_01", 31.9f, 5.0f, 93, 1.1f, true, 0.42f);
    w.addSolid({{31.6f, 0, 4.5f}, {32.3f, 0.62f, 8.0f}}, false, true, true);
    prop("portable_generator", 37.6f, 7.5f, 180);
    prop("Barrel_02", 24.4f, 7.6f, 0);
    prop("trashbag", 40.8f, 5.0f, 0);
    prop("utility_box_01", 22.0f, 4.75f, 0);
    locker(20.38f, 11.6f, 90, "c2");          // خزانتان على طرفي الحفرة
    locker(22.62f, 22.4f, 270, "c2");
    locker(24.2f, 4.88f, 0, "c3");
    locker(38.8f, 4.88f, 0, "c3");
    stain(Claws, {34.5f, 1.9f, 8.0f}, 180, 1.2f, 1.4f, 0.9f, 8);
    stain(Leak, {36.8f, 1.9f, 4.5f}, 0, 2, 2.4f, 0.8f, 6);
    stain(Cracks, {27.5f, 2.0f, 4.5f}, 0, 2.6f, 2.4f, 0.9f, 8);
    w.drips.push_back({28.4f, 3.15f, 6.7f});
    w.sparks.push_back({30.2f, 2.95f, 7.6f});

    // ---------------- ممر الطوارئ
    pipe({{45.3f, 2.9f, 4.7f}, {45.3f, 2.9f, 26.3f}}, 0.12f, M_RED, 2.4f);
    pipe({{42.65f, 0.35f, 4.7f}, {42.65f, 0.35f, 17.6f}}, 0.07f, M_RUST, 2.4f);
    prop("korean_fire_extinguisher_01", 45.1f, 13.4f, 270);
    prop("propane_tank", 45.0f, 24.6f, 0);
    prop("propane_tank", 45.05f, 25.05f, 50);
    prop("metal_trash_can", 43.6f, 5.2f, 0, 0.9f);
    locker(42.88f, 13.0f, 90, "c4");
    locker(45.12f, 19.8f, 270, "c4");
    w.steam.push_back({42.8f, 0.45f, 11.6f});
    w.marks["barsLever"] = {42.56f, 1.35f, 24.6f};
    stain(Claws, {45.5f, 1.7f, 10.8f}, 270, 1.2f, 1.8f, 0.95f, 9);

    // ---------------- المختبر
    auto bench = [&](float x0, float z0, float x1, float z1) {
        block({x0 + 0.06f, 0, z0 + 0.06f}, {x1 - 0.06f, 0.86f, z1 - 0.06f}, M_WHITE, 0.01f);
        block({x0, 0.86f, z0}, {x1, 0.91f, z1}, M_BLACK, 0.01f);
        Geo& h = at({(x0 + x1) / 2, 1, (z0 + z1) / 2}, M_CHROME);
        for (float x = x0 + 0.5f; x < x1 - 0.3f; x += 0.75f) for (float z : {z0 + 0.05f, z1 - 0.05f}) h.box({x, 0.68f, z}, {0.2f, 0.018f, 0.03f}, 0.004f);
    };
    bench(27, 17.6f, 31.6f, 18.7f);
    bench(33.8f, 17.6f, 38.4f, 18.7f);
    bench(27, 21.6f, 31.6f, 22.7f);
    prop("vintage_microscope", 27.8f, 18.1f, 20, 1.15f, false, 0.91f);
    prop("industrial_microscope", 29.4f, 18.1f, 10, 1, false, 0.91f);
    prop("vintage_microscope", 30.8f, 18.2f, 200, 1.15f, false, 0.91f);
    prop("chemistry_set", 36.1f, 18.2f, 5, 1, false, 0.91f);
    prop("bunsen_burner", 34.5f, 18.1f, 0, 1.1f, false, 0.91f);
    prop("magnifying_glass_01", 37.6f, 18.4f, 30, 1, false, 0.91f);
    prop("industrial_microscope", 28.0f, 22.2f, 190, 1, false, 0.91f);
    prop("clipboard", 29.6f, 22.1f, 15, 1, false, 0.92f);
    prop("chemistry_set", 30.6f, 22.2f, 185, 0.9f, false, 0.91f);
    for (auto [x, z] : std::vector<Vector2>{{28.4f, 19.3f}, {30.2f, 19.35f}, {35.2f, 19.3f}, {28.8f, 21.0f}, {30.9f, 20.95f}, {36.9f, 17.0f}}) prop("metal_stool_01", x, z, x * 40, 0.8f);
    prop("Shelf_01", 24.03f, 15.5f, 90, 1);
    prop("Shelf_01", 24.03f, 17.0f, 90, 1);
    prop("worn_metal_rack", 24.4f, 22.5f, 90);
    prop("tool_cart", 40.9f, 23.8f, 80);
    prop("medical_box", 36.6f, 25.4f, 180, 1, false, 0.92f);
    bench(33.5f, 25.1f, 38.5f, 26);
    prop("Television_01", 34.4f, 25.6f, 175, 1, false, 0.91f);
    prop("classic_laptop", 37.8f, 25.5f, 180, 0.7f, false, 0.91f);
    prop("security_camera_01", 41.7f, 12.3f, 225, 1, false, 3.2f);
    // خزانات زجاجية خضراء على الجدار الغربي
    for (float z : {19.2f, 20.6f}) {
        const float x = 24.55f;
        at({x, 1, z}, M_METAL2).cylinder({x, 0, z}, {x, 0.4f, z}, 0.42f, 0.42f, 28);
        at({x, 1, z}, M_METAL2).cylinder({x, 2.35f, z}, {x, 2.7f, z}, 0.42f, 0.36f, 28);
        Geo liquid;
        liquid.cylinder({x, 0.42f, z}, {x, 2.2f, z}, 0.33f, 0.33f, 28);
        const int id = lamp({x + 0.5f, 1.3f, z}, {1, 0, 0}, {0.20f, 1.0f, 0.45f}, 5, 5, 80, 0.4f, Flicker::Pulse, false, false, 50);
        fixture(liquid, {0.10f, 0.75f, 0.28f}, id, w.findRoom("lab"));
        w.addSolid({{x - 0.42f, 0, z - 0.42f}, {x + 0.42f, 2.7f, z + 0.42f}}, false, true, true);
    }
    prop("binder_notebook", 35.7f, 25.5f, 170, 1, false, 0.91f);
    w.marks["science"] = {29.4f, 1.15f, 18.1f};
    w.marks["theory"] = {36.1f, 1.1f, 18.2f};
    w.marks["method"] = {29.6f, 0.95f, 22.1f};
    w.marks["groups"] = {35.7f, 0.95f, 25.5f};
    w.marks["vars"] = {37.8f, 1.05f, 25.5f};
    screen("order", {33.0f, 2.0f, 12.08f}, 0, 4.6f, 2.6f, 1408, 800);
    screen("gull", {41.94f, 2.0f, 23.2f}, 270, 3.2f, 2.1f, 1216, 800);
    prop("projector_screen", 26.2f, 13.4f, 330, 1.05f);
    w.marks["keypad"] = {41.93f, 1.4f, 17.45f};
    {
        Geo& k = at({41.8f, 1.4f, 17.45f}, M_METAL2);
        k.box({41.96f, 1.4f, 17.45f}, {0.06f, 0.34f, 0.24f}, 0.01f);
        Geo& b = at({41.8f, 1.4f, 17.45f}, M_BLACK);
        for (int y = 0; y < 4; y++) for (int x = 0; x < 3; x++) b.box({41.925f, 1.30f + y * 0.05f, 17.39f + x * 0.06f}, {0.012f, 0.034f, 0.042f}, 0.004f);
        glowDot({41.92f, 1.53f, 17.36f}, {1, 0.15f, 0.08f}, 0.25f, 1.2f);
    }
    // مجرى التهوية يبرز في المختبر
    stain(Leak, {37.5f, 2.2f, 12.0f}, 0, 1.8f, 1.8f, 0.5f, 3);

    // ---------------- غرفة التقويم
    prop("metal_office_desk", 50.2f, 12.2f, 0, 1.05f);
    prop("television_02", 50.2f, 12.1f, 0, 1.25f, false, 0.83f);
    prop("SchoolChair_01", 51.9f, 12.9f, 215);
    w.marks["quiz"] = {50.2f, 1.1f, 12.4f};
    for (float x : {47.6f, 49.2f}) for (float z : {16.6f, 18.2f}) { prop("SchoolChair_01", x, z + 0.55f, 180); prop("WoodenTable_02", x, z, 0, 1.65f); }
    prop("wall_clock", 50.2f, 11.02f, 0, 1.5f, false, 2.75f);
    prop("GothicCabinet_01", 47.0f, 11.6f, 0, 0.9f);
    prop("medical_box", 53.9f, 18.6f, 270, 1, false, 0.0f);
    // قضبان حجرة الرافعة
    for (int k = 1; k < 13; k++) at({54.4f, 1.5f, 15.5f}, M_RUST).cylinder({54.75f, 0.9f, 14.5f + k * 2.0f / 13}, {54.75f, 2.3f, 14.5f + k * 2.0f / 13}, 0.014f, 0.014f, 8);
    w.addSolid({{54.7f, 0.9f, 14.5f}, {54.8f, 2.3f, 16.5f}}, false, false);
    w.marks["gateLever"] = {56.93f, 1.35f, 15.5f};
    prop("cardboard_box_01", 55.5f, 16.6f, 20);

    // ---------------- قاعة البوابة
    w.marks["sword"] = {53.5f, 1.45f, 26.75f};
    {
        Geo& g = at({53.5f, 1, 26.75f}, M_BLUEMETAL);
        g.cylinder({53.5f, 0.4f, 26.75f}, {53.5f, 0.5f, 26.75f}, 0.6f, 0.55f, 8);
        g.cylinder({53.5f, 0.5f, 26.75f}, {53.5f, 1.15f, 26.75f}, 0.26f, 0.2f, 8);
        g.cylinder({53.5f, 1.15f, 26.75f}, {53.5f, 1.22f, 26.75f}, 0.34f, 0.34f, 8);
        w.addSolid({{53.2f, 0.4f, 26.45f}, {53.8f, 1.22f, 27.05f}}, false, true, true);
    }
    pipe({{46.7f, 5.4f, 20.9f}, {59.8f, 5.4f, 20.9f}}, 0.2f, M_RUST_PLATE, 2.6f);
    pipe({{46.8f, 0.2f, 32.7f}, {46.8f, 6.8f, 32.7f}, {59.7f, 6.8f, 32.7f}}, 0.16f, M_RUST_PLATE, 2.4f);
    pipe({{59.7f, 0.2f, 21.0f}, {59.7f, 7.2f, 21.0f}}, 0.12f, M_RUST, 2);
    for (float x : {49.5f, 53.5f, 57.5f}) at({x, 7, 26.7f}, M_RUST_PLATE).box({x, 7.35f, 26.75f}, {0.26f, 0.45f, 12.4f}, 0.012f);
    // ممشى علوي
    block({46.5f, 4.1f, 20.5f}, {48.0f, 4.22f, 33}, M_GRATE, 0.006f);
    railing({48.0f, 4.22f, 20.6f}, {48.0f, 4.22f, 32.9f}, false);
    // فتحة مجرى كبيرة يخرج منها الوحش
    w.marks["burst"] = {59.9f, 5.4f, 26.5f};
    {
        Geo& g = at({59.5f, 5, 26.5f}, M_METAL2);
        Geo t;
        t.torus(1.05f, 0.09f, 10, 32);
        g.add(t, MatrixMultiply(MatrixRotateZ(PI / 2), MatrixTranslate(59.94f, 5.4f, 26.5f)));
        at({59.5f, 5, 26.5f}, M_BLACK).cylinder({59.99f, 5.4f, 26.5f}, {59.96f, 5.4f, 26.5f}, 1.0f, 1.0f, 32);
    }
    for (auto [x, z] : std::vector<Vector2>{{47.2f, 30.6f}, {47.8f, 31.2f}, {58.9f, 31.6f}}) prop("Barrel_01", x, z, x * 77);
    prop("barrel_03", 47.2f, 31.7f, 0);
    prop("old_military_crate", 58.6f, 22.0f, 10, 1.2f);
    prop("old_military_crate", 58.6f, 22.0f, 14, 1.1f, true, 0.36f);
    prop("wooden_crate_02", 59.2f, 29.3f, 0);
    prop("portable_generator", 47.6f, 21.4f, 90, 1.3f);
    prop("hand_truck", 48.2f, 28.6f, 60);
    locker(59.62f, 24.0f, 270, "gate");
    w.marks["source2"] = {50.6f, 1.45f, 32.93f};
    w.marks["sink2"] = {56.4f, 1.45f, 32.93f};
    w.steam.push_back({47.0f, 0.5f, 32.4f});
    w.sparks.push_back({57.2f, 6.9f, 22.6f});
    w.drips.push_back({52.0f, 7.5f, 29.6f});
    w.drips.push_back({56.0f, 7.5f, 25.0f});
    stain(Leak, {49.6f, 3.6f, 20.5f}, 0, 3, 4, 0.8f, 2);
    stain(Claws, {60.0f, 3.2f, 26.2f}, 270, 2.0f, 2.8f, 0.95f, 4);
    stain(Leak, {60.0f, 3.4f, 30.0f}, 270, 3, 4.4f, 0.8f, 3);
    prop("Barrel_02", 51.7f, 37.8f, 0);
    prop("fern_02#0", 51.5f, 34.6f, 0, 1.6f, false);
}

void Builder::words() {
    const Color cream = {232, 224, 200, 255}, ink = {28, 30, 28, 255}, green = {24, 58, 46, 255}, teal = {22, 44, 52, 255}, redc = {150, 26, 20, 255}, paper = {222, 214, 190, 255};
    // الاستقبال
    sign({24, 4.7f, 30.08f}, 0, 7.4f, 1.5f, {30, 26, 20, 255}, {{"معمل الأحياء الحيوية", 200, {226, 178, 92, 255}}}, {1.3f, 0.9f, 0.4f});
    sign({24, 3.25f, 30.05f}, 0, 4.6f, 0.95f, green, {{"الجناح 1  ·  دراسة الحياة", 128, cream}});
    stencil({16.2f, 4.0f, 30.0f}, 0, 2.0f, 2.4f, {200, 190, 160, 255}, {{"1", 330, WHITE}}, 0.65f);
    sign({33.94f, 2.75f, 38.5f}, 270, 1.6f, 0.42f, teal, {{"مكاتب الباحثين", 56, cream}});
    sign({13.56f, 2.6f, 32.0f}, 90, 1.5f, 0.4f, teal, {{"غرفة الخزائن", 54, cream}});
    sign({13.56f, 3.0f, 40.0f}, 90, 1.7f, 0.4f, teal, {{"غرفة التجهيز", 54, cream}});
    // لوحة تعريف علم الأحياء
    sign({30.9f, 1.95f, 30.05f}, 0, 2.6f, 1.7f, paper, {{"ما علم الأحياء؟", 78, redc},
        {"يُعنى بدراسة أنواع الحياة وتاريخها، وتركيب المخلوقات الحية ووظائفها، وكيف تتفاعل هذه المخلوقات مع بعضها.", 50, ink, false}});
    sign({13.0f - 0.05f, 2.95f, 40.0f}, 270, 1.4f, 0.36f, redc, {{"مخرج  ·  باب كهربائي", 46, cream}}, {0.8f, 0.7f, 0.6f});
    stencil({8.4f, 2.6f, 43.5f}, 180, 5.0f, 0.8f, {90, 26, 20, 255}, {{"النور أمان", 110, WHITE}}, 0.75f);
    // الممر الجنوبي
    sign({11.5f, 2.85f, 26.55f}, 0, 2.4f, 0.42f, green, {{"مكتبة علوم الحياة  1-1", 60, cream}}, {0.5f, 0.6f, 0.5f});
    sign({21.5f, 2.95f, 29.44f}, 180, 2.0f, 0.4f, teal, {{"الاستقبال  ·  المكتبة", 52, cream}});
    stencil({36.5f, 1.75f, 29.5f}, 180, 4.2f, 0.9f, {150, 30, 20, 255}, {{"لا تركض", 130, WHITE}}, 0.7f);
    stencil({20.0f, 1.9f, 23.5f}, 90, 2.4f, 0.8f, {180, 140, 40, 255}, {{"خطر سقوط", 88, WHITE}}, 0.7f);
    stencil({24.6f, 1.9f, 4.5f + 3.5f}, 180, 2.2f, 0.8f, {60, 90, 80, 255}, {{"الممر الشمالي", 70, WHITE}}, 0.7f);
    sign({30.5f, 2.6f, 7.95f}, 180, 2.0f, 0.42f, green, {{"مختبر المجاهر  1-2", 58, cream}});
    stencil({36.0f, 1.0f, 8.0f}, 180, 1.4f, 0.5f, {180, 140, 40, 255}, {{"فتحة تهوية", 58, WHITE}}, 0.8f);
    sign({45.44f, 2.75f, 15.25f}, 270, 1.5f, 0.4f, green, {{"غرفة التقويم", 58, cream}}, {0.5f, 0.6f, 0.5f});
    stencil({44.0f, 1.8f, 4.5f}, 0, 2.2f, 0.9f, {190, 40, 30, 255}, {{"مخرج طوارئ", 82, WHITE}}, 0.8f);
    // المكتبة: لوحات الدرس الأول
    sign({4.05f, 3.6f, 14.0f}, 90, 5.6f, 1.0f, green, {{"1-1  مدخل إلى علم الأحياء", 128, cream}});
    sign({17.1f, 1.95f, 25.94f}, 180, 2.4f, 1.6f, paper, {{"الفكرة الرئيسة", 72, redc}, {"تشترك جميع المخلوقات الحية في خصائص الحياة.", 66, ink}});
    // المختبر: الدرس الثاني
    sign({33.0f, 3.52f, 12.05f}, 0, 4.2f, 0.42f, green, {{"1-2  طبيعة العلم وطرائقه", 66, cream}});
    sign({30.5f, 2.0f, 25.94f}, 180, 2.8f, 1.7f, paper, {{"الفكرة الرئيسة", 66, redc},
        {"العلم عملية تعتمد على تساؤل يبحث عن إجابة تقدم تفسيرات علمية للظواهر المختلفة.", 56, ink}});
    stencil({42.0f, 2.4f, 16.2f}, 270, 1.8f, 0.8f, {110, 20, 16, 255}, {{"1 كجم = ؟ ملجم", 62, WHITE}}, 0.9f);
    // التقويم والبوابة
    sign({50.2f, 2.2f, 11.05f}, 0, 2.8f, 0.5f, green, {{"تقويم الفصل الأول", 82, cream}});
    stencil({52.4f, 1.8f, 20.0f}, 180, 2.4f, 0.7f, {60, 90, 80, 255}, {{"قاعة البوابة", 84, WHITE}}, 0.8f);
    sign({53.5f, 3.75f, 32.94f}, 180, 5.2f, 0.95f, {34, 26, 16, 255}, {{"الجناح 2  ·  تنظيم تنوع الحياة", 118, {226, 178, 92, 255}}}, {1.3f, 0.9f, 0.4f});
    stencil({58.0f, 2.0f, 33.0f}, 180, 2.0f, 2.2f, {200, 190, 160, 255}, {{"2", 300, WHITE}}, 0.6f);
}

// ساحة المصنع ليلًا: واجهة المبنى، والسور، والسماء
void Builder::yard() {
    const int Y = w.yard;
    const Vector3 moon = {0.50f, 0.64f, 1.0f}, old = {1.0f, 0.66f, 0.34f};
    // السماء: قبة من الغيوم تضيء مع البرق
    {
        Image img = GenImagePerlinNoise(1024, 1024, 40, 90, 13), fine = GenImagePerlinNoise(1024, 1024, 7, 300, 46);
        Color *p = (Color*)img.data, *q = (Color*)fine.data;
        for (int i = 0; i < 1024 * 1024; i++) {
            const float n = smooth(0.25f, 0.85f, p[i].r / 255.0f * 0.72f + q[i].r / 255.0f * 0.28f), k = 0.10f + 0.90f * n * n;
            p[i] = {(unsigned char)(150 * k), (unsigned char)(172 * k), (unsigned char)(215 * k), 255};
        }
        Material3& m = w.mats[M_SKY];
        m.albedo = uploadImage(img, true);
        m.rough = 1;
        m.metal = 0;
        m.emissiveMap = m.twoSided = true;
        UnloadImage(img);
        UnloadImage(fine);
        Geo& g = at(Y, M_SKY);
        const Vector3 c = {24, -5, 55};
        const int sides = 36, rings = 12;
        for (int r = 0; r <= rings; r++) for (int s = 0; s <= sides; s++) {
            const float a = 2 * PI * s / sides, e = r * PI / 2 / rings;
            const Vector3 d = {cosf(a) * cosf(e), sinf(e), sinf(a) * cosf(e)};
            Vertex v;
            v.pos = c + d * 64;
            v.normal = d * -1.0f;
            v.uv = Vector2{0.5f, 0.5f} + Vector2{d.x, d.z} * (0.17f / (0.35f + d.y));  // داخل الصورة كلها حتى لا يظهر لحام
            v.color = {255, 255, 0, 0};
            g.v.push_back(v);
        }
        for (int r = 0; r < rings; r++) for (int s = 0; s < sides; s++) {
            const unsigned a = r * (sides + 1) + s, b = a + sides + 1;
            for (unsigned i : {a, a + 1, b + 1, a, b + 1, b}) g.i.push_back(i);
        }
    }
    // الواجهة
    auto mass = [&](Vector3 lo, Vector3 hi, int mat, float bevel = 0.03f) { at(Y, mat).box((lo + hi) * 0.5f, hi - lo, bevel); };
    auto wall = [&](Vector3 lo, Vector3 hi, int mat, float bevel = 0.03f) { mass(lo, hi, mat, bevel); w.addSolid({lo, hi}); };
    wall({8, 0, 44.5f}, {23, 9, 44.9f}, M_CONCRETE_ROUGH);
    wall({25, 0, 44.5f}, {40, 9, 44.9f}, M_CONCRETE_ROUGH);
    wall({23, 2.62f, 44.5f}, {25, 9, 44.9f}, M_CONCRETE_ROUGH);
    wall({8, 8.7f, 44.5f}, {40, 9.1f, 45.35f}, M_CONCRETE);
    mass({8, 3.55f, 44.7f}, {40, 3.75f, 45.02f}, M_CONCRETE, 0.02f);
    for (float x : {9.2f, 13.0f, 16.8f, 20.6f, 27.4f, 31.2f, 35.0f, 38.8f}) mass({x - 0.28f, 0, 44.7f}, {x + 0.28f, 8.7f, 45.12f}, M_CONCRETE, 0.03f);
    // الكتلة الوسطى والمداخن وخزان الماء خلف الواجهة
    wall({19.2f, 9.1f, 41}, {28.8f, 12.0f, 44.7f}, M_FACTORY);
    mass({19.0f, 12.0f, 40.8f}, {29.0f, 12.35f, 44.95f}, M_CONCRETE);
    for (const Vector4 c : {Vector4{12.5f, 39.5f, 1.15f, 21}, Vector4{16.0f, 37.0f, 0.95f, 17.5f}}) {
        at(Y, M_CONCRETE_ROUGH).cylinder({c.x, 6, c.y}, {c.x, c.w, c.y}, c.z, c.z * 0.74f, 28);
        for (float y : {0.55f, 0.75f, 0.985f}) at(Y, M_RUST).cylinder({c.x, c.w * y - 0.12f, c.y}, {c.x, c.w * y + 0.12f, c.y}, c.z * 0.95f, c.z * 0.93f, 28);
    }
    at(Y, M_RUST_PLATE).cylinder({35.6f, 13.0f, 39.5f}, {35.6f, 16.2f, 39.5f}, 1.7f, 1.7f, 28);
    at(Y, M_RUST_PLATE).cylinder({35.6f, 16.2f, 39.5f}, {35.6f, 17.3f, 39.5f}, 1.8f, 0.1f, 28);
    for (float a : {0.8f, 2.4f, 3.9f, 5.5f}) at(Y, M_RUST).cylinder({35.6f + cosf(a) * 1.5f, 8, 39.5f + sinf(a) * 1.5f}, {35.6f + cosf(a) * 1.2f, 13.1f, 39.5f + sinf(a) * 1.2f}, 0.09f, 0.09f, 8);
    // نوافذ: زجاج أسود بقضبان، والسفلى مسمّرة بألواح
    int seed = 0;
    for (float x : {11.1f, 14.9f, 18.7f, 29.3f, 33.1f, 36.9f}) {
        mass({x - 1.1f, 4.7f, 44.86f}, {x + 1.1f, 7.6f, 44.92f}, M_BLACK, 0);
        for (float o : {-1.1f, -0.37f, 0.37f, 1.1f}) mass({x + o - 0.035f, 4.7f, 44.88f}, {x + o + 0.035f, 7.6f, 44.98f}, M_RUST, 0.005f);
        for (float y : {4.7f, 5.67f, 6.63f, 7.6f}) mass({x - 1.14f, y - 0.035f, 44.88f}, {x + 1.14f, y + 0.035f, 44.98f}, M_RUST, 0.005f);
        mass({x - 1.25f, 4.5f, 44.8f}, {x + 1.25f, 4.64f, 45.1f}, M_CONCRETE, 0.01f);
        mass({x - 0.9f, 1.2f, 44.86f}, {x + 0.9f, 2.9f, 44.92f}, M_BLACK, 0);
        for (int k = 0; k < 4; k++, seed++) {
            Geo b;
            b.box({0, 0, 0}, {2.1f, 0.24f, 0.035f}, 0.006f);
            at(Y, M_PLANKS).add(b, MatrixMultiply(MatrixRotateZ(0.09f * sinf(seed * 2.7f)), MatrixTranslate(x + 0.05f * sinf(seed * 4.1f), 1.38f + k * 0.43f, 44.95f)));
        }
    }
    // المدخل: مظلة ومصباح وبوق المذياع
    mass({21.9f, 3.05f, 44.7f}, {26.1f, 3.22f, 46.5f}, M_RUST_PLATE, 0.02f);
    for (float x : {22.05f, 25.95f}) at(Y, M_RUST).cylinder({x, 3.1f, 46.35f}, {x, 4.6f, 44.95f}, 0.025f, 0.025f, 8);
    for (float x : {22.7f, 25.3f}) mass({x - 0.17f, 0, 44.8f}, {x + 0.17f, 3.05f, 45.02f}, M_RUST_PLATE, 0.02f);
    mass({22.3f, 0, 44.9f}, {25.7f, 0.05f, 46.4f}, M_METAL2, 0.01f);
    caged({24, 2.84f, 44.9f}, {0, 0, 1}, old, 26, 9, Flicker::Buzz, false);
    {
        Geo horn;
        horn.lathe({{0.02f, 0}, {0.05f, 0.02f}, {0.06f, 0.16f}, {0.11f, 0.27f}, {0.24f, 0.36f}, {0.25f, 0.37f}, {0.10f, 0.28f}, {0.03f, 0.18f}}, 24);
        at(Y, M_PAINTMETAL).add(horn, MatrixMultiply(MatrixRotateX(PI / 2 + 0.25f), MatrixTranslate(26.65f, 3.05f, 44.95f)));
        at(Y, M_RUST).box({26.65f, 3.05f, 44.98f}, {0.07f, 0.3f, 0.12f}, 0.01f);
    }
    // اللوحة الكبيرة، ويرتعش ضوؤها مع مصباحها
    const int glow = lamp({24, 6.1f, 46.6f}, {0, -0.35f, 1}, {1.0f, 0.60f, 0.24f}, 34, 17, 0, 1.2f, Flicker::Broken, false, false);
    w.lampLogic[glow].group = 5;
    sign({24, 6.05f, 45.0f}, 0, 5.6f, 1.9f, {20, 17, 14, 255}, {{"معمل الأحياء الحيوية", 200, {238, 178, 88, 255}}}, {9.0f, 5.9f, 2.6f});
    w.chunks_.back().lamp = glow;
    w.chunks_.back().glow = w.chunks_.back().own.emissive;
    for (float x : {21.6f, 26.4f}) at(Y, M_RUST).box({x, 6.05f, 44.94f}, {0.08f, 2.3f, 0.1f}, 0.01f);
    for (float x : {10.6f, 21.1f, 30.6f}) pipe({{x, 8.7f, 45.05f}, {x, 0.3f, 45.05f}}, 0.06f, M_RUST_PLATE, 2.2f);
    stain(Leak, {17.6f, 7.4f, 44.9f}, 0, 3.0f, 3.0f, 0.8f, 3);
    stain(Leak, {31.9f, 7.2f, 44.9f}, 0, 2.6f, 3.4f, 0.8f, 6);
    stain(Cracks, {28.4f, 2.0f, 44.9f}, 0, 2.2f, 2.4f, 0.8f, 5);
    stencil({21.9f, 1.75f, 44.9f}, 0, 1.3f, 0.9f, {150, 30, 20, 255}, {{"ممنوع", 74, WHITE}, {"الدخول", 74, WHITE}}, 0.8f);
    // السور والبوابة
    wall({8, 0, 66}, {21.5f, 3.0f, 66.5f}, M_CONCRETE);
    wall({26.5f, 0, 66}, {40, 3.0f, 66.5f}, M_CONCRETE);
    wall({8, 0, 45}, {8.5f, 3.0f, 66}, M_CONCRETE);
    wall({39.5f, 0, 45}, {40, 3.0f, 66}, M_CONCRETE);
    for (float x : {21.4f, 26.6f}) mass({x - 0.35f, 0, 65.8f}, {x + 0.35f, 3.6f, 66.5f}, M_CONCRETE_ROUGH);
    for (int k = 0; k <= 32; k++) if (k < 15 || k > 18) at(Y, M_RUST).cylinder({21.8f + k * 0.1375f, 0.1f, 66.2f}, {21.8f + k * 0.1375f, 3.1f, 66.2f}, 0.016f, 0.016f, 6);
    for (float y : {0.25f, 1.7f, 2.95f}) at(Y, M_RUST).box({24, y, 66.2f}, {4.5f, 0.06f, 0.05f}, 0.005f);
    for (float h : {3.12f, 3.27f, 3.42f}) for (float x : {8.25f, 39.75f}) at(Y, M_RUST).cylinder({x, h, 45}, {x, h, 66}, 0.008f, 0.008f, 5);
    // عمود إنارة، وأشياء متروكة
    at(Y, M_RUST_PLATE).cylinder({20.4f, 0, 56.5f}, {20.4f, 5.6f, 56.5f}, 0.09f, 0.06f, 14);
    at(Y, M_RUST_PLATE).tube({{20.4f, 5.5f, 56.5f}, {20.8f, 5.85f, 56.5f}, {21.7f, 5.9f, 56.5f}}, 0.04f, 10);
    at(Y, M_METAL2).box({21.9f, 5.86f, 56.5f}, {0.62f, 0.12f, 0.26f}, 0.03f);
    {
        Geo bulb;
        bulb.box({21.9f, 5.785f, 56.5f}, {0.46f, 0.03f, 0.18f}, 0.01f);
        const int id = lamp({21.9f, 5.7f, 56.5f}, {0.16f, -1, 0}, old, 150, 13, 58, 0.2f, Flicker::Buzz, false);
        fixture(bulb, old * 22, id, Y);
    }
    lamp({33, 19, 63}, {-0.36f, -0.72f, -0.66f}, moon, 760, 40, 48, 0.6f, Flicker::Steady, false, true, 20);
    prop("wooden_crate_01", 18.6f, 46.2f, 14);
    prop("wooden_crate_02", 17.2f, 46.0f, -8);
    prop("Barrel_01", 28.6f, 45.9f, 0);
    prop("Barrel_02", 29.4f, 46.5f, 40);
    prop("barrel_03", 15.4f, 52.5f, 0);
    prop("old_military_crate", 32.0f, 47.0f, 24, 1.2f);
    prop("hand_truck", 31.0f, 45.6f, 200);
    prop("trashbag", 20.3f, 46.0f, 60);
    prop("trashbag", 19.8f, 46.6f, 190);
    prop("metal_trash_can", 27.6f, 45.7f, 0);
    prop("propane_tank", 34.6f, 46.0f, 90);
}

void Builder::finish() {
    for (auto& [key, g] : extra) {
        if (g.i.empty()) continue;
        World::Chunk c;
        for (Vertex& v : g.v) if (v.color.g == 255) v.color = {255, 60, 0, 0};
        c.mesh.upload(g);
        c.room = key.first;
        c.mat = key.second;
        w.chunks_.push_back(c);
    }
}

bool World::load(const std::string& assetDir, ArabicText& text, Renderer& r, int which) {
    assets = assetDir;
    renderer_ = &r;
    map = which;
    r.resetTiles();
    Builder b{*this, text, r, {}};
    b.materials();
    if (map) {
        b.wing = 0;
        wing_ = map;
        b.bookCovers();
        b.wingRooms(map);
        buildGeometry();
        b.wingContent(map);
        b.finish();
        buildDoors();
        computePvs();
        bakeLight(r);
        finishTextures();
        return rooms.size() > 5;
    }
    b.rooms();
    b.wing = 2;
    b.archiveRooms();
    b.wing = 1;
    b.home();             // آخر غرفة، حتى لا تتغير أرقام غيرها في الحفظ
    buildGeometry();
    b.wing = 1;
    b.lights();
    b.dressing();
    b.words();
    b.yard();
    b.wing = 2;
    b.archiveLights();
    b.archiveDressing();
    b.archiveWords();
    b.wing = 1;
    b.homeDressing();
    b.finish();
    buildDoors();
    shareTiles(r);
    computePvs();
    bakeLight(r);
    finishTextures();
    return rooms.size() > 10;
}

// تصميم الجناح الخامس: الفطريات. مخبز وقاعة رطبة وقبو ابتلعها الغزل الفطري.
#include "Builder.h"
#include "Specimens.h"

void Builder::rooms5() {
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_WORN_PLASTER, {0.62f, 0.48f, 0.32f});
    copy(M_GREEN2, M_PANEL, {0.40f, 0.22f, 0.10f});
    copy(M_BOX, M_WORN_PLASTER, {0.95f, 0.26f, 0.09f});
    copy(M_BOX2, M_SOIL, {0.62f, 0.44f, 0.30f});
    copy(M_RUG, M_WHITE_TILE, {0.86f, 0.76f, 0.58f});
    w.mats[M_BOX].rough = 0.32f;
    w.mats[M_BOX].rim = 0.3f;
    const Skin damp = {M_CONC_BROKEN, M_MUSEUM, M_CONCRETE, M_GREEN2, 1.3f, Surface::Concrete, {0.40f, 0.30f, 0.20f}};
    const Skin bake = {M_CHECK, M_RUG, M_WORN_PLASTER, M_GREEN2, 1.1f, Surface::Tile, {0.56f, 0.46f, 0.32f}};
    const Skin cave = {M_SOIL, M_CONCRETE_ROUGH, M_CONCRETE_ROUGH, M_BOX2, 1.8f, Surface::Soil, {0.30f, 0.22f, 0.14f}};
    const Skin lab = {M_TILE, M_WHITE_TILE, M_CEILTILE, M_BLUEPAINT, 1.1f, Surface::Tile, {0.62f, 0.64f, 0.62f}};
    const Skin root = {M_SOIL, M_BOX2, M_SOIL, -1, 0, Surface::Soil, {0.26f, 0.18f, 0.12f}};
    const Skin garden = {M_FLOOR_TILE, M_CONCRETE, M_CORRUGATED, M_GREENRUST, 1.0f, Surface::Tile, {0.44f, 0.46f, 0.36f}};
    const Skin cellar = {M_CONC_FLOOR, M_FACTORY, M_PLANKS, M_RUST, 1.2f, Surface::Concrete, {0.32f, 0.24f, 0.16f}};

    area("start5", "المدخل الرطب", 4, 4, 16, 16, 0, 4.0f, damp, Safe, 0.5f, 0.8f);
    area("bakery5", "المخبز المهجور", 16.5f, 4, 36, 20, 0, 4.2f, bake, Safe, 0.4f, 0.9f);
    area("grow5", "قاعة الفطر العملاق", 36.5f, 4, 74, 34, 0, 10.0f, cave, Roam, 1.2f, 2.2f);
    area("lab5", "مختبر البنسلين", 74.5f, 4, 94, 20, 0, 3.8f, lab, Safe, 0.4f, 0.4f);
    area("root5", "نفق الجذور", 74.5f, 20.5f, 94, 44, 0, 2.9f, root, Roam, 0.5f, 1.6f);
    area("lichen5", "حديقة الأشنات", 50, 34.5f, 74, 52, 0, 6.0f, garden, Safe, 0.6f, 0.6f);
    area("office5", "أرشيف الصيانة", 36.5f, 40, 49.5f, 52, 0, 3.0f, damp, Safe, 0.3f, 0.7f);
    area("store5", "قبو التخمير", 16.5f, 34, 36, 56, 0, 3.8f, cellar, Roam, 0.8f, 1.6f);
    area("quiz5", "غرفة التقويم الخامسة", 16.5f, 20.5f, 36, 33.5f, 0, 3.6f, lab, Safe, 0.3f, 0.4f);
    area("run5", "ممر الهروب", 10.5f, 20.5f, 16, 66, 0, 3.8f, cellar, Arena, 0.9f, 1.8f);
    area("gate6", "قاعة البوابة السادسة", 16.5f, 56.5f, 36, 66, 0, 6.4f, damp, Safe, 1.0f, 1.2f);

    gap("start5", 16, 9, 16.5f, 11, 2.4f, M_METAL);
    gap("bakery5", 36, 11, 36.5f, 13.5f, 2.8f, M_METAL);
    gap("lab5", 74, 10, 74.5f, 12, 2.5f, M_METAL);
    gap("lab5", 84, 20, 86, 20.5f, 2.4f, M_METAL);
    gap("lichen5", 74, 40, 74.5f, 42, 2.4f, M_METAL);
    gap("office5", 49.5f, 45, 50, 46.5f, 2.2f, M_METAL);
    gap("office5", 36, 46, 36.5f, 48, 2.3f, M_METAL);
    gap("quiz5", 24, 33.5f, 26, 34, 2.4f, M_METAL);
    gap("quiz5", 16, 26, 16.5f, 28, 2.4f, M_METAL);
    gap("gate6", 16, 60, 16.5f, 62.5f, 2.7f, M_METAL);
    gap("gate6", 36, 59.5f, 36.5f, 63, 3.3f, M_METAL);

    // هوة الغزل: أرض لا تحمل أحدًا، وفي وسطها جزيرة
    each(48, 4, 60, 25, [&](Cell& c, float, float) { c.floor = -4; c.surface = Surface::Soil; });
    each(52.5f, 12, 55.5f, 15.5f, [&](Cell& c, float, float) { c.floor = 0; });

    door("oak5", DoorType::Oak, 16.25f, 10, 90, 2, 2.4f, "start5", true, 0.6f);
    door("strips5", DoorType::Strips, 36.25f, 12.25f, 90, 2.5f, 2.8f, "bakery5", true, 0.5f);
    door("petal5", DoorType::Petal, 74.25f, 11, 90, 2, 2.5f, "lab5", true, 0.4f);
    door("silk5", DoorType::Silk, 85, 20.25f, 0, 2, 2.4f, "lab5", true, 0.5f);
    door("rings5", DoorType::Rings, 74.25f, 41, 90, 2, 2.4f, "lichen5", true, 0.4f);
    door("office5d", DoorType::Office, 49.75f, 45.75f, 90, 1.5f, 2.2f, "office5", true, 0.8f);
    door("iron5", DoorType::Iron, 36.25f, 47, 90, 2, 2.3f, "office5", true, 0.5f);
    door("frost5", DoorType::Frost, 25, 33.75f, 0, 2, 2.4f, "quiz5", true, 0.5f);
    door("air5", DoorType::Airlock, 16.25f, 27, 90, 2, 2.4f, "quiz5", true, 0.7f);
    door("slab5", DoorType::Slab, 16.25f, 61.25f, 90, 2.5f, 2.7f, "gate6", true, 1.6f);
    door("blast6", DoorType::Blast, 36.25f, 61.25f, 90, 3.5f, 3.3f, "gate6", true, 0.3f);
}

void Builder::content5() {
    addSpecimens(w);
    addFungi(w);
    const Vector3 warm = {1.0f, 0.66f, 0.32f}, amber = {1.0f, 0.50f, 0.14f}, white = {0.92f, 0.96f, 1.0f}, red = {1.0f, 0.10f, 0.05f}, sun = {1.0f, 0.90f, 0.66f}, ghost = {0.45f, 0.95f, 0.70f};
    const Color cream = {236, 222, 190, 255}, brown = {66, 34, 16, 255}, redc = {130, 28, 22, 255};

    // ---------------- المدخل
    spawn("start5", 6.0f, 10, 90);
    hanging(9.6f, 7.6f, 1.2f, 80, warm, Flicker::Steady, false, 11, 72);
    hanging(12.8f, 13.4f, 1.0f, 60, warm, Flicker::Buzz, false, 10, 70);
    savePoint("save1", 5.0f, 15.0f, 140);
    title({15.94f, 3.1f, 10}, 270, 4.4f, 0.8f, "الجناح 5   الفطريات", brown, cream, {1.0f, 0.7f, 0.4f});
    station("f5_what", "مملكة الفطريات", 11.4f, 6.4f, 0, "mushroom", 1.5f, M_GREEN2, M_BRASS);
    station("f5_yeast", "الخميرة", 11.4f, 13.8f, 180, "u_yeast", 1.3f, M_GREEN2, M_BRASS);
    idea({8.0f, 1.95f, 4.06f}, 0, 4.0f, 1.9f, "الفطريات مخلوقات *حقيقية النوى* و*غير ذاتية التغذي*، معظمها رمي يحلل المخلوقات الميتة.");
    mycelium({4.05f, 1.6f, 6.6f}, 90, 3.6f, 2.8f, 3);
    mycelium({8.0f, 0.015f, 9.8f}, -1, 4.0f, 3.4f, 4);
    for (int k = 0; k < 6; k++) mushroom(4.8f + (k * 5 % 9) * 0.30f, 5.0f + k * 0.35f, 0, 0.22f + 0.08f * (k % 3), 0.13f + 0.04f * (k % 2), M_BOX, 10 + k);
    for (int k = 0; k < 4; k++) bracket({15.94f, 0.7f + k * 0.55f, 5.4f + (k % 2) * 0.7f}, 270, 0.28f, k, M_BOX);
    locker(4.4f, 13.2f, 90, "start5");
    overhead(4, 4, 16, 16, 3);
    stain(Leak, {4.0f, 2.4f, 11.0f}, 90, 2.4f, 3.2f, 0.8f, 2);
    w.drips.push_back({7.4f, 3.9f, 12.4f});

    // ---------------- المخبز
    spawn("bakery5", 18.4f, 10, 90);
    for (float x : {21.0f, 27.0f, 33.0f}) hanging(x, 9.4f, 1.3f, 85, warm, x > 30 ? Flicker::Buzz : Flicker::Steady, false, 11, 72);
    hanging(24.0f, 16.4f, 1.3f, 75, warm, Flicker::Steady, false, 11, 72);
    // أفران حجرية بفوهات جمر
    for (float x : {19.6f, 23.2f}) {
        block({x - 1.5f, 0, 4.0f}, {x + 1.5f, 2.5f, 5.3f}, M_CONC_BROKEN, 0.05f);
        block({x - 1.62f, 2.5f, 4.0f}, {x + 1.62f, 2.68f, 5.4f}, M_CONCRETE, 0.03f);
        block({x - 0.62f, 2.6f, 4.0f}, {x + 0.62f, 4.2f, 4.8f}, M_CONC_BROKEN, 0.03f, false);
        Geo mouth, arch;
        const int n = 16;
        for (int i = 0; i < n; i++) {
            const float a = PI * i / n, b = PI * (i + 1) / n;
            mouth.quad({x - cosf(a) * 0.62f, 1.0f, 5.312f}, {x - cosf(b) * 0.62f, 1.0f, 5.312f}, {x - cosf(b) * 0.62f, 1.0f + sinf(b) * 0.55f, 5.312f}, {x - cosf(a) * 0.62f, 1.0f + sinf(a) * 0.55f, 5.312f}, {1, 1});
            arch.box({x - cosf((a + b) / 2) * 0.71f, 1.0f + sinf((a + b) / 2) * 0.64f, 5.34f}, {0.15f, 0.15f, 0.12f}, 0.02f);
        }
        const int id = lamp({x, 1.25f, 5.6f}, {0, 0.1f, 1}, {1.0f, 0.36f, 0.08f}, 16, 6, 80, 0.4f, Flicker::Pulse, false, false, 60);
        fixture(mouth, {1.5f, 0.34f, 0.05f}, id, w.roomAt({x, 1, 7}));
        at({x, 1, 6}, M_CONCRETE).add(arch, MatrixIdentity());
        block({x - 0.8f, 0.88f, 5.3f}, {x + 0.8f, 0.98f, 5.62f}, M_METAL, 0.01f, false);
    }
    station("f5_wall", "الكايتين والخيوط", 20.4f, 12.6f, 90, "u_hypha", 1.3f, M_WOODPANEL, M_BRASS);
    station("f5_cross", "الحواجز", 20.4f, 17.6f, 180, "u_hypha", 1.3f, M_WOODPANEL, M_BRASS);
    station("f5_food", "كيف تأكل؟", 25.6f, 18.0f, 180, "u_trap", 1.4f, M_WOODPANEL, M_BRASS);
    station("f5_repro", "التبرعم والتجزؤ", 30.4f, 18.0f, 180, "u_yeast", 1.3f, M_WOODPANEL, M_BRASS);
    station("f5_spore", "الأبواغ", 34.2f, 16.4f, 270, "u_puff", 1.4f, M_WOODPANEL, M_BRASS);
    screen("mush", {28.2f, 2.15f, 4.08f}, 0, 4.4f, 2.5f, 1408, 800);
    screen("mold", {33.2f, 2.15f, 4.08f}, 0, 4.4f, 2.5f, 1408, 800);
    bench(23.6f, 11.4f, 31.4f, 12.8f, M_WOOD, M_WOOD, 0.86f);
    for (int k = 0; k < 9; k++) prop("u_bread", 24.2f + k * 0.82f, 12.0f + (k % 2) * 0.35f, k * 47, 1.0f + 0.15f * (k % 3), false, 0.87f);
    prop("worn_metal_rack", 17.4f, 15.6f, 90);
    for (int k = 0; k < 3; k++) prop("wooden_crate_01", 17.6f, 18.4f - k * 0.05f, k * 20, 0.8f, k == 0, k * 0.52f);
    mycelium({31.0f, 1.8f, 19.94f}, 180, 5.0f, 3.4f, 21);
    mycelium({27.0f, 0.015f, 14.6f}, -1, 5.4f, 3.6f, 22);
    for (int k = 0; k < 9; k++) mushroom(28.4f + (k * 7 % 11) * 0.36f, 19.2f - (k % 3) * 0.3f, 0, 0.18f + 0.09f * (k % 4), 0.12f + 0.035f * (k % 3), M_BOX, 30 + k);
    savePoint("save2", 35.2f, 19.0f, 230);
    title({35.94f, 3.2f, 12.25f}, 270, 3.2f, 0.5f, "قاعة الفطر العملاق", redc, cream, {0.8f, 0.4f, 0.4f});
    idea({17.0f - 0.44f, 2.0f, 13.0f}, 90, 3.0f, 1.8f, "الفطريات *تهضم الطعام أولًا ثم تمتصه* عبر جدرانها الخلوية.");
    overhead(16.5f, 4, 36, 20, 5);

    // ---------------- قاعة الفطر العملاق
    {
        const struct { float x, z, h, r; Vector3 g; float p; } big[] = {
            {42.0f, 7.0f, 5.2f, 2.8f, amber, 60}, {44.6f, 19.0f, 6.6f, 3.4f, ghost, 80}, {40.0f, 28.6f, 4.0f, 2.2f, amber, 46}, {53.6f, 29.8f, 5.6f, 2.8f, amber, 70},
            {64.0f, 29.6f, 4.4f, 2.4f, ghost, 60}, {70.4f, 23.6f, 6.4f, 3.2f, amber, 80}, {63.6f, 14.8f, 5.0f, 2.4f, ghost, 60}, {69.4f, 6.8f, 4.6f, 2.4f, amber, 54}};
        for (int k = 0; k < 8; k++) mushroom(big[k].x, big[k].z, 0, big[k].h, big[k].r, k % 3 == 1 ? M_GREEN2 : M_BOX, 100 + k, big[k].g, big[k].p);
        for (int k = 0; k < 26; k++) { const float a = k * 2.4f, q = 1.2f + 0.5f * (k % 4); const auto& b = big[k % 8]; const float x = b.x + cosf(a) * q, z = b.z + sinf(a) * q; if (w.cell(x, z).floor > -1) mushroom(x, z, 0, 0.3f + 0.16f * (k % 4), 0.18f + 0.05f * (k % 3), M_BOX, 140 + k); }
        for (auto [x, z] : std::vector<Vector2>{{40.0f, 12.0f}, {54.0f, 13.8f}, {66.0f, 10.0f}, {46.0f, 24.0f}, {68.0f, 29.0f}, {57.0f, 27.6f}}) hanging(x, z, 2.4f, 210, x > 50 && x < 60 ? sun : warm, z > 26 ? Flicker::Buzz : Flicker::Steady, x > 60, 17, 72);
        // قبعات يُقفز عليها إلى الجزيرة
        mushroom(50.25f, 13.7f, -4, 3.98f, 0.98f, M_BOX, 180, amber, 24, true);
        mushroom(57.75f, 13.7f, -4, 3.98f, 0.98f, M_BOX, 181, amber, 24, true);
        for (int k = 0; k < 9; k++) mushroom(49.4f + (k * 5 % 10), 5.6f + k * 2.1f, -4, 1.0f + 0.4f * (k % 4), 0.7f + 0.12f * (k % 3), k % 2 ? M_BOX : M_GREEN2, 190 + k, k % 2 ? ghost : amber, k % 3 ? 0.0f : 16);
        for (int k = 0; k < 4; k++) mycelium({54.0f, -2.0f, k % 2 ? 24.94f : 4.06f}, k % 2 ? 180 : 0, 8, 3.4f, 210 + k);
    }
    mycelium({54.0f, 0.02f, 13.8f}, -1, 2.6f, 3.0f, 215);
    for (float z : {9.0f, 20.0f, 30.0f}) { mycelium({36.56f, 3.2f, z}, 90, 6.0f, 6.0f, 220 + (int)z); mycelium({73.94f, 3.2f, z - 2}, 270, 6.0f, 6.0f, 240 + (int)z); }
    for (int k = 0; k < 10; k++) bracket({44.0f + k * 2.9f, 1.2f + (k * 3 % 5) * 0.7f, 33.94f}, 180, 0.55f, 260 + k, k % 2 ? M_BOX : M_GREEN2);
    const struct { const char* k; Vector3 p; float yaw; } fans[] = {{"fanA", {54.0f, 1.25f, 12.92f}, 0}, {"fanB", {48.0f, 1.35f, 33.88f}, 180}, {"fanC", {73.88f, 1.35f, 15.6f}, 270}};
    block({53.5f, 0, 12.5f}, {54.5f, 1.8f, 12.8f}, M_BLUEMETAL, 0.03f);
    for (int k = 0; k < 3; k++) {
        spot(fans[k].k, fans[k].p, fans[k].yaw);
        const Vector3 n = {sinf(fans[k].yaw * DEG2RAD), 0, cosf(fans[k].yaw * DEG2RAD)}, c = k ? fans[k].p + Vector3{0, 2.3f, 0} : Vector3{54, 3.0f, 12.9f};
        Geo ring, blades;
        ring.torus(0.95f, 0.10f, 10, 36);
        for (int b = 0; b < 6; b++) { const float a = b * PI / 3; blades.quad({cosf(a) * 0.12f, sinf(a) * 0.12f, 0.06f}, {cosf(a + 0.1f) * 0.86f, sinf(a + 0.1f) * 0.86f, 0.10f}, {cosf(a + 0.62f) * 0.86f, sinf(a + 0.62f) * 0.86f, -0.04f}, {cosf(a + 0.9f) * 0.12f, sinf(a + 0.9f) * 0.12f, 0}, {1, 1}); }
        blades.sphere({0, 0, 0.05f}, 0.15f, 14, 10);
        const Matrix m = trs(c, fans[k].yaw * DEG2RAD);
        at(c + n * 0.3f, M_RUST_PLATE).add(ring, MatrixMultiply(MatrixRotateX(PI / 2), m));
        at(c + n * 0.3f, M_METAL2).add(blades, m);
        if (!k) for (float s : {-0.45f, 0.45f}) block({54 + s - 0.05f, 1.8f, 12.6f}, {54 + s + 0.05f, 2.4f, 12.7f}, M_BLUEMETAL, 0.01f, false);
    }
    const Color dust = {214, 150, 70, 255};
    for (const Vector3 c : {Vector3{45.0f, 1.2f, 27.4f}, {56.4f, 1.2f, 27.6f}, {67.0f, 1.2f, 19.0f}}) w.clouds.push_back({c, 1.7f, dust, "petal5"});
    caged({74.0f, 3.2f, 8.4f}, {-1, 0, 0}, red, 16, 8, Flicker::Pulse, false);
    title({73.94f, 2.9f, 11}, 270, 2.8f, 0.45f, "مختبر البنسلين", {30, 60, 80, 255}, cream, {0.5f, 0.7f, 0.8f});
    locker(37.0f, 24.0f, 90, "grow5");
    locker(73.6f, 30.4f, 270, "grow5");
    w.lairs = {{66.0f, 0, 26.0f}, {40.0f, 0, 22.6f}, {78.0f, 0, 40.6f}, {20.0f, 0, 38.0f}, {33.0f, 0, 53.0f}};
    stain(Claws, {74.0f, 2.0f, 28.0f}, 270, 1.8f, 2.6f, 0.95f, 5);

    // ---------------- مختبر البنسلين
    spawn("lab5", 76.4f, 11, 90);
    for (float x : {79.0f, 85.0f, 91.0f}) for (float z : {8.0f, 15.6f}) fluoro(x, z, true, 30, x > 90 && z > 10 ? Flicker::Buzz : Flicker::Steady, false, white);
    station("d5_chytrid", "اللزجة المختلطة", 78.6f, 6.2f, 0, "u_chytrid", 1.3f, M_WHITE, M_CHROME);
    station("d5_zygo", "الاقترانية", 82.8f, 6.2f, 0, "u_bread", 1.4f, M_WHITE, M_CHROME);
    station("d5_sac", "الكيسية", 87.0f, 6.2f, 0, "u_cup", 1.4f, M_WHITE, M_CHROME);
    station("d5_club", "الدعامية", 91.4f, 6.8f, 270, "u_club", 1.4f, M_WHITE, M_CHROME);
    station("d5_other", "الناقصة والدواء", 91.8f, 12.0f, 270, "u_pen", 1.2f, M_WHITE, M_CHROME);
    bench(79.4f, 15.4f, 84.4f, 16.2f);
    spot("sortTable", {81.9f, 0.86f, 15.8f}, 0);
    const char* names[4] = {"لزجة مختلطة", "اقترانية", "كيسية", "دعامية"};
    for (int k = 0; k < 4; k++) {
        const float x = 78.0f + k * 2.6f, z = 11.4f;
        Geo dish;
        dish.lathe({{0.30f, 0}, {0.32f, 0.70f}, {0.42f, 0.78f}, {0.42f, 0.84f}, {0.38f, 0.84f}, {0.36f, 0.79f}, {0, 0.78f}}, 36);
        at({x, 1, z}, M_CHROME).add(dish, MatrixTranslate(x, 0, z));
        w.addSolid({{x - 0.3f, 0, z - 0.3f}, {x + 0.3f, 0.78f, z + 0.3f}}, false, true, true);
        spot(("bin" + std::to_string(k)).c_str(), {x, 0.79f, z}, 0);
        for (float s : {-0.7f, 0.7f}) at({x, 1, z}, M_PAINTMETAL).cylinder({x + s, 0, z - 0.5f}, {x + s, 1.9f, z - 0.5f}, 0.018f, 0.018f, 8);
        title({x, 1.72f, z - 0.48f}, 0, 1.5f, 0.42f, names[k], {24, 62, 78, 255}, cream, {0.5f, 0.7f, 0.8f});
    }
    keypadBox("pad5", {86.8f, 1.42f, 19.97f}, 180);
    title({85, 2.75f, 19.95f}, 180, 2.4f, 0.42f, "نفق الجذور", redc, cream, {0.8f, 0.4f, 0.4f});
    idea({79.6f, 2.1f, 19.94f}, 180, 3.8f, 1.8f, "تصنف الفطريات إلى *أربع شعب رئيسة* بناءً على تركيبها وطرائق تكاثرها.");
    savePoint("save3", 93.0f, 18.8f, 220);
    prop("industrial_microscope", 84.0f, 15.8f, 0, 1, false, 0.86f);
    prop("medical_box", 93.4f, 15.0f, 270);
    tank(75.4f, 18.8f, 0.55f, 2.8f, ghost, 14, 3);
    overhead(74.5f, 4, 94, 20, 6);

    // ---------------- نفق الجذور
    block({74.5f, 0, 28.0f}, {88.0f, 2.9f, 28.6f}, M_BOX2, 0.12f);
    block({80.0f, 0, 36.0f}, {94.0f, 2.9f, 36.6f}, M_BOX2, 0.12f);
    roots({{87.8f, 1.6f, 27.6f}, {89.6f, 1.38f, 28.3f}, {92.0f, 1.42f, 28.4f}, {94.2f, 1.7f, 28.2f}}, 0.24f, 1);      // ينحني تحته
    w.addSolid({{88.0f, 1.10f, 28.0f}, {94, 2.9f, 28.7f}}, false, true);
    for (float x : {88.8f, 90.6f, 92.6f}) roots({{x, 1.5f, 28.4f}, {x + 0.1f, 2.2f, 28.3f}, {x - 0.1f, 3.0f, 28.5f}}, 0.16f, (int)(x * 3));
    roots({{74.3f, 0.35f, 36.4f}, {76.4f, 0.24f, 36.2f}, {78.4f, 0.28f, 36.5f}, {80.2f, 0.4f, 36.3f}}, 0.26f, 2);        // ينط فوقه
    w.addSolid({{74.5f, 0, 36.1f}, {80, 0.50f, 36.4f}}, false, true, true);
    for (int k = 0; k < 11; k++) { const float x = 75.6f + (k * 7 % 18), z = k % 2 ? 20.9f : 43.6f; roots({{x, 2.95f, z}, {x + 0.3f, 1.8f, z + (k % 2 ? 0.1f : -0.1f)}, {x - 0.3f, 0.7f, z}, {x + 0.2f, -0.1f, z + (k % 2 ? 0.4f : -0.4f)}}, 0.13f + 0.03f * (k % 3), 20 + k); }
    for (int k = 0; k < 6; k++) roots({{76.0f + k * 3, 2.85f, 21}, {77.0f + k * 3, 2.7f, 26}, {75.6f + k * 3, 2.8f, 33}, {76.6f + k * 3, 2.75f, 43.6f}}, 0.14f, 40 + k);
    for (auto [x, z] : std::vector<Vector2>{{79.0f, 24.4f}, {90.6f, 32.4f}, {78.0f, 33.0f}, {86.6f, 40.6f}}) { mycelium({x, 0.02f, z}, -1, 4.2f, 3.4f, (int)(x + z)); mushroom(x + 1.6f, z + 1.2f, 0, 0.7f, 0.42f, M_GREEN2, (int)(x * z), ghost, 9); }
    mycelium({80.0f, 1.5f, 28.64f}, 0, 6, 2.6f, 71);
    mycelium({86.0f, 1.5f, 35.94f}, 180, 6, 2.6f, 72);
    caged({94.0f, 2.2f, 24.0f}, {-1, 0, 0}, amber, 60, 11, Flicker::Buzz, true);
    caged({94.0f, 2.2f, 40.0f}, {-1, 0, 0}, warm, 50, 11, Flicker::Steady, true);
    caged({74.5f, 2.2f, 32.0f}, {1, 0, 0}, amber, 60, 11, Flicker::Buzz, true);
    title({74.56f, 2.62f, 41}, 90, 2.2f, 0.36f, "حديقة الأشنات", brown, cream, {0.8f, 0.7f, 0.5f});
    locker(93.6f, 42.0f, 270, "root5");
    w.clouds.push_back({{84.4f, 1.2f, 32.2f}, 1.4f, dust, "blast6"});

    // ---------------- حديقة الأشنات
    spawn("lichen5", 72.2f, 41, 270);
    lamp({62.0f, 5.9f, 43.0f}, {-0.12f, -1, 0.06f}, sun, 700, 13, 56, 0.4f, Flicker::Steady, false, true, 18);
    hanging(62.0f, 36.6f, 2.0f, 70, sun, Flicker::Steady, false, 11, 72);
    hanging(54.0f, 47.0f, 2.2f, 80, warm, Flicker::Steady, false, 12, 72);
    {   // فتحة السقف التي يدخل منها الضوء
        Geo sky;
        sky.quad({60.4f, 5.96f, 41.4f}, {63.6f, 5.96f, 41.4f}, {63.6f, 5.96f, 44.6f}, {60.4f, 5.96f, 44.6f}, {1, 1});
        fixture(sky, sun * 2.2f, (int)w.lampLogic.size() - 1, w.findRoom("lichen5"));
        for (float s : {-1.0f, 0.0f, 1.0f}) { block({62 + s * 1.6f - 0.05f, 5.86f, 41.4f}, {62 + s * 1.6f + 0.05f, 5.98f, 44.6f}, M_PAINTMETAL, 0.01f, false); block({60.4f, 5.86f, 43 + s * 1.6f - 0.05f}, {63.6f, 5.98f, 43 + s * 1.6f + 0.05f}, M_PAINTMETAL, 0.01f, false); }
    }
    hanging(54.0f, 38.4f, 2.2f, 90, warm, Flicker::Steady, false, 12, 72);
    hanging(69.0f, 48.6f, 2.2f, 90, warm, Flicker::Steady, false, 12, 72);
    station("l5_lichen", "الأشنات", 66.4f, 38.0f, 0, "u_lichen", 1.4f, M_GREENRUST, M_BRASS);
    station("l5_bio", "المؤشر الحيوي", 57.6f, 38.0f, 0, "u_lichen", 1.4f, M_GREENRUST, M_BRASS);
    station("l5_myco", "الفطريات الجذرية", 57.0f, 48.6f, 180, "u_root", 1.2f, M_GREENRUST, M_BRASS);
    station("l5_harm", "نافعة وضارة", 65.6f, 49.0f, 180, "u_wheat", 1.2f, M_GREENRUST, M_BRASS);
    for (int k = 0; k < 11; k++) { const float a = k * 2.4f, q = 1.0f + 0.16f * k; prop(k % 2 ? "moon_rock_02" : "u_lichen", 62 + cosf(a) * q, 43 + sinf(a) * q * 0.8f, k * 50, k % 2 ? 1.0f : 2.4f, false); }
    for (int k = 0; k < 7; k++) prop(k % 2 ? "fern_02" : "u_lichen", 51.0f + (k * 5 % 22), k % 2 ? 51.2f : 35.4f, k * 63, 1.8f, false);
    bench(51.0f, 51.0f, 53.6f, 51.9f, M_WOOD, M_WOOD);
    thing("key5", "magnifying_glass_01", 52.3f, 0.87f, 51.35f, 40, 1.3f);
    idea({50.06f, 2.3f, 40.0f}, 90, 3.8f, 1.9f, "تمثل *الأشنات* و*الفطريات الجذرية* علاقات تكافلية مهمة بين الفطريات والمخلوقات الأخرى.");
    title({50.05f, 2.65f, 45.75f}, 90, 2.0f, 0.38f, "أرشيف الصيانة", brown, cream, {0.8f, 0.6f, 0.4f});
    savePoint("save4", 73.0f, 51.0f, 220);
    for (int k = 0; k < 5; k++) mycelium({53.0f + k * 4.6f, 2.0f, k % 2 ? 51.94f : 34.56f}, k % 2 ? 180 : 0, 4.0f, 3.4f, 300 + k);

    // ---------------- أرشيف الصيانة
    spawn("office5", 48.0f, 45.75f, 270);
    hanging(43.0f, 45.6f, 0.7f, 60, warm, Flicker::Buzz, false, 10, 72);
    bench(41.2f, 44.8f, 45.2f, 45.8f, M_WOOD, M_WOOD, 0.8f);
    paper("s5_lock", "clipboard", 42.2f, 0.81f, 45.3f, 10);
    paper("s5_book", "binder_notebook", 44.2f, 0.81f, 45.3f, 340);
    prop("desk_lamp_arm_01", 43.2f, 45.1f, 0, 1, false, 0.8f);
    prop("SchoolChair_01", 43.2f, 46.8f, 180);
    for (int k = 0; k < 7; k++) prop(k % 3 ? "worn_metal_rack" : "wooden_bookshelf_worn", 38.0f + k * 1.6f, 40.45f, 0);
    prop("worn_metal_rack", 48.4f, 51.5f, 180);
    prop("wall_clock", 43.0f, 51.95f, 180, 1.4f, false, 2.1f);
    title({36.56f, 2.6f, 47}, 90, 2.0f, 0.36f, "قبو التخمير", redc, cream, {0.7f, 0.4f, 0.4f});
    clutter(36.5f, 40, 49.5f, 52, 51, 4);

    // ---------------- قبو التخمير
    for (float z : {38.0f, 44.4f, 50.8f}) for (float x : {19.6f, 24.0f, 28.4f, 32.4f}) {   // براميل خشبية نائمة
        if (x < 26 && x > 22 && z < 40) continue;
        Geo b, hoop;
        const float r = 0.95f;
        std::vector<Vector2> pr = {{0, -1.0f}, {r * 0.82f, -1.0f}};
        for (int i = 0; i <= 8; i++) { const float t = i / 8.0f * 2 - 1; pr.push_back({r * (1 - 0.18f * t * t), t * 1.04f}); }
        pr.push_back({r * 0.82f, 1.0f});
        pr.push_back({0, 1.0f});
        b.lathe(pr, 28);
        for (float y : {-0.8f, -0.35f, 0.35f, 0.8f}) { Geo t; t.torus(r * (1 - 0.18f * y * y) + 0.01f, 0.022f, 6, 32); hoop.add(t, MatrixTranslate(0, y, 0)); }
        const Matrix m = MatrixMultiply(MatrixRotateX(PI / 2), MatrixTranslate(x, r + 0.16f, z));
        at({x, 1, z}, M_WOOD).add(b, m);
        at({x, 1, z}, M_RUST_PLATE).add(hoop, m);
        for (float s : {-0.6f, 0.6f}) block({x - 0.8f, 0, z + s - 0.1f}, {x + 0.8f, 0.34f, z + s + 0.1f}, M_WOOD, 0.02f, false);
        w.addSolid({{x - 0.9f, 0, z - 1.0f}, {x + 0.9f, 2.05f, z + 1.0f}}, true, true);
    }
    caged({26.0f, 3.0f, 56.0f}, {0, 0, -1}, warm, 80, 13, Flicker::Buzz, true);
    caged({16.5f, 3.0f, 41.4f}, {1, 0, 0}, warm, 80, 13, Flicker::Buzz, true);
    caged({26.8f, 2.9f, 34.0f}, {0, 0, 1}, red, 16, 8, Flicker::Pulse, false);
    spot("volt5A", {23.0f, 1.45f, 34.06f}, 0);
    spot("volt5B", {29.6f, 1.45f, 34.06f}, 0);
    title({25, 2.75f, 34.05f}, 0, 2.8f, 0.45f, "غرفة التقويم الخامسة", brown, cream, {0.8f, 0.6f, 0.4f});
    mycelium({35.94f, 1.8f, 41.4f}, 270, 5, 3.2f, 401);
    mycelium({26.2f, 0.02f, 47.6f}, -1, 6, 4.4f, 402);
    for (int k = 0; k < 12; k++) mushroom(17.4f + (k * 7 % 18), k % 2 ? 55.2f : 41.2f + (k % 5) * 0.2f, 0, 0.3f + 0.12f * (k % 3), 0.18f + 0.04f * (k % 3), M_BOX, 410 + k, k % 4 ? Vector3{} : amber, k % 4 ? 0.0f : 7);
    locker(35.6f, 53.6f, 270, "store5");
    locker(17.0f, 47.6f, 90, "store5");
    w.drips.push_back({22.0f, 3.7f, 47.4f});
    // آثار من اختبأوا هنا: سبعة أكواب وبطانيات
    for (int k = 0; k < 3; k++) prop("wooden_crate_02", 33.8f - k * 0.9f, 55.2f, k * 31, 0.8f, k == 0);
    prop("Lantern_01", 33.8f, 55.1f, 40, 1, false, 0.62f);

    // ---------------- التقويم
    spawn("quiz5", 25, 31.8f, 0);
    fluoro(22.0f, 27.0f, false, 32, Flicker::Steady, false, white);
    fluoro(30.6f, 27.0f, false, 32, Flicker::Steady, false, white);
    quizDesk(34.8f, 27, 270, {25, 0, 36.4f});
    title({35.95f, 2.7f, 27}, 270, 4.2f, 0.7f, "تقويم الفصل الخامس", brown, cream, {0.8f, 0.6f, 0.4f});
    prop("wall_clock", 21.0f, 20.55f, 0, 1.4f, false, 2.5f);
    savePoint("save5", 17.6f, 32.4f, 140);
    title({16.56f, 2.75f, 27}, 90, 2.2f, 0.4f, "ممر الهروب", redc, cream, {0.8f, 0.4f, 0.4f});
    tank(35.0f, 21.6f, 0.5f, 2.8f, amber, 10, 8);

    // ---------------- ممر الهروب
    w.marks["burst5"] = {13.2f, 0, 22.6f};
    for (float z = 25; z < 65; z += 7.5f) caged({10.5f, 2.9f, z}, {1, 0, 0}, red, 70, 11, Flicker::Pulse, false);
    roots({{10.3f, 1.7f, 38.0f}, {12.4f, 1.40f, 38.2f}, {14.4f, 1.42f, 38.0f}, {16.2f, 1.7f, 38.2f}}, 0.24f, 61);
    w.addSolid({{10.5f, 1.10f, 37.8f}, {16, 3.8f, 38.4f}}, false, true);
    for (float x : {11.2f, 13.0f, 15.0f}) roots({{x, 1.5f, 38.1f}, {x + 0.15f, 2.6f, 38.0f}, {x, 3.9f, 38.2f}}, 0.17f, (int)(x * 7));
    roots({{10.3f, 0.35f, 45.3f}, {12.4f, 0.24f, 45.2f}, {14.4f, 0.26f, 45.3f}, {16.2f, 0.4f, 45.2f}}, 0.26f, 62);
    w.addSolid({{10.5f, 0, 45.1f}, {16, 0.50f, 45.4f}}, false, true, true);
    block({10.5f, 0, 51.4f}, {13.4f, 1.9f, 52.4f}, M_WOOD, 0.03f);
    block({13.6f, 0, 55.6f}, {16.0f, 1.9f, 56.6f}, M_WOOD, 0.03f);
    for (int k = 0; k < 6; k++) mycelium({k % 2 ? 15.94f : 10.56f, 1.8f, 24.5f + k * 6.6f}, k % 2 ? 270 : 90, 4.4f, 3.2f, 500 + k);
    w.steam.push_back({11.0f, 0.3f, 42.0f});
    title({15.94f, 3.1f, 58.6f}, 270, 2.0f, 0.4f, "المخرج", {20, 80, 40, 255}, cream, {0.4f, 1.2f, 0.6f});

    // ---------------- البوابة السادسة
    spawn("gate6", 18.6f, 61.25f, 90);
    lamp({33.0f, 6.0f, 61.25f}, {0.28f, -1, 0}, {1.0f, 0.80f, 0.50f}, 330, 13, 40, 0.3f, Flicker::Steady, false, true, 14);
    hanging(23.0f, 61.0f, 2.4f, 110, warm, Flicker::Buzz, false, 12, 72);
    title({35.94f, 4.7f, 61.25f}, 270, 5.4f, 0.9f, "الجناح 6   الحيوانات", {40, 56, 70, 255}, cream, {0.8f, 1.0f, 1.2f});
    spot("palm5", {35.94f, 1.35f, 58.0f}, 270);
    mushroom(20.0f, 64.6f, 0, 3.6f, 1.7f, M_BOX, 600, amber, 40);
    mushroom(29.0f, 57.9f, 0, 2.6f, 1.2f, M_GREEN2, 601, ghost, 30);
    mycelium({26.0f, 0.02f, 61.2f}, -1, 6, 4.6f, 602);
    mycelium({26.0f, 2.6f, 65.94f}, 180, 7, 4.8f, 603);
    overhead(16.5f, 56.5f, 36, 66, 7);


    // أثاث الغرف الواسعة
    furnish(4, 4, 16, 16, Depot, 501, 1.2f);
    furnish(16.5f, 4, 36, 20, Depot, 502, 1.6f);
    furnish(74.5f, 4, 94, 20, Lab, 503, 1.6f);
    furnish(36.5f, 40, 49.5f, 52, Office, 504, 0.8f);
    furnish(16.5f, 20.5f, 36, 33.5f, Office, 505, 2.0f);
    pupils(20.4f, 23.2f, 31.6f, 32.0f, 90, 506);
    furnish(16.5f, 56.5f, 36, 66, Depot, 507, 1.0f);

    const std::pair<Vector3, Vector3> views[] = {{{38.6f, 0.05f, 12.2f}, {54, 1.6f, 14}}, {{34.4f, 0.05f, 14.6f}, {22, 1.2f, 6}}, {{53.6f, 0.05f, 13.8f}, {66, 2.4f, 20}}, {{92.4f, 0.05f, 25.6f}, {90.6f, 1.2f, 29}}, {{71.0f, 0.05f, 47.4f}, {60, 1.8f, 41}}, {{34.4f, 0.05f, 47.6f}, {22, 1.2f, 44}}, {{13.2f, 0.05f, 29.4f}, {13.2f, 1.4f, 40}}, {{18.4f, 0.05f, 63}, {34, 2.4f, 60.6f}}};
    for (int k = 0; k < 8; k++) { w.marks["view" + std::to_string(k + 1)] = views[k].first; w.marks["view" + std::to_string(k + 1) + "@"] = views[k].second; }
}

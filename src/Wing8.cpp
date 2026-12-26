// تصميم الجناح الثامن والأخير: المفصليات. خلية عسل وحرير وكهرمان، ثم ممر العزل وغرفة التحكم والعنبر وبوابة الفجر.
#include "Builder.h"
#include "Specimens.h"

void Builder::rooms8() {
    auto copy = [&](int to, int from, Vector3 tint) { w.mats[to] = w.mats[from]; w.mats[to].tint = tint; };
    copy(M_MUSEUM, M_PLASTER, {0.86f, 0.78f, 0.62f});
    copy(M_GREEN2, M_PANEL, {0.20f, 0.12f, 0.07f});
    copy(M_BOX, M_CONCRETE_ROUGH, {0.70f, 0.56f, 0.42f});
    copy(M_BOX2, M_METAL2, {0.86f, 0.52f, 0.18f});
    copy(M_RUG, M_RUBBER, {0.30f, 0.14f, 0.05f});
    const Skin amber = {M_CHECK, M_MUSEUM, M_PLASTER, M_GREEN2, 1.2f, Surface::Tile, {0.60f, 0.46f, 0.28f}};
    const Skin lab = {M_TILE, M_WHITE_TILE, M_CEILTILE, M_GREEN2, 1.2f, Surface::Tile, {0.60f, 0.56f, 0.48f}};
    const Skin silk = {M_CONC_BROKEN, M_BOX, M_CONCRETE_ROUGH, M_RUST, 0.7f, Surface::Concrete, {0.30f, 0.27f, 0.23f}};
    const Skin comb = {M_CHECK, M_BOX, M_CORRUGATED, M_BOX2, 0.9f, Surface::Metal, {0.46f, 0.32f, 0.16f}};
    const Skin hut = {M_WOOD, M_PLANKS, M_PLANKS, M_WOOD, 0.8f, Surface::Wood, {0.34f, 0.26f, 0.18f}};
    const Skin iso = {M_CONC_FLOOR, M_PAINTMETAL, M_CORRUGATED, M_RUST_PLATE, 1.1f, Surface::Metal, {0.36f, 0.34f, 0.32f}};
    const Skin control = {M_LINO, M_PANEL, M_CEILTILE, M_WOODPANEL, 1.1f, Surface::Tile, {0.40f, 0.42f, 0.40f}};
    const Skin ward = {M_CONC_FLOOR, M_CONCRETE, M_CORRUGATED, M_RUST_PLATE, 1.5f, Surface::Concrete, {0.34f, 0.33f, 0.31f}};
    const Skin way = {M_CONC_FLOOR, M_PLASTER, M_PLASTER, M_CONCRETE, 1.0f, Surface::Concrete, {0.50f, 0.46f, 0.40f}};

    area("start8", "مدخل الخلية", 84, 50, 98, 65, 0, 3.8f, comb, Safe, 0.6f, 0.8f);
    area("body8", "قاعة الهيكل الخارجي", 64, 48, 83.5f, 66, 0, 6.6f, amber, Safe, 1.0f, 0.6f);
    area("breath8", "مختبر الأجهزة", 64, 28, 83.5f, 47.5f, 0, 3.6f, lab, Safe, 0.4f, 0.3f);
    area("web8", "قبو الحرير", 84, 10, 98, 49.5f, 0, 4.4f, silk, Roam, 0.9f, 2.0f);
    area("crust8", "قاعة المجموعات", 62, 6, 83.5f, 27.5f, 0, 5.4f, amber, Safe, 0.8f, 0.6f);
    area("hive8", "الخلية الكبيرة", 34, 6, 61.5f, 34, 0, 8.4f, comb, Roam, 1.2f, 1.2f);
    area("store8", "مخزن الأستاذ", 20.5f, 6, 33.5f, 16.5f, 0, 2.8f, hut, Safe, 0.2f, 0.7f);
    area("quiz8", "غرفة التقويم الثامنة", 20.5f, 17, 33.5f, 30, 0, 3.6f, lab, Safe, 0.3f, 0.3f);
    area("run8", "ممر العزل", 4, 14, 20, 46, 0, 3.8f, iso, Arena, 0.9f, 1.8f);
    area("lock8", "فاصل العزل", 4, 46.5f, 15.5f, 60, 0, 3.4f, iso, Safe, 0.5f, 0.4f);
    area("control8", "غرفة التحكم", 16, 46.5f, 31.5f, 61, 0, 3.4f, control, Safe, 0.3f, 0.5f);
    area("arena8", "عنبر العزل", 32, 35, 56, 62, 0, 9.0f, ward, Arena, 1.4f, 1.4f);
    area("nook8", "غرفة الممر", 56.5f, 34.5f, 63.5f, 37, 0, 3.0f, way, Safe, 0.3f, 0.3f);
    area("exit8", "ممر الفجر", 56.5f, 37.5f, 63.5f, 55, 0, 4.4f, way, Safe, 0.9f, 0.8f);
    area("out8", "باب المصنع", 56.5f, 55.5f, 63.5f, 66.5f, 0, 9.5f, way, Safe, 1.0f, 1.0f);

    gap("body8", 83.5f, 57, 84, 59, 2.4f, M_METAL);
    gap("breath8", 72, 47.5f, 74.5f, 48, 2.5f, M_METAL);
    gap("web8", 83.5f, 37, 84, 39, 2.4f, M_METAL);
    gap("crust8", 83.5f, 14, 84, 16, 2.4f, M_METAL);
    gap("hive8", 61.5f, 12.5f, 62, 15.5f, 3.0f, M_METAL);
    gap("store8", 33.5f, 10, 34, 12, 2.3f, M_METAL);
    gap("quiz8", 33.5f, 24, 34, 26, 2.4f, M_METAL);
    gap("run8", 20, 20, 20.5f, 22, 2.4f, M_METAL);
    gap("lock8", 7, 46, 10, 46.5f, 2.8f, M_METAL);
    gap("control8", 15.5f, 52, 16, 53.5f, 2.2f, M_METAL);
    gap("arena8", 31.5f, 58.5f, 32, 60.5f, 2.4f, M_METAL);
    gap("control8", 31.5f, 47.5f, 32, 57.5f, 2.6f, M_METAL);
    gap("exit8", 56, 43, 56.5f, 46, 3.0f, M_METAL);
    gap("exit8", 59, 37, 61, 37.5f, 2.3f, M_METAL);
    gap("out8", 58, 55, 62, 55.5f, 3.8f, M_METAL);

    each(40, 6, 56, 34, [&](Cell& c, float, float) { c.floor = -4; });

    door("hex8", DoorType::Hex, 83.75f, 58, 90, 2, 2.4f, "body8", true, 0.5f);
    door("iris8", DoorType::Iris, 73.25f, 47.75f, 0, 2.5f, 2.5f, "breath8", true, 0.5f);
    door("silk8", DoorType::Silk, 83.75f, 38, 90, 2, 2.4f, "web8", true, 0.5f);
    door("white8", DoorType::White, 83.75f, 15, 90, 2, 2.4f, "crust8", true, 0.6f);
    door("rings8", DoorType::Rings, 61.75f, 14, 90, 3, 3.0f, "hive8", true, 0.5f);
    door("vault8", DoorType::Vault, 33.75f, 11, 90, 2, 2.3f, "store8", true, 0.5f);
    door("keypad8", DoorType::Keypad, 33.75f, 25, 90, 2, 2.4f, "quiz8", true, 0.6f);
    door("vent8", DoorType::Shutter, 20.25f, 21, 90, 2, 2.4f, "run8", true, 0.6f);
    door("blast8", DoorType::Blast, 8.5f, 46.25f, 0, 3, 2.8f, "lock8", true, 0.9f);
    door("ctrl8", DoorType::Office, 15.75f, 52.75f, 90, 1.5f, 2.2f, "control8", true, 0.5f);
    door("arena8d", DoorType::Steel, 31.75f, 59.5f, 90, 2, 2.4f, "arena8", true, 0.7f);
    door("seal8d", DoorType::Grid, 56.25f, 44.5f, 90, 3, 3.0f, "exit8", false, 0.7f);
    door("side8", DoorType::Iron, 60, 37.25f, 0, 2, 2.3f, "exit8", true, 0.6f);
    door("dawn8", DoorType::Round, 60, 55.25f, 0, 4, 3.8f, "out8", true, 0.16f);
}

void Builder::content8() {
    addSpecimens(w);
    addAnimals(w);
    addArthropods(w);
    const Vector3 cool = {0.84f, 0.90f, 1.0f}, honey = {1.0f, 0.58f, 0.18f}, warm = {1.0f, 0.68f, 0.38f}, red = {1.0f, 0.10f, 0.05f}, pale = {0.80f, 0.86f, 1.0f}, dawn = {1.0f, 0.70f, 0.42f};
    const Color cream = {244, 232, 208, 255}, brown = {74, 42, 14, 255}, redc = {130, 28, 22, 255};
    const Vector3 gold = {1.0f, 0.75f, 0.35f};
    // خلايا سداسية بارزة على جدار، بعضها مملوء عسلًا مضيئًا
    auto cells = [&](Vector3 c, float yaw, int cols, int rows, float r, float power, int seed) {
        Geo wax, full;
        const float dx = r * 1.732f, dy = r * 1.5f;
        for (int j = 0; j < rows; j++) for (int i = 0; i < cols; i++) {
            if ((i * 7 + j * 13 + seed) % 9 == 0 && (i == 0 || j == 0 || i == cols - 1 || j == rows - 1)) continue;
            const float x = (i - (cols - 1) / 2.0f + (j & 1) * 0.5f) * dx, y = (j - (rows - 1) / 2.0f) * dy;
            std::vector<Vector3> p;
            for (int k = 0; k <= 6; k++) { const float a = (k + 0.5f) * PI / 3; p.push_back({x + cosf(a) * r * 0.97f, y + sinf(a) * r * 0.97f, 0.06f}); }
            for (int k = 0; k < 6; k++) { wax.cylinder(p[k], p[k + 1], r * 0.13f, r * 0.13f, 6); }
            if ((i * 5 + j * 3 + seed) % 4 == 0) for (int k = 0; k < 6; k++) { const Vector3 o = {x, y, 0.035f}; full.quad(o, p[k] - Vector3{0, 0, 0.025f}, p[k + 1] - Vector3{0, 0, 0.025f}, o, {1, 1}); }
        }
        const Matrix m = trs(c, yaw * DEG2RAD);
        const Vector3 n = {sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD)}, in = c + n * 0.4f;
        Geo a, b;
        a.add(wax, m);
        b.add(full, m);
        at(in, M_BRASS).add(a, MatrixIdentity());
        const int id = lamp(c + n * 0.5f, n, honey, power, 8, 84, 0.6f, seed % 3 ? Flicker::Steady : Flicker::Pulse, false, false, 60);
        fixture(b, {0.95f, 0.36f, 0.04f}, id, std::max(0, w.roomAt(in)));
        w.fixtures_.back().mat.tint = {0.5f, 0.2f, 0.03f};
    };
    // شبكة عنكبوت: خيوط من المركز وحلقات بينها
    auto web = [&](Vector3 c, float yaw, float pitch, float r, int seed) {
        Geo g, q;
        std::vector<float> ang, len;
        for (int k = 0; k < 14; k++) { ang.push_back(k * 2 * PI / 14 + 0.10f * sinf(k * 5.0f + seed)); len.push_back(r * (0.86f + 0.20f * sinf(k * 3.1f + seed))); }
        auto pt = [&](int k, float t) { k %= 14; return Vector3{cosf(ang[k]) * len[k] * t, sinf(ang[k]) * len[k] * t, 0.05f * r * t * t}; };
        for (int k = 0; k < 14; k++) g.cylinder({0, 0, 0}, pt(k, 1), 0.0042f, 0.0042f, 4);
        for (int j = 2; j < 15; j++) for (int k = 0; k < 14; k++) { const Vector3 a = pt(k, j / 15.0f), b = pt(k + 1, j / 15.0f), m = (a + b) * 0.49f; g.cylinder(a, m, 0.0030f, 0.0030f, 4); g.cylinder(m, b, 0.0030f, 0.0030f, 4); }
        q.add(g, MatrixMultiply(MatrixRotateX(pitch), trs(c, yaw * DEG2RAD)));
        at(c, M_BONE).add(q, MatrixIdentity());
    };
    auto cocoon = [&](float x, float z, float y, float s, int seed) {
        Geo g;
        g.lathe({{0, -s}, {s * 0.22f, -s * 0.86f}, {s * 0.36f, -s * 0.40f}, {s * 0.38f, s * 0.05f}, {s * 0.28f, s * 0.55f}, {s * 0.08f, s * 0.92f}, {0, s}}, 20);
        for (int k = 0; k < 16; k++) { std::vector<Vector3> p; for (int i = 0; i <= 14; i++) { const float t = i / 14.0f, a = t * 5 + k * 1.3f + seed, rr = s * 0.40f * sqrtf(std::max(0.0f, 1 - powf(2 * t - 1, 2))) + 0.004f; p.push_back({cosf(a) * rr, -s + 2 * s * t, sinf(a) * rr}); } g.tube(p, 0.005f, 4); }
        g.cylinder({0, s * 0.9f, 0}, {0, w.cell(x, z).ceil - y, 0}, 0.012f, 0.012f, 6);
        at({x, 1, z}, M_BONE).add(g, MatrixTranslate(x, y, z));
    };

    // ---------------- المدخل
    spawn("start8", 95.6f, 58, 270);
    hanging(94.0f, 56.0f, 0.9f, 70, honey, Flicker::Buzz, false, 11, 72);
    hanging(87.6f, 60.6f, 0.9f, 80, honey, Flicker::Steady, false, 11, 72);
    prop("portable_generator", 91.6f, 63.6f, 180, 1.25f);
    spot("gen8", {91.6f, 1.0f, 63.0f}, 180);
    lamp({91.6f, 2.2f, 62.6f}, {0, -1, 0.3f}, gold, 30, 5, 70, 0.1f, Flicker::Pulse, false, false, 40);
    cells({84.08f, 2.0f, 54.0f}, 90, 6, 6, 0.24f, 30, 3);
    cells({91.0f, 2.0f, 50.08f}, 0, 12, 7, 0.26f, 44, 4);
    title({84.06f, 3.10f, 58}, 90, 4.6f, 0.72f, "الجناح 8   المفصليات", brown, cream, {1.2f, 0.8f, 0.4f});
    idea({97.94f, 1.95f, 61.4f}, 270, 3.8f, 1.9f, "للمفصليات *تكيفات* ساعدت على تنوعها، وعيشها في *جماعات*، ومقاومتها للظروف البيئية بصورة ناجحة.");
    savePoint("save1", 97.0f, 51.4f, 310);
    stain(Claws, {97.96f, 2.0f, 55.0f}, 270, 2.2f, 2.6f, 1.0f, 61);
    overhead(84, 50, 98, 65, 3);
    floorStain({90, 0, 58}, 4, 0.8f, 4);

    // ---------------- قاعة الهيكل الخارجي: قشرة الوحش القديمة في الوسط
    spawn("body8", 81.6f, 58, 270);
    for (float x : {68.6f, 79.0f}) for (float z : {52.4f, 61.8f}) hanging(x, z, 1.9f, 130, warm, Flicker::Steady, false, 14, 74);
    block({70.8f, 0, 54.0f}, {77.0f, 0.36f, 60.0f}, M_WOODPANEL, 0.05f);
    prop("x_husk", 73.9f, 57.0f, 60, 1.0f, false, 0.36f);
    w.addSolid({{71.8f, 0.3f, 55.0f}, {76.0f, 1.7f, 59.0f}}, true, true);
    lamp({73.9f, 5.9f, 57.0f}, {0, -1, 0}, gold, 260, 9, 40, 0.4f, Flicker::Steady, false, true, 18);
    station("b8_traits", "خصائص المفصليات", 80.4f, 63.8f, 180, "x_mantis", 1.3f, M_WOODPANEL, M_BRASS, 200);
    station("b8_segments", "مناطق الجسم", 73.8f, 63.8f, 180, "x_locust", 1.4f, M_WOODPANEL, M_BRASS, 120);
    station("b8_exo", "الهيكل الخارجي", 67.2f, 62.4f, 180, "x_lobster", 1.5f, M_WOODPANEL, M_BRASS, 150);
    station("b8_molt", "الانسلاخ", 66.0f, 57.0f, 90, "x_molt", 1.5f, M_WOODPANEL, M_BRASS, 40);
    screen("molt", {68.0f, 2.3f, 48.08f}, 0, 4.6f, 2.6f, 1408, 800);
    idea({79.4f, 2.3f, 48.06f}, 0, 4.2f, 2.0f, "للمفصليات *أجسام مقسمة* و*هيكل خارجي* صلب و*زوائد مفصلية*.");
    title({73.25f, 3.15f, 48.06f}, 0, 2.6f, 0.44f, "مختبر الأجهزة", brown, cream, gold);
    for (float x : {66.0f, 81.6f}) pillar(x, 51.4f, 0.32f, M_MUSEUM, M_BRASS);
    savePoint("save2", 82.6f, 64.9f, 220);
    cells({64.08f, 3.6f, 53.0f}, 90, 7, 5, 0.34f, 36, 8);

    // ---------------- مختبر الأجهزة
    spawn("breath8", 73.25f, 45.6f, 0);
    for (float z : {43.6f, 37.6f, 31.6f}) for (float x : {69.4f, 78.4f}) fluoro(x, z, true, 32, x > 75 && z < 33 ? Flicker::Buzz : Flicker::Steady, false, cool);
    station("b8_mouth", "التغذي والفقيم", 66.0f, 43.6f, 90, "x_head", 1.2f, M_WHITE, M_CHROME, 60);
    station("b8_breath", "التنفس", 66.0f, 37.6f, 90, "x_lung", 1.3f, M_WHITE, M_CHROME, 0);
    station("b8_circ", "الدوران والإخراج", 66.6f, 31.0f, 45, "x_bee", 1.4f, M_WHITE, M_CHROME, 30);
    station("b8_sense", "الإحساس", 72.6f, 29.8f, 0, "x_head", 1.4f, M_WHITE, M_CHROME, 0);
    station("b8_move", "الحركة والتكاثر", 78.6f, 29.8f, 0, "x_joint", 1.3f, M_WHITE, M_CHROME, 50);
    bench(72.0f, 36.6f, 77.0f, 37.6f);
    for (int k = 0; k < 3; k++) prop(k % 2 ? "industrial_microscope" : "vintage_microscope", 73.0f + k * 1.6f, 37.1f, k * 40, 1, false, 0.86f);
    {   // صمامات الهواء على الجدار الشرقي، وأنابيب تتفرع كالقصبات
        const char* names[3] = {"القصيبات", "الثغر التنفسي", "القصبة الهوائية"};
        const char* keys[3] = {"airC", "airA", "airB"};
        for (int k = 0; k < 3; k++) {
            const float z = 41.6f + k * 1.9f;
            spot(keys[k], {83.38f, 1.35f, z}, 270);
            title({83.44f, 2.25f, z}, 270, 1.6f, 0.42f, names[k], brown, cream, {0.7f, 0.5f, 0.3f});
        }
        pipe({{83.2f, 3.0f, 47.4f}, {83.2f, 3.0f, 42.0f}, {83.2f, 3.0f, 39.6f}}, 0.17f, M_CHROME, 1.3f);
        for (float z : {41.6f, 43.5f, 45.4f}) pipe({{83.2f, 2.9f, z}, {83.2f, 2.7f, z}, {83.3f, 2.5f, z}}, 0.07f, M_CHROME, 9);
    }
    title({83.44f, 2.75f, 38}, 270, 2.2f, 0.42f, "قبو الحرير", redc, cream, {0.7f, 0.4f, 0.4f});
    savePoint("save3", 82.4f, 29.2f, 300);
    tank(65.0f, 34.2f, 0.5f, 2.7f, honey, 14, 7);

    // ---------------- قبو الحرير
    spawn("web8", 85.6f, 38, 90);
    caged({97.9f, 3.0f, 38.0f}, {-1, 0, 0}, pale, 150, 13, Flicker::Buzz, true);
    caged({84.1f, 3.0f, 45.0f}, {1, 0, 0}, pale, 70, 11, Flicker::Pulse, true);
    caged({97.9f, 3.0f, 28.0f}, {-1, 0, 0}, pale, 140, 13, Flicker::Pulse, true);
    caged({84.1f, 3.0f, 20.5f}, {1, 0, 0}, honey, 80, 12, Flicker::Buzz, true);
    hanging(91.0f, 14.6f, 0.9f, 90, warm, Flicker::Steady, false, 12, 74);
    block({84, 0, 42.0f}, {92.6f, 4.2f, 42.8f}, M_BOX, 0.08f);
    block({89.0f, 0, 32.4f}, {98, 4.2f, 33.2f}, M_BOX, 0.08f);
    block({84, 0, 24.4f}, {93.0f, 4.2f, 25.2f}, M_BOX, 0.08f);
    // حزم حرير سميكة: نمر من تحتها
    for (auto [x0, x1, z] : std::vector<std::array<float, 3>>{{92.6f, 98.0f, 42.4f}, {84.0f, 89.0f, 32.8f}}) {
        w.addSolid({{x0, 1.10f, z - 0.3f}, {x1, 4.4f, z + 0.3f}}, false, true);
        for (int k = 0; k < 7; k++) roots({{x0 - 0.1f, 1.42f + k * 0.42f, z}, {mixf(x0, x1, 0.4f), 1.32f + k * 0.44f, z + 0.12f * sinf(k * 2.0f)}, {mixf(x0, x1, 0.7f), 1.36f + k * 0.40f, z - 0.1f}, {x1 + 0.1f, 1.48f + k * 0.42f, z}}, 0.085f, 800 + k, M_BONE);
        web({(x0 + x1) / 2, 2.7f, z + 0.25f}, 0, 0, 1.7f, 5);
    }
    // حزمة واطئة: نقفز فوقها
    w.addSolid({{93.0f, 0, 24.65f}, {98, 0.50f, 24.95f}}, false, true, true);
    for (int k = 0; k < 3; k++) roots({{92.9f, 0.16f + k * 0.13f, 24.8f}, {94.6f, 0.13f + k * 0.13f, 24.86f}, {96.4f, 0.15f + k * 0.13f, 24.74f}, {98.1f, 0.18f + k * 0.13f, 24.8f}}, 0.09f, 820 + k, M_BONE);
    web({97.6f, 2.6f, 47.0f}, 250, 0.1f, 1.7f, 1); web({84.4f, 2.8f, 29.0f}, 80, -0.1f, 1.9f, 2); web({97.6f, 2.4f, 20.0f}, 280, 0.1f, 1.9f, 3); web({91.0f, 4.1f, 37.6f}, 0, 1.45f, 2.6f, 4); web({90.6f, 4.1f, 18.6f}, 30, 1.45f, 2.4f, 6); web({84.5f, 2.6f, 48.7f}, 130, 0, 1.4f, 7);
    cocoon(87.4f, 45.8f, 2.3f, 0.75f, 1); cocoon(95.6f, 36.0f, 2.5f, 0.62f, 2); cocoon(86.4f, 28.6f, 2.2f, 0.85f, 3); cocoon(95.4f, 29.6f, 2.6f, 0.55f, 4); cocoon(95.6f, 17.4f, 2.4f, 0.8f, 5); cocoon(88.0f, 21.4f, 2.7f, 0.6f, 6);
    prop("x_spider", 94.9f, 36.6f, 30, 2.4f, false, 0); prop("x_spider", 88.6f, 29.8f, 210, 3.0f, false, 0); prop("x_spider", 96.8f, 21.8f, 120, 2.0f, false, 0); prop("x_spider", 89.8f, 47.9f, 80, 2.2f, false, 0);
    prop("wooden_crate_02", 86.2f, 47.6f, 20, 1.0f);
    thing("key8", "magnifying_glass_01", 86.2f, 0.82f, 47.6f, 40, 1.3f);
    lamp({86.2f, 1.9f, 47.6f}, {0, -1, 0}, {0.3f, 0.9f, 0.8f}, 90, 5, 80, 0.1f, Flicker::Pulse, false, false, 40);
    locker(97.3f, 40.4f, 270, "web8"); locker(84.7f, 35.0f, 90, "web8"); locker(97.3f, 26.8f, 270, "web8"); locker(84.7f, 12.0f, 90, "web8");
    title({84.06f, 2.75f, 15}, 90, 2.4f, 0.42f, "قاعة المجموعات", brown, cream, gold);
    w.drips.push_back({90.0f, 4.2f, 30.0f});
    w.hums.push_back({"hum_loop", {91, 1, 34}, 0.3f, 16});
    w.lairs = {{95.0f, 0, 45.6f}, {95.6f, 0, 12.0f}, {86.0f, 0, 22.6f}, {58.6f, 0, 31.6f}, {37.0f, 0, 31.6f}};
    floorStain({90.0f, 0, 28.6f}, 6, 0.9f, 9);

    // ---------------- قاعة المجموعات
    spawn("crust8", 81.8f, 15, 270);
    for (float x : {67.0f, 78.0f}) for (float z : {11.4f, 21.8f}) hanging(x, z, 1.4f, 130, warm, Flicker::Steady, false, 14, 74);
    station("d8_groups", "المجموعات", 81.0f, 8.6f, 270, "x_mantis", 1.2f, M_WOODPANEL, M_BRASS, 200);
    station("d8_crust", "القشريات", 76.4f, 8.0f, 0, "x_crab", 1.4f, M_WOODPANEL, M_BRASS, 0);
    station("d8_spider", "العناكب", 71.6f, 8.0f, 0, "x_spider", 1.4f, M_WOODPANEL, M_BRASS, 30);
    station("d8_scorp", "القراد والعقارب", 66.8f, 8.0f, 0, "x_scorp", 1.5f, M_WOODPANEL, M_BRASS, 40);
    station("d8_horse", "حذاء الفرس", 63.8f, 20.4f, 90, "x_horse", 1.3f, M_WOODPANEL, M_BRASS, 60);
    screen("lobster", {67.4f, 2.4f, 27.42f}, 180, 4.8f, 2.7f, 1408, 800);
    bench(73.4f, 21.6f, 79.0f, 22.4f, M_WOOD, M_WOOD);
    spot("sortTable", {76.2f, 0.86f, 22.0f}, 0);
    {
        const char* names[4] = {"قشريات", "عنكبيات", "حشرات", "المئة والألف"};
        for (int k = 0; k < 4; k++) {
            const float x = 72.4f + k * 2.5f, z = 16.6f;
            Geo dish;
            for (int s = 0; s < 6; s++) { const float a = (s + 0.5f) * PI / 3, b = a + PI / 3; dish.cylinder({cosf(a) * 0.46f, 0.80f, sinf(a) * 0.46f}, {cosf(b) * 0.46f, 0.80f, sinf(b) * 0.46f}, 0.045f, 0.045f, 8); }
            dish.cylinder({0, 0, 0}, {0, 0.10f, 0}, 0.40f, 0.36f, 6); dish.cylinder({0, 0.1f, 0}, {0, 0.66f, 0}, 0.16f, 0.16f, 6); dish.cylinder({0, 0.66f, 0}, {0, 0.78f, 0}, 0.24f, 0.46f, 6);
            at({x, 1, z}, M_BRASS).add(dish, MatrixTranslate(x, 0, z));
            w.addSolid({{x - 0.34f, 0, z - 0.34f}, {x + 0.34f, 0.78f, z + 0.34f}}, false, true, true);
            spot(("bin" + std::to_string(k)).c_str(), {x, 0.79f, z}, 0);
            for (float s : {-0.8f, 0.8f}) at({x, 1, z}, M_BRASS).cylinder({x + s, 0, z - 0.6f}, {x + s, 2.0f, z - 0.6f}, 0.02f, 0.02f, 8);
            title({x, 1.8f, z - 0.58f}, 0, 1.7f, 0.44f, names[k], brown, cream, gold);
        }
    }
    idea({78.6f, 2.5f, 27.44f}, 180, 4.2f, 2.0f, "تصنف المفصليات بناءً على *تركيب قطع أجسامها*، وأنواع *الزوائد*، و*أجزاء الفم*.");
    title({62.06f, 3.7f, 14}, 90, 3.4f, 0.55f, "الخلية الكبيرة", redc, cream, {0.8f, 0.4f, 0.4f});
    savePoint("save4", 82.6f, 26.4f, 230);
    cells({62.08f, 2.6f, 8.8f}, 90, 5, 6, 0.32f, 30, 11);

    // ---------------- الخلية الكبيرة: أعمدة سداسية فوق بحيرة عسل
    spawn("hive8", 59.8f, 14, 270);
    {
        Geo lake;
        lake.quad({40, -3.55f, 34}, {56, -3.55f, 34}, {56, -3.55f, 6}, {40, -3.55f, 6}, {1, 1});
        const int id = lamp({48, 0.4f, 13}, {0, -1, 0}, honey, 120, 12, 86, 1.0f, Flicker::Pulse, false, false, 60);
        fixture(lake, {0.42f, 0.13f, 0.010f}, id, w.findRoom("hive8"));
        w.fixtures_.back().mat.rough = 0.06f;
        w.fixtures_.back().mat.tint = {0.5f, 0.2f, 0.03f};
        lamp({48, -2.6f, 16}, {0, 1, 0}, honey, 260, 14, 88, 1.0f, Flicker::Pulse, false, false, 60);
        lamp({48, -2.6f, 27}, {0, 1, 0}, honey, 240, 14, 88, 1.0f, Flicker::Steady, false, false, 60);
    }
    auto column = [&](float x, float z, float top, bool step) {
        const float r = step ? 1.12f : 0.9f;
        Geo g, rim;
        g.cylinder({x, -4, z}, {x, top - 0.02f, z}, r * 1.05f, r, 6);
        for (int k = 0; k < 6; k++) { const float a = k * PI / 3, b = a + PI / 3; rim.cylinder({x + cosf(a) * r * 0.97f, top - 0.03f, z + sinf(a) * r * 0.97f}, {x + cosf(b) * r * 0.97f, top - 0.03f, z + sinf(b) * r * 0.97f}, 0.05f, 0.05f, 8); }
        at({x, 1, z}, M_BOX).add(g, MatrixIdentity());
        at({x, 1, z}, step ? M_YELLOW : M_BOX2).add(rim, MatrixIdentity());
        if (step) w.addSolid({{x - 0.98f, -4, z - 0.98f}, {x + 0.98f, top, z + 0.98f}}, true, true);
    };
    for (auto [x, z, y] : std::vector<Vector3>{{53.4f, 14.0f, 0}, {49.8f, 14.8f, 0}, {46.2f, 15.4f, 0}, {42.6f, 14.6f, 0}}) column(x, z, y, true);
    for (auto [x, z, y] : std::vector<Vector3>{{51.0f, 8.4f, -1.6f}, {46.6f, 8.6f, 0.9f}, {43.0f, 7.8f, -0.9f}, {53.4f, 21.6f, -1.3f}, {49.4f, 22.4f, -2.2f}, {44.0f, 21.8f, -1.7f}, {46.0f, 25.6f, 1.6f}, {52.0f, 27.6f, 0.8f}, {43.0f, 30.4f, 2.6f}, {48.6f, 31.6f, -1.0f}, {54.0f, 31.6f, 2.2f}}) column(x, z, y, false);
    for (int k = 0; k < 3; k++) cells({40.0f + k * 8.0f, 3.6f, 6.08f}, 0, 11, 9, 0.38f, 46, 14 + k);
    for (int k = 0; k < 3; k++) cells({40.0f + k * 8.0f, 3.6f, 33.92f}, 180, 11, 9, 0.38f, 46, 18 + k);
    for (float z : {10.6f, 24.0f}) { hanging(58.8f, z, 3.4f, 120, warm, Flicker::Steady, true, 14, 74); hanging(37.0f, z + 1, 3.4f, 120, warm, z > 20 ? Flicker::Buzz : Flicker::Steady, true, 14, 74); }
    for (auto [z0, z1] : std::vector<Vector2>{{6.2f, 12.6f}, {15.4f, 33.8f}}) { railing({56.1f, 0, z0}, {56.1f, 0, z1}); railing({39.9f, 0, z0}, {39.9f, 0, z1}); }
    station("i8_insects", "تنوع الحشرات", 58.8f, 8.0f, 0, "x_locust", 1.4f, M_PLANKS, M_BRASS, 60);
    station("i8_adapt", "الأرجل وأجزاء الفم", 60.4f, 21.0f, 270, "x_bee", 1.4f, M_PLANKS, M_BRASS, 120);
    station("i8_wings", "الأجنحة والحواس", 60.4f, 27.0f, 270, "x_wing", 1.4f, M_PLANKS, M_BRASS, 240);
    station("i8_meta", "التحول", 37.0f, 7.8f, 0, "x_meta", 1.4f, M_PLANKS, M_BRASS, 0);
    station("i8_society", "مجتمعات الحشرات", 35.2f, 18.0f, 90, "x_bee", 1.5f, M_PLANKS, M_BRASS, 60);
    station("i8_cent", "ذوات الأرجل", 37.0f, 32.0f, 180, "x_cent", 1.4f, M_PLANKS, M_BRASS, 140);
    prop("x_mill", 38.6f, 31.6f, 20, 3.0f, false, 0);
    screen("meta", {34.08f, 2.4f, 21.4f}, 90, 3.6f, 2.1f, 1408, 800);
    keypadBox("pad8", {34.03f, 1.42f, 13.2f}, 90);
    title({34.06f, 2.75f, 11}, 90, 2.4f, 0.42f, "مخزن", redc, cream, {0.7f, 0.4f, 0.4f});
    spot("volt8A", {57.6f, 1.45f, 33.94f}, 180);
    spot("volt8B", {60.4f, 1.45f, 33.94f}, 180);
    locker(60.8f, 30.6f, 270, "hive8"); locker(34.7f, 29.0f, 90, "hive8"); locker(34.7f, 7.6f, 90, "hive8");
    savePoint("save5", 60.6f, 18.0f, 250);
    title({34.06f, 2.85f, 25}, 90, 2.6f, 0.42f, "غرفة التقويم", brown, cream, gold);
    w.hums.push_back({"hum_loop", {48, 0, 18}, 0.6f, 22});

    // ---------------- مخزن الأستاذ
    spawn("store8", 32.0f, 11, 270);
    hanging(27.0f, 11.0f, 0.5f, 130, warm, Flicker::Buzz, false, 9, 74);
    bench(23.0f, 6.6f, 29.0f, 7.6f, M_WOOD, M_WOOD);
    paper("s8_tally", "binder_notebook", 24.4f, 0.87f, 7.1f, 10);
    paper("s8_plan", "clipboard", 27.6f, 0.87f, 7.1f, 350);
    prop("SchoolChair_01", 26.0f, 8.6f, 170);
    prop("Sofa_01", 22.0f, 14.6f, 90, 0.9f);
    for (int k = 0; k < 4; k++) prop(k % 2 ? "cardboard_box_01" : "plastic_crate_02", 31.8f - k * 0.9f, 15.6f, k * 40, 1.0f);
    prop("Lantern_01", 25.9f, 7.0f, 0, 0.9f, false, 0.87f);
    prop("vintage_radio_transceiver", 28.7f, 7.1f, 340, 0.8f, false, 0.87f);
    {   // علامة لكل ليلة: صفوف خماسية على الجدار
        Geo& g = at({21.0f, 1.5f, 10}, M_BONE);
        for (int k = 0; k < 146; k++) { const float z = 8.0f + (k % 21) * 0.30f, y = 2.35f - (k / 21) * 0.26f; for (int j = 0; j < 4; j++) g.box({20.515f, y, z + j * 0.042f}, {0.012f, 0.17f, 0.010f}, 0.002f); g.cylinder({20.516f, y - 0.07f, z - 0.025f}, {20.516f, y + 0.07f, z + 0.155f}, 0.005f, 0.005f, 5); }
        lamp({22.2f, 2.5f, 11.0f}, {-1, -0.5f, 0}, warm, 110, 7, 75, 0.1f, Flicker::Steady, false, false, 40);
    }

    // ---------------- التقويم
    spawn("quiz8", 31.8f, 25, 270);
    fluoro(24.6f, 23.4f, false, 34, Flicker::Steady, false, cool);
    fluoro(30.0f, 23.4f, false, 34, Flicker::Steady, false, cool);
    quizDesk(27.0f, 18.2f, 0, {17.6f, 0, 16.0f});
    title({27.0f, 2.75f, 17.06f}, 0, 4.2f, 0.7f, "تقويم الفصل الثامن", brown, cream, gold);
    savePoint("save6", 32.6f, 29.0f, 230);
    title({20.56f, 2.75f, 21}, 90, 2.2f, 0.4f, "ممر العزل", redc, cream, {0.7f, 0.4f, 0.4f});
    tank(21.4f, 28.6f, 0.5f, 2.8f, honey, 12, 8);

    // ---------------- ممر العزل
    w.marks["burst8"] = {17.6f, 0, 15.8f};
    for (auto [x, z] : std::vector<Vector2>{{4.1f, 20.0f}, {4.1f, 28.6f}, {4.1f, 41.0f}}) caged({x, 3.0f, z}, {1, 0, 0}, red, 110, 13, Flicker::Pulse, false);
    for (float z : {25.0f, 34.0f, 42.0f}) caged({19.9f, 3.0f, z}, {-1, 0, 0}, red, 110, 13, Flicker::Pulse, false);
    for (auto [x, z] : std::vector<Vector2>{{12.0f, 18.6f}, {12.0f, 29.6f}, {8.6f, 42.0f}}) hanging(x, z, 0.5f, 80, warm, Flicker::Buzz, false, 11, 76);
    block({10.0f, 0, 23.4f}, {20, 3.8f, 24.2f}, M_RUST_PLATE, 0.05f);
    block({4, 0, 34.4f}, {14.0f, 3.8f, 35.2f}, M_RUST_PLATE, 0.05f);
    w.addSolid({{4, 1.10f, 26.6f}, {20, 3.8f, 27.2f}}, false, true);
    pipe({{4, 1.44f, 26.9f}, {12, 1.44f, 26.9f}, {20, 1.44f, 26.9f}}, 0.32f, M_GREENRUST, 1.5f);
    pipe({{4, 2.2f, 26.9f}, {12, 2.2f, 26.9f}, {20, 2.2f, 26.9f}}, 0.40f, M_RUST_PLATE, 1.7f);
    pipe({{4, 3.1f, 26.9f}, {12, 3.1f, 26.9f}, {20, 3.1f, 26.9f}}, 0.45f, M_GREENRUST, 1.9f);
    w.addSolid({{14, 0, 38.1f}, {20, 0.50f, 38.4f}}, false, true, true);
    pipe({{14, 0.25f, 38.25f}, {17, 0.25f, 38.25f}, {20, 0.25f, 38.25f}}, 0.25f, M_RUST_PLATE, 1.5f);
    pillar(14.2f, 38.25f, 0.24f, M_RUST_PLATE);
    title({8.5f, 3.25f, 45.94f}, 180, 2.8f, 0.45f, "باب العزل", {20, 80, 40, 255}, cream, {0.4f, 1.3f, 0.6f});
    stain(Claws, {4.02f, 1.8f, 31.0f}, 90, 2.4f, 2.6f, 1.0f, 63);
    w.steam.push_back({18.8f, 0.3f, 30.0f});

    // ---------------- فاصل العزل
    spawn("lock8", 8.5f, 48.8f, 180);
    fluoro(9.4f, 50.0f, true, 34, Flicker::Steady, false, cool);
    fluoro(9.4f, 56.0f, true, 30, Flicker::Buzz, false, cool);
    title({15.44f, 2.6f, 52.75f}, 270, 2.2f, 0.42f, "غرفة التحكم", {30, 34, 38, 255}, cream, {0.6f, 0.6f, 0.6f});
    savePoint("save7", 5.0f, 58.8f, 140);
    locker(12.6f, 59.3f, 180, "lock8");
    {   // سبع خوذات عمال تُركت عند الباب
        for (int k = 0; k < 7; k++) { Geo h; h.lathe({{0.155f, 0}, {0.150f, 0.012f}, {0.118f, 0.020f}, {0.112f, 0.075f}, {0.075f, 0.118f}, {0.0f, 0.130f}}, 26); at({4.5f, 1, 50.0f + k * 0.9f}, k == 0 ? M_RED : M_YELLOW).add(h, MatrixTranslate(4.42f, 1.12f, 50.0f + k * 0.9f)); }
        block({4.0f, 1.04f, 49.6f}, {4.8f, 1.12f, 55.8f}, M_WOOD, 0.01f);
        lamp({5.8f, 2.4f, 52.7f}, {-1, -0.8f, 0}, warm, 46, 6, 70, 0.2f, Flicker::Steady, false, false, 40);
    }

    // ---------------- غرفة التحكم
    spawn("control8", 17.4f, 52.75f, 90);
    hanging(20.2f, 57.0f, 0.5f, 56, warm, Flicker::Steady, false, 9, 74);
    hanging(26.6f, 50.4f, 0.5f, 44, warm, Flicker::Buzz, false, 9, 74);
    prop("metal_office_desk", 24.0f, 47.5f, 0, 1.1f);
    prop("classic_laptop", 23.4f, 47.5f, 0, 1.0f, false, 0.86f);
    {   // جدار شاشات الكاميرات: كل شاشة على غرفة مررت بها
        Geo frame, glow;
        for (int j = 0; j < 3; j++) for (int i = 0; i < 6; i++) { const float x = 19.6f + i * 1.24f, y = 1.45f + j * 0.62f; frame.box({x, y, 46.62f}, {1.14f, 0.56f, 0.16f}, 0.02f); if ((i * 3 + j * 5) % 7) { glow.box({x, y, 46.705f}, {1.0f, 0.44f, 0.01f}, 0.002f); } }
        at({23, 1.5f, 47.0f}, M_BLACK).add(frame, MatrixIdentity());
        const int id = lamp({22.8f, 2.1f, 47.2f}, {0, -0.15f, 1}, {0.48f, 0.72f, 0.86f}, 60, 9, 84, 0.9f, Flicker::Steady, false, false, 60);
        fixture(glow, {0.10f, 0.20f, 0.22f}, id, w.findRoom("control8"));
        w.fixtures_.back().mat.tint = {0.03f, 0.05f, 0.05f};
        const char* cams[4] = {"كاميرا 9", "العنبر", "الجناح 1", "الخلية"};
        for (int k = 0; k < 4; k++) title({19.6f + ((k * 2 + 1) % 6) * 1.24f, 1.45f + (k % 3) * 0.62f, 46.715f}, 0, 0.9f, 0.34f, cams[k], {12, 26, 30, 255}, {150, 220, 210, 255}, {0.9f, 1.2f, 1.2f});
    }
    bench(17.0f, 58.4f, 21.6f, 59.6f, M_WOOD, M_WOOD);
    paper("s8_tape", "vintage_radio_transceiver", 18.2f, 0.87f, 59.0f, 180, 0.8f);
    paper("s8_draft", "clipboard", 20.4f, 0.87f, 59.0f, 170);
    prop("Sofa_01", 28.6f, 59.6f, 180, 0.9f);
    prop("potted_plant_04", 30.6f, 47.4f, 0, 0.9f);
    prop("wooden_crate_01", 25.6f, 60.2f, 10, 0.8f);
    block({28.6f, 0, 48.6f}, {29.8f, 0.92f, 56.2f}, M_METAL2, 0.03f);                                      // لوحة القفل أمام الزجاج
    for (int k = 0; k < 9; k++) { at({29.2f, 1.2f, 49.4f}, k % 3 ? M_CHROME : M_RED).cylinder({29.2f, 0.92f, 49.2f + k * 0.8f}, {29.2f + 0.08f, 1.10f, 49.2f + k * 0.8f}, 0.022f, 0.030f, 10); glowDot({29.6f, 0.94f, 49.2f + k * 0.8f}, k % 2 ? Vector3{0.3f, 1, 0.5f} : Vector3{1, 0.3f, 0.1f}, 0.2f, 1.2f); }
    {   // زجاج العنبر
        at({31.2f, 1.2f, 52}, -2).box({31.75f, 1.75f, 52.5f}, {0.02f, 1.70f, 10.0f});
        block({31.6f, 0, 47.5f}, {31.9f, 0.90f, 57.5f}, M_PAINTMETAL, 0.02f);
        w.addSolid({{31.7f, 0.9f, 47.5f}, {31.8f, 2.6f, 57.5f}}, false, true);
        for (int k = 0; k <= 4; k++) at({31.2f, 1.2f, 52}, M_BLACK).box({31.75f, 1.75f, 47.55f + k * 2.475f}, {0.10f, 1.70f, 0.08f}, 0.01f);
    }
    title({31.44f, 2.75f, 59.5f}, 270, 2.0f, 0.4f, "عنبر العزل", redc, cream, {0.8f, 0.4f, 0.4f});
    savePoint("save8", 16.8f, 48.0f, 60);
    w.marks["host0"] = {23.6f, 0, 49.4f};       // حيث يقف الأستاذ أولًا، ثم عند لوحة القفل
    w.marks["host1"] = {28.0f, 0, 53.6f};

    // ---------------- العنبر: المعركة الأخيرة
    spawn("arena8", 34.0f, 59.5f, 90);
    w.marks["lair8"] = {46.0f, 0, 38.4f};
    for (auto [x, z] : std::vector<Vector2>{{38.6f, 42.0f}, {49.4f, 42.0f}, {38.6f, 54.6f}, {49.4f, 54.6f}}) hanging(x, z, 3.0f, 190, x < 44 ? cool : warm, z < 45 ? Flicker::Buzz : Flicker::Steady, false, 16, 74);
    lamp({44.0f, 8.4f, 48.4f}, {0, -1, 0}, gold, 340, 13, 44, 0.5f, Flicker::Steady, false, true, 20);
    beacon({44.0f, 8.9f, 37.6f}); beacon({44.0f, 8.9f, 59.4f});
    for (auto [x, z] : std::vector<Vector2>{{39.4f, 44.4f}, {48.6f, 44.4f}, {39.4f, 52.6f}, {48.6f, 52.6f}}) pillar(x, z, 0.62f, M_CONCRETE, M_YELLOW);
    for (int k = 0; k < 6; k++) { const float z = 37.0f + k * 4.2f; at({55.6f, 2, z}, M_RUST).box({55.8f, 4.5f, z}, {0.36f, 9.0f, 0.36f}, 0.02f); at({32.4f, 2, z}, M_RUST).box({32.2f, 6.0f, z}, {0.36f, 6.0f, 0.36f}, 0.02f); }
    for (int k = 0; k < 7; k++) { block({34.0f + k * 1.7f, 0, 35.2f}, {35.2f + k * 1.7f, 0.5f, 36.9f}, M_PAINTMETAL, 0.03f); at({34.6f + k * 1.7f, 0.6f, 36}, M_PAPER).box({34.6f + k * 1.7f, 0.56f, 36.0f}, {1.0f, 0.12f, 1.5f}, 0.04f); }   // سبعة أسرّة
    web({33.4f, 6.4f, 36.4f}, 45, 0.3f, 2.6f, 21); web({54.8f, 6.6f, 36.2f}, 315, 0.3f, 2.8f, 22); web({54.8f, 6.8f, 61.0f}, 225, 0.3f, 2.6f, 23);
    cocoon(53.0f, 39.4f, 5.4f, 1.3f, 9); cocoon(35.4f, 41.0f, 6.0f, 1.0f, 10);
    prop("x_husk", 53.0f, 58.4f, 200, 0.62f, false, 0);
    w.addSolid({{51.9f, 0, 57.0f}, {54.1f, 1.0f, 59.8f}}, false, true);
    stain(Claws, {44.0f, 2.6f, 61.96f}, 180, 3.4f, 3.6f, 1.0f, 64);
    title({55.94f, 3.5f, 44.5f}, 270, 3.0f, 0.5f, "ممر الفجر", {20, 80, 40, 255}, cream, {0.4f, 1.2f, 0.6f});
    floorStain({44, 0, 48}, 9, 0.9f, 31);
    overhead(32, 35, 56, 62, 9);

    // ---------------- ممر الفجر
    spawn("exit8", 58.0f, 44.5f, 90);
    spot("seal8", {56.56f, 1.35f, 47.4f}, 90);
    hanging(60, 41.0f, 0.8f, 90, warm, Flicker::Steady, false, 11, 74);
    hanging(60, 49.6f, 0.8f, 80, warm, Flicker::Steady, false, 11, 74);
    fluoro(60, 35.8f, true, 26, Flicker::Steady, false, cool);
    w.marks["host2"] = {60.0f, 0, 35.8f};
    {   // صور العمال السبعة على الجدار
        const char* who[7] = {"أبي", "ناصر", "خالد", "ماجد", "يوسف", "فهد", "راشد"};
        for (int k = 0; k < 7; k++) {
            const float z = 40.0f + k * 1.95f;
            sign({63.46f, 1.75f, z}, 270, 0.86f, 1.10f, {206, 192, 160, 255}, {{who[k], 78, {40, 32, 26, 255}}}, {0.10f, 0.09f, 0.07f});
            Geo& g = at({63.2f, 1.7f, z}, M_BRASS);
            g.box({63.45f, 2.33f, z}, {0.05f, 0.06f, 0.98f}, 0.01f); g.box({63.45f, 1.17f, z}, {0.05f, 0.06f, 0.98f}, 0.01f);
            for (float s : {-0.46f, 0.46f}) g.box({63.45f, 1.75f, z + s}, {0.05f, 1.2f, 0.06f}, 0.01f);
        }
    }
    title({60, 4.12f, 54.94f}, 180, 3.0f, 0.42f, "المخرج", {20, 80, 40, 255}, cream, {0.4f, 1.2f, 0.6f});
    savePoint("save9", 57.2f, 40.0f, 60);

    // ---------------- باب المصنع: الفجر
    {
        Image img = GenImageColor(1024, 1024, BLACK), n = GenImagePerlinNoise(1024, 1024, 40, 90, 5), f = GenImagePerlinNoise(1024, 1024, 7, 3, 14);
        Color *p = (Color*)img.data, *a = (Color*)n.data, *b = (Color*)f.data;
        for (int y = 0; y < 1024; y++) for (int x = 0; x < 1024; x++) {
            const int i = y * 1024 + x;
            const float v = 1 - y / 1023.0f, u = x / 1023.0f - 0.5f, h = (v - 0.20f) / 0.80f;                  // 0 عند الأفق
            const float far = 0.20f + 0.030f * sinf(u * 9 + 1) + 0.018f * (b[(300 * 1024 + x)].r / 255.0f - 0.5f), near = 0.13f + 0.022f * sinf(u * 17) + 0.02f * (a[(500 * 1024 + x)].r / 255.0f - 0.5f);
            Vector3 c = Vector3Lerp({1.0f, 0.56f, 0.24f}, {0.96f, 0.66f, 0.50f}, sat(h * 3));
            c = Vector3Lerp(c, {0.36f, 0.42f, 0.60f}, smooth(0.20f, 0.95f, h));
            const float sun = sqrtf(u * u + (v - 0.29f) * (v - 0.29f));
            const float cloud = smooth(0.48f, 0.72f, a[(y * 2 % 1024) * 1024 + x].r / 255.0f * 0.6f + b[i].r / 255.0f * 0.4f) * smooth(0.10f, 0.40f, h);
            c = Vector3Lerp(c, Vector3{1.0f, 0.62f, 0.44f} * (0.75f + 0.4f * (1 - sat(sun * 1.6f))), cloud * 0.65f);
            c = c + Vector3{1.0f, 0.72f, 0.36f} * (0.75f * expf(-sun * 9)) + Vector3{1, 0.9f, 0.7f} * smooth(0.052f, 0.044f, sun);
            if (v < far) c = {0.40f, 0.25f, 0.19f};
            if (v < near) c = {0.17f, 0.11f, 0.085f};
            p[i] = {(unsigned char)(sat(c.x) * 255), (unsigned char)(sat(c.y) * 255), (unsigned char)(sat(c.z) * 255), 255};
        }
        UnloadImage(n);
        UnloadImage(f);
        panel(img, {60, 4.7f, 66.44f}, 180, 6.96f, 9.4f, {2.4f, 2.4f, 2.4f}, false, 1.0f, false);
        lamp({60, 5.4f, 65.8f}, {0, -0.32f, -1}, dawn, 520, 34, 50, 0.6f, Flicker::Steady, false, true, 26);
        lamp({60, 3.0f, 65.6f}, {0, 0.1f, -1}, dawn, 90, 14, 84, 1.4f, Flicker::Steady, false, false, 60);
    }
    spawn("out8", 60, 57.4f, 180);
    for (int k = 0; k < 9; k++) prop(k % 3 ? "fern_02" : "moss", 57.0f + (k * 29 % 61) * 0.1f, 64.0f + (k % 3) * 0.7f, k * 50, k % 3 ? 0.8f : 2.4f, false);
    patch(56.5f, 61.5f, 63.5f, 66.5f, Surface::Soil, M_SOIL);

    // ---------------- الأثاث: يملأ الجدران والوسط ويترك الطرق مفتوحة
    auto desk = [&](float x, float z, float yaw, int k) {      // طاولة طالب وكرسيها
        block({x - 0.55f, 0.70f, z - 0.28f}, {x + 0.55f, 0.74f, z + 0.28f}, M_WOOD, 0.01f, false);
        for (float sx : {-0.48f, 0.48f}) for (float sz : {-0.22f, 0.22f}) at({x, 0.5f, z}, M_BLACK).cylinder({x + sx, 0, z + sz}, {x + sx, 0.70f, z + sz}, 0.016f, 0.016f, 8);
        w.addSolid({{x - 0.55f, 0, z - 0.28f}, {x + 0.55f, 0.74f, z + 0.28f}}, false, true, true);
        prop("SchoolChair_01", x + 0.05f, z + 0.62f, yaw + k * 13 % 30);
        if (k % 3 == 0) prop("binder_notebook", x - 0.2f, z, k * 31, 0.9f, false, 0.74f);
        if (k % 4 == 1) prop("clipboard", x + 0.2f, z, k * 47, 0.9f, false, 0.74f);
    };
    auto rail = [&](Vector3 a, Vector3 b) {                    // حبل متحف بين عمودين
        for (Vector3 p : {a, b}) { at(p + Vector3{0, 0.5f, 0}, M_BRASS).cylinder(p, p + Vector3{0, 0.04f, 0}, 0.16f, 0.14f, 20); at(p + Vector3{0, 0.5f, 0}, M_BRASS).cylinder(p, p + Vector3{0, 0.95f, 0}, 0.025f, 0.025f, 12); at(p + Vector3{0, 0.5f, 0}, M_BRASS).sphere(p + Vector3{0, 0.98f, 0}, 0.045f, 14, 10); }
        const Vector3 m = (a + b) * 0.5f;
        roots({a + Vector3{0, 0.90f, 0}, Vector3Lerp(a, m, 0.6f) + Vector3{0, 0.70f, 0}, Vector3Lerp(b, m, 0.6f) + Vector3{0, 0.70f, 0}, b + Vector3{0, 0.90f, 0}}, 0.022f, 7, M_RED);
    };
    // المدخل
    pillar(88.6f, 54.0f, 0.34f, M_BOX, M_BRASS); pillar(88.6f, 62.0f, 0.34f, M_BOX, M_BRASS);
    prop("old_military_crate", 85.4f, 63.8f, 10); prop("wooden_crate_01", 86.9f, 64.1f, 32); prop("Barrel_01", 85.0f, 62.3f, 0); prop("Barrel_02", 88.4f, 64.3f, 70);
    prop("hand_truck", 89.3f, 63.7f, 200); prop("tool_cart", 93.6f, 63.9f, 175); prop("power_box_01", 96.0f, 64.8f, 180, 1, false, 1.2f);
    prop("painted_wooden_bench", 97.4f, 54.4f, 270); prop("cardboard_box_01", 85.0f, 51.0f, 20); prop("cardboard_box_01", 85.8f, 51.3f, 70);
    // قاعة الهيكل الخارجي
    rail({70.2f, 0, 60.7f}, {73.9f, 0, 60.7f}); rail({73.9f, 0, 60.7f}, {77.6f, 0, 60.7f}); rail({77.6f, 0, 60.7f}, {77.6f, 0, 57.0f}); rail({70.2f, 0, 53.3f}, {73.9f, 0, 53.3f}); rail({73.9f, 0, 53.3f}, {77.6f, 0, 53.3f}); rail({70.2f, 0, 60.7f}, {70.2f, 0, 57.0f});
    for (float z : {50.2f, 52.0f, 53.8f}) prop("GothicCabinet_01", 82.95f, z, 270);
    prop("marble_bust_01", 64.8f, 64.9f, 135, 1.6f); prop("potted_plant_04", 64.9f, 49.2f, 0, 1.1f); prop("potted_plant_04", 77.0f, 64.8f, 40, 1.0f); prop("painted_wooden_bench", 70.4f, 65.3f, 180);
    prop("x_crab", 83.0f, 61.2f, 270, 2.2f, false, 0.0f);
    // مختبر الأجهزة
    bench(72.0f, 41.0f, 77.0f, 42.0f);
    prop("chemistry_set", 73.2f, 41.5f, 20, 1, false, 0.86f); prop("bunsen_burner", 74.8f, 41.5f, 0, 1, false, 0.86f); prop("desk_lamp_arm_01", 76.4f, 41.5f, 200, 1, false, 0.86f); prop("book_encyclopedia_set_01", 72.4f, 41.4f, 10, 1, false, 0.86f);
    for (float x : {72.8f, 74.5f, 76.2f}) { prop("metal_stool_01", x, 38.4f, x * 40); prop("metal_stool_01", x + 0.3f, 40.2f, x * 70); }
    jarRack(68.0f, 47.1f, 180, 5.0f, 31); jarRack(79.4f, 47.1f, 180, 4.2f, 33);
    prop("medical_box", 64.3f, 40.6f, 90, 1, false, 1.3f); prop("metal_trash_can", 71.2f, 41.4f, 0); prop("tool_cart", 81.6f, 34.6f, 80);
    overhead(64, 28, 83.5f, 47.5f, 21);
    // قاعة المجموعات
    for (float x : {69.0f, 76.6f}) { block({x - 1.3f, 0, 11.6f}, {x + 1.3f, 0.82f, 13.0f}, M_WOODPANEL, 0.03f); block({x - 1.2f, 0.82f, 11.7f}, {x + 1.2f, 0.85f, 12.9f}, M_PAPER, 0.0f, false); }
    prop("x_mantis", 68.3f, 12.3f, 30, 1.8f, false, 0.85f); prop("x_locust", 69.7f, 12.3f, 210, 1.8f, false, 0.85f); prop("x_scorp", 76.0f, 12.3f, 120, 1.6f, false, 0.85f); prop("x_cent", 77.3f, 12.3f, 80, 1.6f, false, 0.85f);
    for (float x : {64.9f, 80.4f}) pillar(x, 17.0f, 0.32f, M_MUSEUM, M_BRASS);
    for (float z : {22.8f, 24.6f}) prop("GothicCabinet_01", 62.6f, z, 90);
    prop("potted_plant_04", 62.8f, 26.7f, 0, 1.1f); prop("potted_plant_04", 82.8f, 6.8f, 0, 1.1f); prop("marble_bust_01", 71.6f, 26.9f, 180, 1.5f); prop("painted_wooden_bench", 82.9f, 20.4f, 270);
    // التقويم: صفوف طلاب
    { int k = 0; for (float z : {23.0f, 26.6f, 28.4f}) for (float x : {24.4f, 27.0f, 29.6f}) desk(x, z, 180, k++); }
    prop("standing_chalkboard_01", 22.4f, 18.3f, 20); prop("wall_clock", 30.6f, 17.08f, 0, 1.2f, false, 2.5f); prop("wooden_bookshelf_worn", 32.9f, 20.6f, 270);
    overhead(20.5f, 17, 33.5f, 30, 23);
    // فاصل العزل
    prop("painted_wooden_bench", 7.4f, 59.4f, 180); prop("painted_wooden_bench", 9.6f, 59.4f, 180); prop("medical_box", 11.0f, 59.94f, 180, 1, false, 1.4f);
    prop("propane_tank", 14.8f, 47.4f, 0); prop("propane_tank", 14.2f, 47.2f, 60); prop("barrel_03", 14.9f, 58.6f, 0); prop("Barrel_01", 14.7f, 57.6f, 40);
    prop("korean_fire_extinguisher_01", 15.0f, 50.8f, 270); block({9.0f, 0, 53.6f}, {11.0f, 0.46f, 54.4f}, M_PAINTMETAL, 0.03f);
    // غرفة التحكم: سكن سنتين
    prop("round_wooden_table_01", 21.4f, 55.4f, 0); prop("painted_wooden_chair_01", 20.4f, 55.8f, 60); prop("painted_wooden_chair_01", 22.4f, 54.8f, 250);
    prop("Television_01", 26.8f, 60.3f, 180); prop("SchoolChair_01", 25.0f, 48.7f, 30);
    bookcase(22.9f, 60.6f, 180);
    prop("GothicCabinet_01", 16.5f, 56.6f, 90); rack(16.45f, 50.0f, 90, 1.8f, 2.0f, 43); prop("cardboard_box_01", 17.0f, 54.9f, 15); prop("trashbag", 27.2f, 47.3f, 0); prop("cardboard_box_01", 28.0f, 47.2f, 50); prop("Lantern_01", 21.5f, 55.3f, 0, 0.8f, false, 0.75f);
    block({29.6f, 0, 58.2f}, {31.3f, 0.02f, 59.0f}, M_RUG, 0.0f, false);
    overhead(16, 46.5f, 31.5f, 61, 27);
    // مخزن الأستاذ
    rack(26.4f, 16.1f, 180, 4.2f, 2.1f, 41);
    prop("wooden_crate_01", 32.8f, 7.0f, 15); prop("wooden_crate_02", 31.6f, 6.8f, 40); prop("Barrel_02", 21.2f, 6.8f, 0); block({21.8f, 0, 11.6f}, {24.6f, 0.03f, 13.4f}, M_RUG, 0.0f, false);
    prop("round_wooden_table_01", 24.4f, 13.4f, 0, 0.8f); prop("television_02", 29.8f, 6.9f, 170);
    // العنبر وغرفة الممر: الأطراف فقط
    prop("Barrel_01", 33.2f, 44.0f, 0); prop("barrel_03", 33.4f, 45.2f, 60); prop("old_military_crate", 54.8f, 50.2f, 80); prop("hand_truck", 55.0f, 52.0f, 270); prop("propane_tank", 33.1f, 51.4f, 0);
    prop("Sofa_01", 57.5f, 35.8f, 90, 0.8f); prop("cardboard_box_01", 62.9f, 35.2f, 20); prop("wooden_crate_02", 62.6f, 36.3f, 50);
    prop("painted_wooden_bench", 57.1f, 51.6f, 90); prop("potted_plant_04", 57.1f, 54.2f, 0, 1.0f);

    const std::pair<Vector3, Vector3> views[] = {{{95.6f, 0.05f, 60.6f}, {84, 1.8f, 55}}, {{82.0f, 0.05f, 53.0f}, {71, 1.8f, 59}}, {{88.6f, 0.05f, 40.6f}, {95, 1.6f, 33}}, {{81.8f, 0.05f, 12.4f}, {68, 1.4f, 17}}, {{59.6f, 0.05f, 11.4f}, {44, -0.2f, 18}}, {{17.6f, 0.05f, 55.4f}, {25.6f, 1.3f, 48.6f}}, {{34.6f, 0.05f, 59.4f}, {47, 2.2f, 43}}, {{60.6f, 0.05f, 42.4f}, {60, 1.7f, 60}}};
    for (int k = 0; k < 8; k++) { w.marks["view" + std::to_string(k + 1)] = views[k].first; w.marks["view" + std::to_string(k + 1) + "@"] = views[k].second; }
}

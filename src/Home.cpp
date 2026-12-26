// غرفة اللاعب في بيته: لا تُرى إلا في المشهد الافتتاحي، ولا يصل إليها أحد في اللعب.
#include "Builder.h"

void Builder::home() {
    Room h;
    h.key = "home"; h.name = "البيت";
    h.x0 = 70; h.z0 = 18; h.x1 = 76; h.z1 = 23.5f;
    h.floor = 0; h.ceil = 2.9f;
    h.floorMat = M_PARQUET; h.wallMat = M_YELLOWWALL; h.ceilMat = M_CEILTILE; h.dadoMat = M_WOODPANEL; h.dado = 0.95f;
    h.surface = Surface::Wood;
    h.safe = true;
    h.reverb = 0.12f; h.dust = 0.35f;
    h.albedo = {0.46f, 0.38f, 0.28f};
    room(h);
    gap("home", 76, 20.5f, 76.5f, 21.5f, 2.1f, M_WOOD);
    gap("home", 76.5f, 19.5f, 81.5f, 22, 2.6f);          // ممر البيت
    gap("home", 81.5f, 20.5f, 82, 21.5f, 2.1f, M_WOOD);
    // عتبة البيت: مكشوفة على الشارع والمطر
    Room p;
    p.key = "porch"; p.name = "أمام البيت";
    p.x0 = 82; p.z0 = 16; p.x1 = 90; p.z1 = 26;
    p.floor = 0; p.ceil = 9;
    p.floorMat = M_CONC_BROKEN; p.wallMat = -1; p.ceilMat = -1;
    p.safe = true;
    p.reverb = 0; p.dust = 1.2f;
    p.albedo = {0.2f, 0.2f, 0.2f};
    w.porch = room(p);
    w.solids.reserve(w.solids.size() + 8);
    door("home", DoorType::Office, 76.25f, 21, 90, 1, 2.1f, "home", true, 0.9f);
    door("street", DoorType::Office, 81.75f, 21, 90, 1, 2.1f, "home", true, 0.8f);
}

// تمويه بسيط: متوسط أفقي ثم رأسي، ثلاث مرات
static void soften(Image& img, int r) {
    ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    const int W = img.width, H = img.height;
    unsigned char* d = (unsigned char*)img.data;
    std::vector<unsigned char> line(std::max(W, H) * 4);
    auto pass = [&](int count, int len, int step, int jump) {
        for (int n = 0; n < count; n++) for (int c = 0; c < 4; c++) {
            unsigned char* a = d + n * jump * 4 + c;
            for (int i = 0; i < len; i++) line[i] = a[i * step * 4];
            for (int i = 0; i < len; i++) {
                int sum = 0;
                for (int o = -r; o <= r; o++) sum += line[std::clamp(i + o, 0, len - 1)];
                a[i * step * 4] = (unsigned char)(sum / (2 * r + 1));
            }
        }
    };
    for (int k = 0; k < 3; k++) { pass(H, W, 1, W); pass(W, H, W, 1); }
}

// صورة قديمة: الأب بخوذته وابنه، من الخلف، ينظران إلى المصنع عند الغروب
static Image fatherPhoto() {
    const int W = 640, H = 480;
    RenderTexture2D rt = LoadRenderTexture(W, H);
    BeginTextureMode(rt);
    ClearBackground(BLACK);
    DrawRectangleGradientV(0, 0, W, 330, {126, 92, 74, 255}, {238, 176, 104, 255});
    DrawCircleGradient({430, 268}, 150, {255, 226, 160, 200}, {255, 200, 120, 0});
    DrawCircleV({430, 268}, 30, {255, 238, 196, 255});
    const Color far = {112, 78, 62, 255}, mid = {84, 58, 48, 255};
    DrawRectangle(60, 226, 330, 110, far);
    DrawRectangle(170, 190, 120, 60, far);
    for (int x : {92, 134}) DrawTriangle({x - 15.0f, 240}, {x + 15.0f, 240}, {x + 9.0f, 92}, far), DrawTriangle({x - 15.0f, 240}, {x + 9.0f, 92}, {x - 9.0f, 92}, far);
    for (int k = 0; k < 7; k++) DrawRectangle(78 + k * 44, 262, 22, 34, {238, 182, 104, 255});
    for (int k = 0; k < 12; k++) DrawCircleV({100.0f + k * 9, 84.0f - k * 5}, 9.0f + k * 1.8f, {150, 116, 96, 90});
    DrawRectangleGradientV(0, 322, W, 158, {126, 92, 60, 255}, {62, 44, 32, 255});
    DrawRectangle(0, 318, W, 6, mid);
    auto person = [](float x, float foot, float s, Color coat, Color legs, bool helmet) {
        const Color skin = {150, 104, 76, 255};
        for (float o : {-0.075f, 0.075f}) {
            DrawRectangleRounded({x + (o - 0.062f) * s, foot - 0.50f * s, 0.124f * s, 0.50f * s}, 0.4f, 8, legs);
            DrawEllipse((int)(x + o * s), (int)foot, 0.08f * s, 0.028f * s, {34, 26, 22, 255});
        }
        DrawRectangleRounded({x - 0.175f * s, foot - 0.86f * s, 0.35f * s, 0.42f * s}, 0.35f, 10, coat);
        DrawRectangleRounded({x - 0.036f * s, foot - 0.92f * s, 0.072f * s, 0.10f * s}, 0.5f, 6, skin);
        DrawEllipse((int)x, (int)(foot - 0.985f * s), 0.072f * s, 0.088f * s, helmet ? skin : Color{40, 28, 22, 255});
        if (helmet) {
            DrawCircleSector({x, foot - 1.0f * s}, 0.098f * s, 180, 360, 24, {226, 168, 62, 255});
            DrawEllipse((int)x, (int)(foot - 1.0f * s), 0.112f * s, 0.018f * s, {186, 130, 44, 255});
        }
    };
    const Color dad = {52, 66, 78, 255}, son = {128, 46, 38, 255};
    person(292, 440, 262, dad, {40, 40, 46, 255}, true);
    person(400, 446, 168, son, {52, 50, 58, 255}, false);
    // يد الابن في يد أبيه
    DrawLineEx({330, 226}, {352, 326}, 21, dad);
    DrawLineEx({376, 318}, {354, 334}, 13, son);
    DrawCircleV({353, 332}, 10, {150, 104, 76, 255});
    DrawLineEx({254, 226}, {242, 324}, 21, dad);
    DrawCircleV({241, 330}, 9, {150, 104, 76, 255});
    DrawLineEx({424, 318}, {432, 374}, 13, son);
    DrawCircleV({432, 378}, 6, {150, 104, 76, 255});
    DrawRectangleLinesEx({0, 0, (float)W, (float)H}, 20, {226, 214, 188, 255});
    EndTextureMode();
    Image img = LoadImageFromTexture(rt.texture);
    UnloadRenderTexture(rt);
    ImageFlipVertical(&img);
    soften(img, 1);
    Image n = GenImagePerlinNoise(W, H, 5, 70, 26);
    Color *p = (Color*)img.data, *q = (Color*)n.data;
    for (int i = 0; i < W * H; i++) {
        const float x = (float)(i % W) / W - 0.5f, y = (float)(i / W) / H - 0.5f, k = (0.86f + 0.26f * q[i].r / 255.0f) * (1.05f - 0.7f * (x * x + y * y));
        p[i] = {(unsigned char)std::min(255.0f, p[i].r * k), (unsigned char)std::min(255.0f, p[i].g * k * 0.97f), (unsigned char)std::min(255.0f, p[i].b * k * 0.90f), 255};
    }
    UnloadImage(n);
    return img;
}

// ما وراء الزجاج: بيوت نائمة وأضواء بعيدة ضبابية تحت المطر
static Image nightStreet(int blur) {
    const int W = 1024, H = 704;
    RenderTexture2D rt = LoadRenderTexture(W, H);
    BeginTextureMode(rt);
    ClearBackground(BLACK);
    DrawRectangleGradientV(0, 0, W, 470, {15, 20, 32, 255}, {40, 48, 66, 255});
    const int roof[9] = {372, 330, 392, 300, 352, 410, 326, 376, 344};
    for (int k = 0; k < 9; k++) DrawRectangle(k * 118 - 10, roof[k], 120, 420, {(unsigned char)(10 + k % 3 * 3), (unsigned char)(13 + k % 3 * 3), (unsigned char)(20 + k % 3 * 4), 255});
    DrawRectangle(0, 560, W, 144, {9, 11, 16, 255});
    for (int k = 0; k < 11; k++) DrawRectangle(24 + (k * 197) % 960, 398 + (k * 61) % 120, 22, 28, k % 3 ? Color{150, 104, 52, 255} : Color{88, 100, 112, 255});
    for (float x : {212.0f, 770.0f}) {
        DrawCircleGradient({x, 430}, 130, {255, 176, 88, 105}, {255, 170, 80, 0});
        DrawCircleV({x, 430}, 17, {255, 214, 150, 255});
        DrawRectangleGradientV((int)x - 16, 566, 32, 130, {190, 124, 62, 130}, {190, 124, 62, 0});
    }
    EndTextureMode();
    Image img = LoadImageFromTexture(rt.texture);
    UnloadRenderTexture(rt);
    ImageFlipVertical(&img);
    soften(img, blur);
    return img;
}

void Builder::homeDressing() {
    const int H = w.findRoom("home");
    auto box = [&](Vector3 c, Vector3 s, int mat, float bevel = 0.006f) { at(H, mat).box(c, s, bevel); };
    // النافذة فوق المكتب
    const Vector3 pane = {73, 1.72f, 18.03f};
    w.marks["pane"] = pane;
    w.pane = lamp({73, 1.95f, 18.16f}, {0, -0.42f, 1}, {0.46f, 0.60f, 0.92f}, 12, 9, 74, 0.5f, Flicker::Steady, false, true, 40);
    w.lampLogic[w.pane].base = 0;
    panel(nightStreet(5), pane - Vector3{0, 0, 0.022f}, 0, 1.84f, 1.26f, {1.0f, 1.0f, 1.0f}, false, 0.12f, false);
    w.chunks_.back().lamp = w.pane;
    w.chunks_.back().glow = w.chunks_.back().own.emissive;
    for (float x : {-0.95f, 0.95f}) box(pane + Vector3{x, 0, 0.02f}, {0.08f, 1.42f, 0.09f}, M_WOOD);
    for (float y : {-0.67f, 0.67f}) box(pane + Vector3{0, y, 0.02f}, {1.98f, 0.08f, 0.09f}, M_WOOD);
    box(pane + Vector3{0, 0, 0.012f}, {0.05f, 1.28f, 0.05f}, M_WOOD);
    box(pane + Vector3{0, 0.22f, 0.012f}, {1.84f, 0.035f, 0.045f}, M_WOOD);
    box(pane + Vector3{0, -0.73f, 0.07f}, {2.14f, 0.04f, 0.20f}, M_WOOD);
    // ستارتان، وقضيبهما
    at(H, M_BRASS).cylinder({71.55f, 2.52f, 18.13f}, {74.45f, 2.52f, 18.13f}, 0.012f, 0.012f, 10);
    for (float s : {-1.0f, 1.0f}) for (int k = 0; k < 9; k++) {
        const float x = 73 + s * (0.96f + k * 0.052f), z = 18.13f + (k % 2 ? 0.022f : -0.012f);
        at(H, M_RUG).cylinder({x, 0.95f, z}, {x - s * 0.01f, 2.53f, z}, 0.036f, 0.029f, 12);
    }
    // المكتب وما عليه
    prop("WoodenTable_01", 73, 18.52f, 0, 1.36f);
    const float top = 0.75f;
    prop("classic_laptop", 72.30f, 18.45f, 14, 0.62f, false, top);
    prop("desk_lamp_arm_01", 74.02f, 18.42f, 250, 0.72f, false, top + 0.06f);
    prop("binder_notebook", 72.98f, 18.74f, 8, 1, false, top);
    for (int k = 0; k < 4; k++) prop("book_encyclopedia_set_01", 71.93f + k * 0.045f, 18.36f, 180, 0.9f, false, top);
    {   // الصورة في إطارها
        const Vector3 c = {73.52f, top + 0.155f, 18.50f};
        panel(fatherPhoto(), c, -14, 0.32f, 0.24f, {0, 0, 0}, false, 0.35f, false);
        Geo f;
        for (float s : {-1.0f, 1.0f}) { f.box({s * 0.172f, 0, 0.012f}, {0.026f, 0.29f, 0.032f}, 0.005f); f.box({0, s * 0.132f, 0.012f}, {0.37f, 0.026f, 0.032f}, 0.005f); }
        f.box({0, 0, 0.004f}, {0.34f, 0.26f, 0.014f});
        f.box({0, -0.02f, -0.05f}, {0.05f, 0.22f, 0.10f}, 0.004f);
        at(H, M_WOOD).add(f, trs(c, -14 * DEG2RAD));
    }
    // ضوء المصباح: دافئ على المكتب، وانعكاسه خافت في الغرفة
    const Vector3 warm = {1.0f, 0.70f, 0.40f};
    lamp({73.86f, top + 0.50f, 18.52f}, {-0.35f, -1, 0.12f}, warm, 11, 6, 72, 0.06f, Flicker::Steady, false, true, 40);
    // قصاصة جريدة ولوح ملاحظات
    sign({71.0f, 1.75f, 18.03f}, 0, 0.62f, 0.46f, {206, 198, 176, 255}, {{"اختفاء عمال معمل الأحياء الحيوية", 15, {28, 26, 24, 255}}, {"خرجت نوبة الليل ولم تعد.", 13, {60, 56, 50, 255}, false}, {"لا أثر بعد أسابيع من البحث.", 13, {60, 56, 50, 255}, false}});
    w.things["seat"] = w.addProp("painted_wooden_chair_01", {73.0f, 0, 19.70f}, 180, 1, false);
    bookcase(70.32f, 20.0f, 90);
    prop("Sofa_01", 73.0f, 23.05f, 180, 1.2f);
    prop("wall_clock", 73.0f, 23.46f, 180, 1.4f, false, 1.95f);
    box({73, 0.006f, 21.1f}, {3.2f, 0.012f, 2.0f}, M_RUG, 0.003f);
    prop("round_wooden_table_01", 75.35f, 22.75f, 0, 0.62f);
    prop("Lantern_01", 75.35f, 22.75f, 30, 1, false, 0.62f);
    lamp({75.35f, 0.95f, 22.70f}, {0, 0, -1}, {1.0f, 0.58f, 0.28f}, 5.5f, 6, 0, 0.08f, Flicker::Buzz, false, false);
    prop("potted_plant_04", 72.15f, 18.13f, 0, 0.9f, false, 1.01f);
    prop("GothicCabinet_01", 70.55f, 22.3f, 90, 0.72f, true, 0.32f);
    prop("cardboard_box_01", 75.4f, 18.6f, 12);
    // مصباح الممر، بعيد وخافت
    lamp({80.4f, 2.4f, 20.9f}, {-0.3f, -1, 0}, {1.0f, 0.62f, 0.34f}, 5, 5, 70, 0.1f, Flicker::Buzz, false, false);
    prop("modern_ceiling_lamp_01", 80.4f, 20.9f, 0, 0.5f, false, 2.05f);
    prop("painted_wooden_bench", 79.4f, 22.0f - 0.25f, 180, 0.8f);
    prop("trashbag", 81.0f, 19.85f, 40, 0.8f);
    // ما يُرى حين يُفتح باب البيت: الشارع ليلًا، وعمود إنارة، ورصيف مبتل
    const int P = w.porch;
    panel(nightStreet(2), {89.9f, 2.9f, 21}, 270, 11.5f, 7.6f, {1.5f, 1.5f, 1.5f}, false, 0.9f, false);
    at(P, M_CONCRETE_ROUGH).box({82.05f, 4.5f, 18.15f}, {0.04f, 9, 4.6f}, 0.01f);
    at(P, M_CONCRETE_ROUGH).box({82.05f, 4.5f, 23.85f}, {0.04f, 9, 4.6f}, 0.01f);
    at(P, M_CONCRETE_ROUGH).box({82.05f, 5.65f, 21.0f}, {0.04f, 7, 1.1f}, 0.01f);
    at(P, M_CONCRETE_ROUGH).box({84.9f, 0.45f, 18.1f}, {0.06f, 0.9f, 4.2f}, 0.01f);
    at(P, M_CONCRETE_ROUGH).box({84.9f, 0.45f, 23.9f}, {0.06f, 0.9f, 4.2f}, 0.01f);
    at(P, M_RUST_PLATE).cylinder({86.6f, 0, 19.2f}, {86.6f, 4.4f, 19.2f}, 0.06f, 0.045f, 12);
    Geo globe;
    globe.sphere({86.6f, 4.5f, 19.2f}, 0.17f, 18, 12);
    const int post = lamp({86.6f, 4.2f, 19.2f}, {-0.15f, -1, 0.2f}, {1.0f, 0.68f, 0.36f}, 46, 12, 76, 0.2f, Flicker::Steady, false, false);
    fixture(globe, {19, 12.5f, 6.5f}, post, P);
}

// رسم إطار اللعبة: الكاميرا والإضاءة، وشاشات الألغاز، ثم الواجهة فوقها.
#include <algorithm>
#include <cmath>
#include "Game.h"

// ---------------------------------------------------------------- شاشات الألغاز

static const Color kScreen = {9, 24, 22, 255}, kTile = {24, 58, 52, 255}, kEdge = {70, 150, 122, 255};

static void tile(UI& ui, Rectangle r, const std::string& s, Color fill, Color edge, float size, bool bold) {
    DrawRectangleRounded(r, 0.16f, 6, fill);
    DrawRectangleRoundedLinesEx(r, 0.16f, 6, 4, edge);
    ui.fit(s, {r.x + 18, r.y, r.width - 36, r.height}, size, kCream, bold);
}

void Game::drawBoard(const Board& b) {
    const World::Screen& s = world.screens[world.screen(b.screen)];
    const float w = (float)s.rt.texture.width, h = (float)s.rt.texture.height;
    const bool on = progress.step >= b.step;
    ClearBackground(kScreen);
    for (int y = 0; y < (int)h; y += 6) DrawRectangle(0, y, (int)w, 2, Fade(BLACK, 0.16f));
    if (!on) {
        ui->fit(b.data->title, {60, h * 0.30f, w - 120, 120}, 70, Fade(kGreen, 0.55f), true);
        ui->fit(b.off, {60, h * 0.50f, w - 120, 90}, 40, Fade(kDim, 0.7f));
        return;
    }
    ui->fit(b.data->title, {40, 12, w - 80, 86}, 58, kAmber, true);
    if (b.screen == "parts" || !b.data->image.empty()) { drawParts(b, tileUnder(nullptr)); return; }
    const Rectangle a = boardRect(b, true, 0), c = boardRect(b, false, 0);
    ui->fit(b.data->left, {a.x, 100, a.width, 66}, 36, kDim);
    ui->fit(b.data->right, {c.x, 100, c.width, 66}, 36, kDim);
    const int n = (int)b.data->pairs.size(), hot = tileUnder(nullptr);
    const bool mine = progress.step == b.step;
    static const Color link[8] = {{98, 200, 150, 255}, {110, 170, 240, 255}, {236, 182, 88, 255}, {214, 120, 190, 255}, {120, 212, 220, 255}, {232, 122, 92, 255}, {180, 210, 96, 255}, {164, 140, 240, 255}};
    for (int side = 0; side < 2; side++) for (int i = 0; i < n; i++) {
        const int pair = side ? i : b.shuffle[i];
        const std::string& t = side ? b.data->pairs[pair].first : b.data->pairs[pair].second;
        Color fill = kTile, edge = kEdge;
        if (b.done[pair]) { fill = {20, 78, 50, 255}; edge = link[pair]; }
        else if (b.pick[side] == i) { fill = {38, 88, 140, 255}; edge = kBlue; }
        else if (mine && hot == I_Tile + side * 50 + i) { fill = {42, 88, 78, 255}; edge = kCream; }
        if (b.bad > 0 && !b.done[pair]) edge = ColorLerp(edge, kRed, b.bad);
        const Rectangle r = boardRect(b, side, i);
        tile(*ui, r, t, fill, edge, n > 5 ? 36 : 42, side);
        if (b.done[pair]) {
            int slot = 0;
            for (int k = 0; k < n; k++) if (b.shuffle[k] == pair) slot = k;
            if (side) { const Rectangle q = boardRect(b, false, slot); DrawLineBezier({r.x, r.y + r.height / 2}, {q.x + q.width, q.y + q.height / 2}, 6, link[pair]); }
        }
    }
}

// رسمة علمية بأربعة أقسام: نبات، وفطر، وخلية حيوانية، وفيروس. الأرقام عند الأجزاء والأسماء يمينًا.
void Game::drawParts(const Board& b, int hot) {
    static const Color link[8] = {{98, 200, 150, 255}, {110, 170, 240, 255}, {236, 182, 88, 255}, {214, 120, 190, 255}, {120, 212, 220, 255}, {232, 122, 92, 255}, {180, 210, 96, 255}, {164, 140, 240, 255}};
    static const Vector2 tip[8] = {{186, 594}, {752, 322}, {728, 640}, {334, 418}, {800, 432}, {282, 650}, {846, 262}, {868, 604}};   // طرف خط كل جزء
    const bool art = !b.data->image.empty();
    const Color line = {150, 214, 190, 255}, soft = {58, 104, 92, 255}, fill = {16, 44, 38, 255};
    const float px[2] = {36, 526}, py[2] = {118, 460};
    if (art) {
        const std::string path = world.assets + "/boards/" + b.data->image;
        if (artPath_ != path) { if (art_.id) UnloadTexture(art_); art_ = LoadTexture(path.c_str()); SetTextureFilter(art_, TEXTURE_FILTER_BILINEAR); artPath_ = path; }
        DrawTexturePro(art_, {0, 0, (float)art_.width, (float)art_.height}, {24, 112, 980, 676}, {0, 0}, 0, WHITE);
    } else {
    const char* names[4] = {"نبات", "فطر", "خلية حيوانية", "فيروس"};
    for (int k = 0; k < 4; k++) {
        const Rectangle r = {px[k % 2 ? 0 : 1], py[k / 2], 474, 326};
        DrawRectangleRounded(r, 0.05f, 6, Color{12, 32, 28, 255});
        DrawRectangleRoundedLinesEx(r, 0.05f, 6, 2, soft);
        text.draw(names[k], r.x + r.width - 18, r.y + 2, 34, kAmber, Align::Right, true);
    }
    auto leaf = [&](Vector2 at, float ang, float len) {
        const Vector2 d = {cosf(ang), sinf(ang)}, n = {-d.y, d.x};
        Vector2 last[2] = {at, at};
        for (int i = 1; i <= 14; i++) {
            const float t = i / 14.0f, w = len * 0.24f * sinf(PI * powf(t, 0.8f));
            const Vector2 c = {at.x + d.x * len * t, at.y + d.y * len * t}, a = {c.x + n.x * w, c.y + n.y * w}, e = {c.x - n.x * w, c.y - n.y * w};
            for (const auto& q : {std::pair{last[0], last[1]}}) { DrawTriangle(q.first, a, e, {30, 88, 62, 255}); DrawTriangle(q.first, e, a, {30, 88, 62, 255}); DrawTriangle(q.first, e, q.second, {30, 88, 62, 255}); DrawTriangle(q.first, q.second, e, {30, 88, 62, 255}); }
            DrawLineEx(last[0], a, 3, line);
            DrawLineEx(last[1], e, 3, line);
            last[0] = a;
            last[1] = e;
        }
        DrawLineEx(at, {at.x + d.x * len, at.y + d.y * len}, 2, line);
    };
    // نبات
    DrawLineEx({560, 372}, {966, 372}, 3, soft);
    DrawLineEx({762, 372}, {758, 262}, 10, line);
    DrawLineEx({758, 262}, {764, 178}, 7, line);
    leaf({759, 300}, -0.42f, 128); leaf({757, 288}, PI + 0.45f, 124); leaf({762, 224}, -0.75f, 96); leaf({762, 216}, PI + 0.8f, 92); leaf({764, 182}, -1.6f, 48);
    for (int k = 0; k < 7; k++) {
        Vector2 a = {762, 372};
        const float side = (k - 3) / 3.0f;
        for (int i = 0; i < 5; i++) { const Vector2 c = {a.x + side * 14 + 3 * sinf(i * 2.1f + k), a.y + 12.0f}; DrawLineEx(a, c, 6.0f - i, line); a = c; }
    }
    // فطر
    DrawLineEx({60, 372}, {486, 372}, 3, soft);
    DrawEllipse(256, 226, 104, 58, {104, 60, 40, 255});
    DrawEllipseLines(256, 226, 104, 58, line);
    DrawRectangle(148, 228, 216, 62, {12, 32, 28, 255});
    DrawEllipse(256, 230, 104, 16, {150, 116, 88, 255});
    DrawEllipseLines(256, 230, 104, 16, line);
    DrawTriangle({238, 240}, {230, 372}, {282, 372}, {176, 160, 132, 255});
    DrawTriangle({238, 240}, {282, 372}, {274, 240}, {176, 160, 132, 255});
    DrawLineEx({238, 242}, {230, 372}, 3, line);
    DrawLineEx({274, 242}, {282, 372}, 3, line);
    for (int k = 0; k < 13; k++) {
        Vector2 a = {256 + (k - 6) * 5.0f, 372};
        for (int i = 0; i < 9; i++) { const Vector2 c = {a.x + (k - 6) * 2.6f + 7 * sinf(i * 1.7f + k * 2.3f), a.y + 6.4f}; DrawLineEx(a, c, 2.2f, line); a = c; }
    }
    // خلية حيوانية
    DrawEllipse(762, 636, 164, 118, fill);
    for (int k = 0; k < 4; k++) DrawEllipseLines(762, 636, 164 - k, 118 - k, line);
    DrawCircle(738, 640, 50, {54, 60, 104, 255});
    DrawRing({738, 640}, 48, 51, 0, 360, 48, line);
    DrawCircle(748, 648, 16, {128, 112, 190, 255});
    for (const Vector3 q : {Vector3{850, 612, 0.5f}, Vector3{824, 700, -0.4f}, Vector3{654, 588, -0.8f}, Vector3{680, 706, 0.3f}}) {
        // عضية: كبسولة بغشاء داخلي متعرج
        const Vector2 d = {cosf(q.z), sinf(q.z)};
        DrawLineEx({q.x - d.x * 18, q.y - d.y * 18}, {q.x + d.x * 18, q.y + d.y * 18}, 30, {122, 66, 48, 255});
        for (float e : {-18.0f, 18.0f}) DrawCircleV({q.x + d.x * e, q.y + d.y * e}, 15, {122, 66, 48, 255});
        for (int i = -5; i < 5; i++) DrawLineEx({q.x + d.x * i * 5 - d.y * (i % 2 ? 9 : -9), q.y + d.y * i * 5 + d.x * (i % 2 ? 9 : -9)}, {q.x + d.x * (i + 1) * 5 + d.y * (i % 2 ? 9 : -9), q.y + d.y * (i + 1) * 5 - d.x * (i % 2 ? 9 : -9)}, 2, {240, 190, 150, 255});
    }
    // فيروس: غلاف مضلع يحيط بحمض نووي
    DrawPoly({272, 640}, 6, 104, 30, {44, 74, 96, 255});
    DrawPoly({272, 640}, 6, 80, 30, {12, 32, 28, 255});
    DrawPolyLinesEx({272, 640}, 6, 104, 30, 4, line);
    DrawPolyLinesEx({272, 640}, 6, 80, 30, 2, line);
    for (int i = 0; i < 40; i++) {
        auto at = [](int i, float ph) { return Vector2{228 + i * 2.2f, 640 + 24 * sinf(i * 0.42f + ph)}; };
        DrawLineEx(at(i, 0), at(i + 1, 0), 4, {236, 182, 88, 255});
        DrawLineEx(at(i, PI), at(i + 1, PI), 4, {214, 110, 120, 255});
        if (i % 4 == 2) DrawLineEx(at(i, 0), at(i, PI), 2, line);
    }
    }
    const bool mine = progress.step == b.step;
    for (int side = 0; side < 2; side++) for (int i = 0; i < (int)b.data->pairs.size(); i++) {
        const int pair = side ? i : b.shuffle[i];
        const Rectangle r = boardRect(b, side, i);
        Color in = kTile, edge = kEdge;
        if (b.done[pair]) { in = {20, 78, 50, 255}; edge = link[pair]; }
        else if (b.pick[side] == i) { in = {38, 88, 140, 255}; edge = kBlue; }
        else if (mine && hot == I_Tile + side * 50 + i) { in = {42, 88, 78, 255}; edge = kCream; }
        if (b.bad > 0 && !b.done[pair]) edge = ColorLerp(edge, kRed, b.bad);
        if (side) { tile(*ui, r, b.data->pairs[pair].first, in, edge, 36, true); continue; }
        const Vector2 c = {r.x + r.width / 2, r.y + r.height / 2};
        const Vector2 end = art ? Vector2{b.data->at[pair][2], b.data->at[pair][3]} : tip[pair];
        DrawLineEx(c, end, 4, edge);
        DrawCircleV(end, 7, edge);
        DrawCircleV(c, 34, in);
        DrawRing(c, 31, 35, 0, 360, 40, edge);
        text.draw(std::to_string(i + 1), c.x, c.y - 36, 44, kCream, Align::Center, true);
    }
    // الأسماء الصحيحة تحمل رقمها
    for (int i = 0; i < (int)b.shuffle.size(); i++) if (b.done[b.shuffle[i]]) {
        const Rectangle r = boardRect(b, true, b.shuffle[i]);
        DrawCircleV({r.x + 4, r.y + r.height / 2}, 24, link[b.shuffle[i]]);
        text.draw(std::to_string(i + 1), r.x + 4, r.y + r.height / 2 - 27, 34, kInk, Align::Center, true);
    }
}

void Game::drawOrder(const Sequence& q) {
    const World::Screen& s = world.screens[world.screen(q.screen)];
    const float w = (float)s.rt.texture.width, h = (float)s.rt.texture.height;
    ClearBackground(kScreen);
    for (int y = 0; y < (int)h; y += 6) DrawRectangle(0, y, (int)w, 2, Fade(BLACK, 0.16f));
    if (progress.step < q.step) {
        ui->fit(q.data->title, {60, h * 0.30f, w - 120, 120}, 70, Fade(kGreen, 0.55f), true);
        ui->fit(q.off, {60, h * 0.50f, w - 120, 90}, 40, Fade(kDim, 0.7f));
        return;
    }
    ui->fit(q.data->title, {40, 12, w - 80, 86}, 58, kAmber, true);
    ui->fit(q.next < (int)q.shuffle.size() ? (!q.data->ask.empty() ? q.data->ask + " " : q.screen == "order" ? "المس الخطوة رقم " : "المس المستوى رقم ") + std::to_string(q.next + 1) : "الترتيب صحيح", {40, 98, w - 80, 60}, 38, kDim);
    const int hot = tileUnder(nullptr);
    for (int i = 0; i < (int)q.shuffle.size(); i++) {
        const int step = q.shuffle[i];
        const bool done = step < q.next, over = progress.step == q.step && hot == I_Tile + i;
        const Rectangle r = orderRect(i);
        Color fill = done ? Color{20, 78, 50, 255} : over ? Color{42, 88, 78, 255} : kTile, edge = done ? kGreen : over ? kCream : kEdge;
        if (q.flash > 0 && q.bad == i) { fill = {112, 34, 28, 255}; edge = kRed; }
        DrawRectangleRounded(r, 0.16f, 6, fill);
        DrawRectangleRoundedLinesEx(r, 0.16f, 6, 4, edge);
        ui->fit(q.data->steps[step], {r.x + 22, r.y, r.width - 120, r.height}, q.screen == "levels" ? 52 : 40, kCream);
        DrawCircleV({r.x + r.width - 52, r.y + r.height / 2}, 34, done ? kGreen : Fade(BLACK, 0.35f));
        if (done) text.draw(std::to_string(step + 1), r.x + r.width - 52, r.y + r.height / 2 - 35, 44, kInk, Align::Center, true);
    }
}

void Game::drawScreens() {
    if (screenHash_.size() != world.screens.size()) screenHash_.assign(world.screens.size(), 0);
    const uint64_t seen = world.pvs[std::max(0, world.roomAt(viewEye()))];
    for (size_t i = 0; i < world.screens.size(); i++) {
        World::Screen& s = world.screens[i];
        const int room = world.roomAt(s.center + Vector3{sinf(s.yaw), 0, cosf(s.yaw)} * 0.2f);
        if (room >= 0 && !(seen >> room & 1) && screenHash_[i]) continue;
        // لا نعيد الرسم إلا إذا تغير ما على الشاشة
        unsigned h = 7u + progress.step * 31u + (unsigned)(tileUnder(nullptr) + 2) * 1009u;
        for (const Sequence& q : sequences_) h = h * 31 + (unsigned)q.next * 77u + (q.flash > 0) * 5003u;
        for (const Board& b : boards_) { h = h * 31 + b.pick[0] + 1; h = h * 31 + b.pick[1] + 1; h = h * 31 + (unsigned)(b.bad * 20); for (char d : b.done) h = h * 3 + d; }
        if (h == screenHash_[i]) continue;
        screenHash_[i] = h;
        BeginTextureMode(s.rt);
        if (const Board* b = boardOn(s.key)) drawBoard(*b);
        for (const Sequence& q : sequences_) if (q.screen == s.key) drawOrder(q);
        EndTextureMode();
        GenTextureMipmaps(&s.rt.texture);
        SetTextureFilter(s.rt.texture, TEXTURE_FILTER_TRILINEAR);
    }
}

// ---------------------------------------------------------------- الإطار

void Game::render(const Input& in, float dt, RenderTexture2D* out) {
    for (Board& b : boards_) b.bad = std::max(0.0f, b.bad - dt);
    for (Sequence& q : sequences_) q.flash = std::max(0.0f, q.flash - dt);
    wrong_ = std::max(0.0f, wrong_ - dt);
    if (blind) {
        frame_.cam = {player.eye(), player.eye() + player.dir(), {0, 1, 0}, 75, CAMERA_PERSPECTIVE};
        BeginTextureMode(*out);
        drawUi(in, dt);
        drawMeter();
        EndTextureMode();
        return;
    }
    drawScreens();

    const int w = out ? out->texture.width : GetRenderWidth(), h = out ? out->texture.height : GetRenderHeight();
    const bool title = menu(), cinema = filming();
    Frame& f = frame_;
    f.clear();
    f.time = time_;
    Vector3 eye = viewEye(), dir = viewDir();
    if (title) dir = Vector3Normalize(monster.head() - Vector3{0, 0.12f, 0} - eye + Vector3{0, sinf(time_ * 0.3f) * 0.08f, sinf(time_ * 0.21f) * 0.25f});
    if (dying > 0) dir = Vector3Normalize(Vector3Lerp(dir, Vector3Normalize(monster.head() - eye), smooth(0.0f, 0.15f, dying)));
    if (title) dir = Vector3RotateByAxisAngle(dir, {0, 1, 0}, -0.40f);  // القائمة يمين الشاشة والوحش يسارها
    if (hiding >= 0) {
        const World::Hide& k = world.hides[hiding];
        eye = k.pos + Vector3{sinf(k.yaw) * 0.42f, 1.52f, cosf(k.yaw) * 0.42f};
    }
    const float sh = shake_ + danger * 0.12f;
    dir = Vector3Normalize(dir + Vector3{sinf(time_ * 41), sinf(time_ * 47 + 1), sinf(time_ * 37 + 2)} * (0.010f * sh));
    const Vector3 right = Vector3Normalize(Vector3CrossProduct(dir, {0, 1, 0}));
    const float fov = cinema ? film_.fov : 62 + 26 * settings.fov + (player.running ? 3.0f : 0) - (dying > 0 ? 6 : 0);
    f.cam = {eye, eye + dir, Vector3Normalize(Vector3{0, 1, 0} + right * ((cinema ? film_.roll : player.tilt) + 0.012f * sh * sinf(time_ * 29))), fov, CAMERA_PERSPECTIVE};
    const Frustum view(MatrixMultiply(MatrixLookAt(eye, f.cam.target, f.cam.up), MatrixPerspective(fov * DEG2RAD, (double)w / h, 0.03, 90)));
    world.collect(f, eye, view, time_);
    gadgets.draw(f, world, time_);

    // الكشاف يلحق النظر بتأخر بسيط، وضوؤه يرتد عما يصيبه
    flashDir_ = Vector3Normalize(approach(flashDir_, dir, 14, std::max(dt, 0.001f)));
    f.flash.pos = eye + right * 0.17f - Vector3{0, 0.16f, 0};
    f.flash.dir = title ? Vector3Normalize(monster.head() - Vector3{0, 0.4f, 0} - f.flash.pos) : flashDir_;
    if (cinema) { f.flash.pos = film_.torch; f.flash.dir = flashDir_ = film_.torchDir; }
    float power = (cinema ? film_.lightOn : light || title) && (hiding < 0) ? 56.0f : 0;
    if (danger > 0.55f && dying <= 0) power *= sinf(time_ * 37) * sinf(time_ * 23.7f) > 0.76f - danger * 0.30f ? 0.5f : 1;
    if (title) power *= 1.3f * (sinf(time_ * 1.3f) + sinf(time_ * 3.1f) > 1.5f ? 0.2f : 1);
    f.flash.power = power;
    if (power > 0) {
        const Hit hit = world.raycast(f.flash.pos, flashDir_, 14, World::RaySight | World::RayProps);
        if (hit.hit) {
            Lamp l;
            l.pos = hit.pos + hit.normal * 0.35f;
            l.color = {1, 0.90f, 0.76f};
            l.power = power * 0.05f / (1 + hit.dist * hit.dist * 0.10f);
            l.range = 5;
            l.radius = 0.4f;
            f.extra.push_back(l);
        }
    }
    if (world.skyFlash > 0.01f && world.outdoors) {  // البرق خلف المبنى
        Lamp l;
        l.pos = {27, 15, 36};
        l.color = {0.70f, 0.82f, 1.0f};
        l.power = 5200 * world.skyFlash;
        l.range = 70;
        f.extra.push_back(l);
    }
    if (dying > 0) {  // ضوء بارد من جهة اللاعب حتى يظهر الوجه كله
        Lamp l;
        l.pos = eye + right * 0.5f + Vector3{0, 0.45f, 0};
        l.color = {0.75f, 0.85f, 1};
        l.power = 5.5f * (0.75f + 0.25f * sinf(time_ * 43));
        l.range = 5;
        f.extra.push_back(l);
    }
    if (hiding >= 0) {
        Lamp l;
        const float a = world.hides[hiding].yaw;
        l.pos = eye + Vector3{sinf(a) * 0.9f, 0.7f, cosf(a) * 0.9f};
        l.color = {0.6f, 0.75f, 1};
        l.power = 1.6f;
        l.range = 9;
        f.extra.push_back(l);
    }
    monster.draw(f, eye, f.flash, time_);
    if (monster.active() && monster.glow() > 0) {   // الفطر على ظهره يضيء ما حوله، فيُرى قادمًا من بعيد
        Lamp l;
        l.pos = monster.pos + Vector3{0, monster.ceiling ? -0.6f : 0.75f, 0};
        l.color = {0.18f, 1.0f, 0.62f};
        l.power = 2.6f * (0.7f + 0.3f * sinf(time_ * 1.6f));
        l.range = 5.5f;
        f.extra.push_back(l);
    }
    if (cinema) {
        ownHands.draw(f, eye, dir, film_.roll);
        if (ownHands.gloves > 0) gadgets.pair(f, ownHands.carry);
        if (!film_.taken) ownHands.drawTorch(f, {75.10f, 0.655f, 22.56f}, {-0.75f, 0, -0.66f});
    }
    else if (!title) hands.draw(f, player, time_);
    particles.draw(f, world, time_);

    const Room& room = world.rooms[std::max(0, world.roomAt(eye))];
    const Vector3 a = world.ambient(eye);
    const float lum = a.x * 0.2126f + a.y * 0.7152f + a.z * 0.0722f;
    exposure_ = approach(exposure_, 1 + 0.45f * (1 - smooth(0.0f, 0.08f, lum)), 1.2f, dt);
    Look& k = f.look;
    k.exposure = exposure_ * (hiding >= 0 ? 1.7f : 1) * mixf(0.6f, 1.45f, settings.brightness);
    k.density = 0.011f * room.dust;
    k.danger = danger * 0.8f;
    k.aberration = danger * 0.9f + shake_ * 0.25f + stun_ * 0.8f;
    k.stun = stun_ * 0.5f;
    k.shake = {sinf(time_ * 71) * 0.002f * shake_, sinf(time_ * 83) * 0.002f * shake_};
    k.fade = (1 - fade_) * (1 - smooth(0, 1, black_));

    const Renderer::Casters casters = [this](const Vector3& p, float range, const Frustum& fr, bool moving, std::vector<DrawItem>& o) {
        if (moving) {
            if (monster.active() && Vector3Distance(p, monster.pos) < range + 2) monster.casters(o);
            if (filming()) { if (Vector3Distance(p, actor.pos) < range + 2 && Vector3Distance(p, actor.head()) > 1.3f) actor.draw(o); }
            else if (hands.wearing && Vector3Distance(p, player.pos) < range + 2) hands.moving(o);
        }
        else { world.casters(p, range, fr, o); gadgets.casters(p, range, o); }
    };
    renderer.renderShadows(world.lamps, casters, black_ > 0.95f ? 64 : 8);
    renderer.render(f, casters, w, h, out ? out->id : 0);

    if (out) BeginTextureMode(*out);
    drawUi(in, dt);
    drawMeter();
    if (out) EndTextureMode();
}

// زر F3: أخضر عند 50 فأكثر، وأصفر عند 30 فأكثر، وأحمر دون ذلك
void Game::drawMeter() {
    if (!settings.fps || meter_.fps <= 0) return;
    UI& u = *ui;
    const float s = u.scale(), x = 14 * s, y = (state == Film ? 84 : 12) * s;
    DrawRectangleRec({x, y, 196 * s, 58 * s}, Fade(BLACK, 0.62f));
    u.text().draw(TextFormat("%d إطار في الثانية", (int)(meter_.fps + 0.5f)), x + 184 * s, y + 4 * s, 19 * s, meter_.fps >= 50 ? kGreen : meter_.fps >= 30 ? kAmber : kRed, Align::Right, true);
    u.text().draw(TextFormat("أبطأ إطار: %d ملي ثانية", (int)(meter_.slow + 0.5f)), x + 184 * s, y + 31 * s, 15 * s, kCream, Align::Right);
}

void Game::drawUi(const Input& in, float dt) {
    UI& u = *ui;
    if (state == Title) { u.drawTitle(true); return; }
    if (state == Film) {
        const Cinema& c = film_;
        const float s = u.scale();
        const float card = c.scene == Outside ? smooth(0.2f, 0.7f, c.c) * (1 - smooth(1.9f, 2.4f, c.c)) : 0;
        if (card > 0) u.text().draw("بعد مرور ساعة", u.width() / 2, u.height() * 0.5f - 24 * s, 40 * s, Fade(kCream, card), Align::Center);
        if (c.caught > 0.8f) u.fit("أمسك بك", {0, 0, u.width(), u.height()}, 54 * s, kRed, true);
        DrawRectangleRec({0, 0, u.width(), u.height() * 0.075f}, BLACK);
        DrawRectangleRec({0, u.height() * 0.925f, u.width(), u.height() * 0.075f + 1}, BLACK);
        if (fade_ < 0.5f && !c.label.empty()) u.press(key(A_Use), c.label, c.t, c.wait);
        u.text().draw("Enter لتخطي المشهد", 26 * s, 20 * s, 19 * s, Fade(kCream, smooth(1.0f, 1.8f, c.t) * (c.hint > 0 ? 0.8f : 0.4f)), Align::Left);
        u.teacher(teacher->text(), teacher->alpha(), teacher->level(), 64);
        return;
    }
    if (state == Paused) { u.dim(0.6f); u.heading("إيقاف مؤقت"); u.drawMenu(); return; }
    if (state == Options) { u.dim(0.72f); u.heading("الإعدادات"); u.drawMenu(); return; }
    if (state == Keys) { u.dim(0.78f); u.text().draw("الأزرار", u.width() / 2, 18 * u.scale(), 36 * u.scale(), kCream, Align::Center, true); u.drawMenu(); return; }

    if (hiding >= 0 && hideT_ > 0.25f && dying <= 0) u.lockerSlits();
    const float lit_ = 1 - black_;
    if (dying > 0) { if (fade_ > 0.9f) u.fit("أمسك بك", {0, 0, u.width(), u.height()}, 54 * u.scale(), kRed, true); return; }
    if (modal == None && lit_ > 0.5f) {
        u.objective(objective(), progressLine());
        Vector3 at;
        if (settings.marker && hiding < 0 && target(at)) {
            const Vector3 v = at - frame_.cam.position;
            const float d = Vector3Length(v);
            if (Vector3DotProduct(v, player.dir()) > 0.1f && d > 2.2f) {
                const Vector2 p = GetWorldToScreenEx(at, frame_.cam, (int)u.width(), (int)u.height());
                if (p.x > 0 && p.x < u.width() && p.y > 0 && p.y < u.height()) u.marker(p, d, 0.8f);
            }
        }
        if (hiding < 0) {
            u.crosshair(hands.aimed, hands.wearing, hands.drawn);
            if (lit >= 0) u.prompt(key(A_Use), uses_[lit].label);
            else if (player.grounded) for (const World::Hide& k : world.hides) {
                const Vector3 q = k.pos + Vector3{sinf(k.yaw), 0, cosf(k.yaw)} * 0.9f;
                if (Vector3Distance({player.pos.x, k.pos.y, player.pos.z}, q) < 1.25f) { u.prompt(key(A_Hide), "اختبئ في الخزانة"); break; }
            }
            if (hands.wearing && hands.aimed >= 0 && lit < 0) {
                const int a = hands.aimed;
                const bool carry = hands.hand[0].carry >= 0 || hands.hand[1].carry >= 0;
                const std::string both = key(A_LeftHand) + " أو " + key(A_RightHand);
                std::string label = "أطلق يدك";
                if (a >= I_Item && a < I_Kind) label = "أمسك: " + lessons.sort[a - I_Item].name;
                else if (a >= I_Kind && a < I_Kind + 20) label = "ضعه في: " + binNames()[a - I_Kind];
                else if (a == I_Palm) label = "ضع كفك على الماسح";
                else if (a == I_BinLiving || a == I_BinDead) label = std::string(carry ? "ضعه في حاوية: " : "") + (a == I_BinLiving ? "حي" : "غير حي");
                else if (a == I_Source1 || a == I_Source2 || a == I_Source3) label = "أمسك المصدر، ولا تترك الزر";
                else if (a == I_Sink1 || a == I_Sink2 || a == I_Sink3) label = "أمسك المقبس باليد الأخرى";
                else if (a == I_Vent) label = "انزع الغطاء";
                else if (a >= I_Task) { const Task* t = task(); label = !t ? "" : t->kind == "power" ? (a % 10 ? "أمسك المقبس باليد الأخرى" : "أمسك المصدر، ولا تترك الزر") : t->kind == "palm" ? "ضع كفك على الماسح" : "أطلق يدك"; }
                else if (a >= I_Tile) label = "المس";
                if (!(player.speed() > 2 && a >= I_Tile && a < I_Task)) u.prompt(both, label);
            }
        } else u.prompt(key(A_Hide), "اخرج", 3);
    }
    switch (modal) {
        case Reading:
            u.dim(0.35f);
            u.note(lessons.notes[page], u.card(), readAge_);
            if (!teacher->busy() || teacher->text().empty()) u.prompt(key(A_Use), "أغلق", 3);
            break;
        case Notebook: {
            std::vector<char> have(lessons.notes.size());
            for (size_t i = 0; i < have.size(); i++) have[i] = known((int)i);
            const int p = u.notebook(lessons.notes, have, page, objective(), in.ui);
            if (p >= 0 && p != page) { page = p; audio.play("page", 0.5f); }
            break;
        }
        case Keypad: {
            const Task* job = task();
            const bool vault = progress.step == Q_Vault;
            const std::string answer = job ? job->answer : vault ? "364" : "1000000";
            const int v = u.keypad(job ? job->question : vault ? "فوق الممالك، ثم الممالك، ثم حقيقية النوى" : "كم مليجرامًا في الكيلوجرام؟", (int)answer.size(), typed, wrong_, in.ui);
            if (v < 0) break;
            audio.play("tick", 0.6f, 0.9f + 0.03f * v);
            if (v < 10) { if (typed.size() < 9) typed += std::to_string(v); }
            else if (v == 10) { if (!typed.empty()) typed.pop_back(); }
            else if (typed == answer) {
                modal = None;
                if (!automated) DisableCursor();
                if (job) { audio.play("unlock", 0.8f); finishTask(); break; }
                setStep(vault ? Q_Wet : Q_Quiz);
                if (vault) spawnMonster(true);
                audio.play("done", 0.8f);
                audio.play("unlock", 0.8f);
                u.toast(vault ? "صحيح. ثلاث فوق ممالك، وست ممالك، أربع منها حقيقية النوى." : "صحيح. الكيلوجرام 1000 جرام، وكل جرام 1000 مليجرام.", 5);
            } else {
                typed.clear();
                wrong_ = 0.7f;
                audio.play("wrong", 0.7f);
                u.toast(job ? job->hint : vault ? "عدّ الحلقات الكبيرة، ثم الكرات كلها، ثم كرات الحلقة الثالثة. راجع محطة النظام الحديث." : "الكيلوجرام 1000 جرام، والجرام 1000 مليجرام. اضربهما.", 5, true);
            }
            break;
        }
        case Test: {
            bool next = false;
            const int o = u.quiz(lessons, quiz, in.ui, next);
            if (o >= 0) answer(o);
            if (next) {
                quiz.chosen = -1;
                quiz.cursor = 0;
                if (++quiz.at >= (int)quiz.pick.size()) {
                    quiz.at = (int)quiz.pick.size() - 1;
                    modal = Report;
                    const float share = (float)quiz.right / quiz.pick.size();
                    const bool pass = share >= lessons.chapters[quiz.chapter].pass;
                    int& best = quiz.chapter > 1 ? progress.later[quiz.chapter - 2] : quiz.chapter ? progress.best2 : progress.best;
                    best = std::max(best, (int)roundf(share * 100));
                    teacher->cut(!pass ? "quiz_fail" : quiz.chapter > 1 ? "w" + std::to_string(quiz.chapter + 1) + "_pass" : quiz.chapter ? "quiz2_pass" : "quiz_pass");
                    audio.play(pass ? "done" : "wrong", 0.8f);
                    alarm_ = 0;
                    save();
                }
            }
            break;
        }
        case Report: {
            const bool pass = (float)quiz.right / quiz.pick.size() >= lessons.chapters[quiz.chapter].pass;
            if (u.report(lessons, quiz, pass, progress.time / 60, progress.caught, in.ui)) {
                modal = None;
                if (!automated) DisableCursor();
                if (pass && task()) finishTask();
                else if (pass && quiz.chapter) { setStep(Q_Run); monster.despawn(); burst_ = false; }
                else if (pass) { setStep(Q_Gate); say("gate_1"); }
            }
            break;
        }
        case Ending: {
            static const char* const nth[9] = {"", "الأول", "الثاني", "الثالث", "الرابع", "الخامس", "السادس", "السابع", "الثامن"};
            const int n = wing();
            std::string marks;
            for (int k = 1; k <= n; k++) marks += (k > 1 ? "  -  " : "") + std::to_string(k) + ": " + std::to_string(k > 2 ? progress.later[k - 3] : k == 2 ? progress.best2 : progress.best) + "%";
            std::vector<std::string> rows = {"نتائج التقويم في كل جناح", marks, "صفحات الدفتر: " + std::to_string(noteCount()) + " من " + std::to_string(lessons.notes.size()),
                          "الوقت: " + std::to_string((int)(progress.time / 60)) + " دقيقة", "أمسك بك الوحش: " + std::to_string(progress.caught)};
            if (n >= 8) rows.insert(rows.begin(), {"طرق الأستاذ عبدالرحمن سبعة أبواب، وقال الحقيقة عند كل باب.", "وبقي الوحش خلف البوابة التي أنزلتها بيدك.", ""});
            if (u.ending(n >= 8 ? "معمل الأحياء الحيوية" : std::string("انتهى الجناح ") + nth[n], n >= 8 ? "النهاية" : std::string("الجناح ") + nth[n + 1] + " قريبًا", endAge_,
                         rows, in.ui)) openTitle();
            u.toastTop = 0.017f;
            return;
        }
        default: break;
    }
    if (modal != Notebook && modal != Report && modal != Ending) u.teacher(teacher->text(), teacher->alpha(), teacher->level());
    u.toastTop = modal == Keypad ? 0.015f : 0.17f;
    u.drawToast(dt);
}

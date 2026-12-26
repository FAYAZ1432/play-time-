// المشهد الافتتاحي: تمشي الشخصية وتنظر وحدها، ويضغط اللاعب زر التفاعل عند كل فعل. في بيته ليلًا تصله رسالة من هاتف أبيه المفقود: «تعال»،
// فيأخذ كشافه ويخرج إلى المصنع، فيُفتح له الباب وحده ثم ينغلق خلفه. وحين يقترب من القفازين
// ينزل الوحش من السقف، فيخطفهما ويهرب إلى غرفة التجهيز.
#include <algorithm>
#include <cmath>
#include "Game.h"

namespace {
constexpr Vector3 kSeat = {73, 0, 19.45f}, kPhoto = {73.52f, 0.93f, 18.55f}, kTorch = {75.10f, 0.66f, 22.56f}, kGloves = {21.45f, 1.10f, 30.52f}, kPounce = {16.75f, 0.90f, 31.95f};
enum Act { None, TakeTorch, OpenRoom, TakeGloves, ShutDoor };
constexpr float kReach = 0.34f;        // زمن وصول اليد إلى ما تأخذه
}

void Game::scene(int next) {
    Cinema& f = film_;
    f.scene = next;
    f.c = 0;
    f.label.clear();
    f.wait = -1;
    f.waited = 0;
    f.leg = 0;
}

void Game::startFilm() {
    placeAtSpawn();
    state = live_ = Film;
    film_ = {};
    teacher->hush();
    world.outdoors = false;       // حتى يصل إلى المصنع
    particles.reset();
    particles.rain = 0.6f;        // عند عتبة البيت
    for (auto [k, speed] : {std::pair{"front", 0.36f}, {"start", 1.7f}, {"office", 0.5f}, {"home", 0.9f}, {"street", 0.8f}}) {
        Door& d = world.doors[world.door(k)];
        d.open = d.target = 0;
        d.speed = speed;
        world.solids[d.solid].on = true;
        world.markLampsNear(d.pos, 0.5f);
    }
    for (Gadget& g : gadgets.all) if (g.type == Gadget::Gloves) { g.pos = kGloves; g.room = world.findRoom("hall"); g.shown = true; }
    for (LampLogic& l : world.lampLogic) if (l.group == 1) l.base = 1;
    world.moveProp(world.things["seat"], trs({73.0f, 0, 19.70f}, PI));
    player.place(kSeat, 0);
    player.pitch = 0.06f;
    actor.place(kSeat, 0);
    actor.aim = actor.look = 0;
    film_.eye = player.eye() - Vector3{0, 0.40f, 0};
    film_.dir = film_.torchDir = player.dir();
    ownHands.phone = ownHands.torch = 0;
    ownHands.glow = 1;
    ownHands.gloves = ownHands.reachK = ownHands.show = 0;
}

// يعيد العالم كما كان قبل المشهد
void Game::clearFilm() {
    world.outdoors = false;
    world.skyFlash = 0;
    world.lampLogic[world.pane].base = 0;
    particles.rain = 0;
    particles.reset();
    danger = shake_ = fade_ = 0;
    monster.despawn();
    for (auto [k, speed] : {std::pair{"front", 0.36f}, {"start", 0.45f}, {"office", 1.2f}, {"home", 0.9f}, {"street", 0.8f}}) {
        Door& d = world.doors[world.door(k)];
        d.open = d.target = d.rattle = 0;
        d.speed = speed;
        world.solids[d.solid].on = true;
        world.markLampsNear(d.pos, 0.5f);
    }
    for (Gadget& g : gadgets.all) if (g.type == Gadget::Gloves) { g.pos = world.marks["gloves"]; g.room = world.findRoom("start"); }
    live_ = Play;
}
void Game::endFilm() {
    clearFilm();
    state = Play;
    enterFactory();
}

void Game::film(const Input& in, float dt) {
    Cinema& f = film_;
    const float real = dt;
    f.t += real;
    f.hint = in.ui.moved ? 1.5f : f.hint - real;
    if (f.t > 0.5f && in.ui.ok) { endFilm(); return; }
    if (in.pause) { openPause(); return; }
    // لحظة خطف القفازين تبطؤ قليلًا
    const float sinceGrab = f.grab >= 0 ? f.c - f.grab : -1;
    if (f.act == TakeGloves || (sinceGrab >= 0 && sinceGrab < 0.30f)) dt *= 0.42f;
    if (f.wait >= 0) dt *= 0.22f;       // والزمن يكاد يقف حتى يضغط
    const float before = f.c;
    f.c += dt;
    const float c = f.c;
    auto at = [&](float when) { return before < when && c >= when; };
    auto after = [&](float since, float when) { return since >= 0 && before < since + when && c >= since + when; };

    Door &front = world.doors[world.door("front")], &start = world.doors[world.door("start")], &office = world.doors[world.door("office")], &door = world.doors[world.door("home")];
    const Vector3 up = {0, 1, 0};
    PlayerInput mv;
    player.stamina = 1;
    player.winded = false;
    // الفأرة تلتفت قليلًا فقط، ثم يعود النظر إلى المشهد
    f.glance.x = std::clamp(f.glance.x + in.move.lookX, -0.40f, 0.40f) * expf(-0.9f * real);
    f.glance.y = std::clamp(f.glance.y - in.move.lookY, -0.22f, 0.22f) * expf(-0.9f * real);

    auto pull = [&](Vector3 p, float rate) {
        const Vector3 d = Vector3Normalize(p - f.eye);
        const float yaw = atan2f(d.x, -d.z), turn = fmodf(yaw - player.yaw + 5 * PI, 2 * PI) - PI, q = 1 - expf(-rate * dt);
        player.yaw += turn * q;
        player.pitch += (asinf(std::clamp(d.y, -1.0f, 1.0f)) - player.pitch) * q;
    };
    // يمشي إلى نقطة أيًا كانت جهة نظره
    auto walk = [&](Vector3 to, float pace, bool run = false) {
        const Vector3 d = {to.x - player.pos.x, 0, to.z - player.pos.z};
        const float len = Vector3Length(d);
        if (len < 0.30f) return true;
        const Vector3 n = d * (pace * (run ? 1 : std::min(1.0f, 0.35f + len)) / len);
        mv.forward = n.x * sinf(player.yaw) - n.z * cosf(player.yaw);
        mv.right = n.x * cosf(player.yaw) + n.z * sinf(player.yaw);
        mv.run = run;
        return false;
    };
    auto along = [&](std::initializer_list<Vector3> way, float pace, bool run = false) {
        if (f.leg < way.size() && walk(way.begin()[f.leg], pace, run)) f.leg++;
        return f.leg >= way.size();
    };
    // تظهر «اضغط E» وينتظره المشهد؛ وحين يضغط تمتد اليد
    f.label.clear();
    const bool pressing = f.wait >= 0;
    f.wait = -1;
    auto offer = [&](const char* label, int act, Vector3 grip, float limit = 0) {
        if (f.act) return;
        f.label = label;
        if (limit > 0) { f.waited = pressing ? f.waited + real : 0; f.wait = std::max(0.0f, 1 - f.waited / limit); }
        if (in.use) { f.act = act; f.actT = 0; f.actAt = grip; f.label.clear(); f.wait = -1; }
    };
    auto phone = [&](int message, float seconds) { f.message = message; f.phone = seconds; };
    bool done = false;                                  // وصلت اليد في هذا الإطار
    if (f.act) { const float was = f.actT; f.actT += dt; done = was < kReach && f.actT >= kReach; }

    switch (f.scene) {
        case Desk: {   // جالس إلى مكتبه تحت المطر، فتصله الرسالة من هاتف أبيه الذي اختفى مع العاملين
            if (at(2.3f) || at(2.5f)) f.bolt = 0.8f;
            if (at(3.9f)) audio.play("thunder", 0.35f, 0.8f);
            if (c > 2.8f && f.read < 0) pull(kPhoto, 2.2f);
            for (int k = 0; k < 40; k++) if (f.read < 0 && at(4.6f + 3.2f * k)) { f.message = 1; audio.play("phone_buzz", 0.8f); }
            if (c > 4.6f && f.read < 0) {
                f.label = "لقراءة الرسالة";
                if (in.use) { f.read = c; f.label.clear(); phone(1, 6.0f); audio.play("cloth", 0.4f); }
            }
            if (f.read >= 0 && f.phone > 0.8f) pull(f.eye + Vector3{sinf(player.yaw) * 1, -0.32f, -cosf(player.yaw)}, 3);
            if (after(f.read, 2.7f)) { f.message = 2; audio.play("phone_buzz", 0.8f); }
            if (after(f.read, 6.6f)) { scene(Home); f.read = -1; audio.play("cloth", 0.7f); audio.playAt("scrape", kSeat, 0.25f, 1.5f, 10); world.moveProp(world.things["seat"], trs({72.35f, 0, 20.35f}, PI * 0.86f)); }
            break;
        }
        case Home: {   // يأخذ الكشاف، ويفتح الباب، فإذا هو أمام المصنع
            if (!f.taken) {
                pull(kTorch, 3);
                const bool near = c > 0.8f && walk({74.65f, 0, 21.55f}, 0.62f);
                if (near || f.act) offer("لأخذ الكشاف", TakeTorch, kTorch);
                if (done && f.act == TakeTorch) { f.taken = f.lightOn = true; audio.play("torch", 0.6f); audio.play("pickup", 0.5f); }
            } else if (!f.act || f.act == OpenRoom) {
                pull(door.target < 0.5f ? door.pos + up * 1.35f : Vector3{81.5f, 1.45f, 21}, door.target < 0.5f ? 3.2f : 7);
                if (door.target < 0.5f) {
                    if (walk({75.15f, 0, 20.95f}, 0.62f) || f.act) offer("لفتح الباب", OpenRoom, {76.17f, 1.04f, 20.60f});
                    if (done) { door.target = 1; f.read = c; f.bolt = 1; audio.playAt("latch", door.pos + up, 0.8f, 1, 12); audio.playAt("creak", door.pos + up, 0.6f, 1.1f, 12); }
                } else if (c > f.read + 0.55f) walk({79, 0, 21}, 0.7f);
            }
            if (after(f.read, 0.5f)) audio.play("thunder", 0.7f, 1);
            if (f.read >= 0 && c > f.read + 1.9f) {
                scene(Outside);
                f.read = -1;
                world.outdoors = true;
                particles.reset();
                particles.rain = 1;
                door.open = door.target = 0;
                f.bolt = 0;
                player.place({24.5f, 0, 60.4f}, 0);
                player.pitch = 0.05f;
                actor.place(player.pos, 0);
                f.torchDir = {0, 0, -1};
            }
            break;
        }
        case Outside: {   // الأستاذ يحذر، والرسالة الثانية تدعوه، فيُفتح الباب وحده
            const bool reading = f.called && (f.read < 0 || c < f.read + 3.9f);
            if (c > 2.6f && !reading) {
                if (f.opened) along({{24, 0, 46}, {24, 0, 42.4f}}, 0.72f);
                else walk({24.05f, 0, 49.9f}, c < 4.5f ? 0.5f : 0.72f);
            }
            pull(player.pos.z > 55.5f ? Vector3{24.1f, 5.2f, 45} : f.opened ? Vector3{24, 1.6f, 38} : front.pos + up * 1.6f, player.pos.z > 55.5f ? 1.4f : 2.2f);
            if (at(3.9f) || at(4.1f) || at(4.9f)) f.bolt = 1;
            if (at(4.7f)) audio.play("thunder", 1.0f, 0.95f);
            if (!f.warned && c > 3 && (player.pos.z < 56 || c > 10)) { f.warned = true; teacher->cut("film_1"); }
            if (f.warned && !f.called && player.pos.z < 50.4f && !teacher->busy()) { f.called = true; f.scare = c; f.message = 3; }
            if (f.called && f.read < 0) {
                for (int k = 0; k < 40; k++) if (after(f.scare, 0.02f + 3.2f * k)) audio.play("phone_buzz", 0.7f);
                f.label = "لقراءة الرسالة";
                if (in.use) { f.read = c; phone(3, 2.6f); audio.play("cloth", 0.4f); f.label.clear(); }
            }
            if (after(f.read, 1.9f)) { audio.playAt("unlock", front.pos + up, 1.0f, 0.8f, 30); front.rattle = 0.5f; }
            if (after(f.read, 2.4f)) { f.opened = true; front.target = 1; audio.playAt("creak", front.pos + up, 1.0f, 0.62f, 30); }
            if (after(f.read, 4.6f)) f.bolt = 1;
            if (after(f.read, 5.4f)) audio.play("thunder", 0.8f, 1.05f);
            if (player.pos.z < 43.0f) { scene(Hall); f.scare = f.read = -1; front.speed = 7; front.target = 0; }
            break;
        }
        case Hall: {   // ينغلق الباب، ويتفقد القاعة، والقفازان في واجهة عرض عند الجدار البعيد
            if (at(0.12f)) {
                audio.playAt("slam", front.pos + up, 1.7f, 1, 40);
                shake_ = 1.6f;
                particles.puff(front.pos + Vector3{0, 0.4f, -0.5f}, 0.6f, 8);
            }
            // يلتفت إلى الباب، ويجرب هاتفه، ثم يدور حول القاعة حتى يرى القفازين
            if (c > 0.15f && c < 5.0f) pull(front.pos + up * 1.4f, c < 1.2f ? 6 : 2);
            else if (c >= 5.0f) {
                along({{28.3f, 0, 40.6f}, {28.3f, 0, 36}, {25.9f, 0, 33.0f}, {22.6f, 0, 31.7f}}, 0.78f);
                pull(c > 7.6f && c < 9.0f ? office.pos + up * 1.4f : f.leg == 0 ? Vector3{28.6f, 1.5f, 36} : kGloves + up * 0.2f, 2.2f);
            }
            if (at(0.9f)) teacher->cut("film_2");
            if (at(1.25f)) { front.rattle = 0.7f; audio.playAt("door_iron", front.pos + up, 0.7f, 0.7f); }
            if (at(2.5f)) { phone(4, 2.4f); audio.play("phone_dead", 0.6f); }
            if (at(6.2f)) audio.playAt("far", {40, 1, 38}, 1.6f, 0.75f, 40);
            if (at(7.4f)) { office.target = 0.42f; audio.playAt("creak", office.pos + up, 1.0f, 0.7f, 30); }
            const float d = Vector2Distance({player.pos.x, player.pos.z}, {kGloves.x, kGloves.z});
            if ((c > 4.5f && d < 5.0f) || c > 24) {
                scene(Scare);
                // فوقه من الجهة الأخرى، فيبقى طريق القفازين مفتوحًا
                Vector3 away = Vector3Normalize(Vector3{player.pos.x - kGloves.x, 0, player.pos.z - kGloves.z});
                if (d < 1) away = {0.8f, 0, 0.6f};
                auto roofed = [](Vector3 p) { return Vector3{std::clamp(p.x, 16.0f, 31.6f), 5.62f, std::clamp(p.z, 31.6f, 40.4f)}; };
                f.above = roofed(player.pos + away * 3.8f);
                f.perch = roofed(player.pos + away * 6.6f);
                monster.pose(f.perch, atan2f(-away.x, away.z), true);
            }
            break;
        }
        case Scare: {   // الوحش على السقف
            if (at(0.2f) || at(1.0f)) { audio.playAt("scrape", f.perch, 1.1f, 0.75f, 26); particles.puff(f.perch + Vector3{0.4f, 0.4f, 0.4f}, 0.35f, 6); }
            if (at(1.1f)) audio.playAt("growl", f.perch, 1.3f, 0.6f, 30);
            monster.script(Vector3Lerp(f.perch, f.above, smooth(0.5f, 2.7f, c)), f.eye);
            pull(c < 1.2f ? kGloves + up * 0.2f : monster.head(), c > 1.8f ? 7 : 3);
            if (at(2.0f)) { teacher->cut("film_3"); audio.play("stinger", 0.8f); }
            if (at(2.6f)) { monster.state = Monster::Chase; audio.playAt("scream", monster.head(), 1.4f, 0.7f, 40); shake_ = 1; }
            if (c > 3.4f) { scene(Chase); f.beast = f.above; f.trail.clear(); f.step = 0; f.grab = f.caught = -1; monster.ceiling = false; }
            break;
        }
        case Chase: {   // يخطف القفازين والوحش خلفه، فيقفز أمامه، فيدور بين المقاعد إلى الباب الأخضر
            if (f.trail.empty() || Vector3Distance(f.trail.back(), player.pos) > 0.25f) f.trail.push_back(player.pos);
            const bool took = f.grab >= 0;
            const float since = took ? c - f.grab : 0;
            bool face = false;
            auto hunt = [&](float speed) {
                Vector3 to = player.pos;
                if (f.step < f.trail.size()) to = f.trail[f.step];
                Vector3 d = {to.x - f.beast.x, 0, to.z - f.beast.z};
                const float len = Vector3Length(d);
                if (len < 0.35f && f.step < f.trail.size()) f.step++;
                if (len > 0.01f) f.beast = f.beast + d * (std::min(len, speed * dt) / len);
                f.beast.y = approach(f.beast.y, 0.90f, 8, dt);
            };
            if (f.caught >= 0) {
                f.caught += real;
                pull(monster.head(), 14);
                face = true;
                if (f.caught > 1.9f) {   // يعيد المطاردة من أولها
                    f.fails++;
                    f.caught = f.grab = -1;
                    f.c = 0;
                    f.leg = 0;
                    f.waited = 0;
                    f.trail.clear();
                    f.step = 0;
                    f.above = {28.6f, 5.62f, 36.0f};
                    f.beast = f.above;
                    ownHands.gloves = 0;
                    start.open = start.target = 0;
                    for (Gadget& g : gadgets.all) if (g.type == Gadget::Gloves) g.shown = true;
                    player.place({25.6f, 0, 33.0f}, 0);
                    player.yaw = atan2f(kGloves.x - 25.6f, -(kGloves.z - 33.0f));
                    monster.pose(f.above, PI * 1.2f, true);
                    monster.state = Monster::Chase;
                    monster.ceiling = false;
                    shake_ = 0;
                    break;
                }
            } else if (!took) {
                const float k = sat(c / 0.42f);
                if (k < 1) { f.beast = f.above; f.beast.y = mixf(f.above.y, 0.90f, k * k); }
                if (at(0.42f)) { audio.playAt("thud", f.beast, 1.6f, 0.7f, 40); shake_ = 1.3f; }
                if (c > 0.9f) hunt(2.6f);
                if (at(1.9f) || at(6.0f)) audio.playAt("roar", monster.head(), 1.3f, 0.8f, 40);
                if (c > 0.45f) pull(kGloves + up * 0.05f, 6);
                if ((c > 0.6f && along({{21.9f, 0, 31.70f}}, 1, true)) || f.act) offer("لأخذ القفازين", TakeGloves, kGloves + Vector3{0, 0.03f, 0.02f}, 3.0f);
                if (f.wait == 0) { f.caught = 0; f.label.clear(); f.wait = -1; f.beast = player.pos + Vector3{1.2f, 0.90f, 0.9f}; audio.playAt("scream", monster.head(), 1.5f, 0.8f, 40); audio.play("stinger", 0.7f); shake_ = 2.2f; }
                if (done && f.act == TakeGloves) {
                    f.grab = c;
                    for (Gadget& g : gadgets.all) if (g.type == Gadget::Gloves) g.shown = false;
                    ownHands.gloves = 1;
                    audio.play("glove_on", 1.0f);
                    audio.play("cloth", 0.8f);
                }
            } else if (since < 1.75f) {   // قفزة من فوقه، ثم زئير في وجهه
                const float k = sat((since - 0.40f) / 0.75f);
                if (k <= 0) f.perch = f.beast;
                f.beast = Vector3Lerp(f.perch, kPounce, k);
                f.beast.y += sinf(k * PI) * 2.4f;
                face = k > 0.35f;
                if (after(f.grab, 0.40f)) audio.playAt("growl", monster.head(), 1.2f, 0.9f, 30);
                if (after(f.grab, 1.15f)) { audio.playAt("thud", kPounce, 1.7f, 0.65f, 40); audio.playAt("roar", kPounce + up, 1.6f, 0.75f, 40); shake_ = 1.9f; particles.puff(kPounce - Vector3{0, 0.7f, 0}, 0.7f, 10); }
                if (after(f.grab, 1.20f)) { start.target = 1; audio.playAt("creak", start.pos + up, 1.2f, 0.8f, 40); f.trail.clear(); f.step = 0; }
                if (since > 0.40f && since < 1.45f) { f.leg = 0; pull(since < 0.75f ? kPounce + up * 0.6f : monster.head(), 8); }
            } else {
                // حول العمود ثم بين المقاعد إلى غرفة التجهيز
                static const Vector3 way[] = {{20.4f, 0, 33.2f}, {22.65f, 0, 35.4f}, {22.65f, 0, 39.4f}, {17.6f, 0, 39.75f}, {12.6f, 0, 39.9f}, {10.7f, 0, 39.95f}};
                if (f.leg < std::size(way)) {
                    if (walk(way[f.leg], 1, f.leg + 1 < std::size(way))) f.leg++;
                    const Vector3 ahead = way[std::min(f.leg, std::size(way) - 1)];
                    pull(f.leg + 1 < std::size(way) ? Vector3{ahead.x, 1.35f, ahead.z} : start.pos + up * 1.5f, 6.5f);
                } else {
                    pull(start.pos + up * 1.4f, 9);
                    if (start.target > 0.5f) offer("لإغلاق الباب", ShutDoor, start.pos + Vector3{-0.35f, 1.15f, 0.55f}, 2.6f);
                    if ((done && f.act == ShutDoor) || f.wait == 0) { start.speed = 3.2f; start.target = 0; f.label.clear(); f.wait = -1; }
                }
                hunt((since < 2.6f ? 2.6f : since < 9 ? 4.3f : 5.0f));
                if (after(f.grab, 3.4f) || after(f.grab, 5.6f) || after(f.grab, 8.4f)) audio.playAt("roar", monster.head(), 1.4f, 0.75f, 40);
                if (after(f.grab, 2.6f) || after(f.grab, 5.2f)) audio.play("pant", 0.55f);
                if (player.pos.x < 14.4f) f.beast.x = std::max(f.beast.x, 14.75f);         // لا يدخل الغرفة الآمنة
            }
            if (f.caught < 0 && c > 1 && !took && f.wait < 0 && !f.act && Vector2Distance({f.beast.x, f.beast.z}, {player.pos.x, player.pos.z}) < 1.15f) {
                f.caught = 0;
                f.act = 0;
                shake_ = 2.2f;
                audio.playAt("scream", monster.head(), 1.5f, 0.8f, 40);
                audio.play("stinger", 0.7f);
            }
            monster.script(f.beast, player.pos.x < 13.4f ? Vector3{11, 1.4f, 40} : f.eye, face);
            if (took && start.target < 0.5f && since > 1.9f) {
                player.pos.x = std::min(player.pos.x, 12.55f);
                if (start.open < 0.37f) {
                    scene(Safe);
                    audio.playAt("slam", start.pos + up, 1.8f, 1.15f, 40);
                    shake_ = 2;
                    particles.burst(start.pos + Vector3{-0.1f, 1.2f, -0.9f}, {-1, 0.2f, 0}, 30, 4, {255, 190, 110, 255});
                }
            }
            break;
        }
        case Safe: {   // الباب صمد، والقفازان في يده
            pull(start.pos + up * 1.5f, 4);
            monster.script({14.75f + 0.10f * sinf(c * 13), 0.9f, 40}, {11, 1.4f, 40});
            if (at(0.8f) || at(1.45f) || at(2.05f) || at(3.1f)) {
                start.rattle = 0.7f;
                shake_ = 1.2f;
                audio.playAt("thud", start.pos + Vector3{0.3f, 1, 0}, 1.5f, 0.6f, 30);
                audio.playAt("scrape", start.pos + Vector3{0.3f, 1.4f, 0}, 1.2f, 0.7f, 30);
            }
            if (at(0.3f) || at(3.8f)) audio.play("pant", 0.55f);
            if (at(1.15f)) {
                for (LampLogic& l : world.lampLogic) if (l.group == 1) l.base = 0;
                audio.play("zap", 0.8f, 0.7f);
                particles.burst({10.8f, 3.2f, 41.5f}, {0, -1, 0}, 30, 3, {255, 210, 140, 255});
            }
            if (c > 3.2f && monster.active()) monster.despawn();
            if (at(4.3f)) audio.playAt("growl", {17, 1, 38}, 0.9f, 0.6f, 30);
            if (c > 4.6f && f.worn < 0) {
                f.label = "لارتداء القفازين";
                if (in.use) { f.worn = c; f.label.clear(); audio.play("glove_on", 0.9f); audio.play("cloth", 0.5f); }
            }
            if (f.worn >= 0 && c > f.worn + 1.7f) { endFilm(); return; }
            break;
        }
    }
    if (f.act && f.actT > kReach + 0.42f) f.act = 0;

    // المشي وخطواته
    if (f.act) mv.forward = mv.right = 0;
    player.update(world, mv, dt);
    if (f.scene == Desk) player.pos = kSeat;
    if (state != Film) return;
    feet();
    actor.walk(dt, player.pos, 60);
    actor.pos = player.pos;

    // البرق
    f.bolt = std::max(0.0f, f.bolt - dt * 2.3f);
    world.skyFlash = f.bolt * f.bolt * (0.75f + 0.25f * sinf(time_ * 90));
    world.lampLogic[world.pane].base = f.scene <= Home ? 1 + 9 * world.skyFlash : 0;

    // اليدان: الهاتف يرتفع للقراءة، واليسرى تمتد إلى ما تأخذه
    const bool safe = f.scene == Safe;
    f.phone = std::max(0.0f, f.phone - dt);
    ownHands.phone = approach(ownHands.phone, f.phone > 0 ? 1 : 0, 6.5f, dt);
    if (ownHands.phone < 0.004f) ownHands.phone = 0;
    ownHands.torch = approach(ownHands.torch, !f.lightOn ? 0 : f.phone > 0 ? 0.62f : 1, 6, dt);
    ownHands.screen(text, f.message, true);
    ownHands.reach = f.actAt;
    ownHands.reachK = !f.act ? 0 : smooth(0, kReach, f.actT) * (1 - smooth(kReach + 0.05f, kReach + 0.42f, f.actT));
    ownHands.curl = f.act ? (f.actT < kReach ? mixf(0.30f, 0.04f, smooth(0, kReach * 0.6f, f.actT)) + 0.45f * smooth(kReach * 0.80f, kReach, f.actT) : 0.80f) : ownHands.gloves > 0 ? 0.80f : 0.3f;
    ownHands.show = ownHands.gloves > 0 ? (safe ? mixf(0.30f, 1, smooth(3.6f, 4.6f, c)) * (f.worn < 0 ? 1 : 1 - 0.35f * smooth(f.worn, f.worn + 0.8f, c)) : 0.30f) : 0;

    // العين
    f.eye = player.eye();
    if (f.scene == Desk || (f.scene == Home && c < 0.9f)) f.eye.y -= 0.40f * (f.scene == Desk ? 1 : 1 - smooth(0, 0.9f, c));     // جالس، ثم يقوم
    const float gy = player.yaw + f.glance.x, gp = std::clamp(player.pitch + f.glance.y, -1.4f, 1.4f);
    f.dir = Vector3Normalize(Vector3{sinf(gy) * cosf(gp), sinf(gp), -cosf(gy) * cosf(gp)} + Vector3{sinf(time_ * 0.8f) * 0.004f, sinf(time_ * 1.3f) * 0.005f, cosf(time_ * 0.7f) * 0.004f});
    // يميل بجسمه نحو ما يأخذه، فتصل إليه ذراعه بطولها الحقيقي
    if (f.act) {
        const Vector3 to = f.actAt - f.eye;
        const float far = Vector3Length(to);
        f.eye = f.eye + to * (std::clamp(far - 0.80f, 0.0f, 0.95f) / far * ownHands.reachK);
        pull(f.actAt + up * 0.05f, 5);
    }
    f.roll = player.tilt + sinf(player.bob) * 0.012f * player.bobAmp;
    const bool fear = f.scene == Scare || f.scene == Chase;
    f.fov = approach(f.fov, f.phone > 0.3f ? 50 : safe && c > 3.6f ? 56 : f.scene == Desk ? 58 : player.running ? 76 : fear ? 70 : 66, f.phone > 0.3f ? 5 : 4, dt);
    f.torchDir = Vector3Normalize(approach(f.torchDir, f.dir, 11, dt));
    ownHands.beam = Vector3Normalize(f.torchDir + Vector3{0, 0.03f, 0} + Vector3{sinf(time_ * 1.7f), cosf(time_ * 2.1f), sinf(time_ * 1.3f)} * 0.006f);
    ownHands.bob = player.bob;
    ownHands.bobAmp = player.bobAmp * (player.running ? 2.2f : 1.4f);
    ownHands.shake = fear || safe ? 1 : f.scene == Hall ? 0.5f : 0.15f;
    const Vector3 r = Vector3Normalize(Vector3CrossProduct(f.dir, up));
    f.torch = f.eye + r * 0.20f - Vector3{0, 0.17f, 0} + f.dir * 0.50f;

    danger = approach(danger, f.scene == Chase || (f.scene == Scare && c > 2.4f) ? 0.55f : 0, 2.5f, dt);
    shake_ = approach(shake_, 0, 4.5f, dt);
    switch (f.scene) {
        case Desk: fade_ = 1 - smooth(0.2f, 2.0f, c); break;
        case Home: fade_ = f.read >= 0 ? smooth(1.0f, 1.8f, c - f.read) : 0; break;
        case Outside: fade_ = 1 - smooth(1.9f, 3.1f, c); break;
        case Chase: fade_ = f.caught >= 0 ? smooth(0.45f, 1.0f, f.caught) : f.fails ? 1 - smooth(0, 0.35f, c) : 0; break;
        case Safe: fade_ = f.worn >= 0 ? smooth(f.worn + 0.6f, f.worn + 1.6f, c) : 0; break;
        default: fade_ = 0;
    }
    teacher->update(dt);
    Prey prey;
    prey.pos = player.pos;
    prey.eye = f.eye;
    monster.update(dt, time_, world, prey, audio);
    particles.update(dt, world, f.eye, audio);
    world.update(dt, time_, monster.pos, monster.active());
    doorNoises();
    sounds(dt);
}

// الأجنحة من الثالث إلى الثامن: كل جناح قائمة مهام في assets/data/wingN.json، وهذا الملف ينفذها.
// أنواع المهام:
//   read   اقرأ محطات keys             board  صِل على الشاشة mark          order  رتّب على الشاشة mark
//   sort   ضع كل عينة في مكانها         code   لوحة رمز عند mark            lever  شغّل كل رافعات keys بأي ترتيب
//   chain  شغّل رافعات keys بالترتيب     power  وصّل التيار بين markA وmarkB   palm   ضع الكف على mark
//   take   خذ الشيء mark               use    استعمل ما عند mark           reach  صِل إلى الغرفة أو الموضع mark
//   hold   اصمد time ثانية في غرفة mark  fight  اصعق الوحش                  chase  اهرب إلى الغرفة mark؛ keys: غرفة البداية ومخرج الوحش
//   quiz   تقويم الفصل عند mark         special مهمة خاصة بالجناح، في GameSpecial.cpp
#include <algorithm>
#include <cmath>
#include "Game.h"

bool Game::known(int i) const {
    const Note& n = lessons.notes[i];
    return n.wing > 2 ? progress.read.count(n.key) > 0 : i < 64 && (progress.notes >> i & 1);
}
void Game::learn(int i) {
    const Note& n = lessons.notes[i];
    if (n.wing > 2) progress.read.insert(n.key); else progress.notes |= 1ull << i;
}
int Game::noteCount() const {
    int c = 0;
    for (size_t i = 0; i < lessons.notes.size(); i++) c += known((int)i);
    return c;
}

// ---------------------------------------------------------------- الانتقال بين الأجنحة

void Game::enterMap(int map) {
    if (world.map == map) return;
    if (!automated) {   // شاشة انتظار قصيرة، لأن بناء العالم يأخذ ثواني
        EndDrawing();
        BeginDrawing();
        ClearBackground(BLACK);
        ui->size(GetScreenWidth(), GetScreenHeight());
        const auto it = lessons.wings.find(map);
        ui->fit(it == lessons.wings.end() ? "معمل الأحياء الحيوية" : it->second.name, {0, ui->height() * 0.40f, ui->width(), ui->height() * 0.12f}, 48 * ui->scale(), kCream, true);
        ui->fit("لحظة من فضلك…", {0, ui->height() * 0.54f, ui->width(), ui->height() * 0.06f}, 24 * ui->scale(), kDim);
        EndDrawing();
        BeginDrawing();
    }
    audio.stopAll();
    loops_.clear();
    level_.clear();
    chargeSound_ = 0;
    teacher->hush();
    host_ = {};
    monster.soft = 0;
    monster.despawn();
    monster.dropPath();
    particles.reset();
    hands.reset();
    world.unload();
    world = World();
    world.load(assets_, text, renderer, map);
    buildMap(map);
    room_ = -1;
    time_ = std::max(time_, 1.0f);
    black_ = 1;
}

void Game::goToWing(int n) {
    progress.step = n * 100;
    progress.spawn = 0;
    enterMap(n);
    apply();
    placeAtSpawn();
    light = true;
    save();
    audio.play("pickup_big", 0.6f);
    if (!wingData()->intro.empty()) say(wingData()->intro.c_str());
    if (task() && !task()->line.empty()) say(task()->line.c_str());
}

// ---------------------------------------------------------------- المهام

bool Game::doneBefore(const std::string& until) const {
    if (until.empty()) return false;
    const WingData* d = wingData();
    for (int i = 0; d && i < taskIndex() && i < (int)d->tasks.size(); i++) {
        const Task& t = d->tasks[i];
        if (t.mark == until || std::find(t.opens.begin(), t.opens.end(), until) != t.opens.end()) return true;
    }
    return false;
}

void Game::applyWing() {
    const WingData& d = *wingData();
    const int at = taskIndex();
    hands.wearing = hands.sword = true;
    auto has = [](const std::vector<std::string>& v, const std::string& k) { return std::find(v.begin(), v.end(), k) != v.end(); };
    for (const auto& [key, i] : world.doorKeys) {
        Door& o = world.doors[i];
        if (o.type == DoorType::Locker) continue;
        bool ready = has(d.open, key), owned = ready;
        const bool manual = has(d.manual, key);
        for (int t = 0; t < (int)d.tasks.size(); t++) {
            if (has(d.tasks[t].opens, key)) { owned = true; if (t < at) ready = true; }
            if (has(d.tasks[t].closes, key) && t < at) ready = false;
        }
        if (manual) { o.locked = owned && !ready; if (o.locked) o.target = 0; }
        else { o.locked = !ready; o.target = ready; }
    }
    for (size_t i = 0; i < d.tasks.size(); i++) {
        const Task& t = d.tasks[i];
        for (int k = 0; k < std::max(1, (int)t.keys.size()); k++) if (Gadget* g = gadgets.find(I_Task + (int)i * 10 + k)) {
            const bool now = (int)i == at, past = (int)i < at;
            g->on = now;
            if (g->type == Gadget::Lever) g->target = past;
            else g->t = past;
        }
        if (t.kind == "power") if (Gadget* g = gadgets.find(I_Task + (int)i * 10 + 1)) { g->on = (int)i == at; g->t = (int)i < at; }
        if (t.kind == "take") { const auto it = world.things.find(t.mark); if (it != world.things.end()) world.props[it->second].visible = (int)i >= at; }
    }
    for (size_t i = 0; i < d.tasks.size(); i++) for (const std::string& k : d.tasks[i].moves) if (Mover* m = world.mover(k)) m->target = (int)i < at;
    for (World::Zone& z : world.zones) if (z.lamp >= 0) world.lampLogic[z.lamp].base = doneBefore(z.until) ? 0 : 1;
    int sortAt = 99;
    for (size_t i = 0; i < d.tasks.size(); i++) if (d.tasks[i].kind == "sort") sortAt = (int)i;
    for (size_t i = 0; i < items_.size(); i++) if (items_[i] >= 0) {
        if (at < sortAt) sorted[i] = 0;
        if (at > sortAt) sorted[i] = 1;
        placeItem((int)i, sorted[i]);
    }
    const int q = progress.step;
    for (Board& b : boards_) {
        const int n = (int)b.data->pairs.size();
        if (q < b.step || (int)b.shuffle.size() != n) { b.shuffle.resize(n); for (int i = 0; i < n; i++) b.shuffle[i] = i; std::shuffle(b.shuffle.begin(), b.shuffle.end(), rng_); b.done.assign(n, 0); }
        if (q > b.step) b.done.assign(n, 1);
        b.pick[0] = b.pick[1] = -1;
    }
    for (Sequence& s : sequences_) {
        const int n = (int)s.data->steps.size();
        if (q < s.step || (int)s.shuffle.size() != n) { s.shuffle.resize(n); for (int i = 0; i < n; i++) s.shuffle[i] = i; std::shuffle(s.shuffle.begin(), s.shuffle.end(), rng_); s.next = 0; }
        if (q > s.step) s.next = n;
    }
    monster.evolve(wing());
    screenHash_.assign(world.screens.size(), 0);
    navT_ = 0;
}

void Game::finishTask() {
    const Task* now = task();
    if (!now) return;
    const Task t = *now;
    const int count = (int)wingData()->tasks.size();
    audio.play("done", 0.7f);
    if (!t.toast.empty() && taskIndex() + 1 < count) ui->toast(t.toast, 5);
    if (!t.done.empty()) teacher->cut(t.done);
    if (taskIndex() + 1 >= count) {
        const int next = world.map + 1;
        if (lessons.wings.count(next)) { goToWing(next); return; }
        progress.step++;
        save();
        endAge_ = 0;
        modal = Ending;
        if (!automated) EnableCursor();
        return;
    }
    const bool before = hunted();
    burst_ = false;
    setStep(progress.step + 1);
    if (!task()->line.empty()) say(task()->line.c_str());
    if (hunted() && !before && !monster.active()) spawnMonster(true);
    // قد تكون محطات المهمة التالية قُرئت من قبل
    if (const Task* n = task()) if (n->kind == "read" && std::all_of(n->keys.begin(), n->keys.end(), [&](const std::string& k) { return known(lessons.note(k)); })) finishTask();
}

std::vector<int> Game::taskGadgets() const {
    std::vector<int> v;
    for (const Gadget& g : gadgets.all) if (g.id >= I_Task && (g.id - I_Task) / 10 == taskIndex()) v.push_back(g.id);
    return v;
}

std::string Game::progressWing() const {
    const Task* t = task();
    if (!t) return "";
    auto of = [](int a, int b) { return std::to_string(a) + " من " + std::to_string(b); };
    if (t->kind == "read") { int c = 0; for (const std::string& k : t->keys) c += known(lessons.note(k)); return of(c, (int)t->keys.size()); }
    if (t->kind == "sort") return of(sortedCount(wing()), sortedCount(wing(), true));
    if ((t->kind == "lever" || t->kind == "chain") && t->keys.size() > 1) return of(chain_, (int)t->keys.size());
    if (t->kind == "hold") return "بقي " + std::to_string((int)ceilf(std::max(0.0f, t->time - hold_))) + " ثانية";
    return "";
}

// ---------------------------------------------------------------- علامة المهمة

bool Game::targetWing(Vector3& at) const {
    const Task* t = task();
    if (!t || t->kind == "fight") return false;
    Vector3 goal{};
    float best = 1e9f;
    auto offer = [&](Vector3 p) { const float d = Vector3Distance(p, player.pos); if (d < best) { best = d; goal = p; } };
    if (t->kind == "read") { for (const std::string& k : t->keys) if (!known(lessons.note(k))) offer(world.marks.at(k) + Vector3{0, 0.35f, 0}); }
    else if (t->kind == "board" || t->kind == "order") offer(world.screens[world.screen(t->mark)].center);
    else if (t->kind == "sort") offer(world.marks.at("sortTable"));
    else if (t->kind == "chain") offer(world.marks.at(t->keys[std::min(chain_, (int)t->keys.size() - 1)]));
    else if (t->kind == "lever") { for (int id : taskGadgets()) for (const Gadget& g : gadgets.all) if (g.id == id && g.target < 0.5f) offer(g.pos); }
    else if (t->kind == "power") offer((world.marks.at(t->mark + "A") + world.marks.at(t->mark + "B")) * 0.5f);
    else if (t->kind == "quiz") offer(world.marks.at("quiz"));
    else if (world.findRoom(t->mark) >= 0 && !world.marks.count(t->mark)) {
        const Room& r = world.rooms[world.findRoom(t->mark)];
        if (roomKey() == t->mark) return false;
        offer({(r.x0 + r.x1) / 2, r.floor + 1.3f, (r.z0 + r.z1) / 2});
    } else if (world.marks.count(t->mark)) offer(world.marks.at(t->mark));
    if (best > 1e8f) return false;
    // إذا كان الهدف في غرفة أخرى تشير العلامة إلى الباب الذي يوصل إليها
    Game* self = const_cast<Game*>(this);
    if (Vector3Distance(goal, guideFor_) > 0.1f || time_ > navT_ + 0.6f || navT_ == 0) {
        self->navT_ = time_;
        guideFor_ = guide_ = goal;
        const int here = roomNow();
        const std::vector<NavStep> path = self->nav.path(world, player.pos, goal);
        for (const NavStep& s : path) if (world.roomAt(s.pos) != here) { guide_ = s.pos + Vector3{0, 1.35f, 0}; break; }
        if (!path.empty() && world.roomAt(path.back().pos) == here) guide_ = goal;
    }
    at = guide_;
    return true;
}

// ---------------------------------------------------------------- اللعب

void Game::enterWing(const std::string& k) {
    const WingData& d = *wingData();
    const auto it = d.rooms.find(k);
    if (it != d.rooms.end() && !told("r_" + k)) teacher->cut(it->second);
    for (size_t s = 0; s < world.spawns.size(); s++) if (world.spawns[s].room == k && task()) {
        if (progress.spawn != (int)s) ui->toast("حُفظ التقدم", 2);
        progress.spawn = (int)s;
        save();
    }
    if (task() && task()->kind == "reach" && task()->mark == k) finishTask();
}

void Game::burn(const char* why, Vector3 back, float yaw) {
    audio.play("zap", 0.9f, 0.7f);
    audio.play("wrong", 0.5f);
    stun_ = 0.6f;
    shake_ = 1.4f;
    black_ = 1;
    player.place(back, yaw);
    ground_.clear();
    ui->toast(why, 4, true);
    monster.hear(back, 12);
}

void Game::playWing(float dt) {
    const Task* t = task();
    if (!t) {   // حفظ بعد النهاية
        if (world.map == 8 && modal == None) { endAge_ = 0; modal = Ending; if (!automated) EnableCursor(); }
        return;
    }
    // آخر أرض ثابتة، للعودة بعد السقوط
    if (player.grounded && player.pos.y > -1 && (safeT_ -= dt) <= 0) {
        safeT_ = 0.25f;
        ground_.push_back(player.pos);
        if (ground_.size() > 6) ground_.erase(ground_.begin());
    }
    if (player.pos.y < -2.2f && dying <= 0) {
        audio.play(world.cell(player.pos.x, player.pos.z).surface == Surface::Water ? "splash" : "thud", 0.9f, 0.7f);
        const float yaw = player.yaw * RAD2DEG;
        Vector3 back = world.spawns[progress.spawn].pos;
        for (const Vector3& p : ground_) {   // نختار مكانًا بعيدًا عن الحافة
            bool rim = false;
            for (int k = 0; k < 8; k++) rim = rim || world.cell(p.x + cosf(k * PI / 4) * 0.6f, p.z + sinf(k * PI / 4) * 0.6f).floor < -1.5f;
            if (!rim) { back = p; }
        }
        player.place(back, yaw);
        black_ = 1;
        ground_.clear();
        ui->toast("سقطت. اركض ثم انطّ من الحافة.", 4, true);
        monster.hear(player.pos, 10);
    }
    // الهواء الملوث
    bool inside = false;
    for (const World::Cloud& c : world.clouds) {
        if (doneBefore(c.until)) continue;
        const float d = Vector3Distance(c.pos, player.eye());
        if (d < 16) particles.spores(c.pos, c.radius, 24 * dt, c.color);
        inside = inside || (hypotf(c.pos.x - player.pos.x, c.pos.z - player.pos.z) < c.radius * 0.85f && fabsf(c.pos.y - player.pos.y) < 1.8f);
    }
    cough_ -= dt;
    inSpore_ = inside && modal == None && hiding < 0 && dying <= 0 ? inSpore_ + dt : std::max(0.0f, inSpore_ - dt);
    if (inSpore_ > 0.55f && cough_ <= 0) {
        cough_ = 3.2f;
        audio.play("cough", 0.9f, rnd(0.95f, 1.05f));
        shake_ = std::max(shake_, 0.7f);
        monster.hear(player.pos, 16);
        if (!monster.active() && hunted()) spawnMonster(false);
    }
    // أشعة تعمل وتتوقف: يعبر اللاعب بين الومضتين
    for (World::Zone& z : world.zones) {
        const bool off = doneBefore(z.until);
        const float phase = fmodf(time_ + z.phase, z.period);
        const bool live = !off && phase < z.on;
        if (z.lamp >= 0) {
            LampLogic& l = world.lampLogic[z.lamp];
            const float want = off ? 0 : live ? 1.0f : phase > z.period - 0.5f ? 0.22f : 0.05f;
            if (l.base != want && want == 1 && Vector3Distance(player.pos, (z.box.min + z.box.max) * 0.5f) < 14) audio.playAt("buzz_loop", (z.box.min + z.box.max) * 0.5f, 0.35f, 1.4f, 14);
            l.base = want;
        }
        if (live && dying <= 0 && CheckCollisionBoxes(z.box, player.box(player.pos, player.height))) { burn(z.why.c_str(), z.back, z.backYaw); break; }
    }

    // إذا خرجت المهمة من وقت المطاردة ابتعد الوحش
    if (!t->hunt && t->kind != "chase" && t->kind != "fight" && t->kind != "quiz" && t->kind != "hold" && t->kind != "special" && monster.active() && dying <= 0 && alarm_ <= 0 && monster.soft < 0.5f &&
        (Vector3Distance(monster.pos, player.pos) > 11 || !world.sees(player.eye(), monster.head()))) monster.despawn();

    if (t->kind == "reach" && modal == None && world.marks.count(t->mark) && hypotf(player.pos.x - world.marks[t->mark].x, player.pos.z - world.marks[t->mark].z) < 1.5f && fabsf(player.pos.y + 1 - world.marks[t->mark].y) < 2) { finishTask(); return; }
    if (t->kind == "hold" && dying <= 0) {
        if (roomKey() == t->mark) {
            if (hold_ == 0) {
                monster.arena = true;
                alarm_ = t->time;
                for (const std::string& k : t->closes) if (const int o = world.door(k); o >= 0) { world.doors[o].locked = true; world.doors[o].target = 0; }
                if (world.marks.count("holdLair")) { const Vector3 b = world.marks["holdLair"]; monster.dropPath(); monster.spawn(b, 0); }
                else if (!monster.active()) spawnMonster(true);
            }
            hold_ += dt;
            if ((eventT_ -= dt) <= 0) { eventT_ = 6; if (monster.state != Monster::Chase) monster.summon(world.marks.count("holdDoor") ? world.marks["holdDoor"] : player.pos, 7); }
            if (hold_ >= t->time) { alarm_ = 0; monster.despawn(); finishTask(); return; }
        } else if (hold_ > 0) { hold_ = 0; ui->toast("ابقَ داخل الغرفة حتى ينتهي العد.", 3, true); }
    }
    if (t->kind == "fight" && dying <= 0) {
        eventT_ += dt;
        if (!burst_ && roomKey() == t->mark && eventT_ > 1.5f) {
            burst_ = true;
            if (!hands.drawn) ui->toast(key(A_Sword) + " لإخراج السيف، و" + key(A_RightHand) + " للضرب", 6);
            const Vector3 b = world.marks.at(t->keys.at(0));
            monster.arena = true;
            monster.dropPath();
            monster.spawn({b.x, 0, b.z}, 0);
            monster.pos.y = std::max(1.0f, b.y);
            monster.attack();
            audio.playAt("scream", b, 1.6f, 0.7f, 50);
            particles.puff(b, 1.2f, 14);
            shake_ = 2;
        }
        if (burst_ && monster.active() && (monster.state == Monster::Patrol || monster.state == Monster::Search || monster.state == Monster::Flee)) monster.attack();
    }
    if (t->kind == "chase" && dying <= 0) {
        const Room& end = world.rooms[world.findRoom(t->mark)];
        const std::string from = t->keys.at(0);
        eventT_ += dt;
        const Vector3 b = world.marks.at(t->keys.at(1));
        if (!burst_ && roomKey() == from && Vector3Distance({player.pos.x, 0, player.pos.z}, {b.x, 0, b.z}) > 4.2f) {
            burst_ = true;
            eventT_ = 0;
            monster.arena = true;
            monster.dropPath();
            monster.spawn({b.x, 0, b.z}, 0);
            monster.pos.y = std::max(1.0f, b.y);
            monster.stun(t->time > 0 ? t->time : 1.1f);      // time في المطاردة: مهلة اللاعب قبل أن يلحق به
            audio.playAt("vent_fall", b, 1.6f, 0.6f, 40);
            audio.playAt("scream", b, 1.6f, 0.7f, 50);
            particles.puff(b, 1.3f, 16);
            shake_ = 2;
            player.stamina = 1;
            player.winded = false;
            alarm_ = 40;
            teacher->cut("w" + std::to_string(world.map) + "_run");
        }
        if (burst_ && (monster.state == Monster::Flee || monster.state == Monster::Patrol || monster.state == Monster::Search)) monster.attack();
        // البوابة تنزل بعد أن يبتعد اللاعب عنها، لا فوقه
        const Vector3 at = player.pos;
        const float m = 0.9f;
        if (burst_ && roomKey() == end.key && at.x > end.x0 + m && at.x < end.x1 - m && at.z > end.z0 + m && at.z < end.z1 - m) {
            shake_ = 1.6f;
            alarm_ = 0;
            finishTask();
            monster.despawn();
            return;
        }
    }
    playSpecial(dt);
}

void Game::thingsWing(const std::function<void(Vector3, float, const std::string&, std::function<void()>)>& add) {
    const WingData& d = *wingData();
    const Task* t = task();
    for (const auto& [key, i] : world.doorKeys) {
        const Door& o = world.doors[i];
        if (o.type == DoorType::Locker) continue;
        const Vector3 at = o.pos + Vector3{0, std::min(1.15f, o.h * 0.5f), 0};
        if (o.locked) {
            if (o.target > 0.5f) continue;
            add(at, 2.0f, "جرّب الباب", [this, i = i, key = key] {
                Door& o = world.doors[i];
                o.rattle = 0.5f;
                audio.playAt("door_iron", o.pos, 0.6f, 1.1f);
                monster.hear(o.pos, 8);
                const auto why = wingData()->refuse.find(key);
                ui->toast(why == wingData()->refuse.end() ? "الباب مقفل. أكمل المهمة الحالية أولًا." : why->second, 3.5f, true);
            });
        } else if (std::find(d.manual.begin(), d.manual.end(), key) != d.manual.end())
            add(at, 2.2f, o.target > 0.5f ? "أغلق الباب" : "افتح الباب", [this, i = i] { Door& o = world.doors[i]; o.target = o.target > 0.5f ? 0 : 1; monster.hear(o.pos, 9); });
    }
    for (int k = 1; world.marks.count("save" + std::to_string(k)); k++) add(world.marks["save" + std::to_string(k)], 2.0f, "احفظ التقدم", [this] { save(); audio.play("done", 0.5f); ui->toast("حُفظ التقدم"); });
    if (!t) return;
    if (t->kind == "take" || t->kind == "use") add(world.marks[t->mark], 2.1f, t->label, [this, take = t->kind == "take"] {
        audio.play(take ? "key" : "unlock", 0.8f);
        audio.play(take ? "pickup_big" : "correct", 0.45f);
        finishTask();
    });
    if (t->kind == "code") add(world.marks[t->mark], 1.9f, "أدخل الرمز", [this] { modal = Keypad; typed.clear(); wrong_ = 0; if (!automated) EnableCursor(); });
    if (t->kind == "quiz") add(world.marks["quiz"], 2.6f, "ابدأ الاختبار", [this] { startQuiz(); });
}

bool Game::grabbedWing(int id) {
    const Task* t = task();
    Gadget* g = gadgets.find(id);
    if (!g || !t || (id - I_Task) / 10 != taskIndex()) return false;
    const int k = (id - I_Task) % 10;
    if (g->type == Gadget::Palm) {
        g->t = 1;
        audio.playAt("unlock", g->pos, 0.9f);
        finishTask();
        return true;
    }
    if (g->type != Gadget::Lever) { audio.playAt("zap", g->pos, 0.6f); return true; }
    audio.playAt("lever", g->pos, 1);
    world.markLampsNear(g->pos, 0.5f);
    if (t->kind == "chain" && k != chain_) {
        // ترتيب خاطئ: ترجع كل الرافعات
        chain_ = 0;
        for (int o : taskGadgets()) { Gadget* q = gadgets.find(o); q->target = 0; q->on = true; }
        g->t = 0.3f;
        audio.play("wrong", 0.7f);
        ui->toast(t->hint.empty() ? "ليس هذا دورها. ابدأ من الأولى." : t->hint, 4, true);
        monster.hear(g->pos, 26);
        return true;
    }
    g->target = 1;
    g->on = false;
    audio.play("correct", 0.4f, 1 + 0.06f * chain_);
    if (++chain_ >= std::max(1, (int)t->keys.size())) finishTask();
    return true;
}

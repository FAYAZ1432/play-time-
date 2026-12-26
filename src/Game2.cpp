// مهام الجناح الثاني: ماسح الكف، والمخزن ذو الرفوف المتحركة، والمصعد، والمتحف، والمستودع، والهروب.
#include <algorithm>
#include <cmath>
#include "Game.h"

void Game::apply2() {
    const int q = progress.step;
    auto power = [&](int id, bool on, bool full) { Gadget* g = gadgets.find(id); g->on = on; g->t = full; };
    auto door = [&](const char* k, bool open) { Door& d = world.doors[world.door(k)]; d.target = open; d.locked = !open; };
    power(I_Palm, q == Q_Palm, q > Q_Palm);
    power(I_Source3, q == Q_Lift, q > Q_Lift);
    power(I_Sink3, q == Q_Lift, q > Q_Lift);
    gadgets.find(I_Badge)->shown = q <= Q_Badge;
    gadgets.find(I_Fuse)->shown = q <= Q_Shelf;
    Gadget* lever = gadgets.find(I_SlabLever);
    lever->on = q == Q_Run;
    lever->target = q > Q_Run;
    door("archive", q > Q_Palm);
    door("shelf", q > Q_Terms);
    door("push", progress.push);
    door("museum", q > Q_Museum);
    door("vault", q > Q_Vault);
    door("tilt", q > Q_Quiz2);
    door("slab", q <= Q_Run);
    // في الهروب لا أمان خلف البوابة قبل أن تُغلق
    Room& last = world.rooms[world.findRoom("gate3")];
    last.safe = q != Q_Run;
    last.arena = q == Q_Run;
    if (q <= Q_Lift) world.mover("lift")->target = 0;
    monster.evolve(wing());
}

std::string Game::objective2() const {
    switch (progress.step) {
        case Q_Palm: return "ضع كفك على ماسح باب الأرشيف";
        case Q_ReadNames: return "اقرأ محطات تاريخ التصنيف في قاعة القراءة";
        case Q_Levels: return "رتّب مستويات التصنيف من الأوسع إلى الأضيق";
        case Q_Terms: return "صِل كل مصطلح بتعريفه على الشاشة المقابلة";
        case Q_Shelf: return "أدر عجلة رف الدب الكسلان في المخزن، وخذ القاطع";
        case Q_Lift: return "شغّل المصعد: أمسك المصدر بيد والمقبس بالأخرى";
        case Q_Badge: return "اصعد بالمصعد، واقفز فوق الشرفة المكسورة، وابحث في مكتب السجلات";
        case Q_Museum: return "مرّر بطاقة أبيك على باب المتحف في الممر الضيق";
        case Q_ReadKinds: return "اقرأ محطات التصنيف الحديث في المتحف";
        case Q_Kinds: return "ضع كل عينة على قاعدة مملكتها";
        case Q_Parts: return "تعرّف على الأجزاء في رسمة الشاشة الكبيرة";
        case Q_Vault: return "أدخل رمز باب المستودع";
        case Q_Wet: return "اعبر المستودع إلى مجرى الخدمة، وتجنّب الغبار الأخضر";
        case Q_Quiz2: return "اجتز تقويم الفصل الثاني";
        case Q_Run: return burst_ ? "اركض! ثم أسقط البوابة بالرافعة" : "اخرج من مخرج الطوارئ";
        case Q_Petal: return "اقترب من بوابة الجناح الثالث";
        default: return "";
    }
}

bool Game::target2(Vector3& at) const {
    auto mark = [&](const char* k) { at = world.marks.at(k); return true; };
    auto door = [&](const char* k) { at = world.doors[world.door(k)].pos + Vector3{0, 1.3f, 0}; return true; };
    auto screen = [&](const char* k) { at = world.screens[world.screen(k)].center; return true; };
    auto point = [&](Vector3 p) { at = p; return true; };
    const std::string& here = roomKey();
    const bool above = here == "atrium" && player.pos.y > 3;
    // من أي غرفة إلى الممر الضيق
    auto toSpine = [&] {
        if (here == "records") return door("records");
        if (here == "reading") return door("shelf");
        if (here == "stacks") return point({68.2f, 1.3f, 59});
        if (above) return mark("liftHigh");
        return progress.push ? door("push") : door("reading");
    };
    switch (progress.step) {
        case Q_Palm: return mark("scanner");
        case Q_ReadNames: return here == "wing2" ? door("archive") : door("reading");
        case Q_Levels: return here == "reading" ? screen("levels") : door("reading");
        case Q_Terms: return here == "reading" ? screen("terms") : door("reading");
        case Q_Shelf:
            if (here == "stacks") return aisle_ == 1 ? mark("fuse") : mark("wheel1");
            return here == "reading" ? door("shelf") : here == "spine" ? point({68.2f, 1.3f, 59}) : door("reading");
        case Q_Lift: return here == "stacks" ? point({68.2f, 1.3f, 59}) : here == "spine" ? door("push") : here == "reading" ? door("reading") : mark("sink3");
        case Q_Badge:
            if (here == "records") return mark("card2");
            if (above) return door("records");
            return here == "atrium" ? point(world.marks.at("lift") + Vector3{0, 1.3f, 0}) : here == "spine" ? door("push") : door("reading");
        case Q_Museum: return here == "spine" ? mark("reader") : toSpine();
        case Q_ReadKinds: return here == "spine" ? door("museum") : toSpine();
        case Q_Kinds: return here == "museum" ? mark("sortTable2") : toSpine();
        case Q_Parts: return here == "museum" ? screen("parts") : toSpine();
        case Q_Vault: return here == "museum" ? mark("vaultPad") : toSpine();
        case Q_Wet: return here == "museum" ? door("vault") : here == "wet" ? door("hatch") : here == "duct" ? point({94, 0.8f, 52.7f}) : toSpine();
        case Q_Quiz2: return mark("quiz2");
        case Q_Run: return here == "quiz2" ? door("tilt") : mark("slabLever");
        case Q_Petal: return mark("petal");
        default: return false;
    }
}

void Game::enter2(const std::string& k, bool first) {
    if (k == "atrium" && first) say("arch_1");
    if (k == "reading" && first) teacher->cut("read_1");
    if (k == "stacks" && first) teacher->cut("shelf_2");
    if (k == "museum" && first) teacher->cut("mus_1");
    if (k == "wet" && first) teacher->cut("wet_1");
    if (k == "quiz2" && progress.step == Q_Wet) { setStep(Q_Quiz2); teacher->cut("quiz2_1"); }
}

// كل لفة تفتح ممرًا واحدًا وتغلق البقية، وصوتها يصل إلى آخر الجناح
void Game::turnWheel(int k) {
    aisle_ = k;
    for (int i = 0; i < 4; i++) world.mover("shelf" + std::to_string(i))->target = i >= k;
    const Vector3 at = world.marks["wheel" + std::to_string(k)];
    audio.playAt("lever", at, 0.8f, 0.7f);
    monster.hear(at, 24);
    if (progress.step == Q_Shelf && k != 1) say("shelf_bad");
}

void Game::things2(const std::function<void(Vector3, float, const std::string&, std::function<void()>)>& add) {
    if (world.wing() != 2) return;
    const int q = progress.step;
    auto refuse = [this](const char* door, const char* why) {
        return [this, door, why] {
            Door& d = world.doors[world.door(door)];
            d.rattle = 0.5f;
            audio.playAt("door_iron", d.pos, 0.6f, 1.1f);
            monster.hear(d.pos, 8);
            ui->toast(why, 3.5f, true);
        };
    };
    // المخزن
    for (int k = 0; k < 4; k++) {
        const std::string n = std::to_string(k);
        add(world.marks["wheel" + n] + world.mover("shelf" + n)->offset(), 1.8f, aisle_ == k ? "هذا الممر مفتوح" : "أدر العجلة", [this, k] { if (aisle_ != k) turnWheel(k); });
    }
    if (q == Q_Shelf && world.mover("shelf1")->t > 0.8f && world.mover("shelf0")->t < 0.2f) add(world.marks["fuse"], 1.6f, "خذ قاطع المصعد", [this] {
        setStep(Q_Lift);
        audio.play("key", 0.8f);
        audio.play("pickup_big", 0.5f);
        ui->toast("قاطع المصعد معك");
        teacher->cut("fuse_1");
        monster.hear(player.pos, 30);
    });
    // باب الدفع: من جهة الممر الضيق فقط
    if (!progress.push) {
        const Vector3 p = world.doors[world.door("push")].pos + Vector3{0, 1.1f, 0};
        if (player.pos.x > 68.3f) add(p, 2.2f, "ادفع القضيب", [this] {
            progress.push = true;
            apply();
            save();
            monster.hear(player.pos, 14);
            ui->toast("انفتح طريق مختصر إلى القاعة الكبرى");
        });
        else add(p, 2.0f, "ادفع الباب", refuse("push", "يفتح من الجهة الأخرى."));
    }
    // المصعد
    const Mover& lift = *world.mover("lift");
    auto call = [this](float to) { return [this, to] { Mover& m = *world.mover("lift"); m.target = to; audio.play("lever", 0.5f, 1.4f); monster.hear(world.marks["lift"], 12); }; };
    auto dead = [this] { audio.play("wrong", 0.4f); ui->toast(progress.step == Q_Lift ? "وصّل الكهرباء بين المصدر والمقبس أولًا." : "المصعد بلا كهرباء، وقاطعه في المخزن.", 3.5f, true); };
    const bool live = q > Q_Lift, onIt = CheckCollisionPointRec({player.pos.x, player.pos.z}, {65.7f, 51.7f, 2.2f, 2.2f}) && fabsf(player.pos.y - 0.09f - lift.offset().y) < 0.3f;
    if (onIt) { if (live) add(Vector3{67.5f, 1.24f, 53.46f} + lift.offset(), 2.4f, lift.target > 0.5f ? "انزل بالمصعد" : "اصعد بالمصعد", call(lift.target > 0.5f ? 0.0f : 1.0f)); }
    else {
        if (!live) add(world.marks["liftLow"], 1.9f, "زر المصعد", dead);
        else if (lift.target > 0.5f) add(world.marks["liftLow"], 1.9f, "أنزل المصعد", call(0));
        if (live && lift.target < 0.5f) add(world.marks["liftHigh"], 1.9f, "ارفع المصعد", call(1));
    }
    if (q == Q_Badge) add(gadgets.find(I_Badge)->pos, 2.0f, "خذ بطاقة أبيك", [this] {
        setStep(Q_Museum);
        audio.play("key", 0.8f);
        audio.play("pickup_big", 0.5f);
        ui->toast("بطاقة أبيك معك");
        teacher->cut("father_1");
    });
    // المتحف والمستودع
    if (q == Q_Museum) add(world.marks["reader"], 2.0f, "مرّر بطاقة أبيك", [this] {
        audio.play("unlock", 0.9f);
        audio.play("correct", 0.4f);
        setStep(Q_ReadKinds);
    });
    else if (q < Q_Museum) add(world.marks["reader"], 2.0f, "قارئ البطاقات", refuse("museum", "المتحف مقفل. يحتاج بطاقة عامل."));
    if (q == Q_Vault) add(world.marks["vaultPad"], 1.9f, "أدخل الرمز", [this] { modal = Keypad; typed.clear(); wrong_ = 0; if (!automated) EnableCursor(); });
    else if (q < Q_Vault) add(world.marks["vaultPad"], 1.9f, "لوحة الرمز", [this] { audio.play("wrong", 0.4f); ui->toast("اللوحة تعمل بعد حل ألغاز المتحف.", 3.5f, true); });
    Door& hatch = world.doors[world.door("hatch")];
    if (hatch.target < 0.5f) add(hatch.pos + Vector3{0, 0.45f, 0}, 1.9f, "ارفع الشبك", [this] { Door& d = world.doors[world.door("hatch")]; d.target = 1; monster.hear(d.pos, 9); });
    if (q == Q_Quiz2) add(world.doors[world.door("tilt")].pos + Vector3{0, 1.2f, 0}, 2.0f, "مخرج الطوارئ", refuse("tilt", "يفتح بعد اجتياز التقويم."));
}

void Game::play2(float dt) {
    // باب البوابة الدائرية ينغلق خلف اللاعب، ثم تُضاء مصابيح الأرشيف بدل الجناح الأول
    if (world.wing() == 1) {
        Door& round = world.doors[world.door("round")];
        round.target = roomKey() == "wing2" && player.pos.z > 34.6f ? 0 : 1;
        if (round.target == 0 && round.open <= 0) world.setWing(2);
        return;
    }
    if (roomKey() == "atrium" && player.step.kind == Step::Land && player.fell > 2 && dying <= 0) {
        audio.play("thud", 0.8f, 0.7f);
        shake_ = 1.2f;
        monster.hear(player.pos, 18);
        once(S_Fall, "fall_1");
    }
    // الغبار الأخضر: يتركه الوحش خلفه، وبعضه ثابت قرب الفطر في المستودع
    if (monster.active() && monster.state != Monster::Stunned && (sporeIn_ -= dt) <= 0) {
        sporeIn_ = monster.state == Monster::Chase ? 1.6f : 3.4f;
        spores_.push_back({{monster.pos.x, std::max(0.0f, world.cell(monster.pos.x, monster.pos.z).floor) + 0.7f, monster.pos.z}, 0, 8});
        if (spores_.size() > 14) spores_.erase(spores_.begin());
    }
    for (Spore& s : spores_) s.age += dt;
    spores_.erase(std::remove_if(spores_.begin(), spores_.end(), [](const Spore& s) { return s.age > s.life; }), spores_.end());
    static const Vector3 still[] = {{80.6f, 0.6f, 62.9f}, {85.8f, 0.6f, 62.9f}, {74.4f, 0.6f, 60.6f}, {92.2f, 0.6f, 60.6f}};
    bool inside = false;
    auto cloud = [&](Vector3 p, float r, float k) {
        const float d = Vector3Distance(p, player.eye());
        if (d < 16) particles.spores(p, r, k * dt);
        inside = inside || (k > 6 && hypotf(p.x - player.pos.x, p.z - player.pos.z) < r * 0.85f && fabsf(p.y - player.pos.y) < 1.8f);
    };
    for (const Spore& s : spores_) cloud(s.pos, 1.0f, 26 * smooth(0, 0.6f, s.age) * (1 - smooth(s.life - 2.5f, s.life, s.age)));
    for (const Vector3& p : still) cloud(p, 1.1f, 24);
    cough_ -= dt;
    inSpore_ = inside && modal == None && hiding < 0 && dying <= 0 ? inSpore_ + dt : std::max(0.0f, inSpore_ - dt);
    if (inSpore_ > 0.55f && cough_ <= 0) {
        cough_ = 3.2f;
        audio.play("cough", 0.9f, rnd(0.95f, 1.05f));
        shake_ = std::max(shake_, 0.7f);
        monster.hear(player.pos, 16);
        once(S_Spore, "spore_1");
    }

    // ممر الهروب
    if (progress.step == Q_Run && dying <= 0) {
        const bool out = roomKey() == "escape";
        eventT_ += dt;
        if (!burst_ && out && player.pos.z < 34.5f) {
            burst_ = true;
            eventT_ = 0;
            Vector3 b = world.marks["burst2"];
            monster.arena = true;
            monster.dropPath();
            monster.spawn(b, 0);
            monster.pos.y = 3.0f;
            monster.stun(1.1f);                      // لحظة السقوط من السقف
            audio.playAt("vent_fall", b, 1.6f, 0.6f, 40);
            audio.playAt("scream", b, 1.6f, 0.7f, 50);
            particles.puff(b + Vector3{0, 1.6f, 0}, 1.3f, 16);
            particles.burst(b + Vector3{0, 3, 0}, {0, -1, 0}, 50, 5, {255, 180, 90, 255});
            shake_ = 2;
            player.stamina = 1;
            player.winded = false;
            alarm_ = 30;
            teacher->cut("run_1");
        }
        if (burst_ && (monster.state == Monster::Flee || monster.state == Monster::Patrol || monster.state == Monster::Search) && (out || roomKey() == "gate3")) monster.attack();
        if (burst_ && roomKey() == "quiz2" && monster.active() && eventT_ > 6) { monster.despawn(); burst_ = false; alarm_ = 0; }
    }
    if (progress.step == Q_Petal && modal == None) {
        eventT_ += dt;
        if (monster.active()) {
            if (eventT_ < 0.1f) monster.summon({96.5f, 0, 13.0f}, 6);
            if (eventT_ > 7) { monster.despawn(); alarm_ = 0; }
        }
        if (dying <= 0 && player.pos.x < 90.6f && roomKey() == "gate3" && (!teacher->busy() || player.pos.x < 88.6f)) {
            setStep(Q_End);
            monster.despawn();
            alarm_ = 0;
            teacher->cut("petal_2");
            audio.play("phone_buzz", 0.8f);
            endAge_ = 0;
        }
    }
    if (progress.step == Q_End && lessons.wings.count(3)) {
        if ((endAge_ += dt) > 6) goToWing(3);
    } else if (progress.step == Q_End && modal == None && (endAge_ += dt) > 7) { modal = Ending; endAge_ = 0; if (!automated) EnableCursor(); }
}

// أحداث الجناح الثامن: لقاء الأستاذ، والمعركة الأخيرة، والخروج إلى الفجر.
#include <algorithm>
#include <cmath>
#include "Game.h"

namespace {
float turnTo(float from, float to, float k) { return from + (fmodf(to - from + 5 * PI, 2 * PI) - PI) * k; }
constexpr float kArmor = 6.5f, kSoft = 6.5f;      // ثوانٍ يبقى فيها الدرع، ثم ثواني الانسلاخ
}  // namespace

// الأستاذ مجسمان: الجسد والرأس. الثوب يخفي رجليه، فتكفي حركة خفيفة ليبدو ماشيًا
void Game::hostMove(float dt) {
    Host& h = host_;
    const std::string kind = task()->kind == "special" ? task()->keys.at(0) : "";
    if (h.body < 0) {
        h.body = world.addProp("x_teacher", {0, -20, 0}, 0, 1.06f, false);
        h.face = world.addProp("x_face", {0, -20, 0}, 0, 1.06f, false);
    }
    // أين هو في هذه المرحلة؟
    int meet = -1, last = -1, home = -1;
    const auto& tasks = wingData()->tasks;
    for (int i = 0; i < (int)tasks.size(); i++) if (tasks[i].kind == "special") (tasks[i].keys[0] == "meet" ? meet : tasks[i].keys[0] == "last" ? last : home) = i;
    const int at = taskIndex();
    if (!h.ready) {
        h.ready = true;
        h.pos = at >= home ? world.marks["host2"] : at > meet ? world.marks["host1"] : world.marks["host0"];
        h.yaw = at > meet ? PI / 2 : PI;
        h.stage = 0;
    }
    if (kind == "home" && h.stage == 0) { h.pos = world.marks["host2"]; h.yaw = 0; h.stage = 1; Door& d = world.doors[world.door("side8")]; d.locked = false; d.target = 1; audio.playAt("door_iron", d.pos, 0.7f); }
    Vector3 to = h.pos;
    float pace = 0;
    if (kind == "home") {                 // يمشي أمام اللاعب، وينتظره إن تأخر
        static const float stops[4] = {39.6f, 46.0f, 53.0f, 61.0f};
        const float ahead = player.pos.z + 3.0f;
        for (float s : stops) if (h.pos.z < s - 0.1f) { to = {h.pos.z < 38.5f ? 60.0f : 61.2f, 0, s}; break; }
        pace = h.pos.z < 39.0f ? 1.2f : h.pos.z < ahead ? 1.35f : 0;
        if (h.pos.z > 52.0f && world.doors[world.door("dawn8")].open < 0.9f) pace = 0;
    } else if (at > meet && at <= home) { to = world.marks["host1"]; pace = 0.9f; }
    const Vector3 d = {to.x - h.pos.x, 0, to.z - h.pos.z};
    const float len = Vector3Length(d);
    const Vector3 v = player.pos - h.pos;
    const float near = hypotf(v.x, v.z);
    if (len < 0.08f || near < 0.55f) pace = 0;
    h.moving = approach(h.moving, pace > 0 ? 1.0f : 0.0f, 6, dt);
    if (pace > 0) h.pos = h.pos + d * (std::min(len, pace * dt) / len);
    // ينظر إلى طريقه وهو يمشي، وإلى العنبر أثناء المعركة، وإلى اللاعب في غير ذلك
    const float player_ = atan2f(v.x, v.z), fight = monster.active() ? atan2f(monster.pos.x - h.pos.x, monster.pos.z - h.pos.z) : PI / 2;
    const bool shy = kind == "meet" && eventT_ < 0.5f;
    const float body = pace > 0 ? atan2f(d.x, d.z) : shy ? PI : kind == "last" ? PI / 2 : player_;
    h.yaw = turnTo(h.yaw, body, 1 - expf(-2.4f * dt));
    float want = fmodf((shy ? PI : kind == "last" ? fight : player_) - h.yaw + 5 * PI, 2 * PI) - PI;
    want = std::clamp(want, -1.0f, 1.0f);
    h.look = approach(h.look, want, 3.5f, dt);
    h.phase += dt * (1.4f + 6.0f * h.moving);
    const float bob = 0.014f * h.moving * fabsf(sinf(h.phase)), sway = 0.025f * h.moving * sinf(h.phase), breath = 0.010f * sinf(h.phase * 0.9f) * (1 - h.moving);
    const Matrix m = MatrixMultiply(MatrixMultiply(MatrixScale(1.06f, 1.06f + 0.004f * breath, 1.06f), MatrixMultiply(MatrixRotateX(0.05f + 0.03f * h.moving + breath * 0.6f), MatrixRotateZ(sway))), trs(h.pos + Vector3{0, bob, 0}, h.yaw));
    world.moveProp(h.body, m);
    const float nod = 0.08f + 0.05f * sinf(h.phase * 0.7f) + (teacher->level() > 0.1f ? 0.05f * sinf(time_ * 5.0f) : 0);
    world.moveProp(h.face, MatrixMultiply(MatrixMultiply(MatrixRotateX(nod), MatrixMultiply(MatrixRotateY(h.look), MatrixTranslate(0, 1.465f, 0.004f))), m));
    if (h.moving > 0.1f) world.markLampsNear(h.pos + Vector3{0, 1, 0}, 0.6f);
}

void Game::playSpecial(float dt) {
    if (world.map != 8) return;
    const Task* t = task();
    if (!t) return;
    hostMove(dt);
    if (t->kind == "chase" && burst_ && eventT_ > 0.9f) {      // هذه المرة يفتح الأستاذ الباب في وقته
        Door& d = world.doors[world.door("blast8")];
        if (d.target < 0.5f) { d.locked = false; d.target = 1; audio.playAt("unlock", d.pos, 1.4f, 0.7f, 60); audio.playAt("creak", d.pos, 1.2f, 0.6f, 60); }
    }
    if (t->kind != "special") return;
    const std::string kind = t->keys.at(0);
    if (kind == "meet") {
        Door& d = world.doors[world.door("ctrl8")];
        if (d.target < 0.5f && !teacher->busy() && hypotf(d.pos.x - player.pos.x, d.pos.z - player.pos.z) < 5) { d.locked = false; d.target = 1; audio.playAt("unlock", d.pos, 1.0f, 0.8f); }
        if (roomKey() != "control8") { if (hold_ == 0) eventT_ = 0; return; }
        eventT_ += dt;
        if (hold_ == 0 && eventT_ > 0.6f) { hold_ = 1; teacher->hush(); for (const char* k : {"w8_meet1", "w8_meet2", "w8_meet3", "w8_meet4"}) say(k); return; }
        if (hold_ == 1 && eventT_ > 2 && !teacher->busy()) finishTask();
        return;
    }
    if (kind == "last") { lastFight(dt); return; }
    // الخروج
    if (eventT_ == 0) { eventT_ = 1; hands.drawn = false; }
    if (hold_ == 0 && roomKey() == "exit8" && !teacher->busy()) { hold_ = 1; say("w8_home1"); }
    if (hold_ == 1 && player.pos.z > 51.0f && !teacher->busy()) { hold_ = 2; say("w8_home2"); }
    if (hold_ >= 1 && hold_ < 3 && roomKey() == "out8" && !teacher->busy()) { hold_ = 3; say("w8_home3"); return; }
    if (hold_ == 3 && !teacher->busy()) finishTask();
}

// الدرع لا يُخترق. ينسلخ الوحش كل بضع ثوانٍ فيضيء جسده، وعندها فقط تنفع الضربة. ثلاث ضربات تنهيه
void Game::lastFight(float dt) {
    if (dying > 0) return;
    if (roomKey() != "arena8" && !burst_) return;
    if (!burst_) {
        if ((eventT_ += dt) < 1.6f) return;
        burst_ = true;
        eventT_ = 0;
        monster.arena = true;
        monster.soft = 0;
        const Vector3 b = world.marks.at("lair8");
        monster.dropPath();
        monster.spawn({b.x, 0, b.z}, 0);
        monster.stun(2.2f);
        audio.playAt("scream", b, 1.6f, 0.62f, 60);
        particles.puff(b + Vector3{0, 1, 0}, 1.6f, 20);
        shake_ = 2;
        player.stamina = 1;
        if (!hands.drawn) ui->toast(key(A_Sword) + " لإخراج السيف، و" + key(A_RightHand) + " للضرب", 6);
        return;
    }
    if (!monster.active()) { burst_ = false; eventT_ = 0; return; }
    alarm_ = std::max(alarm_, 1.0f);
    eventT_ += dt;
    const bool molting = hold_ > 0;
    if (monster.state == Monster::Chase) player.stamina = std::min(1.0f, player.stamina + dt / 14.0f);      // نَفَس أطول في المعركة الأخيرة
    monster.soft = approach(monster.soft, molting ? 1.0f : 0.0f, molting ? 3.5f : 5.0f, dt);
    if (!molting && eventT_ > kArmor && monster.state != Monster::Stunned) {      // يتشقق الدرع
        hold_ = 1;
        eventT_ = 0;
        monster.stun(kSoft);
        teacher->cut("w8_soft");
        audio.playAt("hurt", monster.head(), 1.5f, 0.5f, 60);
        audio.playAt("vent_fall", monster.pos, 0.8f, 1.5f, 40);
        particles.burst(monster.pos, {0, 1, 0}, 70, 4, {255, 176, 80, 255});
        particles.puff(monster.pos, 1.2f, 12);
        return;
    }
    if (molting) {
        if (rnd(0, 1) < dt * 16) particles.burst(monster.pos + Vector3{rnd(-0.6f, 0.6f), rnd(-0.1f, 0.5f), rnd(-0.6f, 0.6f)}, {0, 1, 0}, 3, 1.6f, {255, 190, 100, 255});
        if (eventT_ > kSoft) { hold_ = 0; eventT_ = 0; monster.attack(); ui->toast("تصلب درعه الجديد. انتظر الانسلاخ التالي.", 3, true); }
        return;
    }
    if (monster.state == Monster::Patrol || monster.state == Monster::Search || monster.state == Monster::Flee) monster.attack();
}

bool Game::lastHit() {
    const Task* t = task();
    if (!t || t->kind != "special" || t->keys.at(0) != "last") return false;
    const Vector3 e = player.eye(), h = monster.head();
    audio.playAt("zap", h, 1.4f, 0.8f);
    shake_ = 1.2f;
    if (hold_ <= 0) {                     // على الدرع: شرر فقط، ويتراجع لحظة
        recharge_ = 3.5f;
        audio.playAt("door_iron", h, 1.2f, 0.8f);
        particles.burst(h, e - h, 30, 4, {255, 220, 150, 255});
        monster.stun(1.5f);
        if (!told("w8_hard")) teacher->cut("w8_hard");
        ui->toast("الدرع صلب. اضربه حين يضيء جسده.", 2.5f, true);
        return true;
    }
    recharge_ = 2;
    hold_ = eventT_ = 0;
    chain_++;
    stun_ = 0.5f;
    audio.playAt("hurt", h, 1.5f, 0.6f, 60);
    particles.burst(h, e - h, 80, 6, {150, 210, 255, 255});
    particles.burst(monster.pos, {0, 1, 0}, 60, 4, {255, 180, 90, 255});
    if (chain_ >= 3) {
        finishTask();
        monster.stun(1e6f);
        monster.soft = 1;
        alarm_ = 0;
        return true;
    }
    teacher->cut(chain_ == 1 ? "w8_hit1" : "w8_hit2");
    ui->toast("الضربة " + std::to_string(chain_) + " من 3", 3);
    return true;
}

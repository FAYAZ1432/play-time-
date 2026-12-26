#include "Monster.h"
#include "Specimens.h"
#include <algorithm>
#include <cmath>
#include <queue>
#include "Sdf.h"

// ---------------------------------------------------------------- الشكل

bool Monster::load(const std::string& assets) {
    (void)assets;
    sculpt();
    fleshMat_.tint = {0.17f, 0.022f, 0.026f}; fleshMat_.rough = 0.20f; fleshMat_.metal = 0; fleshMat_.twoSided = true;
    toothMat_.tint = {0.66f, 0.55f, 0.38f}; toothMat_.rough = 0.28f; toothMat_.metal = 0;
    eyeMat_.tint = {0.9f, 0.8f, 0.7f}; eyeMat_.rough = 0.12f; eyeMat_.metal = 0;
    clawMat_.tint = {0.20f, 0.155f, 0.11f}; clawMat_.rough = 0.26f; clawMat_.metal = 0;
    spikeMat_.tint = {0.045f, 0.038f, 0.040f}; spikeMat_.rough = 0.35f; spikeMat_.metal = 0;
    droolMat_.tint = {0.42f, 0.36f, 0.32f}; droolMat_.rough = 0.06f; droolMat_.metal = 0; droolMat_.rim = 0.5f;
    furMat_.tint = {0.1f, 0.07f, 0.08f};
    for (int k = 0; k < kLegs; k++) {
        Leg& l = leg_[k];
        l.side = k & 1 ? 1.0f : -1.0f;
        static const float kFore[3] = {1.25f, 0.15f, -0.45f}, kSize[3] = {1.20f, 0.90f, 1.02f};
        static const int kAt[3] = {0, 3, 6};
        l.fore = kFore[k / 2];
        l.seg = kAt[k / 2];
        l.size = kSize[k / 2];
        l.group = (k / 2 + (k & 1)) & 1;
    }
    // قبعات مضيئة على الظهر، وخيوط فطرية بين الأطواق
    cap_ = fungusCap();
    stem_ = fungusStem();
    {
        Geo t;
        for (int k = 0; k < 7; k++) {
            const float a = -1.1f + k * 0.37f;
            std::vector<Vector3> p;
            for (int j = 0; j <= 8; j++) { const float b = a + 0.16f * sinf(j * 1.3f + k * 2.1f), r = 1.05f + 0.05f * sinf(j * 2.0f + k); p.push_back({sinf(b) * r, -0.5f + j / 8.0f, cosf(b) * r}); }
            t.tube(p, 0.018f, 6);
        }
        thread_.upload(t);
    }
    capMat_.tint = {0.16f, 0.42f, 0.34f}; capMat_.metal = 0; capMat_.rough = 0.35f; capMat_.rim = 0.4f;
    stemMat_.tint = {0.52f, 0.60f, 0.50f}; stemMat_.metal = 0; stemMat_.rough = 0.7f;
    {
        std::mt19937 r(12);
        auto u = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(r); };
        for (int k = 1; k < 8; k++) for (int j = 0; j < (k < 6 ? 4 : 2); j++) fungi_.push_back({k, u(-0.5f, 0.5f), u(-1.05f, 1.05f), u(0.05f, 0.125f) * (j == 0 ? 1.35f : 1), u(-0.35f, 0.35f)});
    }
    evolve(1);
    return true;
}

void Monster::evolve(int wing) {
    wing_ = wing;
    const float t = std::clamp((wing - 1) / 7.0f, 0.0f, 1.0f);
    scale_ = 1.30f + 0.12f * t;
    // فرو أسود رمادي وجلد محمر في كل الأجنحة، ومسحة خفيفة من لون الجناح
    static const Vector3 kHue[8] = {{0.60f, 0.52f, 0.55f}, {0.42f, 0.62f, 0.55f}, {0.58f, 0.48f, 0.72f}, {0.38f, 0.62f, 0.60f}, {0.70f, 0.58f, 0.44f}, {0.48f, 0.50f, 0.74f}, {0.70f, 0.50f, 0.48f}, {0.78f, 0.44f, 0.34f}};
    const Vector3 hue = kHue[std::clamp(wing - 1, 0, 7)];
    look_.root = {0.012f, 0.010f, 0.012f};
    look_.tip = hue * 0.27f;
    look_.highlight = hue * 0.46f;
    look_.skin = Vector3Lerp({0.31f, 0.070f, 0.060f}, {0.35f, 0.060f, 0.045f}, t);
    if (grown_ != wing) { grow(wing); grown_ = wing; }
}

void Monster::unload() {
    for (Growth& g : growth_) g.mesh->unload();
    growth_.clear();
    for (Mesh3* m : {&skull_, &jaw_, &flesh_, &tooth_[0], &tooth_[1], &eye_, &claw_, &ear_, &maw_, &tongue_, &neck_, &hand_, &spikes_, &strand_, &cap_, &stem_, &thread_}) m->unload();
    for (auto& [full, rough] : shade_) rough->unload();
    shade_.clear();
    for (Mesh3& m : segment_) m.unload();
    for (Mesh3& m : limb_) m.unload();
}

// ---------------------------------------------------------------- الطريق

void Monster::buildNav(const World& w) {
    unsigned key = (arena ? 7u : 3u) + w.wing() * 11u;
    for (const Solid& s : w.solids) key = key * 31 + s.on;
    for (const Mover& m : w.movers) key = key * 31 + (unsigned)(m.t * 8);
    for (const Room& r : w.rooms) key = key * 3 + r.safe;
    if (key == navKey_ && !nav_.empty()) return;
    navKey_ = key;
    nav_.assign(World::W * World::H, 0);
    for (int z = 1; z + 1 < World::H; z++)
        for (int x = 1; x + 1 < World::W; x++) {
            const Cell& c = w.at(x, z);
            if (c.room < 0 || w.rooms[c.room].safe) continue;
            if (w.rooms[c.room].wing && w.rooms[c.room].wing != w.wing()) continue;
            if (!w.rooms[c.room].roam && !(arena && w.rooms[c.room].arena)) continue;
            // فوق الصناديق وتحت الشبّاك العالق
            const float y = std::max(0.0f, c.floor), cx = (x + 0.5f) / 2, cz = (z + 0.5f) / 2;
            bool open = true;
            for (const Solid& s : w.solids)
                if (s.on && s.sight && s.b.min.x < cx + 0.3f && s.b.max.x > cx - 0.3f && s.b.min.z < cz + 0.3f && s.b.max.z > cz - 0.3f && s.b.min.y < y + 1.05f && s.b.max.y > y + 0.72f) { open = false; break; }
            for (int d = 0; d < 4 && open; d++) open = w.at(x + (d == 0) - (d == 1), z + (d == 2) - (d == 3)).room >= 0;
            nav_[z * World::W + x] = open;
        }
    // نُبقي ما يصل إليه فقط، حتى لا يختار وجهة خلف باب مغلق
    int start = -1;
    float near = 2.5f;
    for (int c = 0; c < (int)nav_.size(); c++) if (nav_[c]) {
        const float d = hypotf((c % World::W + 0.5f) / 2 - pos.x, (c / World::W + 0.5f) / 2 - pos.z);
        if (d < near) { near = d; start = c; }
    }
    if (start < 0) return;
    std::vector<int> stack = {start};
    nav_[start] = 2;
    while (!stack.empty()) {
        const int c = stack.back();
        stack.pop_back();
        for (int n : {c + 1, c - 1, c + World::W, c - World::W}) if (passable(n) && nav_[n] == 1) { nav_[n] = 2; stack.push_back(n); }
    }
    for (char& c : nav_) c = c == 2;
}

static Vector3 centerOf(int c) { return {(c % World::W + 0.5f) / 2, 0, (c / World::W + 0.5f) / 2}; }

bool Monster::route(const World& w, Vector3 to) {
    buildNav(w);
    auto snap = [&](Vector3 p) {
        int best = -1;
        float d = 9;
        const int cx = (int)(p.x * 2), cz = (int)(p.z * 2);
        for (int z = std::max(0, cz - 5); z <= std::min(World::H - 1, cz + 5); z++)
            for (int x = std::max(0, cx - 5); x <= std::min(World::W - 1, cx + 5); x++) {
                const int c = z * World::W + x;
                if (!passable(c)) continue;
                const Vector3 q = centerOf(c);
                const float e = hypotf(q.x - p.x, q.z - p.z);
                if (e < d) { d = e; best = c; }
            }
        return best;
    };
    const int a = snap(pos), b = snap(to);
    path_.clear();
    if (a < 0 || b < 0) return false;
    // بحث A* على الشبكة، مع تفضيل وسط الممر
    std::vector<float> cost(nav_.size(), 1e9f);
    std::vector<int> from(nav_.size(), -1);
    using Node = std::pair<float, int>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> open;
    const Vector3 goal = centerOf(b);
    cost[a] = 0;
    open.push({0, a});
    while (!open.empty()) {
        const int c = open.top().second;
        open.pop();
        if (c == b) break;
        for (int k = 0; k < 8; k++) {
            static const int dx[8] = {1, -1, 0, 0, 1, 1, -1, -1}, dz[8] = {0, 0, 1, -1, 1, -1, 1, -1};
            const int n = c + dz[k] * World::W + dx[k];
            if (!passable(n) || (k > 3 && (!passable(c + dx[k]) || !passable(c + dz[k] * World::W)))) continue;
            float step = k > 3 ? 0.707f : 0.5f;
            for (int j = 0; j < 4; j++) if (!passable(n + dz[j] * 2 * World::W + dx[j] * 2)) step += 0.08f;
            if (cost[c] + step < cost[n]) {
                cost[n] = cost[c] + step;
                from[n] = c;
                const Vector3 q = centerOf(n);
                open.push({cost[n] + hypotf(q.x - goal.x, q.z - goal.z), n});
            }
        }
    }
    if (from[b] < 0 && a != b) return false;
    for (int c = b; c >= 0; c = from[c]) path_.push_back(centerOf(c));
    std::reverse(path_.begin(), path_.end());
    return true;
}

Vector3 Monster::randomSpot(const World& w, Vector3 around, float lo, float hi) {
    buildNav(w);
    Vector3 best = pos;
    float score = 1e9f;
    for (int k = 0; k < 400; k++) {
        const int c = std::uniform_int_distribution<int>(0, (int)nav_.size() - 1)(rng_);
        if (!passable(c)) continue;
        const Vector3 q = centerOf(c);
        const float d = hypotf(q.x - around.x, q.z - around.z), s = (d < lo ? lo - d : d > hi ? d - hi : 0) + rnd(0, 2) + (hypotf(q.x - pos.x, q.z - pos.z) < 5 ? 4 : 0);
        if (s < score) { score = s; best = q; }
    }
    return best;
}

// ---------------------------------------------------------------- العقل

void Monster::spawn(Vector3 at, float yaw) {
    pos = {at.x, height_, at.z};
    dir_ = headDir_ = {sinf(yaw), 0, -cosf(yaw)};
    vel_ = {0, 0, 0};
    roll_ = 0;
    ceiling = scripted = false;
    state = Patrol;
    t_ = sight_ = unseen_ = wound_ = summon_ = 0;
    path_.clear();
    navKey_ = 0;
    for (int k = 0; k < kSegments; k++) seg_[k] = pos - dir_ * (kSpacing * k);
    headPos_ = pos + dir_ * 0.45f;
    for (Leg& l : leg_) { l.t = 1; l.foot = l.to = l.from = pos + Vector3{dir_.z * -l.side, 0, dir_.x * l.side} * 0.9f + dir_ * l.fore - Vector3{0, height_, 0}; for (Vector3& j : l.joint) j = pos; }
    lookAt_ = pos + dir_ * 4;
}

void Monster::pose(Vector3 at, float yaw, bool onCeiling) {
    spawn(at, yaw);
    scripted = true;
    ceiling = onCeiling;
    roll_ = onCeiling ? PI : 0;
    state = Listen;
    mark_ = pos = at;
    const Vector3 u = up();
    for (int k = 0; k < kSegments; k++) seg_[k] = pos - dir_ * (kSpacing * k);
    headPos_ = pos + dir_ * 0.45f + u * 0.14f;
    for (Leg& l : leg_) l.foot = l.to = l.from = pos + Vector3Normalize(Vector3CrossProduct(dir_, u)) * (l.side * 0.9f) + dir_ * l.fore - u * 0.9f;
}

void Monster::hear(Vector3 at, float radius) {
    if (state == Away || state == Chase || state == Stunned || state == Kill || state == Lurk || state == Flee) return;
    const float d = Vector3Distance(at, pos);
    if (d > radius) return;
    const bool again = state == Listen && seen_.x > 0;   // صوت ثانٍ وهو يصغي: يتحرك أسرع ولا يبدأ الإصغاء من جديد
    seen_ = at + Vector3{rnd(-1, 1), 0, rnd(-1, 1)} * std::min(2.0f, d * 0.15f);  // يعرف المكان تقريبًا
    if (again) patience_ = std::min(patience_, t_ + 0.35f);
    else if (state != Investigate) { state = Listen; t_ = 0; patience_ = d < radius * 0.5f ? 0.35f : 1.1f; }
    path_.clear();
    lookAt_ = at;
}
void Monster::summon(Vector3 at, float seconds) {
    if (state == Away || state == Kill) return;
    state = Lurk;
    goal_ = at;
    summon_ = seconds;
    t_ = 0;
    path_.clear();
}
void Monster::attack() { if (state == Kill) return; state = Chase; t_ = 0; unseen_ = 0; path_.clear(); ceiling = false; }
bool Monster::stun(float seconds) {
    if (state == Away || state == Kill || state == Stunned) return false;
    state = Stunned;
    t_ = 0;
    patience_ = seconds;
    wound_ = 1;
    ceiling = false;
    return true;
}
void Monster::startle(Vector3 eye, Vector3 dir) {
    if (state == Kill) return;
    state = Kill;
    t_ = 0;
    killEye_ = eye;
    killDir_ = dir;
    ceiling = false;
}
float Monster::dangerAt(Vector3 p) const {
    if (state == Away) return 0;
    const float d = Vector3Distance(p, pos), k = 1 - smooth(2.0f, state == Chase ? 13.0f : 10.0f, d);
    return state == Stunned || state == Flee ? k * 0.35f : state == Chase ? std::max(k, 0.35f) : k * 0.8f;
}
Vector3 Monster::up() const {
    const Vector3 side = {dir_.z * rollSide_, 0, -dir_.x * rollSide_};
    return Vector3Normalize(Vector3{0, cosf(roll_), 0} + side * sinf(roll_));
}
BoundingBox Monster::bounds() const { return {pos - Vector3{2.4f, 2.4f, 2.4f}, pos + Vector3{2.4f, 2.4f, 2.4f}}; }

void Monster::think(float dt, const World& w, const Prey& prey, Audio& audio) {
    const Vector3 to = prey.eye - headPos_;
    const float dist = Vector3Length(to), flat = hypotf(prey.pos.x - pos.x, prey.pos.z - pos.z);
    // البصر: مخروط أمامه، ويرى الضوء والركض أبعد من الجالس في الظلام
    bool sees = false;
    if (!prey.safe && !prey.hidden && state != Stunned && state != Flee && state != Lurk) {
        const float reach = (state == Chase ? 24 : prey.light ? 17 : prey.crouched ? 6.5f : 11) * ease;
        const float cone = Vector3DotProduct(Vector3Normalize(to), headDir_);
        if (dist < reach && (cone > 0.25f || dist < 2.2f || state == Chase)) sees = w.sees(headPos_, prey.eye) || w.sees(headPos_, prey.pos + Vector3{0, 0.5f, 0});
    }
    sight_ = sees ? std::min(1.0f, sight_ + dt * (dist < 5 * ease ? 5 : prey.crouched ? 1.2f : 2.4f) * ease * ease) : std::max(0.0f, sight_ - dt * 0.6f);
    if (sees && sight_ > 0.55f && state != Chase && state != Kill) {
        state = Chase;
        t_ = 0;
        justSaw++;
        roar_ = 0.5f + 9.0f * (1 - ease);      // يقف ويزأر، فيجد اللاعب وقتًا ليهرب أو يختبئ
        ceiling = false;
        path_.clear();
        audio.playAt("scream", headPos_, 1.5f, rnd(0.62f, 0.72f), 40);
        audio.playAt("roar", headPos_, 1.2f, rnd(0.75f, 0.85f), 40);
    }
    t_ += dt;
    switch (state) {
        case Patrol:
            // في الأجنحة الأولى يفسح الطريق غالبًا إذا اقترب من لاعب لم يره
            yield_ -= dt;
            if (ease < 0.95f && flat < 19 && sight_ <= 0 && yield_ <= 0) {
                yield_ = 2.5f;
                if (rnd(0, 1) < 4.2f * (1 - ease))
                    for (int k = 0; k < 10; k++) {
                        if (!route(w, randomSpot(w, prey.pos, 18, 45))) continue;
                        float close = 99;
                        for (const Vector3& p : path_) close = std::min(close, hypotf(p.x - prey.pos.x, p.z - prey.pos.z));
                        if (close > flat * 0.8f) break;
                        path_.clear();
                    }
            }
            if (path_.empty() && !route(w, randomSpot(w, prey.pos, 6 + 30 * (1 - ease), 16 + 40 * (1 - ease)))) { state = Listen; t_ = 0; patience_ = 2; seen_ = pos; }
            go(dt, w, 1.55f);
            if (path_.empty()) { state = Listen; t_ = 0; patience_ = rnd(1.4f, 3.6f); seen_ = {-1, 0, 0}; }
            climb_ -= dt;
            if (climb_ <= 0) { climb_ = rnd(11, 22); ceiling = !ceiling; rollSide_ = rnd(0, 1) > 0.5f ? 1.0f : -1.0f; }
            break;
        case Listen:  // يسكت تمامًا ويصغي
            go(dt, w, 0);
            if (t_ > patience_) {
                t_ = 0;
                if (seen_.x >= 0) { state = Investigate; route(w, seen_); audio.playAt("growl", headPos_, 0.9f, rnd(0.6f, 0.8f), 26); }
                else state = Patrol;
            }
            break;
        case Investigate:
            go(dt, w, 2.7f);
            if (path_.empty()) { state = Search; t_ = 0; patience_ = 7; }
            break;
        case Search:
            if (path_.empty()) route(w, randomSpot(w, seen_, 0, 6));
            go(dt, w, 1.9f);
            if (t_ > patience_) { state = Patrol; t_ = 0; path_.clear(); lostHim++; }
            break;
        case Chase: {
            if (sees) { seen_ = prey.pos; unseen_ = 0; } else unseen_ += dt;
            // من يختبئ أمام عينيه لا ينجو
            if (prey.hidden && unseen_ < 0.9f && flat < 6) seen_ = prey.pos;
            scrape_ -= dt;
            if (scrape_ <= 0 || path_.empty()) { scrape_ = 0.25f; route(w, seen_); }
            const bool direct = sees && flat < 3.5f;
            if (direct) path_ = {{prey.pos.x, 0, prey.pos.z}};
            if ((roar_ -= dt) > 0) { lookAt_ = prey.eye; go(dt, w, 0); break; }
            go(dt, w, 4.75f * ease);
            if (prey.safe && unseen_ > 1.2f) { state = Search; t_ = 0; patience_ = 5; path_.clear(); }
            if (unseen_ > 4.5f * ease || (path_.empty() && !sees)) { state = Search; t_ = 0; patience_ = 8; }
            break;
        }
        case Lurk:  // يخدش باب الغرفة الآمنة ثم يمل
            if (path_.empty() && t_ < 0.1f) route(w, goal_);
            go(dt, w, path_.size() > 6 ? 4.2f : 2.2f);
            summon_ -= dt;
            lookAt_ = prey.eye;
            scrape_ -= dt;
            if (path_.empty() && scrape_ <= 0) { scrape_ = rnd(0.5f, 1.4f); audio.playAt("scrape", headPos_, 1.0f, rnd(0.7f, 1.0f), 24); }
            if (summon_ <= 0) { state = Patrol; t_ = 0; path_.clear(); route(w, randomSpot(w, prey.pos, 18, 40)); }
            break;
        case Stunned:
            go(dt, w, 0);
            if (t_ > patience_) { state = Flee; t_ = 0; path_.clear(); route(w, randomSpot(w, prey.pos, 14, 40)); audio.playAt("hurt", headPos_, 1, 0.6f, 30); }
            break;
        case Flee:
            go(dt, w, 3.6f);
            if (t_ > 7 || path_.empty()) { state = Patrol; t_ = 0; path_.clear(); }
            break;
        default: break;
    }
}

void Monster::go(float dt, const World& w, float speed) {
    Vector3 want = {0, 0, 0};
    while (!path_.empty() && hypotf(path_[0].x - pos.x, path_[0].z - pos.z) < (path_.size() > 1 ? 0.7f : 0.35f)) path_.erase(path_.begin());
    if (!path_.empty() && speed > 0) {
        // ينظر عدة نقاط إلى الأمام حتى تكون الحركة منحنية لا متعرجة
        const Vector3 q = path_[std::min((size_t)2, path_.size() - 1)];
        const Vector3 d = Vector3Normalize({q.x - pos.x, 0, q.z - pos.z});
        const float turn = smooth(-0.4f, 0.7f, Vector3DotProduct(d, dir_));
        want = d * (speed * (0.35f + 0.65f * turn));
        if (state != Lurk || path_.size() > 3) lookAt_ = pos + d * 5;
    }
    vel_ = approach(vel_, want, state == Chase ? 5.5f : 3.5f, dt);
    Vector3 next = pos + vel_ * dt;
    if (!w.rooms.empty() && w.cell(next.x, next.z).room >= 0) { pos.x = next.x; pos.z = next.z; } else { path_.clear(); vel_ = {0, 0, 0}; }
    speed_ = hypotf(vel_.x, vel_.z);
}

// ---------------------------------------------------------------- الأرجل

bool Monster::foothold(const World& w, const Leg& l, Vector3 hip, Vector3 ahead, Vector3& at, Vector3& n) const {
    const Vector3 u = up(), side = Vector3Normalize(Vector3CrossProduct(dir_, u)) * l.side;
    // نجرب أن تقف الرجل على الجدار الجانبي أو الأرض، ونأخذ الأقرب لطولها المريح
    float best = 1e9f;
    for (const Vector2 q : {Vector2{0.95f, -0.75f}, Vector2{0.55f, -1.0f}, Vector2{1.0f, -0.25f}, Vector2{0.25f, -1.0f}, Vector2{1.0f, 0.25f}}) {
        const Vector3 d = Vector3Normalize(side * q.x + u * q.y + dir_ * (l.fore * 0.62f));
        const Hit h = w.raycast(hip + ahead, d, 2.1f * scale_, World::RaySight);
        if (!h.hit) continue;
        const float s = fabsf(h.dist - 1.18f * scale_) + 0.15f * (q.y > -0.5f);
        if (s < best) { best = s; at = h.pos; n = h.normal; }
    }
    return best < 1e8f;
}

void Monster::solve(Leg& l, Vector3 hip, Vector3 pole) {
    // FABRIK: نبدأ من قوس مرفوع نحو القطب ثم نقرّب الطرفين
    const Vector3 end = l.foot + l.normal * (0.15f * l.size * scale_);
    Vector3* j = l.joint;
    const float z = l.size * scale_, bone[4] = {kBone[0] * z, kBone[1] * z, kBone[2] * z, kBone[3] * z};
    j[0] = hip;
    const Vector3 mid = (hip + end) * 0.5f + pole * 0.85f;
    j[1] = hip + Vector3Normalize(mid - hip) * bone[0];
    j[2] = hip + Vector3Normalize(mid - hip) * (bone[0] + bone[1]);
    j[3] = end + l.normal * bone[3] + Vector3Normalize(mid - end) * 0.12f;
    j[4] = end;
    for (int k = 0; k < 9; k++) {
        j[4] = end;
        for (int i = 3; i >= 0; i--) j[i] = j[i + 1] + Vector3Normalize(j[i] - j[i + 1]) * bone[i];
        j[0] = hip;
        for (int i = 1; i <= 4; i++) j[i] = j[i - 1] + Vector3Normalize(j[i] - j[i - 1]) * bone[i - 1];
    }
}

void Monster::walkLegs(float dt, const World& w, Audio& audio) {
    const Vector3 u = up();
    const bool fast = state == Chase;
    int air[2] = {0, 0};
    for (const Leg& l : leg_) if (l.t < 1) air[l.group]++;
    for (int k = 0; k < kLegs; k++) {
        Leg& l = leg_[k];
        const Vector3 base = seg_[l.seg], side = Vector3Normalize(Vector3CrossProduct(dir_, u)) * l.side;
        const Vector3 hip = base + side * (kGirth[l.seg] * 0.62f * scale_) + u * 0.02f;
        const Vector3 ahead = vel_ * (fast ? 0.16f : 0.24f);
        Vector3 at{}, n = u;
        bool ok = false;
        if (state == Kill) { at = killEye_ + killDir_ * (0.7f + 0.2f * l.fore) + side * (0.75f + 0.1f * k) + Vector3{0, l.fore * 0.55f - 0.1f, 0}; n = side * -1.0f; ok = true; }
        else if (state == Stunned) { at = base + side * (0.75f + 0.12f * sinf(t_ * 31 + k)) + dir_ * (l.fore * 0.5f) - Vector3{0, 0.35f + 0.1f * sinf(t_ * 27 + k * 2), 0}; n = {0, 1, 0}; ok = true; }
        else ok = foothold(w, l, hip, ahead, at, n);
        if (!ok) { at = hip + side * 0.7f - u * 0.8f + dir_ * (l.fore * 0.5f); n = u; }
        if (state == Kill || state == Stunned) {
            l.foot = approach(l.foot, at, state == Kill ? 14 : 6, dt);
            l.normal = Vector3Normalize(approach(l.normal, n, 10, dt));
            l.t = 1;
        } else if (l.t >= 1) {
            const float off = Vector3Distance(l.foot, at), reach = Vector3Distance(l.foot, hip);
            if ((off > (fast ? 0.42f : 0.34f) && air[1 - l.group] == 0) || reach > 1.62f * scale_ * l.size || off > 1.1f) {
                l.from = l.foot;
                l.to = at;
                l.wantN = n;
                l.t = 0;
                l.time = std::clamp(0.30f / std::max(0.8f, speed_), 0.075f, 0.24f) * rnd(0.85f, 1.15f);
                air[l.group]++;
            }
        }
        if (l.t < 1) {
            l.t = std::min(1.0f, l.t + dt / l.time);
            if (l.t < 0.6f && ok) { l.to = at; l.wantN = n; }
            const float s = smooth(0, 1, l.t);
            l.foot = Vector3Lerp(l.from, l.to, s) + Vector3Normalize(l.normal + l.wantN) * (sinf(PI * s) * 0.26f);
            l.normal = Vector3Normalize(Vector3Lerp(l.normal, l.wantN, s));
            if (l.t >= 1) {
                audio.playAt("claw", l.foot, (fast ? 1.25f : 0.85f) * rnd(0.75f, 1.1f), rnd(0.85f, 1.2f) * (fast ? 0.92f : 1), 26);
                if (ceiling && rnd(0, 1) < 0.10f) audio.playAt("scrape", l.foot, 0.5f, rnd(0.8f, 1.2f), 18);
                if (rnd(0, 1) < 0.22f) audio.playAt("fur", pos, 0.5f, rnd(0.8f, 1.1f), 12);
            }
        }
        solve(l, hip, u * 0.45f + side * 0.55f + dir_ * (l.fore > 0.5f ? -0.40f : l.fore < 0 ? 0.45f : -0.1f));
    }
}

void Monster::update(float dt, float time, World& w, const Prey& prey, Audio& audio) {
    justSaw = lostHim = 0;
    if (state == Away) { if (breath_) { audio.stop(breath_, 0.3f); breath_ = 0; } return; }
    if (state != Kill) {
        if (scripted) {
            t_ += dt;
            vel_ = (mark_ - pos) / std::max(dt, 0.004f);
            speed_ = hypotf(vel_.x, vel_.z);
        } else think(dt, w, prey, audio);
        // الارتفاع: على الأرض أو السقف، وينخفض تحت العوائق
        roll_ = approach(roll_, ceiling ? PI : 0, 2.6f, dt);
        bob_ += dt * (2 + speed_ * 3.2f);
        if (scripted) pos = mark_ + Vector3{0, sinf(bob_) * 0.025f, 0};
        else {
            const Cell& c = w.cell(pos.x, pos.z);
            const float floor = std::max(c.floor, c.room >= 0 && w.rooms[c.room].key == "c2" ? 0.0f : c.floor);
            const Hit over = w.raycast({pos.x, floor + 0.5f, pos.z}, {0, 1, 0}, 3.4f, World::RaySight);
            const float room = over.hit ? over.dist + 0.5f : 3.4f;
            if (!over.hit) ceiling = false;            // السقف أعلى من أن يصل إليه
            const float h = (state == Stunned ? 0.45f : state == Chase ? 0.86f : 0.98f) * scale_;
            height_ = approach(height_, std::min(h, room * 0.52f), 6, dt);
            const float low = floor + height_, high = floor + std::max(room - 0.62f, height_), a = (1 - cosf(roll_)) / 2;
            pos.y = approach(pos.y, mixf(low, high, a) + sinf(bob_) * 0.025f + (state == Stunned ? sinf(time * 60) * 0.02f : 0), 9, dt);
        }
        if (scripted && face_) dir_ = Vector3Normalize(approach(dir_, Vector3Normalize({lookAt_.x - pos.x, 0, lookAt_.z - pos.z}) + Vector3CrossProduct(dir_, {0, 1, 0}) * 0.05f, 8, dt));
        else if (speed_ > 0.15f) dir_ = Vector3Normalize(approach(dir_, Vector3Normalize({vel_.x, 0, vel_.z}), state == Chase ? 7 : 4, dt));
        const Vector3 look = state == Chase && !scripted ? prey.eye : lookAt_;
        Vector3 hd = Vector3Normalize(look - headPos_);
        const float turn = Vector3DotProduct(hd, dir_);
        if (turn < 0.1f) hd = Vector3Normalize(hd + dir_ * (0.6f - turn));
        if (state == Listen || state == Search) hd = Vector3Normalize(hd + Vector3CrossProduct(dir_, {0, 1, 0}) * (0.55f * sinf(time * 0.9f)));
        headDir_ = Vector3Normalize(approach(headDir_, hd, 6, dt));
        const Vector3 u = up();
        headPos_ = approach(headPos_, pos + dir_ * (0.60f * scale_) + u * (-0.02f + 0.03f * sinf(time * 1.3f)), 16, dt);
        tiltHead_ = approach(tiltHead_, state == Listen ? 0.55f * (sinf(time * 0.7f) > 0 ? 1.0f : -1.0f) : 0.16f * sinf(time * 0.8f), 3, dt);
        mouth = approach(mouth, state == Chase ? 0.75f + 0.25f * sinf(time * 7) : state == Stunned ? 0.9f : 0.22f + 0.10f * sinf(time * 1.4f), 6, dt);
        // الجسد يتبع الرأس مثل سلسلة
        seg_[0] = pos;
        for (int k = 1; k < kSegments; k++) {
            Vector3 d = seg_[k] - seg_[k - 1];
            const Vector3 line = dir_ * -1.0f + u * (0.10f * sinf(time * 2.2f - k * 0.7f) + kArch[k]);
            d = Vector3Normalize(Vector3Normalize(d) + line * (0.12f + dt * 2));
            seg_[k] = seg_[k - 1] + d * (kSpacing * scale_);
        }
    } else {
        // يندفع إلى وجه اللاعب بفم مفتوح
        t_ += dt;
        const Vector3 at = killEye_ + killDir_ * mixf(2.5f, 1.55f, smooth(0, 0.22f, t_)) + Vector3{sinf(time * 53) * 0.012f, -0.02f + sinf(time * 61) * 0.012f, 0};
        headPos_ = approach(headPos_, at, 22, dt);
        headDir_ = Vector3Normalize(killDir_ * -1.0f);
        dir_ = Vector3Normalize({headDir_.x, 0, headDir_.z});
        pos = headPos_ - headDir_ * 0.6f + Vector3{0, 0.05f, 0};
        roll_ = 0;
        tiltHead_ = 0.25f * sinf(t_ * 9);
        mouth = approach(mouth, 1.0f + 0.12f * sinf(time * 40), 16, dt);
        seg_[0] = pos;
        for (int k = 1; k < kSegments; k++) seg_[k] = seg_[k - 1] - dir_ * (kSpacing * 0.95f) + Vector3{0, 0.05f, 0};
    }
    wound_ = std::max(0.0f, wound_ - dt * 0.35f);
    walkLegs(dt, w, audio);

    if (!breath_) breath_ = audio.loopAt("breath", headPos_, 0, 14);
    audio.move(breath_, headPos_);
    audio.set(breath_, state == Listen ? 0 : state == Chase ? 1.0f : 0.6f, state == Chase ? 0.85f : 0.62f);
    growl_ -= dt;
    if (growl_ <= 0 && state != Listen && state != Kill) {
        growl_ = state == Chase ? rnd(1.1f, 2.2f) : rnd(5, 11);
        audio.playAt(state == Chase ? "roar" : "growl", headPos_, state == Chase ? 1.2f : 0.7f, rnd(0.6f, 0.8f), 28);
    }
}

// ---------------------------------------------------------------- الرسم

// مصفوفة تضع محور +Y من a نحو b
static Matrix along(Vector3 a, Vector3 b, Vector3 hint, float sx = 1, float sy = 1) {
    const Vector3 y = Vector3Normalize(b - a);
    Vector3 x = Vector3CrossProduct(y, hint);
    if (Vector3Length(x) < 1e-3f) x = Vector3CrossProduct(y, {0.3f, 0.9f, 0.2f});
    x = Vector3Normalize(x);
    return basis(x * sx, y * sy, Vector3CrossProduct(x, y) * sx, a);
}

void Monster::draw(Frame& f, Vector3 eye, const Flash& flash, float time) {
    if (state == Away) return;
    f.furLook = look_;
    f.furLook.wound = wound_ * (0.6f + 0.4f * sinf(time * 70));
    const Vector3 u = up(), sway = vel_ * -0.045f + Vector3{sinf(time * 2.1f), 0, cosf(time * 1.7f)} * 0.05f;
    auto fur = [&](const Mesh3* m, const Matrix& t, float len, float density) { f.fur.push_back({m, t, len, density, sway, nullptr, 0.72f}); };
    auto part = [&](const Mesh3* m, const Material3* mat, const Matrix& t) { f.opaque.push_back({m, mat, t}); };

    // الرأس. ما ينبت عليه في الأجنحة يستعمل الإطار نفسه دون تكبير
    const Vector3 hx0 = Vector3Normalize(Vector3CrossProduct(headDir_, u)), hy0 = Vector3CrossProduct(hx0, headDir_);
    const Vector3 hx = hx0 * cosf(tiltHead_) + hy0 * sinf(tiltHead_), hy = hy0 * cosf(tiltHead_) - hx0 * sinf(tiltHead_);
    const float s = scale_, hs = s * kHead;
    const Matrix head = basis(hx * s, hy * s, headDir_ * -s, headPos_);
    const float gape = sat(mouth);
    const Matrix face = MatrixMultiply(MatrixRotateX(gape * 0.16f), basis(hx * hs, hy * hs, headDir_ * -hs, headPos_));
    const Matrix drop = MatrixMultiply(MatrixMultiply(MatrixTranslate(0, 0.05f, -0.08f), MatrixRotateX(-gape * 1.08f)), MatrixTranslate(0, -0.05f, 0.08f));
    const Matrix jaw = MatrixMultiply(drop, face);
    fur(&skull_, face, 0.070f, 175);
    fur(&jaw_, jaw, 0.050f, 175);
    const float twitch = 0.10f * sinf(time * 1.7f) + 0.16f * powf(std::max(0.0f, sinf(time * 0.83f + 1)), 24), back = state == Chase ? 0.35f : 0;
    const Vector4 ears[3] = {{-0.185f, 0.150f, 0.06f, 1.02f + twitch}, {0.185f, 0.150f, 0.06f, -1.02f + 0.7f * twitch}, {0.030f, 0.225f, 0.08f, -0.10f - 0.4f * twitch}};
    for (const Vector4& e : ears) fur(&ear_, MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixScale(1.2f, 1.18f, 1.2f), MatrixRotateX(back)), MatrixRotateZ(e.w)), MatrixTranslate(e.x, e.y, e.z)), face), 0.035f, 130);
    part(&flesh_, &fleshMat_, face);
    part(&tongue_, &fleshMat_, MatrixMultiply(MatrixRotateX(0.05f * sinf(time * 3.3f)), jaw));
    part(&maw_, &fleshMat_, MatrixMultiply(MatrixMultiply(MatrixScale(0.135f, 0.15f + 0.05f * gape, 0.10f), MatrixTranslate(0, -0.10f - 0.05f * gape, 0.05f)), face));
    part(&tooth_[0], &toothMat_, face);
    part(&tooth_[1], &toothMat_, jaw);
    // أوتار لحم بين الفكين، ولعاب يتدلى من الأنياب
    for (float q : {-1.0f, 1.0f}) for (int k = 0; k < 7; k++) {
        const float z = 0.075f - k * 0.030f;
        const Vector3 a = Vector3Transform({q * (0.172f - 0.003f * k), -0.030f, z}, face), b = Vector3Transform({q * (0.158f - 0.004f * k), -0.100f, z + 0.01f}, jaw);
        const float w = (0.024f - 0.0022f * k) * hs;
        part(&strand_, &fleshMat_, along(a, b, headDir_, w, Vector3Distance(a, b)));
    }
    static const int kDrool[6] = {3, 8, 10, 13, 17, 26};
    for (int k = 0; k < 6; k++) {
        const Tooth& t = teeth_[kDrool[k]];
        const float len = (0.10f + 0.13f * (0.5f + 0.5f * sinf(time * (0.5f + 0.07f * k) + k * 2.1f))) * (0.35f + gape) * hs * (ceiling ? 0.6f : 1);
        const Vector3 a = Vector3Transform(t.base + Vector3{0, -t.len * 0.93f, 0}, face), b = a + Vector3{sway.x * 0.6f, -len, sway.z * 0.6f};
        part(&strand_, &droolMat_, along(a, b, headDir_, 0.0042f, len));
    }
    // ستة عيون مضيئة، ترمش أحيانًا وتخفت حين يُصعق
    const float blink = powf(std::max(0.0f, sinf(time * 0.61f)), 200), power = (state == Stunned ? 0.35f + 0.3f * sinf(time * 47) : 1.0f) * (1 - 0.95f * blink);
    eyeMat_.emissive = Vector3{1.0f, 0.66f, 0.40f} * ((state == Chase || state == Kill ? 1.0f : 0.8f) * power);
    for (const Vector4& e : eyes_) part(&eye_, &eyeMat_, MatrixMultiply(MatrixMultiply(MatrixScale(e.w, e.w, e.w), MatrixTranslate(e.x, e.y, e.z)), face));

    // الرقبة والجسد
    const Vector3 nape = headPos_ - headDir_ * (0.05f * s) - hy0 * (0.02f * s);
    fur(&neck_, along(seg_[0], nape, u, s, Vector3Distance(seg_[0], nape) / 0.50f), 0.165f, 145);
    for (int k = 0; k < kSegments; k++) {
        const Vector3 a = seg_[std::max(0, k - 1)], b = seg_[std::min(kSegments - 1, k + 1)];
        const Matrix m = along(seg_[k], seg_[k] + (a - b), u, s, s);
        fur(&segment_[k], m, 0.130f, 145);
        const float r = kGirth[k];
        if (wing_ != 8) part(&spikes_, &spikeMat_, MatrixMultiply(MatrixScale(r, r, r), m));
    }
    // الأطراف
    for (const Leg& l : leg_) {
        const float z = s * l.size;
        for (int j = 0; j < 4; j++) fur(&limb_[j], along(l.joint[j], l.joint[j + 1], u + dir_ * 0.3f, z, z), j < 2 ? 0.095f : 0.060f, 155);
        const Matrix h = palm(l, z);
        fur(&hand_, h, 0.034f, 170);
        part(&claw_, &clawMat_, h);
    }
    if (wing_ == 2) {
        const float beat = 0.55f + 0.45f * sinf(time * 1.6f);
        capMat_.emissive = Vector3{0.05f, 0.62f, 0.40f} * (0.35f + 0.5f * beat);
        stemMat_.emissive = Vector3{0.04f, 0.24f, 0.17f} * (0.3f + 0.3f * beat);
        for (const Fungus& q : fungi_) {
            const Vector3 a = seg_[q.seg - 1], b = seg_[std::min(kSegments - 1, q.seg + 1)], ax = Vector3Normalize(a - b), side = Vector3Normalize(Vector3CrossProduct(ax, u)), top = Vector3CrossProduct(side, ax);
            const Vector3 out = Vector3Normalize(top * cosf(q.angle) + side * sinf(q.angle)), grow = Vector3Normalize(out + Vector3{0, 0.35f, 0} + ax * q.lean);
            const Vector3 foot = seg_[q.seg] + ax * (q.along * kSpacing) + out * (kGirth[q.seg] * s * 0.98f), tip = foot + grow * (0.055f + q.size * 1.25f);
            part(&stem_, &stemMat_, along(foot, tip, ax, q.size * 1.1f, Vector3Distance(foot, tip)));
            part(&cap_, &capMat_, along(tip - grow * (q.size * 0.15f), tip + grow, ax, q.size, q.size * (0.95f + 0.05f * beat)));
        }
        for (int k = 1; k < 7; k += 2) {
            const Vector3 a = seg_[k + 1], b = seg_[k];
            const float r = kGirth[k] * 1.08f * s;
            part(&thread_, &stemMat_, along((a + b) * 0.5f, b + (b - a), u, r, kSpacing * 1.6f * s));
        }
    }
    if (wing_ == 8) {                  // الدرع يشحب ويضيء من الداخل حين ينسلخ
        const float beat = 0.75f + 0.25f * sinf(time * 9);
        growMat_[0].tint = Vector3Lerp({0.115f, 0.060f, 0.030f}, {0.96f, 0.72f, 0.44f}, soft);
        growMat_[0].emissive = Vector3{1.0f, 0.46f, 0.12f} * (soft * 0.55f * beat);
        growMat_[1].emissive = Vector3{0.8f, 0.30f, 0.08f} * (soft * 0.30f * beat);
    }
    for (const Growth& g : growth_) {
        const int k = std::max(0, g.seg);
        const Vector3 a = seg_[std::max(0, k - 1)], b = seg_[std::min(kSegments - 1, k + 1)];
        const Matrix at = g.seg < 0 ? head : along(seg_[k], seg_[k] + (a - b), u, s, s);
        if (g.sway > 0) {
            const float w = g.sway * (0.6f + 0.25f * std::min(4.0f, speed_)), x = w * sinf(time * 2.3f + g.phase), z = w * cosf(time * 1.9f + g.phase * 1.3f);
            const Matrix turn = MatrixMultiply(MatrixMultiply(MatrixTranslate(-g.pivot.x, -g.pivot.y, -g.pivot.z), MatrixMultiply(MatrixRotateX(x), MatrixRotateZ(z))), MatrixTranslate(g.pivot.x, g.pivot.y, g.pivot.z));
            part(g.mesh.get(), &growMat_[g.mat], MatrixMultiply(turn, at));
        } else part(g.mesh.get(), &growMat_[g.mat], at);
    }
    (void)eye;
}

// اليد مبسوطة على السطح، وأصابعها إلى الأمام والخارج
Matrix Monster::palm(const Leg& l, float z) const {
    const Vector3 n = l.normal, side = Vector3Normalize(Vector3CrossProduct(dir_, up())) * l.side;
    Vector3 fw = dir_ + side * 0.35f + (l.joint[4] - l.joint[3]) * 0.8f + Vector3{0, 0.02f, 0};
    fw = fw - n * Vector3DotProduct(fw, n);
    if (Vector3Length(fw) < 0.05f) fw = up() - n * Vector3DotProduct(up(), n);
    fw = Vector3Normalize(fw);
    const Vector3 x = Vector3Normalize(Vector3CrossProduct(fw, n));
    // الإبهام إلى الداخل
    return basis(x * (z * kHand * -l.side), n * (z * kHand), fw * (-z * kHand), l.joint[4] - n * (0.15f * z));
}

void Monster::casters(std::vector<DrawItem>& out) const {
    if (state == Away) return;
    const size_t first = out.size();
    const Vector3 u = up(), hx = Vector3Normalize(Vector3CrossProduct(headDir_, u)), hy = Vector3CrossProduct(hx, headDir_);
    const float hs = scale_ * kHead * 1.04f;
    const Matrix head = basis(hx * hs, hy * hs, headDir_ * -hs, headPos_);
    out.push_back({&skull_, &furMat_, head});
    out.push_back({&jaw_, &furMat_, MatrixMultiply(MatrixMultiply(MatrixMultiply(MatrixTranslate(0, 0.05f, -0.08f), MatrixRotateX(-sat(mouth) * 1.0f)), MatrixTranslate(0, -0.05f, 0.08f)), head)});
    const Vector4 ears[3] = {{-0.185f, 0.150f, 0.06f, 1.02f}, {0.185f, 0.150f, 0.06f, -1.02f}, {0.030f, 0.225f, 0.08f, -0.10f}};
    for (const Vector4& e : ears) out.push_back({&ear_, &furMat_, MatrixMultiply(MatrixMultiply(MatrixRotateZ(e.w), MatrixTranslate(e.x, e.y, e.z)), head)});
    out.push_back({&neck_, &furMat_, along(seg_[0], headPos_, u, scale_ * 1.1f, Vector3Distance(seg_[0], headPos_) / 0.50f)});
    for (int k = 0; k < kSegments; k++) {
        const Vector3 a = seg_[std::max(0, k - 1)], b = seg_[std::min(kSegments - 1, k + 1)];
        out.push_back({&segment_[k], &furMat_, along(seg_[k], seg_[k] + (a - b), u, scale_ * 1.1f, scale_)});
    }
    for (const Leg& l : leg_) {
        const float z = scale_ * l.size;
        for (int j = 0; j < 4; j++) out.push_back({&limb_[j], &furMat_, along(l.joint[j], l.joint[j + 1], u + dir_ * 0.3f, z * 1.1f, z)});
        out.push_back({&hand_, &furMat_, palm(l, z)});
        out.push_back({&claw_, &clawMat_, palm(l, z)});
    }
    for (size_t k = first; k < out.size(); k++) for (const auto& [full, rough] : shade_) if (out[k].mesh == full) { out[k].mesh = rough.get(); break; }
}

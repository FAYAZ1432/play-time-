#include "Audio.h"
#include <raymath.h>
#include <algorithm>
#include <cmath>
#include <cstring>

static constexpr float kRate = 48000;
static Audio* gAudio = nullptr;
static float sat_(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }

static bool readWave(const std::string& path, std::vector<float>& pcm, float& rate) {
    Wave w = LoadWave(path.c_str());
    if (!w.data) return false;
    WaveFormat(&w, w.sampleRate, 32, 1);
    pcm.assign((float*)w.data, (float*)w.data + w.frameCount);
    rate = (float)w.sampleRate;
    UnloadWave(w);
    return !pcm.empty();
}

bool Audio::load(const std::string& assets) {
    assets_ = assets;
    for (const char* dir : {"footsteps", "monster", "sfx"}) {
        FilePathList l = LoadDirectoryFiles((assets + "/audio/" + dir).c_str());
        std::vector<std::string> files(l.paths, l.paths + l.count);
        UnloadDirectoryFiles(l);
        std::sort(files.begin(), files.end());
        for (const std::string& f : files) {
            Sample s;
            if (!readWave(f, s.pcm, s.rate)) continue;
            // نوحد الشدة: كل العينات بذروة واحدة، والقوة تحددها اللعبة
            float peak = 0;
            for (float v : s.pcm) peak = std::max(peak, fabsf(v));
            if (peak > 1e-4f) for (float& v : s.pcm) v *= 0.8f / peak;
            std::string key = GetFileNameWithoutExt(f.c_str());
            // نحذف رقم النسخة من الآخر
            const size_t us = key.rfind('_');
            if (us != std::string::npos && us + 1 < key.size() && key.find_first_not_of("0123456789", us + 1) == std::string::npos) key = key.substr(0, us);
            groups_[key].push_back(std::move(s));
        }
    }
    const int comb[8] = {1687, 1601, 1949, 2053, 1427, 2141, 1783, 1873}, all[4] = {347, 113, 557, 241};
    for (int i = 0; i < 8; i++) comb_[i].assign(comb[i], 0);
    for (int i = 0; i < 4; i++) all_[i].assign(all[i], 0);
    voices_.reserve(96);
    if (IsAudioDeviceReady()) {
        gAudio = this;
        SetAudioStreamBufferSizeDefault(1024);
        stream_ = LoadAudioStream((unsigned)kRate, 32, 2);
        SetAudioStreamCallback(stream_, callback);
        PlayAudioStream(stream_);
    }
    return !groups_.empty();
}

void Audio::unload() {
    if (gAudio == this) {
        StopAudioStream(stream_);
        UnloadAudioStream(stream_);
        gAudio = nullptr;
    }
}

void Audio::callback(void* data, unsigned frames) {
    if (gAudio) gAudio->mix((float*)data, frames);
    else memset(data, 0, frames * 2 * sizeof(float));
}

const Audio::Sample* Audio::pick(const std::string& group) {
    const auto it = groups_.find(group);
    if (it == groups_.end()) { TraceLog(LOG_WARNING, "صوت غير موجود: %s", group.c_str()); return nullptr; }
    size_t k = rng_() % it->second.size(), &last = last_[group];
    if (it->second.size() > 1 && k == last) k = (k + 1) % it->second.size();
    last = k;
    return &it->second[k];
}

int Audio::add(const Sample* s, float gain, float pitch) {
    if (!s) return 0;
    Voice v;
    v.id = next_++;
    v.s = s;
    v.gain = gain;
    v.pitch = pitch;
    if (voices_.size() > 80) {  // نضحي بأقدم صوت غير مستمر
        const auto it = std::find_if(voices_.begin(), voices_.end(), [](const Voice& x) { return !x.looped && !x.radio; });
        if (it != voices_.end()) voices_.erase(it);
    }
    voices_.push_back(v);
    return v.id;
}

int Audio::play(const std::string& group, float gain, float pitch) {
    std::lock_guard<std::mutex> g(lock_);
    const int id = add(pick(group), gain, pitch);
    if (id) { Voice& v = voices_.back(); v.tl = v.tr = v.l = v.r = gain * 0.7f; v.wet = 0.35f; v.fresh = false; }
    return id;
}
int Audio::playAt(const std::string& group, Vector3 pos, float gain, float pitch, float range) {
    if (Vector3Distance(pos, ear_) > range * 1.1f) return 0;
    std::lock_guard<std::mutex> g(lock_);
    const int id = add(pick(group), gain, pitch);
    if (id) { Voice& v = voices_.back(); v.placed = true; v.at = pos; v.range = range; place(v, 0); }
    return id;
}
int Audio::loop(const std::string& group, float gain) {
    const int id = play(group, gain, 1);
    std::lock_guard<std::mutex> g(lock_);
    if (id) voices_.back().looped = true;
    return id;
}
int Audio::loopAt(const std::string& group, Vector3 pos, float gain, float range) {
    std::lock_guard<std::mutex> g(lock_);
    const int id = add(pick(group), gain, 1);
    if (id) {
        Voice& v = voices_.back();
        v.looped = v.placed = true;
        v.at = pos;
        v.range = range;
        v.pos = rng_() % v.s->pcm.size();
        place(v, 0);
    }
    return id;
}
void Audio::set(int id, float gain, float pitch) {
    std::lock_guard<std::mutex> g(lock_);
    for (Voice& v : voices_) if (v.id == id) { v.gain = gain; v.pitch = pitch; }
}
void Audio::move(int id, Vector3 pos) {
    std::lock_guard<std::mutex> g(lock_);
    for (Voice& v : voices_) if (v.id == id) v.at = pos;
}
void Audio::stop(int id, float fade) {
    std::lock_guard<std::mutex> g(lock_);
    for (Voice& v : voices_) if (v.id == id) { v.stopping = true; v.fadeRate = 1 / std::max(0.005f, fade) / kRate; }
}
void Audio::stopAll() {
    std::lock_guard<std::mutex> g(lock_);
    for (Voice& v : voices_) { v.stopping = true; v.fadeRate = 1 / 0.08f / kRate; }
}
bool Audio::playing(int id) {
    std::lock_guard<std::mutex> g(lock_);
    for (const Voice& v : voices_) if (v.id == id) return true;
    return false;
}

float Audio::speak(const std::string& file) {
    silence();
    const std::string path = assets_ + "/audio/teacher/" + file;
    if (!FileExists(path.c_str())) return 0;
    std::vector<float> pcm;
    float rate = 44100;
    if (!readWave(path, pcm, rate)) return 0;
    std::lock_guard<std::mutex> g(lock_);
    voices_.erase(std::remove_if(voices_.begin(), voices_.end(), [&](const Voice& v) { return v.s == &speech_; }), voices_.end());
    speech_.pcm = std::move(pcm);
    speech_.rate = rate;
    add(&speech_, 1, 1);
    Voice& v = voices_.back();
    v.radio = true;
    v.fresh = false;
    v.tl = v.tr = v.l = v.r = 0.9f;
    v.wet = 0.12f;
    return speech_.pcm.size() / speech_.rate;
}
void Audio::silence() {
    std::lock_guard<std::mutex> g(lock_);
    for (Voice& v : voices_) if (v.radio) { v.stopping = true; v.fadeRate = 1 / 0.05f / kRate; }
}

void Audio::place(Voice& v, float dt) {
    const Vector3 d = v.at - ear_;
    const float dist = Vector3Length(d);
    v.check -= dt;
    if (v.check <= 0) {
        v.check = 0.12f;
        v.clear = !hears_ || dist > v.range || hears_(v.at);
    }
    const float edge = sat_(1 - dist / v.range), fall = edge * edge * (1.0f / (1 + dist * 0.22f)) * 1.25f;
    const float side = dist > 0.05f ? Vector3DotProduct(d, right_) / dist : 0, near = std::min(1.0f, dist / 0.8f);
    const float pan = side * 0.85f * near, g = v.gain * fall * (v.clear ? 1.0f : 0.5f);
    v.tl = g * cosf((pan + 1) * PI / 4) * 1.2f;
    v.tr = g * sinf((pan + 1) * PI / 4) * 1.2f;
    v.itd = side * near * 0.00062f;                                   // الرأس يؤخر الصوت عن الأذن البعيدة
    v.tcut = (v.clear ? 1.0f : 0.10f) * (0.35f + 0.65f * edge);       // البعيد والمحجوب أخفت حدّة
    v.wet = 0.25f + 0.75f * sat_(dist / 12);
    if (v.fresh) { v.l = v.tl; v.r = v.tr; v.cut = v.tcut; v.fresh = false; }
}

void Audio::update(float dt, Vector3 ear, Vector3 right, float reverb, const std::function<bool(Vector3)>& hears) {
    std::lock_guard<std::mutex> g(lock_);
    ear_ = ear;
    right_ = right;
    reverb_ = reverb;
    hears_ = hears;
    for (Voice& v : voices_) {
        if (v.placed) place(v, dt);
        else if (!v.radio) v.tl = v.tr = v.gain * 0.7f;
    }
    hears_ = nullptr;
}

void Audio::mix(float* out, unsigned frames) {
    std::lock_guard<std::mutex> g(lock_);
    static thread_local std::vector<float> send;
    send.assign(frames, 0);
    memset(out, 0, frames * 2 * sizeof(float));
    for (Voice& v : voices_) {
        const std::vector<float>& pcm = v.s->pcm;
        const size_t n = pcm.size();
        const double step = v.s->rate / kRate * v.pitch;
        const float itd = v.itd * v.s->rate, k = 0.004f, bus = v.radio ? voiceVol_ : effects_;
        auto at = [&](double p) -> float {
            if (v.looped) { p = fmod(p, (double)n); if (p < 0) p += n; }
            if (p < 0 || p >= n - 1) return v.looped && p >= 0 ? pcm[n - 1] : 0;
            const size_t i = (size_t)p;
            const float f = (float)(p - i);
            return pcm[i] + (pcm[i + 1] - pcm[i]) * f;
        };
        for (unsigned i = 0; i < frames; i++) {
            v.l += (v.tl - v.l) * k;
            v.r += (v.tr - v.r) * k;
            v.cut += (v.tcut - v.cut) * k;
            if (v.stopping) { v.fade -= v.fadeRate; if (v.fade <= 0) { v.fade = 0; break; } }
            float a, b;
            if (v.placed) {
                a = at(v.pos - std::max(0.0f, itd));
                b = at(v.pos - std::max(0.0f, -itd));
            } else a = b = at(v.pos);
            if (v.radio) {
                // سماعة قديمة: نحذف الغليظ والحاد ونشبع قليلًا
                rh_ += (a - rh_) * 0.045f;
                float x = a - rh_;
                rl_ += (x - rl_) * 0.38f;
                rp_ += (rl_ - rp_) * 0.55f;
                a = b = tanhf(rp_ * 3.2f) * 0.62f;
            }
            v.zl += (a - v.zl) * v.cut;
            v.zr += (b - v.zr) * v.cut;
            const float g2 = v.fade * bus, l = v.zl * v.l * g2, r = v.zr * v.r * g2;
            out[i * 2] += l;
            out[i * 2 + 1] += r;
            send[i] += (l + r) * 0.5f * v.wet;
            v.pos += step;
        }
        if (v.looped) v.pos = fmod(v.pos, (double)n);
    }
    voices_.erase(std::remove_if(voices_.begin(), voices_.end(), [](const Voice& v) { return v.fade <= 0 || (!v.looped && v.pos >= v.s->pcm.size() + 64); }), voices_.end());
    // صدى الغرفة: مرشحات مشطية متوازية ثم ناشرات
    float peak = 0;
    for (unsigned i = 0; i < frames; i++) {
        wetNow_ += (reverb_ - wetNow_) * 0.00004f * 5;
        const float fb = 0.62f + 0.27f * wetNow_, in = send[i] * 0.16f;
        float a = 0, b = 0;
        for (int c = 0; c < 8; c++) {
            float& z = comb_[c][ci_[c]];
            cz_[c] += (z - cz_[c]) * 0.45f;
            const float y = z;
            z = in + cz_[c] * fb;
            if (++ci_[c] >= comb_[c].size()) ci_[c] = 0;
            (c & 1 ? a : b) += y;
        }
        for (int c = 0; c < 4; c++) {
            float& x = c & 1 ? a : b;
            float& z = all_[c][ai_[c]];
            const float y = z - 0.5f * x;
            z = x + 0.5f * y;
            x = y;
            if (++ai_[c] >= all_[c].size()) ai_[c] = 0;
        }
        const float w = 0.35f + wetNow_ * 1.1f;
        for (int e = 0; e < 2; e++) {
            float x = (out[i * 2 + e] + (e ? a : b) * w) * master_ * 1.5f;
            x = x / (1 + fabsf(x) * 0.45f) ;                           // محدِّد ناعم يمنع التشويه
            out[i * 2 + e] = std::clamp(x * 1.2f, -1.0f, 1.0f);
            peak = std::max(peak, fabsf(x));
        }
    }
    level_ = std::max(peak, level_ * 0.9f);
}

// خالط الصوت: كل صوت له مكان في العالم. نحسب فرق الشدة والزمن بين الأذنين،
// ونكتم ما خلف الجدران، ونضيف صدى الغرفة، وللأستاذ مسار سماعة خاص.
#pragma once
#include <raylib.h>
#include <functional>
#include <map>
#include <mutex>
#include <random>
#include <string>
#include <vector>

class Audio {
public:
    bool load(const std::string& assets);
    void unload();
    void setVolumes(float master, float effects, float voice) { master_ = master; effects_ = effects; voiceVol_ = voice; }

    // تشغيل مجموعة: "claw" يختار عشوائيًا من claw_1 وclaw_2 وغيرهما دون تكرار الأخير
    int play(const std::string& group, float gain = 1, float pitch = 1);
    int playAt(const std::string& group, Vector3 pos, float gain = 1, float pitch = 1, float range = 22);
    int loop(const std::string& group, float gain = 0);              // صوت مستمر بلا مكان
    int loopAt(const std::string& group, Vector3 pos, float gain, float range = 14);
    void set(int handle, float gain, float pitch = 1);
    void move(int handle, Vector3 pos);
    void stop(int handle, float fade = 0.15f);
    void stopAll();
    bool playing(int handle);

    // صوت الأستاذ عبر السماعة؛ يرجع مدته أو صفرًا إن لم يوجد الملف
    float speak(const std::string& file);
    void silence();

    // يُستدعى كل إطار؛ hears تحدد هل بين الأذن والمصدر جدار
    void update(float dt, Vector3 ear, Vector3 right, float reverb, const std::function<bool(Vector3)>& hears);
    bool has(const std::string& group) const { return groups_.count(group) > 0; }
    size_t variants(const std::string& group) const { const auto it = groups_.find(group); return it == groups_.end() ? 0 : it->second.size(); }
    float level() const { return level_; }                            // شدة الخرج، للاختبار

    // للاختبار بلا جهاز صوت
    void mix(float* out, unsigned frames);

private:
    struct Sample { std::vector<float> pcm; float rate = 44100; };
    struct Voice {
        int id = 0;
        const Sample* s = nullptr;
        double pos = 0;
        float pitch = 1, gain = 1, range = 22;
        bool looped = false, placed = false, radio = false, stopping = false;
        Vector3 at{};
        float l = 0, r = 0, tl = 0, tr = 0, itd = 0, cut = 1, tcut = 1, wet = 0.3f;  // t: الهدف الذي نقترب منه بنعومة
        float zl = 0, zr = 0, fade = 1, fadeRate = 0, check = 0;
        bool fresh = true, clear = true;
    };
    static void callback(void* data, unsigned frames);
    const Sample* pick(const std::string& group);
    int add(const Sample* s, float gain, float pitch);
    void place(Voice& v, float dt);

    std::map<std::string, std::vector<Sample>> groups_;
    std::map<std::string, size_t> last_;
    Sample speech_;
    std::vector<Voice> voices_;
    std::mutex lock_;
    std::mt19937 rng_{11};
    AudioStream stream_{};
    std::string assets_;
    int next_ = 1;
    float master_ = 0.8f, effects_ = 1, voiceVol_ = 1, reverb_ = 0.3f, level_ = 0;
    Vector3 ear_{}, right_{1, 0, 0};
    std::function<bool(Vector3)> hears_;
    // الصدى
    std::vector<float> comb_[8], all_[4];
    size_t ci_[8] = {}, ai_[4] = {};
    float cz_[8] = {}, wetNow_ = 0.3f;
    // مرشح السماعة
    float rl_ = 0, rh_ = 0, rp_ = 0, env_ = 0;
};

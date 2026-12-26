#include "Teacher.h"
#include <algorithm>
#include <cmath>

void Teacher::say(const std::string& key) {
    if (key_ == key && phase_ != Quiet) return;
    if (std::find(queue_.begin(), queue_.end(), key) == queue_.end() && lessons_.lines.count(key)) queue_.push_back(key);
}
void Teacher::cut(const std::string& key) {
    hush();
    say(key);
}
void Teacher::hush() {
    queue_.clear();
    if (phase_ == Talk || phase_ == Open) { audio_.silence(); phase_ = Close; t_ = 0; text_.clear(); }
}

void Teacher::update(float dt) {
    t_ += dt;
    switch (phase_) {
        case Quiet:
            if (queue_.empty()) return;
            key_ = queue_.front();
            queue_.pop_front();
            phase_ = Open;
            t_ = 0;
            audio_.play("radio_in", 0.35f);
            if (!hiss_) hiss_ = audio_.loop("radio_loop", 0.05f);
            break;
        case Open:
            if (t_ < 0.35f) return;
            text_ = lessons_.lines.at(key_).text;
            length_ = audio_.speak(lessons_.lines.at(key_).file);
            // بلا ملف صوتي: تبقى الترجمة وقتًا يكفي لقراءتها
            if (length_ <= 0) { int letters = 0; for (const char c : text_) letters += (c & 0xC0) != 0x80; length_ = 1.4f + letters * 0.058f; }
            phase_ = Talk;
            spoken++;
            t_ = 0;
            break;
        case Talk:
            if (t_ < length_ + 0.3f) return;
            phase_ = Close;
            t_ = 0;
            audio_.play("radio_out", 0.3f);
            break;
        case Close:
            if (t_ < 0.4f) return;
            text_.clear();
            key_.clear();
            phase_ = Quiet;
            if (hiss_ && queue_.empty()) { audio_.stop(hiss_, 0.2f); hiss_ = 0; }
            break;
    }
}
float Teacher::alpha() const { return text_.empty() ? 0 : phase_ == Close ? std::max(0.0f, 1 - t_ * 3) : std::min(1.0f, t_ * 6); }
float Teacher::level() const { return phase_ == Talk ? 0.5f + 0.5f * fabsf(sinf(t_ * 9) * sinf(t_ * 5.3f + 1)) : 0; }

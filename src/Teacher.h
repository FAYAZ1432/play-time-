// أ. عبدالرحمن: طابور الجمل، والسماعة، ومربع الترجمة.
#pragma once
#include <deque>
#include <string>
#include "Audio.h"
#include "Lessons.h"

class Teacher {
public:
    Teacher(const Lessons& l, Audio& a) : lessons_(l), audio_(a) {}
    void say(const std::string& key);                 // بعد ما قبلها
    void cut(const std::string& key);                 // يقاطع: للخطر
    void hush();
    void update(float dt);
    bool busy() const { return !queue_.empty() || phase_ != Quiet; }
    const std::string& text() const { return text_; } // فارغ عند السكوت
    const std::string& key() const { return key_; }
    float alpha() const;
    float level() const;                              // نبض أيقونة السماعة
    int spoken = 0;                                   // كم جملة قيلت، للاختبار

private:
    enum Phase { Quiet, Open, Talk, Close } phase_ = Quiet;
    const Lessons& lessons_;
    Audio& audio_;
    std::deque<std::string> queue_;
    std::string text_, key_;
    float t_ = 0, length_ = 0;
    int hiss_ = 0;
};

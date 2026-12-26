// محتوى الدروس من الكتاب، والأسئلة، وجمل الأستاذ.
#pragma once
#include <algorithm>
#include <array>
#include <map>
#include <string>
#include <vector>

struct Note {
    std::string key, lesson, title, line;
    int page = 0;
    std::vector<std::string> terms, text;
    int wing = 1;
};
struct SortItem { std::string model, name, why; bool living; float scale; int wing, bin; };   // bin: رقم مملكته في الجناح الثاني
struct Pairs {
    std::string title, left, right;
    std::vector<std::pair<std::string, std::string>> pairs;
    std::string off, image;                       // ما يُكتب قبل أن تعمل الشاشة، ورسمة تُوضع عليها الأرقام
    std::vector<std::array<float, 4>> at;         // مكان رقم كل جزء على الرسمة، وطرف خطه
};
struct Steps { std::string title; std::vector<std::string> steps; std::string off, ask; };
struct Question { std::string lesson, q, why; int page, answer; std::vector<std::string> options; };
struct Chapter {                          // تقويم كل فصل
    std::string title, report;
    std::vector<std::string> lessons;
    std::vector<Question> questions;
    int count = 10;
    float pass = 0.6f;
};
struct Line { std::string file, text; };

// مهمة واحدة في الأجنحة من الثالث إلى الثامن. الأنواع مشروحة في Wing.cpp
struct Task {
    std::string kind, text, mark, line, done, toast, label, question, answer, hint;
    std::vector<std::string> keys, opens, closes, moves;   // moves: كتل متحركة تأخذ مكانها بعد المهمة
    bool hunt = false;                            // يتجول الوحش أثناءها
    float time = 0;
};
struct WingData {
    std::string title, name, intro;
    std::vector<Task> tasks;
    std::map<std::string, std::string> rooms;     // جملة أول دخول لكل غرفة
    std::map<std::string, std::string> refuse;    // لماذا لا يُفتح هذا الباب
    std::vector<std::string> manual, open, bins;  // أبواب تُفتح باليد، وأبواب مفتوحة من البداية، وأسماء الحاويات
    std::map<std::string, Pairs> boards;
    std::map<std::string, Steps> orders;
};

class Lessons {
public:
    bool load(const std::string& assets);
    int note(const std::string& key) const;
    bool known(const std::string& key) const { return std::any_of(notes.begin(), notes.end(), [&](const Note& n) { return n.key == key; }); }

    std::vector<Note> notes;
    std::vector<SortItem> sort;
    Pairs match, gull, terms, parts;
    Steps order, levels;
    std::vector<std::string> kingdoms;
    std::vector<Chapter> chapters;
    std::map<int, WingData> wings;        // من wing3.json إلى wing8.json
    std::map<std::string, Line> lines;    // من voice_script.csv
};

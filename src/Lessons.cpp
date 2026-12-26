#include "Lessons.h"
#include <algorithm>
#include <fstream>
#include "Json.h"

static std::vector<std::string> list(const Json& j) {
    std::vector<std::string> v;
    for (const Json& x : j.items) v.push_back(x.str);
    return v;
}
static Pairs pairs(const Json& j) {
    Pairs p{j["title"].str, j["left"].str, j["right"].str, {}, j["off"].str, j["image"].str, {}};
    for (const Json& x : j["pairs"].items) {
        p.pairs.push_back({x[0].str, x[1].str});
        if (x.size() >= 6) p.at.push_back({(float)x[2].number(), (float)x[3].number(), (float)x[4].number(), (float)x[5].number()});
    }
    return p;
}

// سطر CSV قد تحتوي خاناته على فواصل بين علامتي اقتباس
static std::vector<std::string> cells(const std::string& s) {
    std::vector<std::string> v(1);
    bool quoted = false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '"') { if (quoted && i + 1 < s.size() && s[i + 1] == '"') v.back() += s[i++]; else quoted = !quoted; }
        else if (s[i] == ',' && !quoted) v.emplace_back();
        else if (s[i] != '\r') v.back() += s[i];
    }
    return v;
}

static Chapter chapter(const Json& w) {
    Chapter c;
    c.title = w["title"].str;
    c.report = w["report"].str;
    c.lessons = list(w["lessons"]);
    c.pass = (float)w["pass"].number(0.6);
    for (const Json& x : w["questions"].items) {
        Question k{x["lesson"].str, x["q"].str, x["why"].str, x["page"].integer(), x["answer"].integer(), list(x["options"])};
        if (k.answer >= 0 && k.answer < (int)k.options.size()) c.questions.push_back(k);
    }
    c.count = std::min(w["count"].integer(10), (int)c.questions.size());
    return c;
}
static WingData wingData(const Json& j) {
    WingData d;
    d.title = j["title"].str;
    d.name = j["name"].str;
    d.intro = j["intro"].str;
    for (const Json& t : j["tasks"].items) {
        Task k;
        k.kind = t["kind"].str; k.text = t["text"].str; k.mark = t["mark"].str; k.line = t["line"].str; k.done = t["done"].str; k.toast = t["toast"].str; k.label = t["label"].str;
        k.question = t["question"].str; k.answer = t["answer"].str; k.hint = t["hint"].str;
        k.keys = list(t["keys"]); k.opens = list(t["opens"]); k.closes = list(t["closes"]); k.moves = list(t["moves"]);
        k.hunt = t["hunt"].truth();
        k.time = (float)t["time"].number();
        d.tasks.push_back(k);
    }
    for (const auto& [k, v] : j["rooms"].fields) d.rooms[k] = v.str;
    for (const auto& [k, v] : j["refuse"].fields) d.refuse[k] = v.str;
    for (const auto& [k, v] : j["boards"].fields) d.boards[k] = pairs(v);
    for (const auto& [k, v] : j["orders"].fields) d.orders[k] = {v["title"].str, list(v["steps"]), v["off"].str, v["ask"].str};
    d.manual = list(j["manual"]);
    d.open = list(j["open"]);
    d.bins = list(j["bins"]);
    return d;
}

bool Lessons::load(const std::string& assets) {
    const Json j = Json::load(assets + "/data/lessons.json"), q = Json::load(assets + "/data/questions.json");
    for (const Json& n : j["notes"].items) notes.push_back({n["key"].str, n["lesson"].str, n["title"].str, n["line"].str, n["page"].integer(), list(n["terms"]), list(n["text"]), 1});
    for (const Json& s : j["sort"].items) sort.push_back({s["model"].str, s["name"].str, s["why"].str, s["living"].truth(), (float)s["scale"].number(1), s.has("bin") ? 2 : 1, s["bin"].integer()});
    match = pairs(j["match"]);
    gull = pairs(j["gull"]);
    terms = pairs(j["terms"]);
    parts = pairs(j["parts"]);
    order = {j["order"]["title"].str, list(j["order"]["steps"]), "", ""};
    levels = {j["levels"]["title"].str, list(j["levels"]["steps"]), "", ""};
    kingdoms = list(j["kingdoms"]);
    bool whole = true;
    for (const Json& w : q["wings"].items) chapters.push_back(chapter(w));
    // الأجنحة من الثالث: ملف واحد لكل جناح فيه محطاته ومهامه وألغازه وأسئلته
    for (int n = 3; n <= 8; n++) {
        const Json w = Json::load(assets + "/data/wing" + std::to_string(n) + ".json");
        if (!w.has("tasks")) break;
        for (const Json& x : w["notes"].items) notes.push_back({x["key"].str, x["lesson"].str, x["title"].str, x["line"].str, x["page"].integer(), list(x["terms"]), list(x["text"]), n});
        for (const Json& x : w["sort"].items) sort.push_back({x["model"].str, x["name"].str, x["why"].str, true, (float)x["scale"].number(1), n, x["bin"].integer()});
        chapters.push_back(chapter(w["quiz"]));
        wings[n] = wingData(w);
    }
    for (const Chapter& c : chapters) whole = whole && c.count > 0;
    std::ifstream in(assets + "/../voice_script.csv");
    std::string s;
    std::getline(in, s);
    while (std::getline(in, s)) {
        const auto c = cells(s);
        if (c.size() >= 4) lines[c[2]] = {c[1], c[3]};
    }
    return whole && chapters.size() >= 2 && !notes.empty() && !lines.empty() && !order.steps.empty() && !levels.steps.empty() && kingdoms.size() == 6;
}

int Lessons::note(const std::string& key) const {
    for (size_t i = 0; i < notes.size(); i++) if (notes[i].key == key) return (int)i;
    return -1;
}

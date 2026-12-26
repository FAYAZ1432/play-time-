// قارئ JSON صغير يكفي لملفات glTF وبيانات الدروس.
#pragma once
#include <map>
#include <string>
#include <vector>

class Json {
public:
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    double num = 0;
    std::string str;
    std::vector<Json> items;
    std::map<std::string, Json> fields;

    static Json parse(const std::string& text);
    static Json load(const std::string& path);  // فارغ إن لم يوجد الملف أو كان تالفًا

    bool has(const std::string& k) const { return fields.count(k) > 0; }
    const Json& operator[](const std::string& k) const;
    const Json& operator[](size_t i) const;
    size_t size() const { return items.size(); }
    double number(double fallback = 0) const { return type == Number ? num : fallback; }
    int integer(int fallback = 0) const { return type == Number ? (int)num : fallback; }
    bool truth() const { return type == Bool && num != 0; }
};

#include "Json.h"
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>

static const Json kNull;
const Json& Json::operator[](const std::string& k) const {
    const auto it = fields.find(k);
    return it == fields.end() ? kNull : it->second;
}
const Json& Json::operator[](size_t i) const { return i < items.size() ? items[i] : kNull; }

namespace {
struct Parser {
    const char *p, *end;
    bool ok = true;

    void space() { while (p < end && (*p == ' ' || *p == '\n' || *p == '\t' || *p == '\r')) p++; }
    bool eat(char c) { space(); if (p < end && *p == c) { p++; return true; } return false; }
    static void utf8(std::string& s, unsigned c) {
        if (c < 0x80) s += (char)c;
        else if (c < 0x800) { s += (char)(0xC0 | c >> 6); s += (char)(0x80 | (c & 63)); }
        else { s += (char)(0xE0 | c >> 12); s += (char)(0x80 | (c >> 6 & 63)); s += (char)(0x80 | (c & 63)); }
    }
    std::string string() {
        std::string s;
        for (p++; p < end && *p != '"'; p++) {
            if (*p != '\\') { s += *p; continue; }
            if (++p >= end) break;
            switch (*p) {
                case 'n': s += '\n'; break;
                case 't': s += '\t'; break;
                case 'r': case 'b': case 'f': break;
                case 'u': {
                    if (end - p < 5) { ok = false; return s; }
                    const std::string hex(p + 1, 4);
                    utf8(s, (unsigned)strtoul(hex.c_str(), nullptr, 16));
                    p += 4;
                    break;
                }
                default: s += *p;
            }
        }
        if (p >= end) ok = false; else p++;
        return s;
    }
    Json value(int depth) {
        Json j;
        space();
        if (p >= end || depth > 64) { ok = false; return j; }
        if (*p == '{') {
            j.type = Json::Object;
            p++;
            if (eat('}')) return j;
            do {
                space();
                if (p >= end || *p != '"') { ok = false; return j; }
                std::string k = string();
                if (!eat(':')) { ok = false; return j; }
                j.fields[k] = value(depth + 1);
            } while (ok && eat(','));
            if (!eat('}')) ok = false;
        } else if (*p == '[') {
            j.type = Json::Array;
            p++;
            if (eat(']')) return j;
            do j.items.push_back(value(depth + 1)); while (ok && eat(','));
            if (!eat(']')) ok = false;
        } else if (*p == '"') {
            j.type = Json::String;
            j.str = string();
        } else if (!strncmp(p, "true", 4)) { j.type = Json::Bool; j.num = 1; p += 4; }
        else if (!strncmp(p, "false", 5)) { j.type = Json::Bool; p += 5; }
        else if (!strncmp(p, "null", 4)) p += 4;
        else {
            char* after = nullptr;
            j.num = strtod(p, &after);
            if (after == p) ok = false;
            j.type = Json::Number;
            p = after;
        }
        return j;
    }
};
}  // namespace

Json Json::parse(const std::string& text) {
    Parser q{text.c_str(), text.c_str() + text.size()};
    Json j = q.value(0);
    return q.ok ? j : Json();
}

Json Json::load(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    std::ostringstream s;
    s << in.rdbuf();
    return parse(s.str());
}

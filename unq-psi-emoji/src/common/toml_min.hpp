#pragma once
// 中文：极简 TOML 解析器（教学用）。
// 支持：
//  - 注释：# ... 行尾
//  - 赋值：key = value
//  - 字符串："..."
//  - 整数：十进制正数
//  - 字符串数组：["a","b", ...]
// 不支持：表/子表/日期时间/转义复杂性等。

#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

namespace unqpsi { namespace tomlmin {

struct Doc {
    std::unordered_map<std::string, std::string> scalars;
    std::unordered_map<std::string, uint64_t> integers;
    std::unordered_map<std::string, std::vector<std::string>> arrays;
};

inline std::string trim(const std::string& s) {
    size_t i = 0, j = s.size();
    while (i < j && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    while (j > i && std::isspace(static_cast<unsigned char>(s[j-1]))) --j;
    return s.substr(i, j - i);
}

inline std::string strip_comment(const std::string& s) {
    bool in_str = false; std::string out; out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '"') in_str = !in_str;
        if (!in_str && c == '#') break;
        out.push_back(c);
    }
    return out;
}

inline std::string unquote(const std::string& s) {
    std::string t = trim(s);
    if (t.size() >= 2 && t.front() == '"' && t.back() == '"') {
        std::string u; u.reserve(t.size());
        for (size_t i = 1; i + 1 < t.size(); ++i) {
            char c = t[i];
            // 简化：不处理复杂转义
            u.push_back(c);
        }
        return u;
    }
    return t;
}

inline std::vector<std::string> parse_string_array(const std::string& s) {
    std::string t = trim(s);
    if (t.empty() || t.front() != '[' || t.back() != ']')
        throw std::runtime_error("array syntax error: " + s);
    std::vector<std::string> out;
    std::string cur; bool in_str = false; bool has = false;
    for (size_t i = 1; i + 1 < t.size(); ++i) {
        char c = t[i];
        if (c == '"') {
            in_str = !in_str;
            cur.push_back(c);
            continue;
        }
        if (in_str) {
            cur.push_back(c); continue;
        }
        if (c == ',') {
            std::string item = trim(cur);
            if (!item.empty()) out.push_back(unquote(item));
            cur.clear(); has = true; continue;
        }
        cur.push_back(c);
    }
    std::string last = trim(cur);
    if (!last.empty() || !has) out.push_back(unquote(last));
    // 过滤空项
    std::vector<std::string> filtered;
    for (auto& x : out) if (!trim(x).empty()) filtered.push_back(x);
    return filtered;
}

inline Doc parse_file(const std::string& path) {
    std::ifstream ifs(path);
    if (!ifs) throw std::runtime_error("无法打开 TOML：" + path);
    Doc d;
    std::string line;
    while (std::getline(ifs, line)) {
        line = strip_comment(line);
        line = trim(line);
        if (line.empty()) continue;
        auto pos = line.find('=');
        if (pos == std::string::npos) continue; // 忽略不认识的行
        std::string key = trim(line.substr(0, pos));
        std::string val = trim(line.substr(pos + 1));
        if (val.empty()) continue;
        if (val.front() == '"') {
            d.scalars[key] = unquote(val);
        } else if (val.front() == '[') {
            // 处理多行数组
            std::string array_content = val;
            // 如果不以 ] 结束，继续读取后续行
            while (array_content.back() != ']' && std::getline(ifs, line)) {
                line = strip_comment(line);
                line = trim(line);
                if (!line.empty()) {
                    array_content += "," + line;
                }
            }
            d.arrays[key] = parse_string_array(array_content);
        } else {
            // 尝试解析整数
            uint64_t num = 0; for (char c : val) { if (!std::isdigit(static_cast<unsigned char>(c))) { num = 0; break; } num = num * 10 + (c - '0'); }
            d.integers[key] = num;
        }
    }
    return d;
}

inline bool has_scalar(const Doc& d, const std::string& k) { return d.scalars.find(k) != d.scalars.end(); }
inline bool has_integer(const Doc& d, const std::string& k) { return d.integers.find(k) != d.integers.end(); }
inline bool has_array(const Doc& d, const std::string& k) { return d.arrays.find(k) != d.arrays.end(); }

inline std::string get_scalar(const Doc& d, const std::string& k, const std::string& def = {}) {
    auto it = d.scalars.find(k); return it == d.scalars.end() ? def : it->second;
}
inline uint64_t get_integer(const Doc& d, const std::string& k, uint64_t def = 0) {
    auto it = d.integers.find(k); return it == d.integers.end() ? def : it->second;
}
inline std::vector<std::string> get_array(const Doc& d, const std::string& k) {
    auto it = d.arrays.find(k); if (it == d.arrays.end()) return {}; return it->second;
}

}} // namespace unqpsi::tomlmin

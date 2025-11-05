#pragma once
#include <vector>
#include <string>

namespace unqpsi { namespace testdata {

// 中文：三个示例服务器数据集（Emoji）。
// 说明：保证 😎 至少出现在两台服务器中，以满足 README 的演示结论。
inline const std::vector<std::vector<std::string>>& Servers() {
    static const std::vector<std::vector<std::string>> data = {
        {"😀", "😎", "🎈", "🍎", "🚗", "🧩"},
        {"😎", "🔑", "🐱", "🍎", "🎉"},
        {"🙂", "📚", "🪄", "🥝"}
    };
    return data;
}

}} // namespace unqpsi::testdata

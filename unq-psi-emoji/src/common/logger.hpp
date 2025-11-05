#pragma once
// 中文：极简日志工具。默认日志目录为环境变量 LOG_DIR 或 ./logs。
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <filesystem>
#include <chrono>
#include <iomanip>

namespace unqpsi { namespace log {

inline std::string base_dir() {
    const char* p = std::getenv("LOG_DIR");
    return p ? std::string(p) : std::string("./logs");
}

inline std::string ensure_dir() {
    auto dir = base_dir();
    std::filesystem::create_directories(dir);
    return dir;
}

inline std::string now_ts() {
    using namespace std::chrono;
    auto tp = system_clock::now();
    std::time_t t = system_clock::to_time_t(tp);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
    return std::string(buf);
}

inline void write_line(const std::string& file, const std::string& line) {
    auto dir = ensure_dir();
    std::ofstream ofs(dir + "/" + file, std::ios::app);
    ofs << now_ts() << " | " << line << '\n';
}

}} // namespace unqpsi::log

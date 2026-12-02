#include <string>
#include <chrono>
#include <sstream>
#include <iomanip>

std::string format_time(std::chrono::system_clock::time_point tp) {
    // 拆成 秒 和 毫秒 两部分
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(tp.time_since_epoch()) % 1000;
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm_buf{};
    #ifdef _WIN32
        if(localtime_s(&tm_buf, &t) != 0) return "[时间转换失败]";
    #else
        if(localtime_r(&t, &tm_buf) == nullptr) return "[时间转换失败]";
    #endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}
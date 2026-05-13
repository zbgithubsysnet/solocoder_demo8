#include "Logger.h"
#include <iomanip>
#include <ctime>

Logger& Logger::Instance() {
    static Logger instance;
    return instance;
}

void Logger::Log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex_);
    entries_.push_back({level, message, GetCurrentTimestamp()});
}

void Logger::Clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    entries_.clear();
}

const std::vector<LogEntry>& Logger::GetEntries() const {
    return entries_;
}

std::string Logger::GetLevelString(LogLevel level) const {
    switch (level) {
        case LogLevel::Debug:   return "调试";
        case LogLevel::Info:    return "信息";
        case LogLevel::Warning: return "警告";
        case LogLevel::Error:   return "错误";
        default:                return "未知";
    }
}

std::string Logger::GetCurrentTimestamp() const {
    std::time_t now = std::time(nullptr);
    std::tm tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%H:%M:%S");
    return oss.str();
}

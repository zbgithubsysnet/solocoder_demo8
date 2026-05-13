#pragma once

#include <vector>
#include <string>
#include <mutex>
#include <sstream>

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error
};

struct LogEntry {
    LogLevel level;
    std::string message;
    std::string timestamp;
};

class Logger {
public:
    static Logger& Instance();

    void Log(LogLevel level, const std::string& message);
    void Clear();
    
    const std::vector<LogEntry>& GetEntries() const;
    std::string GetLevelString(LogLevel level) const;

private:
    Logger() = default;
    std::vector<LogEntry> entries_;
    mutable std::mutex mutex_;
    
    std::string GetCurrentTimestamp() const;
};

#define LOG_DEBUG(msg) Logger::Instance().Log(LogLevel::Debug, msg)
#define LOG_INFO(msg)  Logger::Instance().Log(LogLevel::Info, msg)
#define LOG_WARN(msg)  Logger::Instance().Log(LogLevel::Warning, msg)
#define LOG_ERROR(msg) Logger::Instance().Log(LogLevel::Error, msg)

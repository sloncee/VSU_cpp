#pragma once
#include <string>
#include <fstream>
#include <mutex>

enum class LogLevel { INFO, WARNING, ERR };

class Logger {
public:
    static Logger& Instance();

    void Init(const std::wstring& filePath);
    void Log(LogLevel level, const std::wstring& message);

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() = default;

    std::wofstream file_;
    std::mutex     mutex_;

    static std::wstring LevelToString(LogLevel level);
    static std::wstring CurrentTimestamp();
};
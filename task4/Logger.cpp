#include "pch.h"
#include "Logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

Logger& Logger::Instance()
{
    static Logger instance;
    return instance;
}

void Logger::Init(const std::wstring& filePath)
{
    std::lock_guard<std::mutex> lock(mutex_);
    file_.open(filePath, std::wios::app);
    if (!file_.is_open())
        throw std::runtime_error("Logger: cannot open log file");
}

void Logger::Log(LogLevel level, const std::wstring& message)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (!file_.is_open()) return;

    file_ << CurrentTimestamp()
        << L" [" << LevelToString(level) << L"] "
        << message << L"\n";
    file_.flush();
}

std::wstring Logger::LevelToString(LogLevel level)
{
    switch (level) {
    case LogLevel::INFO:    return L"INFO";
    case LogLevel::WARNING: return L"WARNING";
    case LogLevel::ERR:     return L"ERROR";
    default:                return L"UNKNOWN";
    }
}

std::wstring Logger::CurrentTimestamp()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
    localtime_s(&tm, &time);

    std::wostringstream ss;
    ss << std::put_time(&tm, L"%Y-%m-%d %H:%M:%S");
    return ss.str();
}
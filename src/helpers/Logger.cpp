#include "Logger.h"

void Logger::LogEntry(std::string line)
{
    Log({
        .plainText = std::move(line),
        .logType = FunctionEntry,
    });
}

void Logger::LogExit(std::string line)
{
    Log({
        .plainText = std::move(line),
        .logType = FunctionExit,
    });
}

void Logger::Log(std::string line)
{
    Log({
        .plainText = std::move(line),
        .logType = Default,
    });
}

void Logger::Log(const LogLine &logLine) { _lines.push_back(logLine); }

const std::vector<Logger::LogLine> &Logger::GetLogLines() const
{
    return _lines;
}


#ifndef JL_LAMBDACALCULUS_LOGGER_H
#define JL_LAMBDACALCULUS_LOGGER_H

#include <functional>
#include <string>
class Logger
{
  public:
    Logger() = default;
    Logger(Logger &&) = default;
    Logger(const Logger &) = default;
    Logger &operator=(Logger &&) = default;
    Logger &operator=(const Logger &) = default;
    ~Logger() = default;

    enum LogLineType
    {
        FunctionEntry,
        FunctionExit,
        Default,
    };

    struct LogLine
    {
        std::string plainText;
        LogLineType logType;
    };

    void Log(std::string line);
    void LogEntry(std::string line);
    void LogExit(std::string line);

    void Log(const LogLine &logLine);

    const std::vector<LogLine> &GetLogLines() const;

  private:
    std::vector<LogLine> _lines;
};

#endif // INCLUDEhelpersLoggerLogger.h_

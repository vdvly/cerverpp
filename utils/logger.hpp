#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>
#include <mutex>
#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

enum class LogLevel
{
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class Logger
{
public:
    static Logger &getInstance();

    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    void setLogLevel(LogLevel level);
    void setLogFile(const std::string &filename);
    void enableConsoleOutput(bool enable);

    void debug(const std::string &message);
    void info(const std::string &message);
    void warning(const std::string &message);
    void error(const std::string &message);

    void log(LogLevel level, const std::string &message);

private:
    Logger();
    ~Logger();

    std::string getCurrentTimestamp();
    std::string levelToString(LogLevel level);
    std::string levelToColor(LogLevel level);

    LogLevel m_logLevel{LogLevel::INFO};
    std::mutex m_mutex;
    std::ofstream m_logFile;
    bool m_consoleOutput{true};
};

// Inline implementations
inline Logger &Logger::getInstance()
{
    static Logger instance;
    return instance;
}

inline Logger::Logger() = default;

inline Logger::~Logger()
{
    if (m_logFile.is_open())
    {
        m_logFile.close();
    }
}

inline void Logger::setLogLevel(LogLevel level)
{
    m_logLevel = level;
}

inline void Logger::setLogFile(const std::string &filename)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_logFile.is_open())
    {
        m_logFile.close();
    }
    m_logFile.open(filename, std::ios::app);
}

inline void Logger::enableConsoleOutput(bool enable)
{
    m_consoleOutput = enable;
}

inline void Logger::debug(const std::string &message)
{
    log(LogLevel::DEBUG, message);
}

inline void Logger::info(const std::string &message)
{
    log(LogLevel::INFO, message);
}

inline void Logger::warning(const std::string &message)
{
    log(LogLevel::WARNING, message);
}

inline void Logger::error(const std::string &message)
{
    log(LogLevel::ERROR, message);
}

inline void Logger::log(LogLevel level, const std::string &message)
{
    if (level < m_logLevel)
    {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);

    std::string timestamp = getCurrentTimestamp();
    std::string levelStr = levelToString(level);
    std::string logMessage = "[" + timestamp + "] [" + levelStr + "] " + message;

    if (m_consoleOutput)
    {
        std::string color = levelToColor(level);
        std::cout << color << logMessage << "\033[0m" << std::endl;
    }

    if (m_logFile.is_open())
    {
        m_logFile << logMessage << std::endl;
        m_logFile.flush();
    }
}

inline std::string Logger::getCurrentTimestamp()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  now.time_since_epoch()) %
              1000;

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

inline std::string Logger::levelToString(LogLevel level)
{
    switch (level)
    {
    case LogLevel::DEBUG:
        return "DEBUG";
    case LogLevel::INFO:
        return "INFO ";
    case LogLevel::WARNING:
        return "WARN ";
    case LogLevel::ERROR:
        return "ERROR";
    default:
        return "UNKN ";
    }
}

inline std::string Logger::levelToColor(LogLevel level)
{
    switch (level)
    {
    case LogLevel::DEBUG:
        return "\033[36m"; // Cyan
    case LogLevel::INFO:
        return "\033[32m"; // Green
    case LogLevel::WARNING:
        return "\033[33m"; // Yellow
    case LogLevel::ERROR:
        return "\033[31m"; // Red
    default:
        return "\033[0m"; // Reset
    }
}

#endif // LOGGER_HPP

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>

struct Config
{
    std::string host = "0.0.0.0";
    int port = 8080;
    size_t threadPoolSize = 4;
    std::string wwwRoot = "./www";
    std::string logFile = "";
    bool enableLogging = true;
    size_t maxConnections = 1000;
    size_t requestTimeout = 30000;   // milliseconds
    size_t maxRequestSize = 1048576; // 1MB

    bool loadFromFile(const std::string &filename);
    bool saveToFile(const std::string &filename) const;

    std::string get(const std::string &key, const std::string &defaultValue = "") const;
    int getInt(const std::string &key, int defaultValue = 0) const;
    bool getBool(const std::string &key, bool defaultValue = false) const;

private:
    std::unordered_map<std::string, std::string> m_customConfig;
    static std::string trim(const std::string &str);
};

inline bool Config::loadFromFile(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        line = trim(line);

        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';')
        {
            continue;
        }

        size_t eqPos = line.find('=');
        if (eqPos == std::string::npos)
        {
            continue;
        }

        std::string key = trim(line.substr(0, eqPos));
        std::string value = trim(line.substr(eqPos + 1));

        // Handle known config keys
        if (key == "host")
        {
            host = value;
        }
        else if (key == "port")
        {
            port = std::stoi(value);
        }
        else if (key == "thread_pool_size")
        {
            threadPoolSize = std::stoul(value);
        }
        else if (key == "www_root")
        {
            wwwRoot = value;
        }
        else if (key == "log_file")
        {
            logFile = value;
        }
        else if (key == "enable_logging")
        {
            enableLogging = (value == "true" || value == "1");
        }
        else if (key == "max_connections")
        {
            maxConnections = std::stoul(value);
        }
        else if (key == "request_timeout")
        {
            requestTimeout = std::stoul(value);
        }
        else if (key == "max_request_size")
        {
            maxRequestSize = std::stoul(value);
        }
        else
        {
            m_customConfig[key] = value;
        }
    }

    return true;
}

inline bool Config::saveToFile(const std::string &filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    file << "# Cerver++ Configuration\n\n";
    file << "host=" << host << "\n";
    file << "port=" << port << "\n";
    file << "thread_pool_size=" << threadPoolSize << "\n";
    file << "www_root=" << wwwRoot << "\n";
    file << "log_file=" << logFile << "\n";
    file << "enable_logging=" << (enableLogging ? "true" : "false") << "\n";
    file << "max_connections=" << maxConnections << "\n";
    file << "request_timeout=" << requestTimeout << "\n";
    file << "max_request_size=" << maxRequestSize << "\n";

    if (!m_customConfig.empty())
    {
        file << "\n# Custom Configuration\n";
        for (const auto &[key, value] : m_customConfig)
        {
            file << key << "=" << value << "\n";
        }
    }

    return true;
}

inline std::string Config::get(const std::string &key, const std::string &defaultValue) const
{
    auto it = m_customConfig.find(key);
    return it != m_customConfig.end() ? it->second : defaultValue;
}

inline int Config::getInt(const std::string &key, int defaultValue) const
{
    auto it = m_customConfig.find(key);
    if (it != m_customConfig.end())
    {
        try
        {
            return std::stoi(it->second);
        }
        catch (...)
        {
            return defaultValue;
        }
    }
    return defaultValue;
}

inline bool Config::getBool(const std::string &key, bool defaultValue) const
{
    auto it = m_customConfig.find(key);
    if (it != m_customConfig.end())
    {
        return (it->second == "true" || it->second == "1");
    }
    return defaultValue;
}

inline std::string Config::trim(const std::string &str)
{
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos)
    {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

#endif // CONFIG_HPP

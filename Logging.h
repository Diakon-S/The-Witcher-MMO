#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <algorithm>
#include <stdexcept>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(const std::string& lvl, const std::string& src, const std::string& msg)
        : level(lvl), source(src), message(msg) {
        timestamp = getCurrentTimestamp();
    }

    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf;
#ifdef _WIN32
        localtime_s(&tm_buf, &now_time);
#else
        localtime_r(&now_time, &tm_buf);
#endif
        std::stringstream ss;
        ss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }
};

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& e) const override {
        return "[" + e.timestamp + "] [" + e.level + "] [" + e.source + "] " + e.message;
    }
};

class JsonFormatter : public ILogFormatter {
private:
    std::string escape(const std::string& str) const {
        std::string res;
        for (char c : str) {
            if (c == '"') res += "\\\"";
            else if (c == '\\') res += "\\\\";
            else if (c == '\n') res += "\\n";
            else res += c;
        }
        return res;
    }
public:
    std::string format(const LogEvent& e) const override {
        return "{\"timestamp\": \"" + e.timestamp + "\", \"level\": \"" + e.level +
            "\", \"source\": \"" + e.source + "\", \"message\": \"" + escape(e.message) + "\"}";
    }
};

class CsvFormatter : public ILogFormatter {
private:
    std::string escape(const std::string& str) const {
        std::string res = str;
        std::replace(res.begin(), res.end(), ';', ',');
        std::replace(res.begin(), res.end(), '\n', ' ');
        return res;
    }
public:
    std::string format(const LogEvent& e) const override {
        return e.timestamp + ";" + e.level + ";" + e.source + ";" + escape(e.message);
    }
};

inline std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv") return std::make_shared<CsvFormatter>();
    return std::make_shared<TextFormatter>();
}

class ILogger {
protected:
    std::shared_ptr<ILogFormatter> formatter_;
public:
    virtual ~ILogger() = default;
    virtual void setFormatter(std::shared_ptr<ILogFormatter> fmt) { formatter_ = fmt; }
    virtual void log(const LogEvent& event) = 0;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
};

class ConsoleLogger : public ILogger {
public:
    void log(const LogEvent& event) override {
        if (formatter_) std::cout << formatter_->format(event) << "\n";
    }
};

class FileLogger : public ILogger {
private:
    std::ofstream file_;
public:
    FileLogger(const std::string& filename) {
        file_.open(filename, std::ios::app);
        if (!file_.is_open()) throw std::runtime_error("Не удалось открыть файл лога: " + filename);
    }
    ~FileLogger() override {
        if (file_.is_open()) file_.close();
    }
    void log(const LogEvent& event) override {
        if (formatter_ && file_.is_open()) {
            file_ << formatter_->format(event) << "\n";
            file_.flush();
        }
    }
};

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
public:
    LoggingProxy(std::shared_ptr<ILogFormatter> fmt) {
        formatter_ = fmt;
        currentLogger_ = std::make_unique<ConsoleLogger>();
        currentLogger_->setFormatter(formatter_);
    }

    void setLogger(std::unique_ptr<ILogger> logger) {
        currentLogger_ = std::move(logger);
        if (currentLogger_) currentLogger_->setFormatter(formatter_);
    }

    void setFormatter(std::shared_ptr<ILogFormatter> fmt) override {
        formatter_ = fmt;
        if (currentLogger_) currentLogger_->setFormatter(formatter_);
    }

    void setLoggerFromString(const std::string& type) {
        if (type == "console") setLogger(std::make_unique<ConsoleLogger>());
        else if (type == "null") setLogger(std::make_unique<NullLogger>());
        else if (type.find("file") == 0) {
            size_t space = type.find(' ');
            std::string filename = (space != std::string::npos) ? type.substr(space + 1) : "game.log";
            setLogger(std::make_unique<FileLogger>(filename));
        }
    }

    void setFormatterFromString(const std::string& type) {
        setFormatter(createFormatter(type));
    }

    void log(const LogEvent& event) override {
        if (currentLogger_) currentLogger_->log(event);
    }
};
#pragma once
#include <fstream>
#include <string>
#include <mutex>

class Logger {
private:
    std::ofstream logFile;
    std::mutex logMutex;

    Logger() {
        logFile.open("tournament_log.txt", std::ios::out);
    }

public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void log(const std::string& message) {
        std::lock_guard<std::mutex> lock(logMutex);
        logFile << message << std::endl;
    }

    ~Logger() {
        if (logFile.is_open()) logFile.close();
    }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};
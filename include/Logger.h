#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <mutex>

class Logger {
private:
    std::mutex logMutex;

public:
    void info(const std::string& message);
    void error(const std::string& message);
};

#endif
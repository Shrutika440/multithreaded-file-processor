#include "../include/Logger.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <ctime>

void Logger::info(const std::string& message) {

    std::lock_guard<std::mutex> lock(logMutex);

    std::ofstream logFile("processor.log", std::ios::app);

    auto now = std::chrono::system_clock::now();
    std::time_t currentTime =
        std::chrono::system_clock::to_time_t(now);

    std::cout << "[INFO] "
              << std::put_time(std::localtime(&currentTime), "%Y-%m-%d %H:%M:%S")
              << " - "
              << message
              << "\n";

    if (logFile.is_open()) {
        logFile << "[INFO] "
                << std::put_time(std::localtime(&currentTime), "%Y-%m-%d %H:%M:%S")
                << " - "
                << message
                << "\n";
    }
}

void Logger::error(const std::string& message) {

    std::lock_guard<std::mutex> lock(logMutex);

    std::ofstream logFile("processor.log", std::ios::app);

    auto now = std::chrono::system_clock::now();
    std::time_t currentTime =
        std::chrono::system_clock::to_time_t(now);

    std::cerr << "[ERROR] "
              << std::put_time(std::localtime(&currentTime), "%Y-%m-%d %H:%M:%S")
              << " - "
              << message
              << "\n";

    if (logFile.is_open()) {
        logFile << "[ERROR] "
                << std::put_time(std::localtime(&currentTime), "%Y-%m-%d %H:%M:%S")
                << " - "
                << message
                << "\n";
    }
}
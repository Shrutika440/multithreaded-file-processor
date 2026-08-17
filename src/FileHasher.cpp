#include "../include/FileHasher.h"

#include <fstream>
#include <sstream>
#include <iomanip>
#include <functional>

std::string FileHasher::calculateHash(const std::string& filePath) {

    std::ifstream file(filePath, std::ios::binary);

    if (!file.is_open()) {
        return "";
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();

    std::string content = buffer.str();

    std::size_t hashValue = std::hash<std::string>{}(content);

    std::stringstream result;
    result << std::hex << hashValue;

    return result.str();
}
#include "../include/FileAnalyzer.h"
#include <fstream>
#include <cctype>

FileStats FileAnalyzer::analyze(const std::string& filePath) {

    std::ifstream file(filePath);

    FileStats stats{0, 0, 0};

    if (!file.is_open()) {
        return stats;
    }

    std::string line;

    while (std::getline(file, line)) {

        stats.lines++;
        stats.characters += static_cast<int>(line.length());

        bool insideWord = false;

        for (char c : line) {

            if (std::isspace(static_cast<unsigned char>(c))) {
                insideWord = false;
            }
            else if (!insideWord) {
                stats.words++;
                insideWord = true;
            }
        }
    }

    return stats;
}
#ifndef FILE_ANALYZER_H
#define FILE_ANALYZER_H

#include <string>

struct FileStats {
    int lines;
    int words;
    int characters;
};

class FileAnalyzer {
public:
    FileStats analyze(const std::string& filePath);
};

#endif
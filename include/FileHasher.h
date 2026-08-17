#ifndef FILE_HASHER_H
#define FILE_HASHER_H

#include <string>

class FileHasher {
public:
    std::string calculateHash(const std::string& filePath);
};

#endif
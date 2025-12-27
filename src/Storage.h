#pragma once
#include <string>
#include <vector>

class Storage {
public:
    static void ensureDataDir();

    // Cache JSON (קריא)
    static void writeTextFile(const std::string& relPath, const std::string& text);
    static std::string readTextFile(const std::string& relPath, const std::string& fallback = "");

    // קובץ בינארי (favorites.enc)
    static void writeBinaryFile(const std::string& relPath, const std::vector<unsigned char>& data);
    static std::vector<unsigned char> readBinaryFile(const std::string& relPath);
};

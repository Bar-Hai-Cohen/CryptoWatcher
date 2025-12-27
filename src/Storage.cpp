#include "Storage.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

static const fs::path DATA_DIR = "data";

void Storage::ensureDataDir() {
    if (!fs::exists(DATA_DIR)) fs::create_directories(DATA_DIR);
}

void Storage::writeTextFile(const std::string& relPath, const std::string& text) {
    ensureDataDir();
    fs::path p = DATA_DIR / relPath;
    std::ofstream out(p, std::ios::binary);
    out << text;
}

std::string Storage::readTextFile(const std::string& relPath, const std::string& fallback) {
    ensureDataDir();
    fs::path p = DATA_DIR / relPath;
    if (!fs::exists(p)) return fallback;
    std::ifstream in(p, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void Storage::writeBinaryFile(const std::string& relPath, const std::vector<unsigned char>& data) {
    ensureDataDir();
    fs::path p = DATA_DIR / relPath;
    std::ofstream out(p, std::ios::binary);
    out.write(reinterpret_cast<const char*>(data.data()), (std::streamsize)data.size());
}

std::vector<unsigned char> Storage::readBinaryFile(const std::string& relPath) {
    ensureDataDir();
    fs::path p = DATA_DIR / relPath;
    if (!fs::exists(p)) return {};
    std::ifstream in(p, std::ios::binary);

    std::vector<unsigned char> buf((std::istreambuf_iterator<char>(in)),
                                   std::istreambuf_iterator<char>());
    return buf;
}

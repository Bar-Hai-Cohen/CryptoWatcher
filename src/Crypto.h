#pragma once
#include <string>
#include <vector>

class Crypto {
public:
    // מחזיר blob בינארי: [salt|iv|tag|ciphertext]
    static std::vector<unsigned char> encryptAesGcm(
        const std::vector<unsigned char>& plaintext,
        const std::string& password);

    static std::vector<unsigned char> decryptAesGcm(
        const std::vector<unsigned char>& blob,
        const std::string& password);
};

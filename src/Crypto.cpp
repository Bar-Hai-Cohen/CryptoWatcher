#include "Crypto.h"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdexcept>
#include <array>

static void fail(const char* msg) { throw std::runtime_error(msg); }

static std::array<unsigned char, 32> deriveKey(const std::string& password,
                                               const unsigned char* salt, int saltLen) {
    std::array<unsigned char, 32> key{};
    // PBKDF2: 100k iterations (סביר לפרויקט)
    if (PKCS5_PBKDF2_HMAC(password.c_str(), (int)password.size(),
                          salt, saltLen, 100000, EVP_sha256(),
                          (int)key.size(), key.data()) != 1) {
        fail("PBKDF2 failed");
    }
    return key;
}

std::vector<unsigned char> Crypto::encryptAesGcm(
    const std::vector<unsigned char>& plaintext,
    const std::string& password) {

    constexpr int SALT_LEN = 16;
    constexpr int IV_LEN   = 12;
    constexpr int TAG_LEN  = 16;

    unsigned char salt[SALT_LEN];
    unsigned char iv[IV_LEN];
    if (RAND_bytes(salt, SALT_LEN) != 1) fail("RAND salt failed");
    if (RAND_bytes(iv, IV_LEN) != 1) fail("RAND iv failed");

    auto key = deriveKey(password, salt, SALT_LEN);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) fail("CTX alloc failed");

    std::vector<unsigned char> ciphertext(plaintext.size());
    int len = 0, outLen = 0;

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1) fail("EncryptInit failed");
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_LEN, nullptr) != 1) fail("IVLEN failed");
    if (EVP_EncryptInit_ex(ctx, nullptr, nullptr, key.data(), iv) != 1) fail("Key/IV init failed");

    if (EVP_EncryptUpdate(ctx, ciphertext.data(), &len, plaintext.data(), (int)plaintext.size()) != 1) fail("EncryptUpdate failed");
    outLen = len;

    if (EVP_EncryptFinal_ex(ctx, ciphertext.data() + outLen, &len) != 1) fail("EncryptFinal failed");
    outLen += len;
    ciphertext.resize(outLen);

    unsigned char tag[TAG_LEN];
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, TAG_LEN, tag) != 1) fail("GET_TAG failed");
    EVP_CIPHER_CTX_free(ctx);

    std::vector<unsigned char> blob;
    blob.insert(blob.end(), salt, salt + SALT_LEN);
    blob.insert(blob.end(), iv, iv + IV_LEN);
    blob.insert(blob.end(), tag, tag + TAG_LEN);
    blob.insert(blob.end(), ciphertext.begin(), ciphertext.end());
    return blob;
}

std::vector<unsigned char> Crypto::decryptAesGcm(
    const std::vector<unsigned char>& blob,
    const std::string& password) {

    constexpr int SALT_LEN = 16;
    constexpr int IV_LEN   = 12;
    constexpr int TAG_LEN  = 16;

    if ((int)blob.size() < SALT_LEN + IV_LEN + TAG_LEN) fail("Bad blob");

    const unsigned char* salt = blob.data();
    const unsigned char* iv   = blob.data() + SALT_LEN;
    const unsigned char* tag  = blob.data() + SALT_LEN + IV_LEN;
    const unsigned char* ct   = blob.data() + SALT_LEN + IV_LEN + TAG_LEN;
    int ctLen = (int)blob.size() - (SALT_LEN + IV_LEN + TAG_LEN);

    auto key = deriveKey(password, salt, SALT_LEN);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) fail("CTX alloc failed");

    std::vector<unsigned char> plaintext(ctLen);
    int len = 0, outLen = 0;

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) != 1) fail("DecryptInit failed");
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, IV_LEN, nullptr) != 1) fail("IVLEN failed");
    if (EVP_DecryptInit_ex(ctx, nullptr, nullptr, key.data(), iv) != 1) fail("Key/IV init failed");

    if (EVP_DecryptUpdate(ctx, plaintext.data(), &len, ct, ctLen) != 1) fail("DecryptUpdate failed");
    outLen = len;

    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, TAG_LEN, (void*)tag) != 1) fail("SET_TAG failed");

    int ok = EVP_DecryptFinal_ex(ctx, plaintext.data() + outLen, &len);
    EVP_CIPHER_CTX_free(ctx);

    if (ok != 1) fail("Wrong password or corrupted file");
    outLen += len;
    plaintext.resize(outLen);
    return plaintext;
}

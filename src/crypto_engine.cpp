#include "crypto_engine.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <cstring>
#include <openssl/evp.h>
#include <openssl/rand.h>

const size_t KEY_SIZE = 32;        // AES-256
const size_t IV_SIZE = 12;          // GCM nonce
const size_t TAG_SIZE = 16;         // Authentication tag
const size_t SALT_SIZE = 16;        // Salt for key derivation
const int PBKDF2_ITERATIONS = 10000;

static bool derive_key(const std::string& password, 
                       const std::vector<unsigned char>& salt,
                       unsigned char* key) {
    return PKCS5_PBKDF2_HMAC(password.c_str(), password.length(),
                             salt.data(), salt.size(),
                             PBKDF2_ITERATIONS, EVP_sha256(),
                             KEY_SIZE, key) == 1;
}

static bool encrypt_file(const Config& cfg) {
    std::ifstream in(cfg.input_path, std::ios::binary);
    std::ofstream out(cfg.output_path, std::ios::binary);
    
    if (!in || !out) {
        std::cerr << "Error: Cannot open files\n";
        return false;
    }
    
    // Generate salt and IV
    std::vector<unsigned char> salt(SALT_SIZE);
    std::vector<unsigned char> iv(IV_SIZE);
    if (!RAND_bytes(salt.data(), salt.size()) ||
        !RAND_bytes(iv.data(), iv.size())) {
        std::cerr << "Error: Random generation failed\n";
        return false;
    }
    
    // Derive key
    unsigned char key[KEY_SIZE];
    if (!derive_key(cfg.password, salt, key)) {
        std::cerr << "Error: Key derivation failed\n";
        return false;
    }
    
    // Write salt and IV
    out.write(reinterpret_cast<char*>(salt.data()), salt.size());
    out.write(reinterpret_cast<char*>(iv.data()), iv.size());
    
    // Setup encryption
    std::unique_ptr<EVP_CIPHER_CTX, decltype(&EVP_CIPHER_CTX_free)> 
        ctx(EVP_CIPHER_CTX_new(), EVP_CIPHER_CTX_free);
    
    EVP_EncryptInit_ex(ctx.get(), EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_EncryptInit_ex(ctx.get(), nullptr, nullptr, key, iv.data());
    
    // Encrypt file
    std::vector<unsigned char> inbuf(8192);
    std::vector<unsigned char> outbuf(8192 + EVP_MAX_BLOCK_LENGTH);
    int outlen;
    
    while (in.good()) {
        in.read(reinterpret_cast<char*>(inbuf.data()), inbuf.size());
        int inlen = in.gcount();
        
        if (inlen > 0) {
            EVP_EncryptUpdate(ctx.get(), outbuf.data(), &outlen, 
                              inbuf.data(), inlen);
            out.write(reinterpret_cast<char*>(outbuf.data()), outlen);
        }
    }
    
    // Finalize
    EVP_EncryptFinal_ex(ctx.get(), outbuf.data(), &outlen);
    out.write(reinterpret_cast<char*>(outbuf.data()), outlen);
    
    // Get and write tag
    unsigned char tag[TAG_SIZE];
    EVP_CIPHER_CTX_ctrl(ctx.get(), EVP_CTRL_GCM_GET_TAG, TAG_SIZE, tag);
    out.write(reinterpret_cast<char*>(tag), TAG_SIZE);
    
    return true;
}

static bool decrypt_file(const Config& cfg) {
    std::ifstream in(cfg.input_path, std::ios::binary);
    std::ofstream out(cfg.output_path, std::ios::binary);
    
    if (!in || !out) {
        std::cerr << "Error: Cannot open files\n";
        return false;
    }
    
    // Read salt and IV
    std::vector<unsigned char> salt(SALT_SIZE);
    std::vector<unsigned char> iv(IV_SIZE);
    in.read(reinterpret_cast<char*>(salt.data()), salt.size());
    in.read(reinterpret_cast<char*>(iv.data()), iv.size());
    
    if (!in) {
        std::cerr << "Error: Invalid file format\n";
        return false;
    }
    
    // Derive key
    unsigned char key[KEY_SIZE];
    if (!derive_key(cfg.password, salt, key)) {
        std::cerr << "Error: Key derivation failed\n";
        return false;
    }
    
    // Get file positions
    in.seekg(0, std::ios::end);
    size_t file_size = in.tellg();
    size_t cipher_size = file_size - salt.size() - iv.size() - TAG_SIZE;
    
    // Read ciphertext
    in.seekg(salt.size() + iv.size());
    std::vector<unsigned char> ciphertext(cipher_size);
    in.read(reinterpret_cast<char*>(ciphertext.data()), cipher_size);
    
    // Read tag
    std::vector<unsigned char> tag(TAG_SIZE);
    in.read(reinterpret_cast<char*>(tag.data()), TAG_SIZE);
    
    // Setup decryption
    std::unique_ptr<EVP_CIPHER_CTX, decltype(&EVP_CIPHER_CTX_free)> 
        ctx(EVP_CIPHER_CTX_new(), EVP_CIPHER_CTX_free);
    
    EVP_DecryptInit_ex(ctx.get(), EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_DecryptInit_ex(ctx.get(), nullptr, nullptr, key, iv.data());
    EVP_CIPHER_CTX_ctrl(ctx.get(), EVP_CTRL_GCM_SET_TAG, TAG_SIZE, tag.data());
    
    // Decrypt
    std::vector<unsigned char> plaintext(cipher_size + EVP_MAX_BLOCK_LENGTH);
    int outlen, plainlen = 0;
    
    EVP_DecryptUpdate(ctx.get(), plaintext.data(), &outlen, 
                      ciphertext.data(), cipher_size);
    plainlen = outlen;
    
    // Verify
    if (EVP_DecryptFinal_ex(ctx.get(), plaintext.data() + plainlen, &outlen) <= 0) {
        std::cerr << "Error: Wrong password or file corrupted\n";
        return false;
    }
    plainlen += outlen;
    
    out.write(reinterpret_cast<char*>(plaintext.data()), plainlen);
    return true;
}

bool process_file(const Config& cfg) {
    try {
        if (cfg.mode == Mode::Encrypt) {
            return encrypt_file(cfg);
        } else {
            return decrypt_file(cfg);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return false;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0] 
                  << " <enc|dec> <input> <output> <password>\n";
        return 1;
    }
    
    Config cfg;
    cfg.mode = (std::string(argv[1]) == "enc") ? Mode::Encrypt : Mode::Decrypt;
    cfg.input_path = argv[2];
    cfg.output_path = argv[3];
    cfg.password = argv[4];
    
    return process_file(cfg) ? 0 : 1;
}
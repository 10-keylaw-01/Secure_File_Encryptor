#ifndef CRYPTO_ENGINE_H
#define CRYPTO_ENGINE_H

#include <string>
#include <vector>

enum class Mode { Encrypt, Decrypt };

struct Config {
    Mode mode;
    std::string input_path;
    std::string output_path;
    std::string password;
};

bool process_file(const Config& cfg);

#endif
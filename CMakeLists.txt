cmake_minimum_required(VERSION 3.10)
project(secure_file_encryptor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenSSL
find_package(OpenSSL REQUIRED)

# Create executable
add_executable(crypto_engine src/crypto_engine.cpp)

# Link OpenSSL
target_link_libraries(crypto_engine OpenSSL::SSL OpenSSL::Crypto)

# Output to build folder
set_target_properties(crypto_engine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
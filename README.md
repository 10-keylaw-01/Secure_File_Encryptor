# 🔐 Secure File Encryptor

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C++](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)](https://cplusplus.com/)
[![Language: Python](https://img.shields.io/badge/Language-Python%203.6%2B-green.svg)](https://www.python.org/)
[![Build: CMake](https://img.shields.io/badge/Build-CMake%203.10%2B-red.svg)](https://cmake.org/)
[![Status: Production Ready](https://img.shields.io/badge/Status-Production%20Ready-brightgreen.svg)](#)

**Secure File Encryptor** is a lightweight, user-friendly application that encrypts and decrypts files using military-grade AES-256 encryption. Perfect for securely sharing documents, images, and sensitive files via email or cloud storage.

---

## 📋 Table of Contents

- [Features](#-features)
- [Quick Demo](#quick-demo)
- [Installation](#-installation)
- [Usage](#-usage)
- [Project Structure](#-project-structure)
- [Configuration](#-configuration)
- [Technologies](#-technologies)
- [Troubleshooting](#-troubleshooting--faq)
- [Contributing](#-contributing)
- [License](#-license)
- [Contact & Support](#-contact--support)

---

## ✨ Features

| Feature | Description | Benefit |
|---------|-------------|---------|
| 🔒 **AES-256 Encryption** | Military-grade encryption standard | Unbreakable security for your files |
| 🖱️ **Intuitive GUI** | Easy-to-use graphical interface | No command-line knowledge required |
| ⚡ **Fast C++ Core** | High-performance encryption engine | Handles large files efficiently |
| 🛡️ **Tamper Detection** | GCM authentication tags | Detects if encrypted files were modified |
| 🌍 **Cross-Platform** | Works on Windows, macOS, and Linux | Use on any computer |
| 🔑 **Auto File Naming** | Suggests output filenames automatically | Saves time during encryption |
| 📱 **Password Privacy** | Masked password input fields | See only dots (•••) while typing |
| ✅ **Input Validation** | Smart error checking and messages | Clear feedback on what went wrong |

---

## Quick Demo

### Encrypting a File

1. Launch the GUI application
2. Click "Browse" and select a file to encrypt
3. Enter a strong password
4. Click the 🔒 **Encrypt** button
5. Done! Your file is now encrypted as `.encrypted`

### Decrypting a File

1. Select your `.encrypted` file
2. Enter the same password used during encryption
3. Click the 🔓 **Decrypt** button
4. Original file is restored

---

## 🚀 Installation

### Prerequisites

**For All Platforms:**
- Git
- Python 3.6 or later (with tkinter)
- CMake 3.10 or later
- C++17-compatible compiler

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install -y python3 python3-tk build-essential cmake libssl-dev
```

**macOS (Homebrew):**
```bash
brew install cmake openssl@1.1 python@3.10
```

**Windows:**
- Install [Visual Studio 2019+](https://visualstudio.microsoft.com/) (with C++ workload)
- Install [CMake](https://cmake.org/download/)
- Install [Python 3.6+](https://www.python.org/)
- Install [OpenSSL](https://slproweb.com/products/Win32OpenSSL.html)

### Step-by-Step Setup

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/secure-file-encryptor.git
   cd secure-file-encryptor
   ```

2. **Build the C++ backend:**
   ```bash
   mkdir build
   cd build
   cmake ..
   make              # Linux/macOS
   # OR for Windows:
   cmake --build . --config Release
   ```

3. **Run the GUI application:**
   ```bash
   cd ..
   python3 gui/file_encryptor_gui.py
   ```

The application will automatically locate the compiled `crypto_engine` binary.

---

## 🎯 Usage

### GUI Application (Recommended for Most Users)

Simply run:
```bash
python3 gui/file_encryptor_gui.py
```

Then use the graphical interface to:
- Select input and output files
- Enter a password
- Click Encrypt or Decrypt

### Command-Line Interface (Advanced Users)

Use the crypto engine directly:

```bash
# Encrypt a file
./build/bin/crypto_engine enc /path/to/file.pdf /path/to/file.pdf.encrypted MyPassword123

# Decrypt a file
./build/bin/crypto_engine dec /path/to/file.pdf.encrypted /path/to/file.pdf MyPassword123
```

**Command Syntax:**
```
crypto_engine <enc|dec> <input_file> <output_file> <password>
```

| Parameter | Description |
|-----------|-------------|
| `enc` or `dec` | Operation mode: encrypt or decrypt |
| `input_file` | Path to file to process |
| `output_file` | Path where encrypted/decrypted file will be saved |
| `password` | Password for encryption/decryption (case-sensitive) |

### Example Workflows

**Encrypt and email a sensitive document:**
```bash
./build/bin/crypto_engine enc report.docx report.docx.encrypted "SecurePass123!"
# Now email report.docx.encrypted to recipient
```

**Decrypt a received file:**
```bash
./build/bin/crypto_engine dec received_file.encrypted original.pdf "SecurePass123!"
```

---

## 🗂️ Project Structure

```
secure-file-encryptor/
├── README.md                          # This file
├── CMakeLists.txt                     # Build configuration
├── requirements.txt                   # Python dependencies (none!)
├── .gitignore                         # Git ignore rules
├── .vscode/                           # VS Code settings
│   ├── launch.json                   # Debug configuration
│   ├── settings.json                 # Editor settings
│   └── tasks.json                    # Build tasks
├── src/
│   ├── crypto_engine.cpp             # Main encryption/decryption logic
│   └── crypto_engine.h               # Header file
├── gui/
│   └── file_encryptor_gui.py         # Python GUI application
└── build/                             # Generated build files (after compilation)
    ├── CMakeFiles/
    ├── bin/crypto_engine             # Compiled binary
    └── cmake_install.cmake
```

### Key Files Explained

| File | Purpose |
|------|---------|
| `src/crypto_engine.cpp` | Implements AES-256-GCM encryption using OpenSSL |
| `gui/file_encryptor_gui.py` | Tkinter GUI that calls the C++ backend |
| `CMakeLists.txt` | CMake configuration for building the C++ engine |

---

## ⚙️ Configuration

### Environment Variables

No environment variables are required. The GUI automatically detects the compiled binary in:
- `./build/bin/crypto_engine`
- `./build/crypto_engine`
- `./crypto_engine`

### Password Requirements

- **Minimum length:** 1 character (recommended: 12+ for security)
- **Character set:** Any printable characters allowed
- **Case sensitivity:** Passwords are case-sensitive
- **Note:** If you forget your password, encrypted files cannot be recovered

### Output File Format

Encrypted files contain:
- **Salt:** 16 bytes (random, for key derivation)
- **IV (Nonce):** 12 bytes (random, for GCM mode)
- **Ciphertext:** Variable length (encrypted data)
- **Authentication Tag:** 16 bytes (detects tampering)

---

## 🔧 Technologies

| Technology | Version | Purpose |
|-----------|---------|---------|
| **C++** | 17 | High-performance encryption engine |
| **OpenSSL** | 1.1+ | Cryptographic library for AES-256-GCM |
| **CMake** | 3.10+ | Build system automation |
| **Python** | 3.6+ | GUI framework and subprocess management |
| **Tkinter** | Built-in | Cross-platform graphical interface |

---

## 🛠️ Troubleshooting & FAQ

### Common Issues

**Q: "Crypto engine not found!" error**
```
A: Build the C++ program first:
   1. mkdir build && cd build
   2. cmake ..
   3. make (or cmake --build . on Windows)
```

**Q: CMake says "Could not find OpenSSL"**
```
A: Install OpenSSL development libraries:
   Ubuntu: sudo apt-get install libssl-dev
   macOS: brew install openssl@1.1
   Windows: Download from https://slproweb.com/products/Win32OpenSSL.html
```

**Q: "Wrong password or file corrupted" when decrypting**
```
A: This means either:
   1. You entered the wrong password, OR
   2. The encrypted file was modified/corrupted
   
   Check that:
   - Password is typed correctly (case-sensitive!)
   - File wasn't damaged during transfer
   - File wasn't edited after encryption
```

**Q: GUI window appears cut off or buttons don't fit**
```
A: The window should be 600x250 pixels. If it's not displaying properly:
   1. Check your display scaling settings
   2. Try maximizing or resizing the window manually
```

**Q: Application crashes when processing large files**
```
A: This is unlikely, but older systems with limited RAM may struggle.
   The application uses 8KB buffer sizes for memory efficiency.
   Restart background applications and try again.
```

### Getting Help

If you encounter an issue not listed above:

1. Check that all [prerequisites](#prerequisites) are installed
2. Verify the build completed successfully (check build output)
3. Try the command-line interface directly to isolate GUI issues
4. Run the encryption/decryption on a small test file first

---

## 🤝 Contributing

Contributions are welcome! Here's how to help:

1. **Fork** the repository
2. **Create** a feature branch (`git checkout -b feature/amazing-feature`)
3. **Commit** your changes (`git commit -m 'Add amazing feature'`)
4. **Push** to the branch (`git push origin feature/amazing-feature`)
5. **Open** a Pull Request

### Guidelines

- Follow existing code style and conventions
- Add comments for complex logic
- Test on multiple platforms if possible
- Update documentation for new features

---

## 📄 License

This project is licensed under the **MIT License** – see the LICENSE file for details.

Permissions: Commercial use, modification, distribution, private use
Conditions: License and copyright notice
Limitations: Liability, warranty

---

## 👥 Contact & Support

**Report Issues:** GitHub Issues
**Questions?** Open a Discussion thread
**Security Vulnerabilities:** Email `lawrencekevinmwangi@gmail.com` (do not open public issues)

---

## 🎯 Roadmap

Planned features and improvements:

- [ ] Multi-file encryption (batch mode)
- [ ] Drag-and-drop file support in GUI
- [ ] Compression before encryption (GZIP)
- [ ] Encrypted ZIP archive creation
- [ ] Dark theme for GUI
- [ ] Automated unit tests with CI/CD
- [ ] Web interface (Flask backend)

---

## 📚 Additional Resources

- [OpenSSL Documentation](https://www.openssl.org/docs/)
- [CMake Documentation](https://cmake.org/documentation/)
- [AES-256 Explanation](https://en.wikipedia.org/wiki/Advanced_Encryption_Standard)
- [PBKDF2 Key Derivation](https://tools.ietf.org/html/rfc8018)

---

## ✅ Acknowledgments

- Built with [OpenSSL](https://www.openssl.org/) for cryptographic operations
- GUI created with Python's [Tkinter](https://docs.python.org/3/library/tkinter.html)
- Build system powered by [CMake](https://cmake.org/)

---

**Made with ❤️ by the Secure File Encryptor Team (BIT_Group_7.2026)**

Last updated: February 2026

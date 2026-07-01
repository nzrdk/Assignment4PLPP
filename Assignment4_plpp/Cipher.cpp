#include "Cipher.h"

Cipher::Cipher(const std::string& dllPath) {
    hLibrary = LoadLibraryA(dllPath.c_str());
    if (!hLibrary) {
        throw std::runtime_error("Failed to load DLL");
    }

    createFunc = (CipherCreateFunc)GetProcAddress(hLibrary, "cipher_create");
    createFunc = (CipherCreateFunc)GetProcAddress(hLibrary, "cipher_create_caesar");

    encryptFunc = (CipherEncryptFunc)GetProcAddress(hLibrary, "cipher_encrypt");
    if (!encryptFunc) throw std::runtime_error("Failed to load function: cipher_encrypt");

    decryptFunc = (CipherDecryptFunc)GetProcAddress(hLibrary, "cipher_decrypt");
    if (!decryptFunc) throw std::runtime_error("Failed to load function: cipher_decrypt");

    freeFunc = (CipherFreeFunc)GetProcAddress(hLibrary, "cipher_free");
    if (!freeFunc) throw std::runtime_error("Failed to load function: cipher_free");

    destroyFunc = (CipherDestroyFunc)GetProcAddress(hLibrary, "cipher_destroy");
    if (!destroyFunc) throw std::runtime_error("Failed to load function: cipher_destroy");
}

Cipher::~Cipher() {
    if (hLibrary) {
        FreeLibrary(hLibrary);
    }
}

std::string Cipher::encryptText(const std::string& text, int key) {
    void* cipher = createFunc(key);
    char* encrypted = encryptFunc(cipher, text.c_str());
    std::string result(encrypted);
    freeFunc(encrypted);
    destroyFunc(cipher);
    return result;
}

std::string Cipher::decryptText(const std::string& text, int key) {
    void* cipher = createFunc(key);
    char* decrypted = decryptFunc(cipher, text.c_str());
    std::string result(decrypted);
    freeFunc(decrypted);
    destroyFunc(cipher);
    return result;
}
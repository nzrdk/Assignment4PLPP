#pragma once
#include "includes.h"

class Cipher {
    HMODULE hLibrary;
    typedef void* (*CipherCreateFunc)(int);
    typedef char* (*CipherEncryptFunc)(void*, const char*);
    typedef char* (*CipherDecryptFunc)(void*, const char*);
    typedef void (*CipherFreeFunc)(void*);
    typedef void (*CipherDestroyFunc)(void*);

    CipherCreateFunc createFunc;
    CipherEncryptFunc encryptFunc;
    CipherDecryptFunc decryptFunc;
    CipherFreeFunc freeFunc;
    CipherDestroyFunc destroyFunc;

public:
    Cipher(const std::string& dllPath);
    ~Cipher();
    std::string encryptText(const std::string& text, int key);
    std::string decryptText(const std::string& text, int key);
};
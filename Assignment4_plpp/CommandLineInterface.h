#pragma once
#include "includes.h"
#include "Cipher.h"
#include "Text.h"

class CommandLineInterface {
    Cipher cipher;
    std::map<std::string, Text*> tabs;
    std::string currentTab;

public:
    CommandLineInterface(const std::string& dllPath);
    ~CommandLineInterface();
    void run();
};
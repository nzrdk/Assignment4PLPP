#include "CommandLineInterface.h"
#include "TextLine.h"
#include "ChecklistLine.h"
#include "ContactLine.h"

CommandLineInterface::CommandLineInterface(const std::string& dllPath) : cipher(dllPath) {}

CommandLineInterface::~CommandLineInterface() {
    for (auto const& pair : tabs) {
        delete pair.second;
    }
}

void CommandLineInterface::run() {
    while (true) {
        std::cout << "\n--- Text Editor ---\n";
        std::cout << "Current Tab: " << (currentTab.empty() ? "None" : currentTab) << "\n";
        std::cout << "1. New Tab\n2. Switch Tab\n3. Add Text Line\n4. Add Checklist Line\n5. Add Contact Line\n";
        std::cout << "6. Print Current Tab\n7. Encrypt Tab to File\n8. Decrypt File to Tab\n0. Exit\nChoice: ";
        
        int choice;
        std::cin >> choice;

        if (choice == 0) break;

        if (choice == 1) {
            std::string tabName;
            std::cout << "Tab name: ";
            std::cin >> tabName;
            if (tabs.find(tabName) == tabs.end()) {
                tabs[tabName] = new Text();
            }
            currentTab = tabName;
        }
        else if (choice == 2) {
            std::string tabName;
            std::cout << "Tab name: ";
            std::cin >> tabName;
            if (tabs.find(tabName) != tabs.end()) {
                currentTab = tabName;
            } else {
                std::cout << "Tab not found.\n";
            }
        }
        else if (choice == 3 && !currentTab.empty()) {
            std::string text;
            std::cout << "Text: ";
            std::cin.ignore();
            std::getline(std::cin, text);
            tabs[currentTab]->addLine(new TextLine(text));
        }
        else if (choice == 4 && !currentTab.empty()) {
            std::string item;
            bool checked;
            std::cout << "Item: ";
            std::cin.ignore();
            std::getline(std::cin, item);
            std::cout << "Checked (1/0): ";
            std::cin >> checked;
            tabs[currentTab]->addLine(new ChecklistLine(item, checked));
        }
        else if (choice == 5 && !currentTab.empty()) {
            std::string name, surname, email;
            std::cout << "Name: ";
            std::cin >> name;
            std::cout << "Surname: ";
            std::cin >> surname;
            std::cout << "Email: ";
            std::cin >> email;
            tabs[currentTab]->addLine(new ContactLine(name, surname, email));
        }
        else if (choice == 6 && !currentTab.empty()) {
            tabs[currentTab]->printAll();
        }
        else if (choice == 7 && !currentTab.empty()) {
            std::string outPath;
            int key;
            std::cout << "Output path: ";
            std::cin >> outPath;
            std::cout << "Key: ";
            std::cin >> key;
            
            std::string content = tabs[currentTab]->serializeAll();
            std::string encrypted = cipher.encryptText(content, key);
            
            std::ofstream outFile(outPath);
            if (outFile) {
                outFile << encrypted;
                std::cout << "Saved and encrypted.\n";
            }
        }
        else if (choice == 8) {
            std::string tabName, inPath;
            int key;
            std::cout << "New Tab name for decrypted data: ";
            std::cin >> tabName;
            std::cout << "Input path: ";
            std::cin >> inPath;
            std::cout << "Key: ";
            std::cin >> key;

            std::ifstream inFile(inPath);
            if (inFile) {
                std::stringstream buffer;
                buffer << inFile.rdbuf();
                std::string decrypted = cipher.decryptText(buffer.str(), key);
                
                tabs[tabName] = new Text();
                currentTab = tabName;
                
                std::istringstream stream(decrypted);
                std::string line;
                while (std::getline(stream, line)) {
                    if (line.empty()) continue;
                    size_t pos = line.find('|');
                    if (pos != std::string::npos) {
                        std::string type = line.substr(0, pos);
                        std::string data = line.substr(pos + 1);
                        if (type == "TEXT") {
                            tabs[tabName]->addLine(new TextLine(data));
                        } else if (type == "CHECKLIST") {
                            size_t pos2 = data.find('|');
                            bool checked = std::stoi(data.substr(0, pos2));
                            std::string item = data.substr(pos2 + 1);
                            tabs[tabName]->addLine(new ChecklistLine(item, checked));
                        } else if (type == "CONTACT") {
                            size_t pos2 = data.find('|');
                            size_t pos3 = data.find('|', pos2 + 1);
                            std::string n = data.substr(0, pos2);
                            std::string s = data.substr(pos2 + 1, pos3 - pos2 - 1);
                            std::string e = data.substr(pos3 + 1);
                            tabs[tabName]->addLine(new ContactLine(n, s, e));
                        }
                    }
                }
                std::cout << "Loaded and decrypted.\n";
            }
        }
    }
}
#include "includes.h"
#include "CommandLineInterface.h"

int main() {
    try {
        CommandLineInterface cli("CipherDll.dll");
        cli.run();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}
#include "../include/assembler.h"
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: assembler <input.asm> <output.bin>" << std::endl;
        return 1;
    }
    if (assembleFile(argv[1], argv[2])) {
        std::cout << "Assembly successful: " << argv[1] << " -> " << argv[2] << std::endl;
        return 0;
    } else {
        std::cerr << "Assembly failed." << std::endl;
        return 1;
    }
}

#include <iostream>
#include <vector>
#include <string>
#include "vm.h"
#include "../include/loader.h"

int main(int argc, char** argv) {
    VM16 vm;
    std::vector<word> program;

    if (argc > 1) {
        std::string path = argv[1];
        if (!loadProgramFile(path, program)) {
            std::cerr << "Failed to load program: " << path << std::endl;
            return 1;
        }
    } else {
        // default demo program
        program = {
            MOVI, 0, 5,   // R0 = 5
            MOVI, 1, 7,   // R1 = 7
            ADD, 2, 0, 1, // R2 = R0 + R1
            HALT
        };
    }

    vm.loadProgram(program);
    vm.run();

    std::cout << "R2 = " << vm.getRegister(2) << std::endl;
    return 0;
}

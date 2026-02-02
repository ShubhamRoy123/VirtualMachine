#include "vm.h"
#include <iostream>
#include <algorithm>

VM16::VM16() : pc(0), sp(65535), running(false), zf(false) {
    std::fill(std::begin(registers), std::end(registers), 0);
    std::fill(std::begin(memory), std::end(memory), 0);
}

void VM16::loadProgram(const std::vector<word>& program) {
    std::copy(program.begin(), program.end(), std::begin(memory));
    pc = 0;
    running = true;
}

void VM16::run() {
    while (running) step();
}

word VM16::getRegister(int idx) const {
    if (idx < 0 || idx >= 8) return 0;
    return registers[idx];
}

word VM16::getSP() const {
    return sp;
}

void VM16::step() {
    word opcode = memory[pc++];

    switch (opcode) {

        case MOVI: {
            word reg = memory[pc++];
            word val = memory[pc++];
            registers[reg] = val;
            break;
        }

        case MOV: {
            word rDest = memory[pc++];
            word rSrc = memory[pc++];
            registers[rDest] = registers[rSrc];
            break;
        }

        case ADD: {
            word rDest = memory[pc++];
            word rSrc1 = memory[pc++];
            word rSrc2 = memory[pc++];
            registers[rDest] = registers[rSrc1] + registers[rSrc2];
            break;
        }

        case SUB: {
            word rDest = memory[pc++];
            word rSrc1 = memory[pc++];
            word rSrc2 = memory[pc++];
            word res = static_cast<word>(registers[rSrc1] - registers[rSrc2]);
            registers[rDest] = res;
            zf = (res == 0);
            break;
        }

        case PUSH: {
            word r = memory[pc++];
            if (sp == 0) { std::cerr << "Stack overflow" << std::endl; running = false; break; }
            memory[sp--] = registers[r];
            break;
        }

        case POP: {
            word r = memory[pc++];
            if (sp == 65535) { std::cerr << "Stack underflow" << std::endl; running = false; break; }
            registers[r] = memory[++sp];
            break;
        }

        case JMP: {
            word address = memory[pc++];
            pc = address;
            break;
        }

        case CMP: {
            word rSrc1 = memory[pc++];
            word rSrc2 = memory[pc++];
            word res = static_cast<word>(registers[rSrc1] - registers[rSrc2]);
            zf = (res == 0);
            break;
        }

        case JZ: {
            word address = memory[pc++];
            if (zf) pc = address;
            break;
        }

        case JNZ: {
            word address = memory[pc++];
            if (!zf) pc = address;
            break;
        }

        case HALT: {
            running = false;
            break;
        }

        default: {
            std::cerr << "Unknown opcode: " << opcode << " at pc: " << (pc - 1) << std::endl;
            running = false;
            break;
        }
    }
}
#pragma once
#include <vector>
#include <cstdint>
#include "../include/opcodes.h"
#include "../include/cpu.h"

class VM16 {
public:
    VM16();
    void loadProgram(const std::vector<word>& program);
    void run();
    word getRegister(int idx) const;
    word getSP() const;

private:
    // 16-bit registers: R0-R7, program counter(pc), stack pointer (sp)
    word registers[8];
    word pc;
    word sp;

    //64KB of virtual memory (2^16 entries)
    word memory[65536];

    bool running;
    // flags
    bool zf; // zero flag

    void step();
};
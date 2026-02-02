#include "../include/memory.h"
#include <algorithm>

namespace Memory {
    word read(const word* mem, word addr) {
        return mem[addr];
    }

    void write(word* mem, word addr, word value) {
        mem[addr] = value;
    }

    size_t loadArray(word* mem, const std::vector<word>& program, word start) {
        size_t maxWrite = 65536 - static_cast<size_t>(start);
        size_t count = std::min(program.size(), maxWrite);
        for (size_t i = 0; i < count; ++i) {
            mem[start + i] = program[i];
        }
        return count;
    }
}

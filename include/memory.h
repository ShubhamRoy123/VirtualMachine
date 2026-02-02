#ifndef MEMORY_H
#define MEMORY_H

#include "cpu.h"
#include <vector>

namespace Memory {
    word read(const word* mem, word addr);
    void write(word* mem, word addr, word value);
    // Load a vector program into the given memory array starting at `start`.
    // Returns the number of words written.
    size_t loadArray(word* mem, const std::vector<word>& program, word start = 0);
}

#endif // MEMORY_H

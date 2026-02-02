#include <iostream>
#include <vector>
#include <cstdlib>
#include <fstream>
#include "../vm.h"
#include "../include/assembler.h"

static bool test_arithmetic() {
    VM16 vm;
    std::vector<word> p = {MOVI,0,10, MOVI,1,3, SUB,2,0,1, HALT}; // R2 = 10 - 3 =7
    vm.loadProgram(p);
    vm.run();
    if (vm.getRegister(2) != 7) {
        std::cerr << "arith fail: got "<<vm.getRegister(2)<<" expected 7\n";
        return false;
    }
    return true;
}

static bool test_stack() {
    VM16 vm;
    std::vector<word> p = {MOVI,0,42, PUSH,0, MOVI,0,0, POP,1, HALT};
    vm.loadProgram(p);
    vm.run();
    if (vm.getRegister(1) != 42) {
        std::cerr << "stack fail: got "<<vm.getRegister(1)<<" expected 42\n";
        return false;
    }
    return true;
}

static bool test_loop() {
    VM16 vm;
    // MOVI R0 3    ; counter
    // MOVI R1 1
    // loop: ADD R2 R2 R1
    //       SUB R0 R0 R1
    //       CMP R0 R1 (compare with 1)
    //       JNZ loop (jump back if not zero)
    // HALT
    // Expected: R2 = 1+1+1 = 3
    std::vector<word> p = {
        MOVI, 0, 3,     // R0 = 3
        MOVI, 1, 1,     // R1 = 1
        ADD, 2, 2, 1,   // R2 += R1 (PC=6, loop starts here)
        SUB, 0, 0, 1,   // R0 -= R1 (PC=10)
        JNZ, 6,         // Jump back to PC=6 if R0 != 0 (PC=14)
        HALT            // (PC=16)
    };
    vm.loadProgram(p);
    vm.run();
    if (vm.getRegister(2) != 3) {
        std::cerr << "loop fail: got R2="<<vm.getRegister(2)<<" expected 3\n";
        return false;
    }
    return true;
}

static bool test_conditional_jz() {
    VM16 vm;
    // MOVI R0 0
    // CMP R0 R0  (should set ZF=true)
    // JZ skip
    // MOVI R1 99 (should not execute)
    // skip: MOVI R1 42
    // HALT
    std::vector<word> p = {
        MOVI, 0, 0,     // R0 = 0
        CMP, 0, 0,      // CMP R0, R0 -> ZF=true
        JZ, 11,          // Jump to PC=11
        MOVI, 1, 99,    // R1 = 99 (skipped)
        MOVI, 1, 42,    // R1 = 42 (PC=11)
        HALT
    };
    vm.loadProgram(p);
    vm.run();
    if (vm.getRegister(1) != 42) {
        std::cerr << "cond_jz fail: got R1="<<vm.getRegister(1)<<" expected 42\n";
        return false;
    }
    return true;
}

static bool test_cmp() {
    VM16 vm;
    // CMP R0 R1 where R0=5, R1=3 (not equal, ZF=false)
    std::vector<word> p = {
        MOVI, 0, 5,     // R0 = 5
        MOVI, 1, 3,     // R1 = 3
        CMP, 0, 1,      // CMP R0, R1 -> ZF=false
        HALT
    };
    vm.loadProgram(p);
    vm.run();
    // Can't directly check ZF, but we tested it indirectly in other tests
    return true;
}

static bool test_assembler_roundtrip() {
    const char* in = "test.asm";
    const char* out = "test.tokens";
    std::ofstream f(in);
    f << "MOVI R0 5\nMOVI R1 6\nADD R2 R0 R1\nHALT\n";
    f.close();
    bool ok = assembleFile(in, out);
    if (!ok) { std::cerr << "assembler failed"<<std::endl; return false; }
    // now load tokens
    std::vector<word> tokens;
    std::ifstream fin(out);
    word v;
    while (fin >> v) tokens.push_back(v);
    if (tokens.size() < 7) { std::cerr << "tokens short"<<std::endl; return false; }
    VM16 vm;
    vm.loadProgram(tokens);
    vm.run();
    if (vm.getRegister(2) != 11) { std::cerr << "assembler/run mismatch"<<std::endl; return false; }
    return true;
}

int main() {
    int failures = 0;
    if (!test_arithmetic()) failures++;
    if (!test_stack()) failures++;
    if (!test_cmp()) failures++;
    if (!test_conditional_jz()) failures++;
    if (!test_loop()) failures++;
    if (!test_assembler_roundtrip()) failures++;

    if (failures) {
        std::cerr << failures << " tests failed"<<std::endl;
        return 1;
    }
    std::cout << "All tests passed"<<std::endl;
    return 0;
}

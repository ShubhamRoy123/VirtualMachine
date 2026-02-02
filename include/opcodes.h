#ifndef OPCODES_H
#define OPCODES_H

enum OpCode {
    HALT = 0x0000,               //STOP EXECUTION
    MOVI = 0x0001,
    MOV = 0x0002,               //MOVE IMMEDIATE
    ADD = 0x0003,                //ADD TWO REGISTERS
    SUB = 0x0004,                //SUBTRACT TWO REGISTERS
    JMP = 0x0005,                //JUMP TO ADDRESS
    PUSH = 0x0006,               //PUSH TO STACK
    POP = 0x0007,                //POP FROM STACK
    CMP = 0x0008,                //COMPARE TWO REGISTERS (sets ZF)
    JZ = 0x0009,                 //JUMP IF ZERO FLAG
    JNZ = 0x000A                 //JUMP IF NOT ZERO
};

#endif
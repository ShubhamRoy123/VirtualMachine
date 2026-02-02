#include "../include/assembler.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>

static std::string upper(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(), [](unsigned char c){ return std::toupper(c); });
    return r;
}

bool assembleFile(const std::string& inPath, const std::string& outPath) {
    std::ifstream in(inPath);
    if (!in) return false;

    std::ofstream out(outPath);
    if (!out) return false;

    std::unordered_map<std::string, unsigned> opcode = {
        {"HALT", 0x0000}, {"MOVI", 0x0001}, {"MOV", 0x0002}, {"ADD", 0x0003}, {"SUB", 0x0004}, 
        {"JMP", 0x0005}, {"PUSH", 0x0006}, {"POP", 0x0007}, {"CMP", 0x0008}, {"JZ", 0x0009}, {"JNZ", 0x000A}
    };

    std::string line;
    while (std::getline(in, line)) {
        size_t pos = line.find('#');
        if (pos != std::string::npos) line = line.substr(0, pos);
        std::istringstream iss(line);
        std::string tok;
        if (!(iss >> tok)) continue;
        tok = upper(tok);
        auto it = opcode.find(tok);
        if (it == opcode.end()) {
            std::cerr << "Unknown mnemonic: " << tok << std::endl;
            return false;
        }
        out << it->second;
        std::string arg;
        while (iss >> arg) {
            // allow R0..R7 or numeric constants
            if (arg.size() > 0 && (arg[0]=='r' || arg[0]=='R')) {
                int reg = std::stoi(arg.substr(1));
                out << ' ' << reg;
            } else {
                unsigned v = std::stoul(arg, nullptr, 0);
                out << ' ' << (v & 0xFFFF);
            }
        }
        out << '\n';
    }

    return true;
}

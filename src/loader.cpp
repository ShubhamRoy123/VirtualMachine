#include "../include/loader.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool loadProgramFile(const std::string& path, std::vector<word>& outProgram) {
    std::ifstream in(path);
    if (!in) return false;

    std::string line;
    while (std::getline(in, line)) {
        // strip comments
        size_t pos = line.find('#');
        if (pos != std::string::npos) line = line.substr(0, pos);

        std::istringstream iss(line);
        std::string tok;
        while (iss >> tok) {
            try {
                unsigned long v = std::stoul(tok, nullptr, 0); // auto-detect base (0x for hex)
                outProgram.push_back(static_cast<word>(v & 0xFFFF));
            } catch (const std::exception& e) {
                std::cerr << "loader: failed to parse token '" << tok << "' (" << e.what() << ")\n";
                return false;
            }
        }
    }

    return !outProgram.empty();
}

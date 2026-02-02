#ifndef LOADER_H
#define LOADER_H

#include <vector>
#include <string>
#include "cpu.h"

// Load a program file into a vector of 16-bit words.
// The file format is simple text: tokens separated by whitespace. Tokens can be decimal or hex (0x prefix).
// Lines can contain comments after '#' which will be ignored.
bool loadProgramFile(const std::string& path, std::vector<word>& outProgram);

#endif // LOADER_H

#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <string>

// Assemble an assembly-like text file into a token file (same format as loader expects).
// Returns true on success.
bool assembleFile(const std::string& inPath, const std::string& outPath);

#endif // ASSEMBLER_H

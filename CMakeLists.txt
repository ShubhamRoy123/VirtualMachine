cmake_minimum_required(VERSION 3.10)
project(VirtualMachine CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# --- Include Directories ---
include_directories(include)

# --- Main VM Executable ---
# This executable can run a binary program file passed as an argument.
add_executable(vm
    src/main.cpp
    src/vm.cpp
    src/loader.cpp
    src/memory.cpp
)

# --- Assembler Tool ---
# This tool converts .asm files into binary files for the VM.
add_executable(assembler
    src/assembler_main.cpp
    src/assembler.cpp
)

# --- Testing ---
# Builds and runs the test suite for the VM.
enable_testing()

add_executable(vm_tests
    src/tests/test_vm.cpp
    src/vm.cpp
    src/assembler.cpp
    src/loader.cpp
    src/memory.cpp
)

add_test(
    NAME vm_unit_tests
    COMMAND vm_tests
)

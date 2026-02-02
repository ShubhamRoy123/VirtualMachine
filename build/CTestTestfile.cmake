# CMake generated Testfile for 
# Source directory: D:/c++project/Virtualmachine/build
# Build directory: D:/c++project/Virtualmachine/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(vm_unit_tests "D:/c++project/Virtualmachine/build/Debug/vm_tests.exe")
  set_tests_properties(vm_unit_tests PROPERTIES  _BACKTRACE_TRIPLES "D:/c++project/Virtualmachine/build/CMakeLists.txt;37;add_test;D:/c++project/Virtualmachine/build/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(vm_unit_tests "D:/c++project/Virtualmachine/build/Release/vm_tests.exe")
  set_tests_properties(vm_unit_tests PROPERTIES  _BACKTRACE_TRIPLES "D:/c++project/Virtualmachine/build/CMakeLists.txt;37;add_test;D:/c++project/Virtualmachine/build/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(vm_unit_tests "D:/c++project/Virtualmachine/build/MinSizeRel/vm_tests.exe")
  set_tests_properties(vm_unit_tests PROPERTIES  _BACKTRACE_TRIPLES "D:/c++project/Virtualmachine/build/CMakeLists.txt;37;add_test;D:/c++project/Virtualmachine/build/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(vm_unit_tests "D:/c++project/Virtualmachine/build/RelWithDebInfo/vm_tests.exe")
  set_tests_properties(vm_unit_tests PROPERTIES  _BACKTRACE_TRIPLES "D:/c++project/Virtualmachine/build/CMakeLists.txt;37;add_test;D:/c++project/Virtualmachine/build/CMakeLists.txt;0;")
else()
  add_test(vm_unit_tests NOT_AVAILABLE)
endif()

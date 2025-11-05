# CMake generated Testfile for 
# Source directory: /Users/jiale/code/shang/shuai/unq-psi-emoji
# Build directory: /Users/jiale/code/shang/shuai/unq-psi-emoji/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(unit "/Users/jiale/code/shang/shuai/unq-psi-emoji/build/tests/unit_tests")
set_tests_properties(unit PROPERTIES  WORKING_DIRECTORY "/Users/jiale/code/shang/shuai/unq-psi-emoji/build" _BACKTRACE_TRIPLES "/Users/jiale/code/shang/shuai/unq-psi-emoji/CMakeLists.txt;46;add_test;/Users/jiale/code/shang/shuai/unq-psi-emoji/CMakeLists.txt;0;")
add_test(integration "/usr/bin/env" "bash" "/Users/jiale/code/shang/shuai/unq-psi-emoji/tests/scripts/run_integration.sh")
set_tests_properties(integration PROPERTIES  WORKING_DIRECTORY "/Users/jiale/code/shang/shuai/unq-psi-emoji/build" _BACKTRACE_TRIPLES "/Users/jiale/code/shang/shuai/unq-psi-emoji/CMakeLists.txt;50;add_test;/Users/jiale/code/shang/shuai/unq-psi-emoji/CMakeLists.txt;0;")

cmake_minimum_required(VERSION 3.14)
project(unq-psi-emoji CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/src/mpc
    ${CMAKE_CURRENT_SOURCE_DIR}/test
)

# Client executable
add_executable(client
    src/client/main.cpp
    src/client/client_engine.cpp
)

# Server executable
add_executable(server
    src/server/main.cpp
    src/server/server_engine.cpp
)

# Platform specifics (sockets on Unix)
if(UNIX)
    # Nothing extra required for macOS/Linux basic BSD sockets
endif()

# Organize output into subfolders (mimic structure in README)
set_target_properties(client PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/client)
set_target_properties(server PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/server)

# ---------------------------
# Tests (CTest)
# ---------------------------
include(CTest)
if(BUILD_TESTING)
    add_executable(unit_tests
        tests/unit/test_common.cpp
    )
    set_target_properties(unit_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests)
    add_test(NAME unit COMMAND unit_tests)
    set_tests_properties(unit PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})

    # Integration test via bash script
    add_test(NAME integration
             COMMAND /usr/bin/env bash ${CMAKE_SOURCE_DIR}/tests/scripts/run_integration.sh)
    set_tests_properties(integration PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

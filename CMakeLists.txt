cmake_minimum_required(VERSION 3.20)

project(orderbook LANGUAGES CXX)

# --- Language standard --------------------------------------------------------
# C++20, required, and no compiler-specific extensions (-std=c++20, not
# gnu++20). Setting it at project scope keeps every target consistent.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Core library -------------------------------------------------------------
# The engine is a STATIC library so both the tests (and later, any demo/bench
# executables) can link the exact same compiled code. Header-only would also
# work today, but a real .cpp gives us a translation unit to grow into.
add_library(orderbook STATIC
    src/order_book.cpp
)

# PUBLIC: consumers of `orderbook` (the test target) inherit this include dir,
# so `#include "orderbook/..."` resolves for them too — no per-target repetition.
target_include_directories(orderbook PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --- Tests --------------------------------------------------------------------
enable_testing()          # register this project with CTest
add_subdirectory(tests)   # GoogleTest is fetched/configured inside tests/

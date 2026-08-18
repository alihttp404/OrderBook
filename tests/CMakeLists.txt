# --- GoogleTest via FetchContent ---------------------------------------------
# We download and build GoogleTest as part of our own build rather than relying
# on a system install. On Windows there's no default system copy, so this makes
# the project build with nothing more than CMake + a compiler + network (once;
# it's cached under the build dir afterwards).
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.15.2   # pinned: reproducible builds, no surprise upgrades
)

# CRITICAL ON MSVC: force GoogleTest to link the SAME C runtime as our targets
# (the dynamic /MD runtime). Without this, gtest defaults to the static runtime
# and you get inscrutable LNK2038 "RuntimeLibrary mismatch" link errors. This
# line is a no-op on Linux/macOS.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# --- Test executable ----------------------------------------------------------
add_executable(orderbook_tests
    order_book_test.cpp
)

# Link our engine plus gtest_main (which provides main(), so we don't write one).
target_link_libraries(orderbook_tests
    PRIVATE
        orderbook
        GTest::gtest_main
)

# Auto-register every TEST() with CTest so `ctest` runs them individually.
include(GoogleTest)
gtest_discover_tests(orderbook_tests)

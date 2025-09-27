cmake_minimum_required(VERSION 3.24)

# LinkedListTest
project(LinkedListTest)

# Find Google Test
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50f33f9647fd2a4b5f4a0b4f3c9c37.zip
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

# Create the test executable
add_executable(LinkedListTest
    LinkedListTest.cpp
    pch.cpp
    pch.h
)

# Link libraries
target_link_libraries(LinkedListTest
    PRIVATE
        LinkedList
        GTest::gtest_main
)

# Include directories
target_include_directories(LinkedListTest
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Enable testing
include(GoogleTest)
gtest_discover_tests(LinkedListTest)
cmake_minimum_required(VERSION 3.10)
project(AutomaticTransmissionControl)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find all source files
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")

# Create main executable
add_executable(AutomaticTransmissionControl ${SOURCES})

# Set include directories
target_include_directories(AutomaticTransmissionControl PRIVATE include)

# Create test executables
add_executable(TransmissionTests tests/TransmissionTests.cpp ${SOURCES})
target_include_directories(TransmissionTests PRIVATE include)

add_executable(StateTests tests/StateTests.cpp ${SOURCES})
target_include_directories(StateTests PRIVATE include)

# Enable testing
enable_testing()

# Add tests
add_test(NAME TransmissionTests COMMAND TransmissionTests)
add_test(NAME StateTests COMMAND StateTests)

# Set compiler flags
if(MSVC)
    target_compile_options(AutomaticTransmissionControl PRIVATE /W4)
    target_compile_options(TransmissionTests PRIVATE /W4)
    target_compile_options(StateTests PRIVATE /W4)
else()
    target_compile_options(AutomaticTransmissionControl PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(TransmissionTests PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(StateTests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Print configuration info
message(STATUS "Building Automatic Transmission Control System")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Source files: ${SOURCES}")
message(STATUS "Test files: ${TEST_SOURCES}")



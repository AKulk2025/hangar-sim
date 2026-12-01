cmake_minimum_required(VERSION 3.14)
project(hangar_sim CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to an optimized build 
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# The simulation itself, as a library
add_library(simulator src/simulator.cpp)
target_include_directories(simulator PUBLIC src)
target_compile_options(simulator PRIVATE -Wall -Wextra)

# The program run
add_executable(hangar src/main.cpp)
target_link_libraries(hangar PRIVATE simulator)

# The tests
enable_testing()
add_executable(test_sim tests/test_sim.cpp)
target_link_libraries(test_sim PRIVATE simulator)
add_test(NAME simulation_matches_theory COMMAND test_sim)
add_executable(sweep src/sweep.cpp)
target_link_libraries(sweep PRIVATE simulator)
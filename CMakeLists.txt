cmake_minimum_required(VERSION 3.10)
project(CricketTournamentSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES src/*.cpp)

list(REMOVE_ITEM SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_library(cricket_lib ${SOURCES})
target_include_directories(cricket_lib PUBLIC include)

add_executable(CricketTournamentSimulator src/main.cpp)
target_link_libraries(CricketTournamentSimulator PRIVATE cricket_lib)

enable_testing()
add_subdirectory(tests)

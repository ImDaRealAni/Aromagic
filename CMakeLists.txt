cmake_minimum_required(VERSION 3.28)
project(Aromagic)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Aromagic's Static Library: Magic
add_library(Magic STATIC
        src/Molecule.cpp
        include/Magic/Math.hpp
)

target_include_directories(Magic PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

# Aromagic's Core Application Executable
add_executable(Aromagic apps/Aromagic/main.cpp)
target_link_libraries(Aromagic PRIVATE Magic)
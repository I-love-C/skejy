cmake_minimum_required(VERSION 3.13)
project(Skejy)

set(CMAKE_CXX_STANDARD 17) # was recommended
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(FLTK REQUIRED)

# WIN32 passed to remove "extra" cmd window in .exe, has no effect on linux
add_executable(skejy WIN32 src/main.cpp)

target_compile_options(skejy PRIVATE -Wall -Wextra -Wpedantic)

if(WIN32)
    # extra windows linking stuff  for rendering
    target_link_libraries(skejy PRIVATE fltk ws2_32 comctl32 gdiplus ole32 uuid)
    target_link_options(skejy PRIVATE -static-libgcc -static-libstdc++ -static)
else()
    target_link_libraries(skejy PRIVATE fltk)
endif()

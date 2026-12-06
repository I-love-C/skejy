cmake_minimum_required(VERSION 3.13)
project(Skejy)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -march=native")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native")
set(CMAKE_BUILD_TYPE "Release")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(FLTK CONFIG REQUIRED)
find_package(Threads REQUIRED)

set(GGML_VULKAN ON CACHE BOOL "" FORCE)
set(WHISPER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(WHISPER_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(WHISPER_BUILD_SERVER OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/whisper.cpp EXCLUDE_FROM_ALL)

add_library(miniaudio STATIC third_party/miniaudio_impl.cpp)
target_include_directories(miniaudio PUBLIC third_party)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(skejy WIN32 ${SOURCES})

target_include_directories(skejy PRIVATE third_party third_party/whisper.cpp)
target_compile_options(skejy PRIVATE -Wall -Wextra -Wpedantic -fpermissive)

if(WIN32)
    target_link_libraries(skejy PRIVATE fltk::fltk ws2_32 comctl32 gdiplus ole32 uuid)
    target_link_options(skejy PRIVATE -static-libgcc -static-libstdc++ -static -s)
else()
    target_link_libraries(skejy PRIVATE miniaudio fltk::fltk whisper Threads::Threads)
    target_link_options(skejy PRIVATE -s)

    find_program(UPX_EXECUTABLE upx)
      if(UPX_EXECUTABLE)
          add_custom_command(TARGET skejy POST_BUILD
          COMMAND ${UPX_EXECUTABLE} --best --lzma $<TARGET_FILE:skejy>
          )
      else()
          message(WARNING "UPX not found")
      endif()
endif()

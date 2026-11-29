cmake_minimum_required(VERSION 3.13)
project(Skejy)

set(CMAKE_BUILD_TYPE "Release")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(FLTK CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
add_executable(skejy WIN32 ${SOURCES})

target_compile_options(skejy PRIVATE -Wall -Wextra -Wpedantic -fpermissive)

if(WIN32)
    target_link_libraries(skejy PRIVATE fltk::fltk ws2_32 comctl32 gdiplus ole32 uuid)
    target_link_options(skejy PRIVATE -static-libgcc -static-libstdc++ -static -s)
else()
    target_link_libraries(skejy PRIVATE fltk::fltk)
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

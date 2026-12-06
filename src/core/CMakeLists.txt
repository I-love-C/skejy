# since both the main application and the tests will be using the same code
# we make a static library they both can use to reduce compile times
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "*.cpp")

add_library(skejy_core STATIC ${CORE_SOURCES})

target_include_directories(skejy_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_SOURCE_DIR}/third_party
    ${CMAKE_SOURCE_DIR}/third_party/whisper.cpp
)

target_compile_options(skejy_core PRIVATE -Wall -Wextra -Wpedantic -fpermissive -O3 -march=native)

# Microphone  => miniaudio
# Transcriber => whisper
target_link_libraries(skejy_core PUBLIC miniaudio whisper Threads::Threads)

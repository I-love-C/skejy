file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS "app/*.cpp")
file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS "ui/*.cpp")

add_executable(skejy WIN32
  Main.cpp
  ${APP_SOURCES}
  ${UI_SOURCES}
)

target_compile_options(skejy PRIVATE -Wall -Wextra -Wpedantic -fpermissive -O3 -march=native)

if(WIN32)
    target_link_libraries(skejy PRIVATE skejy_core fltk::fltk ws2_32 comctl32 gdiplus ole32 uuid)
    target_link_options(skejy PRIVATE -static-libgcc -static-libstdc++ -static -s)
else()
    target_link_libraries(skejy PRIVATE skejy_core fltk::fltk)
    target_link_options(skejy PRIVATE -s)

    # find_program(UPX_EXECUTABLE upx) # optional, it is for compression
    # if(UPX_EXECUTABLE)
    #     add_custom_command(TARGET skejy POST_BUILD COMMAND ${UPX_EXECUTABLE} --best --lzma $<TARGET_FILE:skejy>)
    # endif()
endif()

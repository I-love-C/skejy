enable_testing()
file(GLOB_RECURSE TESTS CONFIGURE_DEPENDS "*.cpp")

add_executable(skejy_tests ${TESTS})
target_include_directories(skejy_tests PRIVATE ${CMAKE_SOURCE_DIR}/src)

target_compile_options(skejy_tests PRIVATE -O3 -march=native)
target_link_libraries(skejy_tests PRIVATE skejy_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(skejy_tests)

add_custom_command(
    TARGET skejy_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:skejy_tests>/assets
)

set(This OrderbookTests)

file(GLOB_RECURSE TestSources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(${This} ${TestSources})

target_link_libraries(${This} PRIVATE
    GTest::gtest_main
    spdlog::spdlog
    OrderbookCore
    project_build_options
)

include(GoogleTest)
gtest_discover_tests(${This})
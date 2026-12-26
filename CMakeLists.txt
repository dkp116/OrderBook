
cmake_minimum_required(VERSION 3.20)

project(Orderbook LANGUAGES CXX)

include("${CMAKE_SOURCE_DIR}/CompileOptions.cmake")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependencies
find_package(spdlog CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)

# Core source files (exclude main.cpp)
file(GLOB_RECURSE CoreSources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

list(FILTER CoreSources EXCLUDE REGEX ".*/main\\.cpp$")

# Core library
add_library(OrderbookCore ${CoreSources})

target_include_directories(OrderbookCore PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(OrderbookCore
    PRIVATE spdlog::spdlog
)

# Main application
add_executable(Orderbook
    src/main.cpp
)

target_link_libraries(Orderbook PRIVATE
    OrderbookCore
    project_build_options
)

# Tests
enable_testing()
add_subdirectory(tests)

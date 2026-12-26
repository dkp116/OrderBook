
# ============================================================
# CompilerOptions.cmake
# Compiler warnings, sanitizers and static analysis
# ============================================================

include_guard(GLOBAL)

# ------------------------------------------------------------
# Options
# ------------------------------------------------------------

option(ENABLE_ASAN "Address Sanitizer" OFF)
option(ENABLE_TSAN "Thread Sanitizer" OFF)
option(ENABLE_UBSAN "Undefined Behaviour Sanitizer" OFF)
option(ENABLE_LSAN "Leak Sanitizer" OFF)

option(ENABLE_STRICT_WARNINGS "Enable strict warnings" ON)
option(ENABLE_WERROR "Treat warnings as errors" OFF)

option(ENABLE_CLANG_TIDY "Enable clang-tidy" OFF)

# ------------------------------------------------------------
# Detect compiler
# ------------------------------------------------------------

message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Compiler version: ${CMAKE_CXX_COMPILER_VERSION}")

set(IS_GNU_CLANG FALSE)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    set(IS_GNU_CLANG TRUE)
endif()

# ------------------------------------------------------------
# Validate sanitizer combinations
# ------------------------------------------------------------

if(ENABLE_ASAN AND ENABLE_TSAN)
    message(FATAL_ERROR "ASan and TSan cannot be combined")
endif()

if(ENABLE_ASAN AND ENABLE_LSAN)
    message(FATAL_ERROR
        "ASan already incorporates LeakSanitizer on supported Linux systems. "
        "Disable ENABLE_LSAN.")
endif()

if(ENABLE_ASAN OR ENABLE_TSAN OR ENABLE_UBSAN OR ENABLE_LSAN)

    if(NOT IS_GNU_CLANG)
        message(FATAL_ERROR
            "Requested sanitizer configuration requires GCC or Clang")
    endif()

endif()

# ------------------------------------------------------------
# Create shared build options target
# ------------------------------------------------------------

add_library(project_build_options INTERFACE)

# ------------------------------------------------------------
# Sanitizers
# ------------------------------------------------------------

set(SANITIZER_FLAGS "")

if(ENABLE_ASAN)
    list(APPEND SANITIZER_FLAGS address)
endif()

if(ENABLE_TSAN)
    list(APPEND SANITIZER_FLAGS thread)
endif()

if(ENABLE_UBSAN)
    list(APPEND SANITIZER_FLAGS undefined)
endif()

if(ENABLE_LSAN)
    list(APPEND SANITIZER_FLAGS leak)
endif()

if(SANITIZER_FLAGS)

    if(IS_GNU_CLANG)

        list(JOIN SANITIZER_FLAGS "," SANITIZER_FLAGS_JOINED)

        target_compile_options(project_build_options INTERFACE
            -fsanitize=${SANITIZER_FLAGS_JOINED}
            -fno-omit-frame-pointer
        )

        target_link_options(project_build_options INTERFACE
            -fsanitize=${SANITIZER_FLAGS_JOINED}
        )

    endif()

endif()

# ------------------------------------------------------------
# Strict compiler warnings
# ------------------------------------------------------------

if(ENABLE_STRICT_WARNINGS)

    if(IS_GNU_CLANG)

        target_compile_options(project_build_options INTERFACE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
            -Wnon-virtual-dtor
            -Wold-style-cast
            -Woverloaded-virtual
            -Wnull-dereference
            -Wdouble-promotion
        )

    elseif(MSVC)

        target_compile_options(project_build_options INTERFACE
            /W4
            /permissive-
        )

    endif()

endif()

# ------------------------------------------------------------
# Warnings as errors
# ------------------------------------------------------------

if(ENABLE_WERROR)

    if(IS_GNU_CLANG)

        target_compile_options(project_build_options INTERFACE
            -Werror
        )

    elseif(MSVC)

        target_compile_options(project_build_options INTERFACE
            /WX
        )

    endif()

endif()

# ------------------------------------------------------------
# MSVC AddressSanitizer
# ------------------------------------------------------------

if(ENABLE_ASAN AND MSVC)

    target_compile_options(project_build_options INTERFACE
        /fsanitize=address
    )

    target_link_options(project_build_options INTERFACE
        /INCREMENTAL:NO
    )

endif()

# ------------------------------------------------------------
# Clang-Tidy
# ------------------------------------------------------------

if(ENABLE_CLANG_TIDY)

    find_program(CLANG_TIDY_EXE
        NAMES clang-tidy
        REQUIRED
    )

    set(CMAKE_CXX_CLANG_TIDY
        "${CLANG_TIDY_EXE}"
        CACHE STRING "Clang-Tidy executable"
        FORCE
    )

endif()

# ------------------------------------------------------------
# Configuration summary
# ------------------------------------------------------------

message(STATUS "========================================")
message(STATUS "       COMPILER CONFIGURATION")
message(STATUS "========================================")

message(STATUS "ASan:             ${ENABLE_ASAN}")
message(STATUS "TSan:             ${ENABLE_TSAN}")
message(STATUS "UBSan:            ${ENABLE_UBSAN}")
message(STATUS "LSan:             ${ENABLE_LSAN}")

message(STATUS "Strict warnings:  ${ENABLE_STRICT_WARNINGS}")
message(STATUS "Warnings as errors: ${ENABLE_WERROR}")

message(STATUS "Clang-Tidy:       ${ENABLE_CLANG_TIDY}")

message(STATUS "========================================")

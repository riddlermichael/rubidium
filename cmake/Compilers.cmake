include_guard(GLOBAL)

set(COMPILER_CLANG OFF)
set(COMPILER_CLANG_GNU OFF)
set(COMPILER_CLANG_MSVC OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang$")
    set(COMPILER_CLANG ON)
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        set(COMPILER_CLANG_MSVC ON)
    elseif(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
        set(COMPILER_CLANG_GNU ON)
    endif()
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(COMPILER_GCC ON)
else()
    set(COMPILER_GCC OFF)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(COMPILER_MSVC ON)
else()
    set(COMPILER_MSVC OFF)
endif()

if(COMPILER_MSVC OR COMPILER_CLANG_MSVC)
    set(COMPILER_MSVC_LIKE ON)
else()
    set(COMPILER_MSVC_LIKE OFF)
endif()

option(USE_TIDY "Run clang-tidy along with build")
option(USE_CLAZY "Enable clazy checks in clang-tidy")

if(USE_CLAZY)
    if(NOT USE_TIDY)
        message(FATAL_ERROR "USE_CLAZY requires USE_TIDY=ON")
    endif()
    if(NOT LINUX)
        message(FATAL_ERROR "USE_CLAZY is supported only on Linux")
    endif()
endif()

if(NOT USE_TIDY)
    return()
endif()

find_program(CLANG_TIDY_EXE NAMES clang-tidy HINTS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin REQUIRED)
set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")

if(NOT USE_CLAZY)
    return()
endif()

find_library(CLAZY_PLUGIN_LIB NAMES ClazyClangTidy.so ClazyPlugin.so ClazyClangTidy HINTS /usr/local/lib)

set(CLAZY_PLUGIN_PATH "${CLAZY_PLUGIN_LIB}")
if(NOT CLAZY_PLUGIN_PATH)
    set(CLAZY_PLUGIN_PATH "ClazyClangTidy")
endif()

execute_process(
    COMMAND "${CLANG_TIDY_EXE}" "--load=${CLAZY_PLUGIN_PATH}" "--checks=-*,clazy-*" "--list-checks"
    OUTPUT_VARIABLE CLAZY_CHECKS_OUT
    ERROR_VARIABLE RUN_TIDY_ERROR
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE RUN_TIDY_RESULT
)

if(NOT RUN_TIDY_RESULT EQUAL 0 OR RUN_TIDY_ERROR)
    message(FATAL_ERROR "Failed to load clazy plugin '${CLAZY_PLUGIN_PATH}':\n${RUN_TIDY_ERROR}")
endif()

if(NOT CLAZY_CHECKS_OUT MATCHES "clazy-")
    message(FATAL_ERROR "Plugin '${CLAZY_PLUGIN_PATH}' loaded, but no 'clazy-*' checks were registered")
endif()

list(APPEND CMAKE_CXX_CLANG_TIDY "--load=${CLAZY_PLUGIN_PATH}")

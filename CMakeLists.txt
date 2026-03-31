cmake_minimum_required(VERSION 3.10)
project(trie_filter C)

# ── Find PHP ──
find_program(PHP_CONFIG php-config)
if(NOT PHP_CONFIG)
    message(FATAL_ERROR "php-config not found. Please ensure PHP is installed and php-config is in PATH.")
endif()

execute_process(
    COMMAND ${PHP_CONFIG} --includes
    OUTPUT_VARIABLE PHP_INCLUDE_FLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
execute_process(
    COMMAND ${PHP_CONFIG} --extension-dir
    OUTPUT_VARIABLE PHP_EXTENSION_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
execute_process(
    COMMAND ${PHP_CONFIG} --vernum
    OUTPUT_VARIABLE PHP_VERSION_NUMBER
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(PHP_VERSION_NUMBER LESS 80100)
    message(FATAL_ERROR "PHP >= 8.1 required, got PHP API version: ${PHP_VERSION_NUMBER}")
endif()

# Parse -I flags into directory list
string(REPLACE "-I" "" PHP_INCLUDE_DIRS_RAW "${PHP_INCLUDE_FLAGS}")
separate_arguments(PHP_INCLUDE_DIRS UNIX_COMMAND "${PHP_INCLUDE_DIRS_RAW}")

# ── Find libdatrie ──
find_path(LIBDATRIE_INCLUDE_DIR NAMES datrie/trie.h)
find_library(LIBDATRIE_LIBRARY NAMES datrie)

if(NOT LIBDATRIE_INCLUDE_DIR OR NOT LIBDATRIE_LIBRARY)
    message(FATAL_ERROR "libdatrie not found.\n  Install: apt install libdatrie-dev (Debian/Ubuntu)\n  or yum install libdatrie-devel (CentOS)")
endif()

message(STATUS "Found libdatrie: ${LIBDATRIE_LIBRARY}")

# ── Build shared library (PHP extension = .so) ──
add_library(trie_filter SHARED trie_filter.c)

target_compile_definitions(trie_filter PRIVATE COMPILE_DL_TRIE_FILTER)
target_include_directories(trie_filter PRIVATE ${PHP_INCLUDE_DIRS} ${LIBDATRIE_INCLUDE_DIR})
target_link_libraries(trie_filter PRIVATE ${LIBDATRIE_LIBRARY})

set_target_properties(trie_filter PROPERTIES
    PREFIX ""
    SUFFIX ".so"
)

# Install to PHP extension directory
install(TARGETS trie_filter DESTINATION ${PHP_EXTENSION_DIR})

message(STATUS "Build configuration:")
message(STATUS "  PHP includes: ${PHP_INCLUDE_DIRS}")
message(STATUS "  PHP extension dir: ${PHP_EXTENSION_DIR}")
message(STATUS "  libdatrie: ${LIBDATRIE_LIBRARY}")

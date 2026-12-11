cmake_minimum_required(VERSION 3.20)
project(live-wallpaper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

# create core library

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/render/*.cpp)
add_library(live-wallpaper-core STATIC ${SOURCES})
target_include_directories(live-wallpaper-core PRIVATE include)
target_compile_options(live-wallpaper-core PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

# Debug builds: catch memory errors and undefined behaviour at runtime.
if(CMAKE_BUILD_TYPE STREQUAL Debug)
    set(SANITIZERS -fsanitize=address,undefined -fno-sanitize-recover=all)
    target_compile_options(live-wallpaper-core PRIVATE -g3 -fno-omit-frame-pointer ${SANITIZERS})
    target_link_options(live-wallpaper-core PRIVATE ${SANITIZERS})
endif()

target_include_directories(live-wallpaper-core PRIVATE include)
target_compile_options(live-wallpaper-core PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

# create main executable and link core library
add_executable(live-wallpaper src/main.cpp)
target_link_libraries(live-wallpaper PRIVATE live-wallpaper-core)

# Testing: set up catch2 for running tests
# create test executable and link core library
if (BUILD_TESTING)
    include (FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/catch2
        GIT_TAG devel
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(unit_tests tests/test_main.cpp)

    # Catch2 can provide the main entry point automatically
    target_link_libraries(unit_tests PRIVATE live-wallpaper-core Catch2::Catch2WithMain)

    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
    include(Catch)
    catch_discover_tests(unit_tests)
endif()


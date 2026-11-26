cmake_minimum_required(VERSION 3.20)
project(live-wallpaper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every .cpp under src/ is compiled; CONFIGURE_DEPENDS picks up new files on the next build.
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(live-wallpaper ${SOURCES})
target_include_directories(live-wallpaper PRIVATE include)
target_compile_options(live-wallpaper PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

# Debug builds: catch memory errors and undefined behaviour at runtime.
if(CMAKE_BUILD_TYPE STREQUAL Debug)
    set(SANITIZERS -fsanitize=address,undefined -fno-sanitize-recover=all)
    target_compile_options(live-wallpaper PRIVATE -g3 -fno-omit-frame-pointer ${SANITIZERS})
    target_link_options(live-wallpaper PRIVATE ${SANITIZERS})
endif()

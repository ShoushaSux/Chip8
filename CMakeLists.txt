cmake_minimum_required(VERSION 3.16)
project(chip8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# --- SDL2 ---------------------------------------------------------------
# Use a system/vcpkg install if one exists (Fedora: SDL2-devel).
# Otherwise download and build SDL2 statically
find_package(SDL2 QUIET)

if(NOT SDL2_FOUND)
  message(STATUS "SDL2 not found on system, fetching it with FetchContent")
  include(FetchContent)
  set(SDL_SHARED OFF CACHE BOOL "" FORCE)
  set(SDL_STATIC ON  CACHE BOOL "" FORCE)
  set(SDL_TEST   OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-2.30.9
    GIT_SHALLOW    TRUE
  )
  FetchContent_MakeAvailable(SDL2)
endif()

if(TARGET SDL2::SDL2)
  set(CHIP8_SDL2_TARGET SDL2::SDL2)
else()
  set(CHIP8_SDL2_TARGET SDL2::SDL2-static)
endif()

# --- Executable ---------------------------------------------------------
add_executable(chip8
  src/main.cpp
  src/chip8.cpp
  src/platform.cpp
)

target_compile_options(chip8 PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra>
  $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

if(TARGET SDL2::SDL2main)
  target_link_libraries(chip8 PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(chip8 PRIVATE ${CHIP8_SDL2_TARGET})

# --- copy ROMs next to the binary --------------------------
add_custom_command(TARGET chip8 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/roms $<TARGET_FILE_DIR:chip8>/roms
)

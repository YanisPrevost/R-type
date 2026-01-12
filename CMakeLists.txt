##
## EPITECH PROJECT, 2024
## R-Type
## File description:
## CMakeLists.txt
##

cmake_minimum_required(VERSION 3.16)
project(RType VERSION 1.0.0 LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options de compilation
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

# Detect platform
if(WIN32)
    set(PLATFORM "Windows")
elseif(APPLE)
    set(PLATFORM "macOS")
elseif(UNIX)
    set(PLATFORM "Linux")
endif()

message(STATUS "Building for platform: ${PLATFORM}")

# SFML dependency for client (include audio since client links to it)
find_package(SFML 2.5 COMPONENTS graphics window system audio QUIET)

if(NOT SFML_FOUND)
    message(STATUS "SFML not found, downloading and building from source...")
    
    # On macOS, help CMake find Homebrew libraries
    if(APPLE)
        if(EXISTS "/opt/homebrew")
            list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")
            set(ENV{PKG_CONFIG_PATH} "/opt/homebrew/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
        endif()
        if(EXISTS "/usr/local")
            list(APPEND CMAKE_PREFIX_PATH "/usr/local")
        endif()
    endif()
    
    include(FetchContent)
    
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
    )
    
    # Configure SFML build options
    set(BUILD_SHARED_LIBS FALSE)
    # Enable audio for Windows as well
    set(SFML_BUILD_AUDIO TRUE)
    set(SFML_BUILD_NETWORK FALSE)
    # Disable FLAC on Windows MinGW due to incompatibility with newer MinGW versions
    if(WIN32 AND MINGW)
        set(SFML_USE_SYSTEM_DEPS FALSE)
        # We'll use Vorbis/Ogg instead of FLAC
    endif()
    
    FetchContent_MakeAvailable(SFML)
    
    message(STATUS "SFML successfully downloaded and configured")
endif()

# Server executable
add_subdirectory(Server)

# Client executable
add_subdirectory(Client)

# Print build information
message(STATUS "==============================================")
message(STATUS "R-Type Project Configuration")
message(STATUS "==============================================")
message(STATUS "Platform: ${PLATFORM}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "==============================================")

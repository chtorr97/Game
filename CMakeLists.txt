cmake_minimum_required(VERSION 3.16)
project(Game LANGUAGES CXX)

# Set C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable compile warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find SFML
# Try to find system SFML first, fallback to bundled version
find_package(SFML 2.5 COMPONENTS system window graphics audio network QUIET)

if(NOT SFML_FOUND)
    message(STATUS "System SFML not found, using bundled SFML-2.3.2")
    set(SFML_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SFML-2.3.2")
    set(SFML_INCLUDE_DIR "${SFML_DIR}/include")
    set(SFML_LIBRARY_DIR "${SFML_DIR}/lib")

    # Create imported targets for bundled SFML
    add_library(sfml-system SHARED IMPORTED)
    add_library(sfml-window SHARED IMPORTED)
    add_library(sfml-graphics SHARED IMPORTED)
    add_library(sfml-audio SHARED IMPORTED)
    add_library(sfml-network SHARED IMPORTED)

    if(WIN32)
        if(CMAKE_BUILD_TYPE STREQUAL "Debug")
            set_target_properties(sfml-system PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-system-d.lib")
            set_target_properties(sfml-window PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-window-d.lib")
            set_target_properties(sfml-graphics PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-graphics-d.lib")
            set_target_properties(sfml-audio PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-audio-d.lib")
            set_target_properties(sfml-network PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-network-d.lib")
        else()
            set_target_properties(sfml-system PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-system.lib")
            set_target_properties(sfml-window PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-window.lib")
            set_target_properties(sfml-graphics PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-graphics.lib")
            set_target_properties(sfml-audio PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-audio.lib")
            set_target_properties(sfml-network PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/sfml-network.lib")
        endif()
    else()
        # For Linux/Mac, link against .so/.dylib
        set_target_properties(sfml-system PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/libsfml-system.so")
        set_target_properties(sfml-window PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/libsfml-window.so")
        set_target_properties(sfml-graphics PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/libsfml-graphics.so")
        set_target_properties(sfml-audio PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/libsfml-audio.so")
        set_target_properties(sfml-network PROPERTIES IMPORTED_LOCATION "${SFML_LIBRARY_DIR}/libsfml-network.so")
    endif()

    foreach(lib sfml-system sfml-window sfml-graphics sfml-audio sfml-network)
        set_target_properties(${lib} PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${SFML_INCLUDE_DIR}"
        )
    endforeach()
endif()

# Add the Game subdirectory
add_subdirectory(Game)

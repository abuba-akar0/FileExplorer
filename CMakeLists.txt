cmake_minimum_required(VERSION 3.16)
project(FileExplorer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── SFML 2.6.1 GCC/MinGW build (GCC 13.1.0 64-bit) ─────────────────────────
# Full SFML root (headers + .a libs)
set(SFML_ROOT "D:/Libraries/Libraries/SFML-2.6.1-mingw")
# Use DLLs from the project lib folder
set(SFML_DLL_DIR "${CMAKE_CURRENT_LIST_DIR}/lib")

find_package(Threads REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/FileSearchEngine.cpp
    src/TaskDispatcher.cpp
    src/ThreadPool.cpp
    src/ResultAggregator.cpp
    src/GUIManager.cpp
)

# Create executable
add_executable(file_explorer ${SOURCES})

# Ensure runtime output directory exists and include SFML DLLs
set_target_properties(file_explorer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
add_custom_command(TARGET file_explorer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${SFML_DLL_DIR}"
            "$<TARGET_FILE_DIR:file_explorer>"
)

# Include directories (explicit for IDE indexing)
set(PROJECT_INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/include")
include_directories("${PROJECT_INCLUDE_DIR}")

target_include_directories(file_explorer PRIVATE
    "${PROJECT_INCLUDE_DIR}"
    "${SFML_ROOT}/include"
)

# Link against MinGW SFML (.a import libraries — GCC-compatible)
target_link_libraries(file_explorer PRIVATE
    "${SFML_ROOT}/lib/libsfml-graphics.a"
    "${SFML_ROOT}/lib/libsfml-window.a"
    "${SFML_ROOT}/lib/libsfml-system.a"
    Threads::Threads
)

if (WIN32)
    target_link_libraries(file_explorer PRIVATE shell32 ole32)
endif()

# Compile options
target_compile_options(file_explorer PRIVATE -Wall -Wextra -O2)

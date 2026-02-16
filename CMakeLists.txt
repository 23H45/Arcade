cmake_minimum_required(VERSION 3.10)
project(arcade CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-gnu-unique")
endif()

set(CMAKE_SHARED_LIBRARY_SUFFIX ".so")
set(LIBRARY_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/lib)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR})

# ─── CORE ───────────────────────────────────────────────
add_executable(arcade
    src/core/main.cpp
    src/core/Core.cpp
    src/core/DLLoader.cpp
)
target_include_directories(arcade PRIVATE include/)
target_link_libraries(arcade dl)

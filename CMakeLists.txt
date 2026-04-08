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
    src/core/Scoreboard.cpp
)
target_include_directories(arcade PRIVATE include/)
target_link_libraries(arcade dl)

# ─── GRAPHICAL LIBRARIES ────────────────────────────────
find_package(Curses REQUIRED)
add_library(arcade_ncurses SHARED
    src/graphicals/ncurses/NcursesDisplay.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_ncurses PRIVATE include/ ${CURSES_INCLUDE_DIR})
target_link_libraries(arcade_ncurses ${CURSES_LIBRARIES})
target_compile_definitions(arcade_ncurses PRIVATE
    ARCADE_ENTRY_KIND_GRAPHICAL
    ARCADE_ENTRY_CLASS=arcade::NcursesDisplay
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/graphicals/NcursesDisplay.hpp\"
)
set_target_properties(arcade_ncurses PROPERTIES PREFIX "")

add_library(arcade_sdl2 SHARED
    src/graphicals/sdl2/SDL2Display.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_sdl2 PRIVATE include/ /opt/homebrew/include /opt/homebrew/include/SDL2)
target_link_libraries(arcade_sdl2 -L/opt/homebrew/lib -lSDL2 -lSDL2_ttf)
target_compile_definitions(arcade_sdl2 PRIVATE
    ARCADE_ENTRY_KIND_GRAPHICAL
    ARCADE_ENTRY_CLASS=arcade::SDL2Display
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/graphicals/SDL2Display.hpp\"
)
set_target_properties(arcade_sdl2 PROPERTIES PREFIX "")

find_package(SFML COMPONENTS Graphics Window System Audio QUIET)
if (SFML_FOUND AND TARGET SFML::Graphics AND TARGET SFML::Window AND TARGET SFML::System)
    add_library(arcade_sfml SHARED
        src/graphicals/sfml/SFMLDisplay.cpp
        src/common/PluginEntry.cpp
    )
    target_include_directories(arcade_sfml PRIVATE include/)
    target_link_libraries(arcade_sfml SFML::Graphics SFML::Window SFML::System SFML::Audio)
    target_compile_definitions(arcade_sfml PRIVATE
        ARCADE_ENTRY_KIND_GRAPHICAL
        ARCADE_ENTRY_CLASS=arcade::SFMLDisplay
        ARCADE_ENTRY_CLASS_HEADER=\"arcade/graphicals/SFMLDisplay.hpp\"
    )
    set_target_properties(arcade_sfml PROPERTIES PREFIX "")
endif()

# ─── GAME LIBRARIES ─────────────────────────────────────
add_library(arcade_menu SHARED
    src/games/menu/Menu.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_menu PRIVATE include/)
target_compile_definitions(arcade_menu PRIVATE
    ARCADE_ENTRY_KIND_GAME
    ARCADE_ENTRY_CLASS=arcade::Menu
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/games/Menu.hpp\"
)
set_target_properties(arcade_menu PROPERTIES PREFIX "")

add_library(arcade_snake SHARED
    src/games/snake/Snake.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_snake PRIVATE include/)
target_compile_definitions(arcade_snake PRIVATE
    ARCADE_ENTRY_KIND_GAME
    ARCADE_ENTRY_CLASS=arcade::Snake
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/games/Snake.hpp\"
)
set_target_properties(arcade_snake PROPERTIES PREFIX "")

add_library(arcade_pacman SHARED
    src/games/pacman/Pacman.cpp
    src/common/PluginEntry.cpp
)
target_include_directories(arcade_pacman PRIVATE include/)
target_compile_definitions(arcade_pacman PRIVATE
    ARCADE_ENTRY_KIND_GAME
    ARCADE_ENTRY_CLASS=arcade::Pacman
    ARCADE_ENTRY_CLASS_HEADER=\"arcade/games/Pacman.hpp\"
)
set_target_properties(arcade_pacman PROPERTIES PREFIX "")

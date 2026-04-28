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

# ─── PLUGIN HELPER ──────────────────────────────────────
# kind = GAME | GRAPHICAL
function(arcade_plugin target kind class header)
    target_sources(${target} PRIVATE src/common/PluginEntry.cpp)
    target_include_directories(${target} PRIVATE include/)
    target_compile_definitions(${target} PRIVATE
        ARCADE_ENTRY_KIND_${kind}
        ARCADE_ENTRY_CLASS=${class}
        ARCADE_ENTRY_CLASS_HEADER="${header}"
    )
    set_target_properties(${target} PROPERTIES PREFIX "")
endfunction()

# ─── GRAPHICAL LIBRARIES ────────────────────────────────
find_package(Curses REQUIRED)
add_library(arcade_ncurses SHARED src/graphicals/ncurses/NcursesDisplay.cpp)
target_include_directories(arcade_ncurses PRIVATE ${CURSES_INCLUDE_DIR})
target_link_libraries(arcade_ncurses ${CURSES_LIBRARIES})
arcade_plugin(arcade_ncurses GRAPHICAL arcade::NcursesDisplay
    "arcade/graphicals/NcursesDisplay.hpp")

add_library(arcade_sdl2 SHARED src/graphicals/sdl2/SDL2Display.cpp)
target_include_directories(arcade_sdl2 PRIVATE /opt/homebrew/include /opt/homebrew/include/SDL2)
target_link_libraries(arcade_sdl2 -L/opt/homebrew/lib -lSDL2 -lSDL2_ttf)
arcade_plugin(arcade_sdl2 GRAPHICAL arcade::SDL2Display
    "arcade/graphicals/SDL2Display.hpp")

find_package(SFML COMPONENTS Graphics Window System QUIET)
if (SFML_FOUND AND TARGET SFML::Graphics AND TARGET SFML::Window AND TARGET SFML::System)
    add_library(arcade_sfml SHARED src/graphicals/sfml/SFMLDisplay.cpp)
    target_link_libraries(arcade_sfml SFML::Graphics SFML::Window SFML::System)
    find_package(SFML COMPONENTS Audio QUIET)
    if (TARGET SFML::Audio)
        target_link_libraries(arcade_sfml SFML::Audio)
        target_compile_definitions(arcade_sfml PRIVATE ARCADE_HAS_SFML_AUDIO=1)
    else()
        target_compile_definitions(arcade_sfml PRIVATE ARCADE_HAS_SFML_AUDIO=0)
    endif()
    arcade_plugin(arcade_sfml GRAPHICAL arcade::SFMLDisplay
        "arcade/graphicals/SFMLDisplay.hpp")
else()
    # SFML unavailable: build a stub so the moulinette still has arcade_sfml.so
    add_library(arcade_sfml SHARED src/graphicals/sfml/SFMLStubDisplay.cpp)
    arcade_plugin(arcade_sfml GRAPHICAL arcade::SFMLStubDisplay
        "arcade/graphicals/SFMLStubDisplay.hpp")
endif()

# ─── GAME LIBRARIES ─────────────────────────────────────
add_library(arcade_menu SHARED src/games/menu/Menu.cpp)
arcade_plugin(arcade_menu GAME arcade::Menu "arcade/games/Menu.hpp")

add_library(arcade_snake SHARED src/games/snake/Snake.cpp)
arcade_plugin(arcade_snake GAME arcade::Snake "arcade/games/Snake.hpp")

add_library(arcade_pacman SHARED src/games/pacman/Pacman.cpp)
arcade_plugin(arcade_pacman GAME arcade::Pacman "arcade/games/Pacman.hpp")

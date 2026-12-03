cmake_minimum_required(VERSION 3.11)

project(RockPaperScissors)

# Require modern C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#### Setup Directories ####

set(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_DIRECTORY}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # do not remove...

foreach(CONFIG ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER "${CONFIG}" CONFIG_UPPER)

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER}
        "${OUTPUT_DIRECTORY}/${CONFIG}"
    )
endforeach()

#### Add External Dependencies ####

# SFML
add_subdirectory("lib/SFML")
set(SFML_INCS "${PROJECT_SOURCE_DIR}/lib/SFML/include")

# Box2D
set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries" FORCE)
add_subdirectory("lib/box2d")
set(B2D_INCS "${PROJECT_SOURCE_DIR}/lib/box2d/include")

# Engine

add_library(engine STATIC
    lib/engine/game_system.cpp
    lib/engine/renderer.cpp
    lib/engine/ecm.cpp
    lib/engine/graphics_cmps.cpp
    lib/engine/physics.cpp
    lib/engine/camera.cpp
    src/game/map.cpp
    lib/engine/helper.cpp
)

target_include_directories(engine
    PUBLIC
        lib/engine
        ${SFML_INCS}
        ${B2D_INCS}
)

target_link_libraries(engine
    PUBLIC
        sfml-graphics
        box2d
)

#### Executable ####

add_executable(RockPaperScissors WIN32
    src/main.cpp
    src/game/scenes.cpp
    src/game/ctrl_cmps.cpp
    src/game/physics_cmps.cpp
    src/game/entities.cpp
    src/game/hud.cpp
)

target_include_directories(RockPaperScissors
    PRIVATE
        ${SFML_INCS}
        lib/engine
)

target_link_libraries(RockPaperScissors
    sfml-graphics
    engine
)

if (WIN32)
    target_link_libraries(RockPaperScissors sfml-main)
endif()

set_target_properties(RockPaperScissors
    PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/$(Configuration)"
)

# Copy Resources

add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/resources"
        "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources"
)

add_dependencies(RockPaperScissors copy_resources)

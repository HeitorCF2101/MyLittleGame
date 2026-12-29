cmake_minimum_required(VERSION 4.1.0)

project(MyGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(GAME_SOURCES
	${PROJECT_SOURCE_DIR}/main.cpp

    ${PROJECT_SOURCE_DIR}/src/types/actions/action.cpp
    ${PROJECT_SOURCE_DIR}/src/types/actions/attack.cpp
    ${PROJECT_SOURCE_DIR}/src/types/actions/heal.cpp
    ${PROJECT_SOURCE_DIR}/src/types/character.cpp

    ${PROJECT_SOURCE_DIR}/src/core/game.cpp
    ${PROJECT_SOURCE_DIR}/src/core/file_handler.cpp
)

set(GAME_HEADERS
    ${PROJECT_SOURCE_DIR}/include/core/game.hpp
    ${PROJECT_SOURCE_DIR}/include/core/file_handler.hpp

    ${PROJECT_SOURCE_DIR}/include/types/actions/action.hpp
	${PROJECT_SOURCE_DIR}/include/types/actions/attack.hpp
    ${PROJECT_SOURCE_DIR}/include/types/actions/heal.hpp
	${PROJECT_SOURCE_DIR}/include/types/character.hpp
)

add_executable(MyGame 
    ${GAME_SOURCES}
    ${GAME_HEADERS}
)

target_include_directories(MyGame PRIVATE 
    ${PROJECT_SOURCE_DIR}/include
)

add_custom_command(
    TARGET MyGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/data $<TARGET_FILE_DIR:MyGame>/data
)

cmake_minimum_required(VERSION 3.14)
project(
    video1
    VERSION 0.0.0
    DESCRIPTION "snake Qt"
    LANGUAGES CXX
)

set(CMAKE_BUILD_TYPE Debug)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LINK_FLAGS "-mwindows -mconsole -Wl,-subsystem,console")

set(sources
    src/game.h
    src/main.cpp
    src/game.cpp
)

find_package(Qt5 COMPONENTS Core REQUIRED)
find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(snake WIN32 ${sources})

target_link_libraries(snake PRIVATE Qt5::Core Qt5::Widgets ${LINK_FLAGS})

set_property(TARGET snake PROPERTY WIN32_EXECUTABLE true)
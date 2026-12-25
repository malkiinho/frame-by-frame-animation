cmake_minimum_required(VERSION 3.22...3.24)
project(Projekt27 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Biblioteki dołączamy do programu przy kompilacji.
set(BUILD_SHARED_LIBS OFF)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set(SFML_USE_STATIC_STD_LIBS ON)
endif()

include(cmake/Biblioteki.cmake)

add_executable(Projekt27 WIN32
    src/main.cpp
    src/Editor.cpp
    src/Shapes.cpp
    src/Canvas.cpp
    src/AnimationIO.cpp
    src/Interface.cpp
)

target_include_directories(Projekt27 PRIVATE include)
target_link_libraries(Projekt27 PRIVATE SFML::Graphics ImGui-SFML::ImGui-SFML ImGuiFileDialog)
if(WIN32)
    target_link_libraries(Projekt27 PRIVATE SFML::Main)
endif()
if(MSVC)
    target_compile_options(Projekt27 PRIVATE /utf-8 /W4 /MP)
else()
    target_compile_options(Projekt27 PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Program szuka czcionki obok pliku wykonywalnego.
add_custom_command(TARGET Projekt27 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FONT_DIR}/Roboto-Light.ttf" "${FONT_DIR}/Roboto-LICENSE.txt"
        "$<TARGET_FILE_DIR:Projekt27>"
    VERBATIM
)

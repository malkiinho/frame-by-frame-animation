include(FetchContent)

# Używamy tylko grafiki, okna i modułu systemowego.
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
set(SFML_USE_SYSTEM_DEPS OFF)

# SFML samo dodaje FreeType. Tutaj podajemy mu gotowy adres archiwum.
FetchContent_Declare(freetype
    URL https://codeload.github.com/freetype/freetype/zip/refs/tags/VER-2-13-2
    URL_HASH SHA256=f7de808a11f00c537a214b0f19d62eea91adef569b871aa8b419bd93605e4e25
    PATCH_COMMAND ${CMAKE_COMMAND} "-DFREETYPE_DIR=<SOURCE_DIR>"
                  -P "${FETCHCONTENT_BASE_DIR}/sfml-src/tools/freetype/PatchFreetype.cmake"
)
FetchContent_Declare(sfml
    URL https://codeload.github.com/SFML/SFML/zip/refs/tags/3.0.2
    URL_HASH SHA256=3c8467414cf634c32419973b22faefcb8b30002f908b77fb658692e9a580a907
)

FetchContent_MakeAvailable(sfml)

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
FetchContent_Declare(imgui
    URL https://codeload.github.com/ocornut/imgui/zip/refs/tags/v1.91.9b
    URL_HASH SHA256=fd37507c8476a6d14cc7c4b352401f31bcbd0f0d995d35390811e968c466f46e
)
FetchContent_Declare(imgui_sfml
    URL https://codeload.github.com/SFML/imgui-sfml/zip/refs/tags/v3.0
    URL_HASH SHA256=000d37c5a2cf6b4cf64fc65183af70cbe1b0f798c0598d2bc0acbad09d69286f
)
FetchContent_Declare(dialog
    URL https://codeload.github.com/aiekick/ImGuiFileDialog/zip/refs/tags/v0.6.7
    URL_HASH SHA256=939fa922162a490353f17b4bc15e59110fc9ea81c123acc29c6e5f3c8f1bbc7c
)

FetchContent_MakeAvailable(sfml imgui)

# ImGui-SFML ma użyć SFML i ImGui pobranych wyżej.
set(IMGUI_DIR "${imgui_SOURCE_DIR}")
set(IMGUI_SFML_FIND_SFML OFF)
FetchContent_MakeAvailable(imgui_sfml dialog)
target_link_libraries(ImGuiFileDialog PUBLIC ImGui-SFML::ImGui-SFML)

# Jeśli plik ma już dobrą sumę kontrolną, CMake nie pobiera go ponownie.
set(FONT_DIR "${FETCHCONTENT_BASE_DIR}/roboto")
set(ROBOTO_URL "https://raw.githubusercontent.com/googlefonts/roboto/38062f4b4a0be4346d07a928408da21602545e9e")
file(MAKE_DIRECTORY "${FONT_DIR}")
file(DOWNLOAD "${ROBOTO_URL}/src/hinted/Roboto-Light.ttf" "${FONT_DIR}/Roboto-Light.ttf"
    EXPECTED_HASH SHA256=028f843b1990ba46e2a1c4ef1b82729c4da9a946b0d9d8dbf59e623d1095e454
    TLS_VERIFY ON)
file(DOWNLOAD "${ROBOTO_URL}/LICENSE" "${FONT_DIR}/Roboto-LICENSE.txt"
    EXPECTED_HASH SHA256=c71d239df91726fc519c6eb72d318ec65820627232b2f796219e87dcf35d0ab4
    TLS_VERIFY ON)

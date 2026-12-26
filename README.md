# Projekt 27 – animacje poklatkowe

## Uruchamianie w VS Code

Otwórz folder `IUiBG` w VS Code w trybie WSL (Ubuntu 22.04). W tym folderze jest konfiguracja `.vscode`.

- **F5** buduje program i uruchamia go z debugerem GDB.
- **Ctrl+F5** uruchamia program bez debugowania.
- **Ctrl+Shift+B** tylko buduje projekt.

Przy pierwszej konfiguracji potrzebny jest internet. CMake pobiera SFML 3.0.2, FreeType 2.13.2, Dear ImGui 1.91.9b, ImGui-SFML 3.0, ImGuiFileDialog 0.6.7 i czcionkę Roboto Light. Wersje i adresy są w `PROJEKT/cmake/Biblioteki.cmake`. Pobrane pliki trafiają do `build/_deps`.

## Uruchamianie w terminalu WSL

W folderze `IUiBG` wykonaj kolejno

```bash
cmake -S PROJEKT -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target Projekt27 --parallel 6
./build/Projekt27
```

Projekt używa C++17 i CMake od wersji 3.22. Na Ubuntu wymaga też Make, kompilatora GCC, bibliotek systemowych X11, OpenGL i udev oraz środowiska graficznego, np. WSLg.

## Jak rysować

1. W menu **File → Open background** wybierz obraz PNG, JPG lub BMP. Możesz też zacząć od pustej kartki.
2. Przy łamanej i krzywej klikaj lewym przyciskiem myszy. Zakończ prawym przyciskiem albo klawiszem **Enter**. Pozostałe figury narysujesz, przeciągając mysz.
3. **Esc** anuluje rysowanie. **Ctrl+Z** cofa ostatni punkt lub figurę.
4. **Next frame** przechodzi dalej. Na końcu dodaje klatkę i szuka kolejnego obrazu, np. po `kadr007.png` szuka `kadr008.png`. Jeśli go nie znajdzie, używa tego samego tła.
5. Ustaw **FPS** i kliknij **Play**. Do zapisu i odczytu służą **File → Save animation** i **File → Open animation**.

Animacja jest zapisywana jako tekst w pliku `.txt` lub `.anim`. Plik zawiera ścieżki do obrazów tła. Przy przenoszeniu animacji zachowaj układ folderów z obrazami.

## Podział kodu

Nagłówki są w `PROJEKT/include`, a pliki źródłowe w `PROJEKT/src`.

| Plik | Za co odpowiada |
| --- | --- |
| `main.cpp` | Okno, klawiatura, mysz i pętla programu |
| `Model.hpp` | Dane figur, klatek i animacji |
| `Editor.cpp` | Rysowanie myszą, cofanie, zmiana klatek i odtwarzanie |
| `Shapes.cpp` | Obliczanie punktów figur i ich rysowanie |
| `Canvas.cpp` | Płótno, tło i podgląd poprzedniej klatki |
| `AnimationIO.cpp` | Zapis, odczyt i numeracja obrazów |
| `Interface.cpp` | Menu, przyciski i okna wyboru plików |

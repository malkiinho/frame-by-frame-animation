# Animacje poklatkowe

Edytor do rysowania animacji wektorowych klatka po klatce. Możesz zacząć od pustego płótna albo wczytać serię obrazów i odrysować ruch postaci. Półprzezroczysty podgląd poprzedniej klatki pomaga ustawić kolejny rysunek.

## Jak działa edytor

[![Podgląd edytora. Rysowanie słońca, porównanie dwóch klatek i odtwarzanie animacji Koi](docs/preview.gif)](docs/preview.mp4)

[Obejrzyj film w pełnej rozdzielczości (MP4, 26 s)](https://raw.githubusercontent.com/malkiinho/frame-by-frame-animation/main/docs/preview.mp4)

Żeby obejrzeć przykład w edytorze, wybierz **File → Open animation**, otwórz [`PROJEKT/Koi.anim`](PROJEKT/Koi.anim) i kliknij **Play**. Animacja ma 1000 klatek i trwa 40 sekund przy 25 FPS. Pierwsze wczytanie może potrwać kilka sekund.

## Budowanie projektu

Potrzebujesz kompilatora z obsługą C++17, CMake i dostępu do internetu przy pierwszej konfiguracji. CMake pobiera SFML, FreeType, Dear ImGui, ImGui-SFML, ImGuiFileDialog i czcionkę Roboto Light. Wersje i adresy znajdziesz w [Biblioteki.cmake](PROJEKT/cmake/Biblioteki.cmake).

Pobierz projekt i przejdź do katalogu głównego repozytorium.

```bash
git clone https://github.com/malkiinho/frame-by-frame-animation.git
cd frame-by-frame-animation
```

### Windows

Zainstaluj Visual Studio lub Build Tools z pakietem **Desktop development with C++** oraz CMake w wersji co najmniej 3.24. Jeśli korzystasz z CMake dołączonego do Visual Studio, otwórz **Developer PowerShell**. Dla generatora Visual Studio wykonaj poniższe polecenia.

```powershell
cmake -S PROJEKT -B build -A x64
cmake --build build --config Release --target Projekt27 --parallel
.\build\Release\Projekt27.exe
```

### Linux i macOS

Potrzebujesz CMake 3.22 lub nowszego, kompilatora GCC lub Clang i narzędzia Make.

**Ubuntu i Debian** wymagają bibliotek systemowych X11, OpenGL i udev. Zainstalujesz je razem z narzędziami do kompilacji.

```bash
sudo apt update
sudo apt install build-essential cmake libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev
```

**macOS** wymaga narzędzi wiersza poleceń Xcode i CMake. Jeśli korzystasz z Homebrew, możesz użyć poniższych poleceń.

```bash
xcode-select --install
brew install cmake
```

Na Linuksie i macOS wykonaj te same polecenia w katalogu głównym repozytorium.

```bash
cmake -S PROJEKT -B build -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --target Projekt27 --parallel
./build/Projekt27
```

W **WSL** użyj instrukcji dla Linuksa. Do wyświetlenia okna potrzebujesz środowiska graficznego, np. WSLg.

### Visual Studio Code

Otwórz folder główny repozytorium, w którym znajduje się [`.vscode`](.vscode). Rozszerzenia **CMake Tools** i **C/C++** pozwalają budować i debugować projekt. W CMake Tools wybierz kompilator i cel `Projekt27`.

Dołączony profil **F5** używa GDB pod ścieżką `/usr/bin/gdb` i jest przeznaczony dla Linuksa oraz WSL. Na Windowsie i macOS uruchom program przez CMake Tools albo skorzystaj z poleceń dla swojego systemu.

## Rysowanie i odtwarzanie

| Czynność | Jak to zrobić |
| --- | --- |
| Wczytanie tła | **File → Open background** obsługuje PNG, JPG i BMP. |
| Łamana lub krzywa | Klikaj lewym przyciskiem, żeby dodać punkty. Zakończ prawym przyciskiem lub klawiszem **Enter**. |
| Okrąg, elipsa, kwadrat lub trójkąt | Wybierz narzędzie i przeciągnij myszą. **Fill closed shapes** włącza wypełnienie. |
| Anulowanie i cofanie | **Esc** anuluje rysowanie. **Ctrl+Z** cofa ostatni punkt lub figurę. |
| Zmiana klatki | **Previous** i **Next frame** przełączają klatki. Na końcu animacji **Next frame** dodaje nową. |
| Podgląd poprzedniej klatki | Włącz **Previous frame layer** i ustaw przezroczystość suwakiem **Opacity**. |
| Odtwarzanie | Ustaw **FPS** od 1 do 60 i kliknij **Play**. **Stop** zatrzymuje animację na bieżącej klatce. |

Przy tworzeniu nowej klatki program szuka kolejnego numeru w nazwie obrazu. Po `kadr007.png` spróbuje otworzyć `kadr008.png`. Jeśli go nie znajdzie, zachowa dotychczasowe tło.

**File → Save animation** zapisuje rysunki, tempo odtwarzania i ścieżki do obrazów w pliku tekstowym `.anim` lub `.txt`. Przy przenoszeniu projektu skopiuj też obrazy tła, zachowując układ folderów.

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

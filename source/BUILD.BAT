@echo off
cd /d "%~dp0"
if not defined SDL2_ROOT set "SDL2_ROOT=C:\SDL2\x86_64-w64-mingw32"
clang -O2 -I"%SDL2_ROOT%\include\SDL2" -c main.c game.c match.c scatter.c stb_vorbis.c
if errorlevel 1 exit /b 1
clang++ -std=c++17 -O2 -I"%SDL2_ROOT%\include\SDL2" -c packs.cpp
if errorlevel 1 exit /b 1
llvm-windres icon.rc -O coff -o icon.o
if errorlevel 1 exit /b 1
clang++ -static -mwindows main.o game.o match.o scatter.o stb_vorbis.o packs.o icon.o -L"%SDL2_ROOT%\lib" -lmingw32 -lSDL2main "%SDL2_ROOT%\lib\libSDL2.dll.a" -lgdiplus -ld2d1 -ldwrite -lwindowscodecs -lole32 -luuid -lmfplat -lmfreadwrite -lmfuuid -o 99Things.exe
if errorlevel 1 exit /b 1
copy /y "%SDL2_ROOT%\bin\SDL2.dll" .

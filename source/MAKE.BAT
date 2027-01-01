@echo off
setlocal EnableExtensions
cd /d "%~dp0"
call :build > LOCAL_BUILD.log 2>&1
set "RESULT=%ERRORLEVEL%"
type LOCAL_BUILD.log
if not "%RESULT%"=="0" exit /b %RESULT%
powershell -NoProfile -Command "Compress-Archive -LiteralPath '99Things.exe','SDL2.dll','LOCAL_BUILD.log' -DestinationPath 'OUTPUT.ZIP' -Force"
exit /b %ERRORLEVEL%
:build
set "BIN="
set "SDL="
for /r "%CD%\TOOLS" %%F in (x86_64-w64-mingw32-clang.exe) do if exist "%%F" if not defined BIN set "BIN=%%~dpF"
set "SDL=%CD%\TOOLS\SDL2-2.30.12\x86_64-w64-mingw32"
if not defined BIN (
 echo Compiler not found
 exit /b 1
)
if not exist "%SDL%\lib\libSDL2.dll.a" (
 echo SDL2 x64 SDK not found
 exit /b 1
)
set "PATH=%BIN%;%PATH%"
x86_64-w64-mingw32-clang --version || exit /b 1
x86_64-w64-mingw32-clang -O2 -I"%SDL%\include\SDL2" -c main.c game.c match.c scatter.c stb_vorbis.c || exit /b 1
x86_64-w64-mingw32-clang++ -std=c++17 -O2 -I"%SDL%\include\SDL2" -c packs.cpp || exit /b 1
x86_64-w64-mingw32-windres icon.rc -O coff -o icon.o || exit /b 1
x86_64-w64-mingw32-clang++ -static -mwindows main.o game.o match.o scatter.o stb_vorbis.o packs.o icon.o -L"%SDL%\lib" -lmingw32 -lSDL2main "%SDL%\lib\libSDL2.dll.a" -lgdiplus -ld2d1 -ldwrite -lwindowscodecs -lole32 -luuid -lmfplat -lmfreadwrite -lmfuuid -o 99Things_NEW.exe || exit /b 1
if exist 99Things.exe copy /y 99Things.exe 99Things_PRELOCAL.exe >nul
move /y 99Things_NEW.exe 99Things.exe || exit /b 1
certutil -hashfile 99Things.exe SHA256
 echo BUILD SUCCESSFUL
exit /b 0

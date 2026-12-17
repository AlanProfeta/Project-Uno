@echo off
setlocal
cd /d "%~dp0"
set "PATH=C:\raylib\w64devkit\bin;%PATH%"
gcc -std=c11 -Wall -Wextra main.c uno.c bot.c ui.c -o uno.exe -lraylib -lopengl32 -lgdi32 -lwinmm

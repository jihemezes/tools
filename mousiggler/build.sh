#!/bin/sh
# Compile Mousiggler.exe (Windows x64) avec MinGW-w64.
set -e
cd "$(dirname "$0")"
mkdir -p build
x86_64-w64-mingw32-windres -I src src/app.rc -O coff -o build/app.res
x86_64-w64-mingw32-gcc -std=c11 -O2 -s -Wall -Wextra -Wno-missing-field-initializers -municode -mwindows -static \
    -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 \
    src/main.c build/app.res -o build/Mousiggler.exe \
    -lcomctl32 -lshell32 -luser32 -lgdi32 -ladvapi32 -lshlwapi
ls -l build/Mousiggler.exe

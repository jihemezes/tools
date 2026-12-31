#!/bin/sh
# Mousiggler - Copyright (C) 2026 Jean-Michel EZES - SPDX-License-Identifier: GPL-3.0-or-later
# Compile les trois éditions de Mousiggler (Windows x64) avec MinGW-w64 :
#   build/portable/Mousiggler.exe   édition portable (n'écrit rien sur le PC)
#   build/installed/Mousiggler.exe  édition installée (réglages mémorisés, démarrage avec Windows)
#   build/store/Mousiggler.exe      édition Microsoft Store (mise en paquet MSIX par le workflow)
set -e
cd "$(dirname "$0")"

build() { # $1 = dossier de sortie, $2 = define éventuel
    mkdir -p "build/$1"
    x86_64-w64-mingw32-windres -I src $2 src/app.rc -O coff -o "build/$1/app.res"
    x86_64-w64-mingw32-gcc -std=c11 -O2 -s -Wall -Wextra -Wno-missing-field-initializers \
        -municode -mwindows -static -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 $2 \
        src/main.c "build/$1/app.res" -o "build/$1/Mousiggler.exe" \
        -lcomctl32 -lshell32 -luser32 -lgdi32 -ladvapi32 -lshlwapi
    rm -f "build/$1/app.res"
    ls -l "build/$1/Mousiggler.exe"
}

build portable ""
build installed "-DMOUSIGGLER_INSTALLED"
build store "-DMOUSIGGLER_STORE"

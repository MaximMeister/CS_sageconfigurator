# CS Sägeschnitt-Konfigurator

Ein einfacher GUI-basierter Sägeschnitt-Konfigurator in C++  
auf Basis von CopperSpice (Qt-Fork).

---

## Voraussetzungen

- Linux / WSL (Ubuntu 24.04 empfohlen)
- C++17 Compiler (g++)
- CMake >= 3.16
- CopperSpice 1.9.x (Prebuilt Libraries)

---

## CopperSpice installieren

Die CopperSpice-Bibliotheken waren bereits lokal im Home-Verzeichnis installiert.

mkdir -p ~/STEMgraph/cpplibs/cs1.9_libs
tar -xvjf copperspice-1.9.2-ubuntu24.04-x64.tar.bz2 -C ~/STEMgraph/cpplibs/cs1.9_libs

## Pfad zu den CopperSpice-CMake-Dateien setzen:

export CS_LIB_PREFIX=~/STEMgraph/cpplibs/cs1.9_libs/lib/cmake/CopperSpice

## Buid and Run

cmake -B build -S . -DCMAKE_PREFIX_PATH=$CS_LIB_PREFIX
cmake --build build

cmake --install build --prefix deploy

## Programm starten:

./deploy/SaegeGui

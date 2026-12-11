# Лабораторная работа №1 — «Утренняя зарядка»

Проект по теме циклов, измерения времени и многопоточности в C++.

## Сборка на macOS

Нужны Xcode Command Line Tools, CMake и компилятор C++.

```bash
cmake -S . -B build
cmake --build build
./build/lab1
```

Для проверки оптимизации можно собрать отдельные папки:

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
./build-debug/lab1

cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/lab1
```

Отчёт со снимками: `report_lab1.pages`.

# Лабораторная работа №2 — What's going on?

## Сборка на macOS

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
./build-debug/lab2
./build-debug/lab2_no_mutex

cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/lab2
./build-release/lab2_no_mutex
```

Программы лучше запустить несколько раз. Числа будут немного отличаться — это и нужно объяснить в отчёте.

Отчёт со снимками: `report_lab2.pages`.

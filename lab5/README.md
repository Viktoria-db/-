# Лабораторная работа №5 — «Самодельный мьютекс»

В этой работе используется собственный класс MyMutex. Внутри он применяет atomic<bool> и compare_exchange_weak.

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/lab5
```

Отчёт со снимками: `report_lab5.pages`.

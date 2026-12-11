# Лабораторная работа №3 — «100 и 1 монета»

Два потока изображают воров Боба и Тома. Они по очереди берут по одной монете из общего мешка. Для синхронизации используется только классический `std::mutex`.

## Сборка на macOS

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
./build-release/lab3
```

Отчёт со снимками: `report_lab3.pages`.

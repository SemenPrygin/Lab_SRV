# Лабораторная работа №2. What’s going on?

Отчёт и снимки запусков в `report.docx`, журналы запусков в папке `results/`.

Выполнить в терминале VS Code (PowerShell) из папки `lab2`:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
```

Запустить оба варианта несколько раз в Debug и Release. Сравнить вывод трёх потоков: `lab2` использует мьютекс при выводе, `lab2_no_mutex` выводит без него. Вычисления в обоих вариантах одинаковые.

```powershell
.\build\Debug\lab2.exe
.\build\Debug\lab2_no_mutex.exe
.\build\Release\lab2.exe
.\build\Release\lab2_no_mutex.exe
```

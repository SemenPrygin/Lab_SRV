# Лабораторная работа №1. Утренняя зарядка

Отчёт и снимки запусков в `report.docx`, журналы замеров в папке `results/`.

Выполнить в терминале VS Code (PowerShell) из папки `lab1`:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
```

**Пункт 1.1.** Запустить исходный цикл в обеих сборках. После вывода цифр от 4 до 0 цикл обращается за границы строки, поэтому программа может завершиться с ошибкой.

```powershell
.\build\Debug\lab1_original_loop.exe
.\build\Release\lab1_original_loop.exe
```

**Пункты 1.2 и 1.3.** Запустить замеры в Debug и Release. Программа сначала замеряет время одного вызова, затем сравнивает два последовательных вызова с двумя параллельными. В каждом вызове `10!` вычисляется 10 млн раз.

```powershell
.\build\Debug\lab1.exe
.\build\Release\lab1.exe
```

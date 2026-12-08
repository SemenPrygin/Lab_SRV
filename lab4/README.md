# Лабораторная работа №4. Три толстяка

Отчёт и снимки запусков в `report.docx`, журналы запусков в папке `results/`.

Выполнить в терминале VS Code (PowerShell) из папки `lab4`:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
```

Запустить программу в Debug и Release. Каждый запуск показывает три исхода: повара увольняют, повар остаётся без зарплаты или уходит сам. В третьем случае программа ждёт около пяти секунд.

```powershell
chcp 65001
.\build\Debug\lab4.exe
.\build\Release\lab4.exe
```

# Лабораторная работа №3

Сборка и запуск из папки проекта в PowerShell:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
./build/Debug/lab3.exe
./build/Release/lab3.exe
```

Программа печатает каждый ход и итог для 0, 1, 2, 5, 100 и 101 монеты.
Снимки запусков в терминале VS Code находятся в отчёте report.docx. Полный вывод сохранён в папке results.

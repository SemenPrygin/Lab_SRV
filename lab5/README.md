# Лабораторная работа №5. Самодельный мьютекс

Отчёт находится в `report.docx`, вывод запусков в папке `results`.
В проект включён код игры из №4. Для сборки достаточно папки `lab5`.

В терминале VS Code (PowerShell) из папки `lab5` выполнить сборку:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
```

Запустить обе сборки:

```powershell
chcp 65001
.\build\Debug\lab5.exe
.\build\Release\lab5.exe
```

В каждом запуске проверить три исхода: увольнение, потерю зарплаты
и добровольный уход после пяти секунд.

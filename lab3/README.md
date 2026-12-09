# Лабораторная работа №3. 100 и 1 монета

Отчёт со снимком запуска в `report.docx`, журнал запусков в папке `results/`.

Выполнить в терминале VS Code (PowerShell) из папки `lab3`:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
```

Запустить программу. В каждом запуске программа выводит ходы Боба и Тома и итог для 0, 1, 2, 5, 100 и 101 монеты.

```powershell
.\build\Debug\lab3.exe
```

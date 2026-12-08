# Лабораторная работа №4

Из папки проекта в PowerShell:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
chcp 65001
./build/Debug/lab4.exe
./build/Release/lab4.exe
```

Программа по очереди запускает три сценария и печатает итог каждого.
Добровольный уход Кука занимает пять секунд. Коэффициент производства
означает общее число наггетсов на три тарелки за раунд.

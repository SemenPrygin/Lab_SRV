# Лабораторная работа №2

Отчёт, журналы и скриншоты находятся рядом с исходным кодом. Сборка для
Windows в PowerShell из папки проекта:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
cmake --build build --config Release
```

Запустите каждый вариант несколько раз и сравните, как выводятся строки с мьютексом и без него.

```powershell
.\build\Debug\lab2.exe
.\build\Debug\lab2_no_mutex.exe
.\build\Release\lab2.exe
.\build\Release\lab2_no_mutex.exe
```

Вариант `lab2_no_mutex` собирается без глобальной переменной `m` и её
вызовов `lock()` и `unlock()`. Цикл вычислений одинаковый в обеих версиях.

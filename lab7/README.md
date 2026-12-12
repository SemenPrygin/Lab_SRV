# Лабораторная работа №7. UDP и TCP

Отчёт и снимки запуска находятся в `report.docx`.

Выполнить в терминале VS Code (PowerShell) из папки `lab7`.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
```

В первом терминале запустить серверы по очереди. TCP-сервер запустится после выхода из UDP-сервера.

```powershell
.\build\Debug\UDPServer.exe; .\build\Debug\TCPServer.exe
```

Во втором терминале из той же папки выполнить первую команду. Дождаться строки `TCP server 127.0.0.1:54000` в первом терминале и выполнить вторую команду.

```powershell
"Hello UDP","/quit" | .\build\Debug\UDPClient.exe
"Hello TCP","/quit" | .\build\Debug\TCPClient.exe
```

Проверить приём обеих строк на каждом сервере и ответ TCP-сервера у клиента. Команда `/quit` завершает обмен.

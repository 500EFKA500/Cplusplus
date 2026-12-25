@echo off
setlocal
cd /d "%~dp0" || exit /b 1
if not exist build mkdir build
cd build || exit /b 1
cl /nologo /EHsc /utf-8 /std:c++17 /DBASELINE ..\test.cpp /Fe:baseline.exe || exit /b 1
cl /nologo /EHsc /utf-8 /std:c++17 ..\test.cpp /Fe:test.exe || exit /b 1
cl /nologo /EHsc /utf-8 /std:c++17 ..\..\Task3\Task3.cpp /Fe:game.exe || exit /b 1
baseline.exe before.bin || exit /b 1
test.exe after.bin || exit /b 1
fc /b before.bin after.bin || exit /b 1
(echo x&echo w&echo 0) | game.exe > session.txt || exit /b 1
powershell.exe -NoProfile -Command "if (Compare-Object (Get-Content -Encoding UTF8 ..\sample.txt -Tail 3) (Get-Content -Encoding UTF8 session.txt -Tail 3 | ForEach-Object { $_.TrimEnd() }) -SyncWindow 0) { exit 1 }" || exit /b 1
echo Input checks OK

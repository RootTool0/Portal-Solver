@echo off
chcp 65001 >nul

echo Ищем виновника...
tasklist /FI "IMAGENAME eq UnrealEditor.exe" 2>nul | find /I "UnrealEditor.exe" >nul
if %errorlevel% == 1 (
    echo UnrealEditor.exe не найден. Удаляем Binaries...
    goto delete_binaries
)

echo Нашли непослушного, убиваем UnrealEditor...
taskkill /F /IM UnrealEditor.exe /T >nul 2>&1

echo Успокаиваем Тим Суини... (ожидание завершения процесса)
:wait_loop
timeout /t 1 /nobreak >nul
tasklist /FI "IMAGENAME eq UnrealEditor.exe" 2>nul | find /I "UnrealEditor.exe" >nul
if %errorlevel% == 0 goto wait_loop

echo Тим Суини успокоен. Удаляю папку Binaries...

:delete_binaries
if exist "Binaries" (
    rmdir /S /Q "Binaries" 2>nul
    echo Бинарники очищены.
) else (
    echo Так бинарников и так нету, что мозги долбишь мне тут ?
)

start "" "./PortalSolver_DEV.uproject"
echo Во имя всех Тимов и Суинов... Да прибудет с тобой Нереальное Движило, смертник ты божьий!

:: pause

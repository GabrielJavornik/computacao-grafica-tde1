@echo off
cd /d "%~dp0"
if not exist "bin\Debug\Exercicio2.exe" (
  echo Abra Exercicio2.sln e compile em Debug x64 primeiro.
  pause
  exit /b 1
)
"bin\Debug\Exercicio2.exe"

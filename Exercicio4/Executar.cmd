@echo off
cd /d "%~dp0"
if not exist "bin\Debug\Exercicio4.exe" (
  echo Abra Exercicio4.sln e compile em Debug x64 primeiro.
  pause
  exit /b 1
)
"bin\Debug\Exercicio4.exe"

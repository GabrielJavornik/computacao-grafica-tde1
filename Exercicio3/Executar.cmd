@echo off
cd /d "%~dp0"
if not exist "bin\Debug\Exercicio3.exe" (
  echo Abra Exercicio3.sln e compile em Debug x64 primeiro.
  pause
  exit /b 1
)
"bin\Debug\Exercicio3.exe"

@echo off
rem build VOLLEY.EXE / VOLLVGA.EXE with djgpp (args go to make)
call "%~dp0..\..\..\djgpp\setenv.bat"
cd /d "%~dp0"
make -f volley.mak %*

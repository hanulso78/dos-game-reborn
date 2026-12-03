@echo off
rem Build BASEBALL.EXE / BBVGA.EXE with djgpp (arguments go to make)
call "%~dp0..\..\..\djgpp\setenv.bat"
cd /d "%~dp0"
make -f bb.mak %*

@echo off
REM LD MABESELE

REM The following command deletes the gcm.cache directory and all its contents
REM or subdirectories (/s) quietly (/q)
rmdir /s /q gcm.cache
REM create output dir if it's not present
if not exist "..\output" mkdir "..\output"

REM the following command create a bin directory if it's not present
if  not exist "..\bin" mkdir "..\bin"

echo Compiling.
REM Listing the source files individually prevents issues that may arise if the compiler reads
REM main.cpp before reading UJImage.cpp (in which case the module would not yet exist).
g++ -std=c++20 -fmodules-ts UJImage.cpp FlagIllustrator.cpp BWIllustrator.cpp GrayscaleIllustrator.cpp main.cpp -o ..\bin\app.exe

echo Running.
..\bin\app.exe > ..\output\image.ppm
REM ..\bin\app > image.ppm

echo Image created successfully.
pause
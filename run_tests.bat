@echo off
REM Compile and run the unit tests (Windows - g++ from MinGW / Code::Blocks / Dev-C++)
g++ -std=c++17 -Wall -o run_tests.exe src\PatientEmail.cpp test\PatientEmailTest.cpp && run_tests.exe
pause

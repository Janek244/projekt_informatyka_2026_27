@echo off
set GPP=C:\Users\jasiu\Desktop\PROJEKT_INF_II\mingw64\bin\g++.exe
set SFML=C:\Users\jasiu\Desktop\PROJEKT_INF_II\SFML-3.1.0

%GPP% -std=c++17 -I. -I"%SFML%\include" tests\*.cpp Cart.cpp Pendulum.cpp Collision.cpp ScoreManager.cpp TimeFormat.cpp -L"%SFML%\lib" -lsfml-graphics -lsfml-window -lsfml-system -o testy.exe
if errorlevel 1 exit /b 1

.\testy.exe
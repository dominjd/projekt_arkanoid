cd /d "%~dp0"
del /q *.o sfml-app.exe 2>nul
E:\pulpit\208938\mingw64\bin\g++ -c main.cpp Menu.cpp Game.cpp GameState.cpp Paletka.cpp Pilka.cpp Stone.cpp -DSFML_STATIC -I"E:\pulpit\208938\SFML-3.1.0\include"
E:\pulpit\208938\mingw64\bin\g++ main.o Menu.o Game.o GameState.o Paletka.o Pilka.o Stone.o -o sfml-app.exe -L"E:\pulpit\208938\SFML-3.1.0\lib" -lsfml-graphics-s -lsfml-window-s -lsfml-system-s -lopengl32 -lfreetype -lharfbuzz -lfreetype -lwinmm -lgdi32
pause
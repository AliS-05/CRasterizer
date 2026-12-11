all:
	x86_64-w64-mingw32-gcc -c main.c -o main.o -I/mnt/d/programming/languages/cpp/games/raylib-5.5_win64_mingw-w64/include
	x86_64-w64-mingw32-g++ -std=c++23 -c obj_loader.cpp -o obj_loader.o -I/mnt/d/programming/languages/cpp/games/raylib-5.5_win64_mingw-w64/include
	x86_64-w64-mingw32-g++ main.o obj_loader.o -o main.exe -L/mnt/d/programming/languages/cpp/games/raylib-5.5_win64_mingw-w64/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static-libgcc -static-libstdc++
run:
	./main.exe
clean:
	rm -f main.o obj_loader.o main.exe

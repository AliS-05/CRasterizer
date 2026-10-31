all:
	x86_64-w64-mingw32-gcc main.c -o main.exe -I/mnt/d/programming/languages/cpp/games/raylib-5.5_win64_mingw-w64/include -L/mnt/d/programming/languages/cpp/games/raylib-5.5_win64_mingw-w64/lib -lraylib -lopengl32 -lgdi32 -lwinmm
run: all
	./main.exe
main: main.c
	gcc  -o main main.c -L./raylib/lib/ -l:libraylib.a -lm


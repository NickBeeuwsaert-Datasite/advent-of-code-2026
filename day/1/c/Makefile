all: main

.PHONY: all run

main: main.c
	gcc -o $@ $^

run: main
	./$< ../input.txt

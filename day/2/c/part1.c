#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char WAYPOINTS[] = "roygbv";

int main(int argc, char* argv[]) {
	int len = strlen(WAYPOINTS);

	if(argc != 2) {
		fprintf(stderr, "USAGE: %s <input.txt>\n", argv[0]);
		return -1;
	}
	FILE *fp = fopen(argv[1], "r");
	if(fp == NULL) {
		fprintf(stderr, "Error opening file: %s\n", argv[1]);
		return -1;
	}
	size_t position = 0;
	
	int ch;

	while((ch = fgetc(fp)) != EOF) {
		if((char)ch == '\n') {
			break;
		}
		
		position += 1;
		while(WAYPOINTS[position % len] != (char)ch) {
			position+=1;
		}
	}
	printf("%zu\n", position);
	

	fclose(fp);
	return 0;
}

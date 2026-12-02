#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char WAYPOINTS[] = "roygbv";

ssize_t indexof(const char* str, char ch) {
	const char *ptr = strchr(str, ch);
	if(ptr == NULL) return -1;
	return ptr - str;
}

int main(int argc, char* argv[]) {
	size_t len = strlen(WAYPOINTS);
	if(argc != 2) {
		fprintf(stderr, "USAGE: %s <input.txt>\n", argv[0]);
		return -1;
	}
	FILE *fp = fopen(argv[1], "r");
	if(fp == NULL) {
		fprintf(stderr, "Opening file failed\n");
		return -1;
	}
	size_t *counts = calloc(len, sizeof(size_t));

	int ch;
	while((ch = fgetc(fp)) != EOF) {
		if((char)ch == '\n') break;
		ssize_t idx = indexof(WAYPOINTS, (char)ch);
		if(idx==-1) {
			fprintf(stderr, "Unexpected character in stream: '%c', expected on of '%s'\n", (char)ch, WAYPOINTS);
			goto exit;
		}

		counts[idx] += 1;
	}

	size_t position = 0;
	for(size_t p = len; p; p--) {
		size_t o = p % len;
		printf("\"%c\" * %zu\n", WAYPOINTS[o], counts[o]);
		
		position += 1;
		while(WAYPOINTS[position % len] != WAYPOINTS[o]) {
			position += 1;
		}
		position += (len * (counts[o]-1));
	}
	printf("POSITION: %zu\n", position);
	
exit:
	free(counts);
	
	fclose(fp);
	return 0;
}

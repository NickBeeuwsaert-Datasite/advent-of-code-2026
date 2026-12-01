#include <stdio.h>
#include <stdlib.h>

typedef struct tuple {
	int num;
	ssize_t count;
} tuple;

typedef struct LinkedList {
	tuple current;
	struct LinkedList *next;
} LinkedList;

int allocations = 0;

LinkedList* LL_new(tuple t, LinkedList* next) {
	LinkedList *l = malloc(sizeof(LinkedList));
	allocations += 1;
	l->current = t;
	l->next = next;
	return l;
}
void LL_free(LinkedList *l) {
	if(l == NULL) return;
	LL_free(l->next);
	free(l);
	allocations -= 1;
}
LinkedList* LL_insert(LinkedList* l, long num) {
	if(l == NULL) {
		tuple t = {.num = num, .count = 1};
		return LL_new(t, NULL);
	}

	LinkedList* it = l;
	while(it->next != NULL) {
		if(it->current.num == num) {
			it->current.count += 1;
			return l;
		}
		it = it->next;
	}
	if(it->current.num == num) {
		it->current.count += 1;
		return l;
	}
	// Number wasn't found, insert at end
	tuple t = { .num = num, .count = 1 };
	it->next = LL_new(t, NULL);
	return l;
}

LinkedList* LL_insort(LinkedList* l, tuple t) {
	if(l == NULL) {
		l = LL_new(t, NULL);
		return l;
	}
	if(l->current.count <= t.count) {
		return LL_new(t, l);
	}
	LinkedList *it = l;
	while(it->next != NULL) {
		if(it->next->current.count < t.count) {
			it->next = LL_new(t, it->next);
			return l;
		}
		it = it->next;
	}
	it->next = LL_new(t, NULL);
	return l;
}

LinkedList* LL_reverse(LinkedList* l) {
	LinkedList* it = l, *prev = NULL, *next;

	while(it != NULL) {
		next = it->next;
		it->next = prev;
		prev = it;
		it = next;
	}
	return prev;
}

int main(int argc, char *argv[]) {
	if(argc != 2) {
		fprintf(stderr, "USAGE: %s <input.txt>\n", argv[0]);
		return -1;
	}
	FILE *fp = fopen(argv[1], "r");

	LinkedList *l = NULL;

	while(!feof(fp)) {
		char* line = NULL;
		size_t size = 0;
		ssize_t read = getline(&line, &size, fp);
		if(read == -1) {
			free(line);
			break;
		}
		l = LL_insert(l, atol(line));
		free(line);
	}
	LinkedList *it = l;
	LinkedList *sorted = NULL;
	while(it != NULL) {
		sorted = LL_insort(sorted, it->current);
		it = it->next;
	}
	it = sorted;
	while(it != NULL) {
		it = it->next;
	}

	it = sorted;

	int r = 1;
	for(int i = 0; i < 3 && it != NULL; i++, it = it->next) {
		r *= it->current.num;
	}
	printf("Top 3, multiplied: %d\n", r);

	sorted = LL_reverse(sorted);
	it = sorted;

	r = 1;
	for(int i = 0; i < 3 && it != NULL; i++, it = it->next) {
		r *= it->current.num;
	}
	printf("Bottom 3, multiplied: %d\n", r);
	
	LL_free(sorted);
	LL_free(l);
	fclose(fp);

	printf("malloc / free: %d\n", allocations);
	return 0;
}

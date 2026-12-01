#include "../common/utils.h"

#include "hashtable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_hashtable(HashTable* hashtable) {
	for (size_t i = 0; i < hashtable->size; i++) {
		char* key = hashtable->keys[i];
		if (key == NULL) {
			continue;
		}
		printf("'%s' -> %d\n", key, hashtable_get_int(hashtable, key));
	}

	printf("Done\n");
}

int get_most_common_id(HashTable* hashtable) {
	int max = -1;
	size_t max_key_i = 0;
	for (size_t i = 0; i < hashtable->size; i++) {
		char* key = hashtable->keys[i];
		if (key == NULL) {
			continue;
		}

		if (hashtable_get_int(hashtable, key) > max) {
			max = hashtable_get_int(hashtable, key);
			max_key_i = i;
		}
	}


	int most_common_id = atoi(hashtable->keys[max_key_i]);

	return (most_common_id);
}

int get_least_common_id(HashTable* hashtable) {
	int min = 2147000000; // close enough
	size_t min_key_i = 0;
	for (size_t i = 0; i < hashtable->size; i++) {
		char* key = hashtable->keys[i];
		if (key == NULL) {
			continue;
		}

		if (hashtable_get_int(hashtable, key) < min) {
			min = hashtable_get_int(hashtable, key);
			min_key_i = i;
		}
	}


	int least_common_id = atoi(hashtable->keys[min_key_i]);

	return (least_common_id);
}

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);

	HashTable* hashtable = hashtable_create();

	char* line = get_next_line(input);
	while (line != NULL) {
		int previous_value = hashtable_get_int(hashtable, line);
		hashtable_insert_int(hashtable, line, previous_value + 1);
		line = get_next_line(input);
	}

	// print_hashtable(hashtable);

	int part_1 = 1;
	int value_buffer[6] = { 0 };
	for (int i = 0; i < 3; i++) {
		int most_common_id = get_most_common_id(hashtable);
		part_1 *= most_common_id;

		// save original values
		value_buffer[i * 2] = most_common_id;
		char buffer[10];
		sprintf(buffer, "%d", most_common_id);
		value_buffer[(i * 2) + 1] = hashtable_get_int(hashtable, buffer);

		// set most common to 0 to get the next one
		hashtable_insert_int(hashtable, buffer, 0);
	}

	printf("Part 1: %d\n", part_1);

	// reset table with value_buffer
	for (int i = 0; i < 3; i++) {
		char buffer[10];
		sprintf(buffer, "%d", value_buffer[i * 2]);
		hashtable_insert_int(hashtable, buffer, value_buffer[(i * 2) + 1]);
	}

	int part_2 = 1;
	for (int i = 0; i < 3; i++) {
		int least_common_id = get_least_common_id(hashtable);
		part_2 *= least_common_id;

		// save original values
		value_buffer[i * 2] = least_common_id;
		char buffer[10];
		sprintf(buffer, "%d", least_common_id);
		value_buffer[(i * 2) + 1] = hashtable_get_int(hashtable, buffer);

		// set least common to 2b to get the next one
		hashtable_insert_int(hashtable, buffer, 2000000000);
	}
	printf("Part 2: %d\n", part_2);

	// reset table with value_buffer
	for (int i = 0; i < 3; i++) {
		char buffer[10];
		sprintf(buffer, "%d", value_buffer[i * 2]);
		hashtable_insert_int(hashtable, buffer, value_buffer[(i * 2) + 1]);
	}
}

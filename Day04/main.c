#include "../common/utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_instruction_valid(char* line, char* instruction) {
	int instruction_len = strlen(instruction);
	for (int i = 0; line[i] != '\0'; i++) {
		if (line[i] == '?') {
			continue; // '?' can be any instruction so who cares
		}
		if (line[i] != instruction[i % instruction_len]) {
			return (0);
		}
	}

	return (1);
}

int recursive(char* symbols, int* used, int count, char** permutation_list, int permutation_count, char* buffer, int depth) {
	if (depth == count) { // we have a complete permutation
		strncpy(permutation_list[permutation_count], buffer, count + 1);
		return (permutation_count + 1);
	}

	for (int i = 0; i < count; i++) {
		if (used[i] == 1) {
			continue;
		}

		buffer[depth] = symbols[i];
		used[i] = 1;

		permutation_count = recursive(symbols, used, count, permutation_list, permutation_count, buffer, depth + 1);

		used[i] = 0;
	}

	return (permutation_count);
}

char** get_all_permutations(char* symbols, int count) {
	// feels like it's going to have to be recursive somehow
	// yeah kinda like backtracking where we pick the first, then the first available, then the first, etc
	int* used = (int*) calloc(count, sizeof(int));
	for (int i = 0; i < count; i++) {
		used[i] = 0; // just in case although I think calloc/malloc initialize to 0
	}

	// factorial
	int permutation_count = 1;
	for (int i = 1; i <= count; i++) {
		permutation_count *= i;
	}
	char** permutations = (char **) calloc(permutation_count, sizeof(char *));
	for (int i = 0; i < permutation_count; i++) {
		permutations[i] = calloc(count + 1, sizeof(char));
	}

	// recursive part?
	char* buffer = (char *) calloc(count + 1, sizeof(char));
	recursive(symbols, used, count, permutations, 0, buffer, 0);

	return (permutations);
}

int symbol_recursion(char** permutations, int permutation_count, char* used_symbols, int symbol_count, int length, char* buffer, int i) {
	if (i >= length) {
		strncpy(permutations[permutation_count], buffer, length);
		return (permutation_count + 1);
	}

	for (int j = 0; j < symbol_count; j++) {
		buffer[i] = used_symbols[j];
		permutation_count = symbol_recursion(permutations, permutation_count, used_symbols, symbol_count, length, buffer, i + 1);
	}

	return (permutation_count);
}

char** get_symbol_permutations(char* used_symbols, int unique_symbols, int length) {
	int permutation_count = 1;
	for (int i = 0; i < length - unique_symbols; i++) {
		permutation_count *= unique_symbols;
	}

	char** permutations = (char **) calloc(permutation_count, sizeof(char *));
	for (int i = 0; i < permutation_count; i++) {
		permutations[i] = (char *) calloc(length + 1, sizeof(char));
		for (int j = 0; j < unique_symbols; j++) {
			permutations[i][j] = used_symbols[j];
		}
	}

	char* buffer = (char *) calloc(length + 1, sizeof(char));
	for (int i = 0; i < unique_symbols; i++) {
		buffer[i] = used_symbols[i];
	}
	symbol_recursion(permutations, 0, used_symbols, unique_symbols, length, buffer, unique_symbols);

	return (permutations);
}

int calculate_min_instructions(char* line, char* used_symbols, int unique_symbols) {
	// We kinda want to make our own number system where 0 is the first in used_symbols
	// 1 is the second in used_symbols, etc
	// Example used_symbols = ['r', 'g', 'o']
	// we should try all permutations with 3 symbols:
	// "rgo" "rog" "gor" "gro" "org" "ogr"
	// then if none work, up to 4 where the 4th can be any of the 3
	// Easiest way is probably to make a function that returns a list of all permutations and then as we get longer, we just add/remove from the OG list

	for (int len = unique_symbols; len <= (int)strlen(line); len++) {
		char** symbol_permutations = get_symbol_permutations(used_symbols, unique_symbols, len);
		int s_permutation_count = 1;
		for (int i = 0; i < len - unique_symbols; i++) {
			s_permutation_count *= unique_symbols;
		}

		// factorial
		int permutation_count = 1;
		for (int i = 1; i <= len; i++) {
			permutation_count *= i;
		}
		for (int i = 0; i < s_permutation_count; i++) {
			char** all_permutations = get_all_permutations(symbol_permutations[i], len);

			// printf("Line: %s\n", line);
			// for (int i = 0; i < permutation_count; i++) {
			// 	printf("%s\n", all_permutations[i]);
			// }
			// printf("---\n");

			for (int j = 0; j < permutation_count; j++) {
				if (is_instruction_valid(line, all_permutations[j]) == 1) {
					//printf("Found Working instruction for '%s'\n%s (%lu)\n", line, all_permutations[j], strlen(all_permutations[j]));
					return (strlen(all_permutations[j]));
				}
			}
		}
		// printf("Could not find a permutation of length %d for '%s' that worked\n", len, line);
	}
	printf("UH OH\n");
	return (0);
}

int get_min_instructions(char* line) {
	// Assuming the only valid symbols are roygbv
	int symbols[26] = { 0 };
	for (int i = 0; line[i] != '\0'; i++) {
		if (line[i] == '?') {
			continue;
		}
		symbols[(int)line[i] - 'a'] = 1;
	}

	char* s = "roygbv";
	int unique_symbols = 0;
	char used_symbols[6] = { 0 };
	for (int i = 0; i < 6; i++) {
		if (symbols[(int)s[i] - 'a'] == 1) {
			used_symbols[unique_symbols] = s[i];
			unique_symbols += 1;
		}
	}

	// used_symbols is now the "list" of all used symbols
	// hopefully, pretty sure

	// really we have 3 cases to consider
	// 1. All question marks, in which case we can use any instruction, so return 1
	if (unique_symbols == 0) {
		return (1);
	}
	// 2. All question marks except for 1 letter, in which case we can just use that letter
	if (unique_symbols == 1) {
		return (1);
	}
	// 3. More than one unique symbol, we try combinations (kinda like counting) until we find one that works
	return (calculate_min_instructions(line, used_symbols, unique_symbols));
}

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);

	int instructions = 0;
	char* line = get_next_line(input);
	while (line != NULL) {
		instructions += get_min_instructions(line);

		line = get_next_line(input);
	}

	printf("Part 1: %d\n", instructions);
}

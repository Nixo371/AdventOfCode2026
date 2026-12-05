#include "../common/utils.h"

#include <stdio.h>
#include <string.h>

int get_shortest_instruction(char* line) {
	// we check each mod, which means there are mod # of "columns"
	// 123456789 "mod 4":
	// 1234
	// 5678
	// 9
	// 4 "columns"
	// in this case we first check [0], then [4], then [8]
	// second column would be [1], [5], etc
	// formula being [(row * mod) + col] (making sure to bounds check)
	char instruction = '?'; // this acts as "doesn't matter which instruction"
	int conflict = 0;
	for (int mod = 1; mod < (int)strlen(line); mod++) {
		printf("Mod %d\n", mod);
		conflict = 0;
		for (int col = 0; col < mod; col++) { // if we check each column one at a time we don't need to remember other columns
			instruction = '?'; // reset for each column
			for (int row = 0; row < (int)strlen(line) / mod; row++) { // "edge" case if it happens to line up, we can check that at the end
				char c = line[(row * mod) + col];
				if (c == instruction) { // no conflict
					continue;
				}
				if (c == '?') { // we don't care
					continue;
				}
				// here we know that they are DIFFERENT and that the character we are scanning is NOT '?'
				if (instruction != '?') { // we have a particular instruction and the character we are scanning is a DIFFERENT particular instruction, conflict, error
					conflict = 1;
					printf("\tConflict [%d] - %c != %c\n", (row * mod) + col, c, instruction);
					break;
				}

				// instruction MUST be '?' and we MUST be looking at a specific character, set instruction
				printf("\tInstruction [%d] - %c\n", col, c);
				instruction = c;
			}
			if (conflict == 1) { // we have a conflict in a previous column, bail
				printf("\tConflict in previous column, skipping remaining columns\n");
				break;
			}
		}
		if (conflict == 0) { // we got through a whole mod with no conflict
			return (mod);
		}
	}

	return ((int)strlen(line));
}

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);

	char* line = get_next_line(input);
	int instructions = get_shortest_instruction(line);
	printf("Part 2: %d\n", instructions);
}

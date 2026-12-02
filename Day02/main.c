#include "../common/utils.h"

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);
	
	int total_step_count = 0;
	int position = 0; // index into path
	char* path = "roygbv";
	char* program = get_next_line(input);

	for (int i = 0; program[i] != '\0'; i++) {
		position = (position + 1) % 6;
		total_step_count += 1;
		while (path[position] != program[i]) {
			position = (position + 1) % 6;
			total_step_count += 1;
		}
	}

	printf("Part 1: %d\n", total_step_count);

	// For part 2 we're gonna count all the different instructions then sort them in reverse color order
	// Going from a color x to the same color is always the maximum (+6)
	// When changing color you always want to pick the one with the longest distance which in this case is reverse order, so "vbgyor"
	// Meaning since we start on 'r', the order will be all the reds, then all the violets, blues, etc
	
	int total_instructions = 0;
	for (int i = 0; program[i] != '\0'; i++) {
		total_instructions += 1;
	}

	// I think we assume there's at least one of each
	// Now the total distance is easy to calculate
	total_step_count = (total_instructions - 5) * 6; // there are going to be 5 instructions which are not optimal (switching colors)
	total_step_count += 5 * 5; // color switch happens optimally

	printf("Part 2: %d\n", total_step_count);
}

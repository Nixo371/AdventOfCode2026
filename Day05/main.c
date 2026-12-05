#include "../common/utils.h"

#include <endian.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
	APPEND,
	MULTIPLY,
	DIVIDE,
	REPLACE,
	OCTAL,
	BACKSPACE
} Operation;

typedef struct s_Button {
	Operation op;
	int a;
	int b;
} Button;

void print_button(Button* button) {
	switch (button->op) {
		case APPEND:
			printf("[%d]", button->a);
			break;
		case MULTIPLY:
			printf("[*%d]", button->a);
			break;
		case DIVIDE:
			printf("[/%d]", button->a);
			break;
		case REPLACE:
			printf("[%d->%d]", button->a, button->b);
			break;
		case OCTAL:
			printf("[oct]");
			break;
		case BACKSPACE:
			printf("[bksp]");
			break;
	}
	printf("\n");
}

// This function receives the CONTENTS of the square brackets
// [*9] -> this function gets "*9"
Button* parse_button(char* line, int len) {
	Button* button = (Button *) malloc(sizeof(Button));
	button->op = APPEND;
	button->a = 0;
	button->b = 0;

	switch (line[0]) {
		case '*':
			button->op = MULTIPLY;
			char* a_str_mul = strndup(line + 1, len - 1);
			button->a = atoi(a_str_mul);
			free(a_str_mul);
			break;
		case '/':
			button->op = DIVIDE;
			char* a_str_div = strndup(line + 1, len - 1);
			button->a = atoi(a_str_div);
			free(a_str_div);
			break;
		case 'o':
			button->op = OCTAL;
			break;
		case 'b':
			button->op = BACKSPACE;
			break;
		default:
			for (int i = 0; i < len; i++) {
				if (line[i] == '-') {
					button->op = REPLACE;
					char* a_str = strndup(line, i);
					char* b_str = strndup(line + i + 2, len - i - 2);
					button->a = atoi(a_str);
					button->b = atoi(b_str);
					free(a_str);
					free(b_str);
					break;
				}
			}
			if (button->op == REPLACE) {
				break;
			}
			button->op = APPEND;
			char* a_str_app = strndup(line, len);
			button->a = atoi(a_str_app);
			free(a_str_app);
			break;
	}

	return (button);
}

Button** parse_buttons(char* line, int* count) {
	Button** buttons = (Button **) calloc(32, sizeof(Button *)); // 32 seems like a big enough buffer
	*count = 0;
	for (int i = 0; line[i] != '\0'; i++) {
		if (line[i] == '[') {
			int len = 0;
			while (line[i] != ']') {
				len += 1;
				i += 1;
			}
			Button* button = parse_button(line + i - len + 1, len - 1);
			buttons[*count] = button;
			*count += 1;
		}
	}

	return (buttons);
}

// Replaces all instances of a with b
int button_replace(int n, int a, int b) {
	if (n == 0 && a == 0) {
		return (b);
	}

	int new_n = 0;

	int multiplier = 1;
	while (n / multiplier > 0) {
		int digit = (n / multiplier) % 10;
		if (digit == a) {
			digit = b;
		}
		new_n += (digit * multiplier);

		multiplier *= 10;
	}

	return (new_n);
}

// Converts n to octal then returns as decimal representation:
// 10 = 0o12
// return (12);
int button_octal(int n) {
	int new_n = n;

	int max_multiplier = 1;
	while (new_n / 8 > 0) {
		new_n /= 8;
		max_multiplier *= 8;
	}

	new_n = 0;
	while (max_multiplier > 0) {
		int octal_digit = (n / max_multiplier);
		new_n = (new_n * 10) + octal_digit;

		n = n % max_multiplier;
		max_multiplier /= 8;
	}

	return (new_n);
}

int press_button(int n, Button* button) {
	int new_n = n;
	switch (button->op) {
		case APPEND:
			new_n *= 10;
			new_n += button->a;
			break;
		case MULTIPLY:
			new_n *= button->a;
			break;
		case DIVIDE:
			new_n /= button->a;
			break;
		case REPLACE:
			new_n = button_replace(new_n, button->a, button->b);
			break;
		case OCTAL:
			new_n = button_octal(new_n);
			break;
		case BACKSPACE:
			new_n /= 10;
			break;
	}

	if (new_n > 9999) {
		return (n);
	}
	return (new_n);
}

int recurse(int** permutations, int permutation_count, int* values, int count, int length, int* buffer, int i) {
	if (i >= length) {
		for (int j = 0; j < length; j++) {
			permutations[permutation_count][j] = buffer[j];
		}
		return (permutation_count + 1);
	}

	for (int j = 0; j < count; j++) {
		buffer[i] = values[j];

		permutation_count = recurse(permutations, permutation_count, values, count, length, buffer, i + 1);
	}

	return (permutation_count);
}

int** get_all_permutations(int* possible_values, int possible_value_count, int length, int* permutation_count) {
	*permutation_count = 1;
	for (int i = 0; i < length; i++) {
		*permutation_count *= possible_value_count; // possible_value_count^length
	}

	int** permutations = (int **) calloc(*permutation_count, sizeof(int *));
	for (int i = 0; i < *permutation_count; i++) {
		permutations[i] = calloc(length, sizeof(int));
	}

	int* buffer = (int *) calloc(length, sizeof(int));
	recurse(permutations, 0, possible_values, possible_value_count, length, buffer, 0);
	free(buffer);

	return (permutations);
}

void free_permutations(int** permutations, int permutation_count) {
	for (int i = 0; i < permutation_count; i++) {
		free(permutations[i]);
	}
	free(permutations);
}

void free_buttons(Button** buttons, int button_count) {
	for (int i = 0; i < button_count; i++) {
		free(buttons[i]);
	}
	free(buttons);
}

void print_permutations(int** permutations, int count, int length) {
	for (int i = 0; i < count; i++) {
		printf("[ ");
		for (int j = 0; j < length; j++) {
			printf("%d ", permutations[i][j]);
		}
		printf("]\n");
	}
}

int calculate_result(Button** buttons, int* order, int count) {
	int n = 0;
	for (int i = 0; i < count; i++) {
		n = press_button(n, buttons[order[i]]);
	}

	return (n);
}

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);

	char* line = get_next_line(input);

	int button_count = 0;
	Button** buttons = parse_buttons(line, &button_count);
	free(line);

	int* values = (int *) calloc(button_count, sizeof(int));
	for (int i = 0; i < button_count; i++) {
		values[i] = i;
	}

	int max_n = 10000; // its actually 9999 but it makes loops easier
	int max_button_length = 10; // what we assume is the longest string of button presses needed to reach all possible numbers (it's not but...)
	// list of numbers reachable with length i so the first list is length 1 with the only element being 0
	// 2nd list is all numbers reached by pressing each button (copies are excluded since they're actually not going to be lists they're going to be "sets" since we know they'll never exceed 9999)
	// etc
	int** reachable_numbers = (int **) calloc(max_button_length, sizeof(int *));
	for (int i = 0; i < max_button_length; i++) {
		reachable_numbers[i] = (int *) calloc(max_n, sizeof(int)); // we assume this initializes to 0
	}
	reachable_numbers[0][0] = 1;

	int* global_reachable_numbers = (int *) calloc(max_n, sizeof(int));
	global_reachable_numbers[0] = 1;

	int new_numbers = 0;
	int length = 1;
	do {
		new_numbers = 0;

		// get all numbers possible from previous length and try all the buttons from that
		for (int i = 0; i < max_n; i++) {
			if (reachable_numbers[length - 1][i] == 0) {
				continue;
			}

			for (int j = 0; j < button_count; j++) {
				int n = press_button(i, buttons[j]);

				reachable_numbers[length][n] = 1;
				if (global_reachable_numbers[n] != 1) {
					new_numbers += 1;
				}
				global_reachable_numbers[n] = 1;
			}
		}

		printf("New numbers reached with length %d: %d\n", length, new_numbers);
		length += 1;
		if (length >= max_button_length) {
			max_button_length *= 2;
			reachable_numbers = (int **) realloc(reachable_numbers, max_button_length * sizeof(int *));
			for (int i = max_button_length / 2; i < max_button_length; i++) {
				reachable_numbers[i] = (int *) calloc(max_n, sizeof(int)); // we assume this initializes to 0
			}
		}
	} while (new_numbers > 0);

	int total = 0;
	printf("Reachable numbers:\n");
	for (int i = 0; i < max_n; i++) {
		if (global_reachable_numbers[i] == 1) {
			total += i;
		}
	}

	printf("Part 2: %d\n", total);

	fclose(input);
}

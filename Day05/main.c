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

	switch (line[0]) {
		case '*':
			button->op = MULTIPLY;
			button->a = atoi(strndup(line + 1, len - 1));
			break;
		case '/':
			button->op = DIVIDE;
			button->a = atoi(strndup(line + 1, len - 1));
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
					button->a = atoi(strndup(line, i));
					button->b = atoi(strndup(line + i + 2, len - i - 2));
					break;
				}
			}
			if (button->op == REPLACE) {
				break;
			}
			button->op = APPEND;
			button->a = atoi(strndup(line, len));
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
	switch (button->op) {
		case APPEND:
			n *= 10;
			n += button->a;
			break;
		case MULTIPLY:
			n *= button->a;
			break;
		case DIVIDE:
			n /= button->a;
			break;
		case REPLACE:
			n = button_replace(n, button->a, button->b);
			break;
		case OCTAL:
			n = button_octal(n);
			break;
		case BACKSPACE:
			n /= 10;
			break;
	}

	return (n);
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

	return (permutations);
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
	print_button(buttons[0]);
	printf("---\n");

	int* values = (int *) calloc(button_count, sizeof(int));
	for (int i = 0; i < button_count; i++) {
		values[i] = i;
	}

	int max_reachable = 1000; // in case we need to expand, yes this is awful
	int* reachable_numbers = (int *) calloc(max_reachable + 1, sizeof(int));
	for (int i = 1; i <= 3; i++) {
		int button_order_count = 0;
		int** button_orders = get_all_permutations(values, button_count, i, &button_order_count);

		// print_permutations(button_orders, button_order_count, i);
		for (int order = 0; order < button_order_count; order++) {
			int n = calculate_result(buttons, button_orders[order], i);
			if (n > max_reachable) {
				max_reachable = n;
				reachable_numbers = (int *) realloc(reachable_numbers, (max_reachable + 1) * sizeof(int));
			}

			reachable_numbers[n] = 1;
		}
	}

	int total = 0;
	printf("Reachable numbers:\n");
	for (int i = 0; i < max_reachable + 1; i++) {
		if (reachable_numbers[i] == 1) {
			printf("%d\n", i);
			total += i;
		}
	}

	printf("Part 1: %d\n", total);
}

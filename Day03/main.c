#include "../common/utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GROUND 0
#define TREE 1

void print_map(int** map, int rows, int columns) {
	for (int row = 0; row < rows; row++) {
		for (int column = 0; column < columns; column++) {
			char c = '@';
			if (map[row][column] == GROUND) {
				c = '.';
			}
			else if (map[row][column] == TREE) {
				c = '#';
			}
			printf("%c", c);
		}
		printf("\n");
	}
}
int squares_from(int** map, int rows, int columns, int row, int column) {
	int squares = 0;

	int r = row + 1;
	int c = column + 1;
	while (r < rows && c < columns) {
		if (
		(map[row][c] == TREE) &    // top right
		(map[r][column] == TREE) & // bottom left
		(map[r][c] == TREE)) {     // bottom right
			squares += 1;
		}
		r += 1;
		c += 1;
	}

	return (squares);
}

// Can't assume this is in bounds
int check_diagonal_square(int** map, int rows, int columns, int row, int column, int row_offset, int column_offset) {
	// Check nodes counter clockwise
	// offset are the difference between row/column and the next counter clockwise node
	
	// Bounds checks
	// Min row = row
	// Max row = row + row_offset + column_offset
	// Min column = column + column_offset
	// Max column = column + row_offset
	// Remember that (row, column) is always the top left corner of the square meaning there is no way for the row to be out of bounds in the negative
	if (
	(row + row_offset - column_offset >= rows) ||
	(column + column_offset < 0) ||
	(column + row_offset >= columns)
	   ) {
		return (0);
	}

	// Row offset is always going to be negative because it MUST be below the original node as the original is the top left
	// Column offset is always going to be negative OR 0
	// So to "move" through the nodes:
	// (+row_offset, +column_offset)
	// (-column_offset, +row_offset)
	// (-row_offset, -column_offset)

	// printf("(%d, %d) -> (%d, %d)\n", row, column, row + row_offset, column + column_offset);
	// printf("(%d, %d) -> (%d, %d)\n", row, column, row + row_offset - column_offset, column + column_offset + row_offset);
	// printf("(%d, %d) -> (%d, %d)\n", row, column, row - column_offset, column + row_offset);
	if (
	(map[row + row_offset][column + column_offset] == TREE) &
	(map[row + row_offset - column_offset][column + column_offset + row_offset] == TREE) &
	(map[row - column_offset][column + row_offset] == TREE)
	   ) {
		// printf("Found square!\n");
		// map[row][column] = 2;
		// map[row + row_offset][column + column_offset] = 2;
		// map[row + row_offset - column_offset][column + column_offset + row_offset] = 2;
		// map[row - column_offset][column + row_offset] = 2;

		// print_map(map, rows, columns);

		// map[row][column] = TREE;
		// map[row + row_offset][column + column_offset] = TREE;
		// map[row + row_offset - column_offset][column + column_offset + row_offset] = TREE;
		// map[row - column_offset][column + row_offset] = TREE;
		return (1);
	}

	return (0);
}

// Since this is always top left corner
// We know that the next node going counter clockwise can only be in a certain area
// That area being the entire grid down and to the left, always at least one down, but could be on the same column
int squares_from_diagonal(int** map, int rows, int columns, int row, int column) {
	int squares = 0;

	for (int r_offset = 1; row + r_offset < rows; r_offset++) {
		for (int c_offset = 0; column + c_offset >= 0; c_offset--) {
			squares += check_diagonal_square(map, rows, columns, row, column, r_offset, c_offset);
		}
	}

	return (squares);
}

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);

	// Count rows and columns
	int rows = 0;
	int columns = 0;

	char* line = get_next_line(input);
	for (columns = 0; line[columns] != '\n' && line[columns] != '\0'; columns++);

	while (line != NULL) {
		rows += 1;
		line = get_next_line(input);
	}

	// reset file
	fseek(input , 0, SEEK_SET);

	// map[row][column]
	int** map = (int **) calloc(rows, sizeof(int *));
	for (int i = 0; i < rows; i++) {
		map[i] = (int *) calloc(columns, sizeof(int));
	}

	int row = 0;
	int column = 0;
	line = get_next_line(input);
	while (line != NULL) {
		for (int i = 0; line[i] != '\0'; i++) {
			if (line[i] == '.') {
				map[row][column] = GROUND;
			}
			else if (line[i] == '#') {
				map[row][column] = TREE;
			}
			else {
				printf("Ya done goofed cuz what the fuck is '%c' at (%d, %d)\n", line[i], row, column);
				exit(1);
			}
			column += 1;
		}
		line = get_next_line(input);
		row += 1;
		column = 0;
	}

	// print_map(map, rows, columns);

	int total_squares_p1 = 0;
	int total_squares_p2 = 0;
	// How many squares have position [row][column] as the top left tree?
	for (int row = 0; row < rows; row++) {
		for (int column = 0; column < columns; column++) {
			if (map[row][column] == TREE) {
				total_squares_p1 += squares_from(map, rows, columns, row, column);
				total_squares_p2 += squares_from_diagonal(map, rows, columns, row, column);
			}
		}
	}

	printf("Part 1: %d\n", total_squares_p1);
	printf("Part 2: %d\n", total_squares_p2);
}

#ifndef UTILS_H
# define UTILS_H

#include <stdio.h>
#include <stdint.h>

FILE* open_file_read(const char* file_path);
FILE* open_file_write(const char* file_path);
FILE* open_file_read_write(const char* file_path);
char* get_next_line(FILE* file);

char** parse_grid(FILE* file, size_t* rows, size_t* columns);
void print_grid(char** grid, size_t rows, size_t columns);
char grid_get(char** grid, int64_t row, int64_t column, size_t rows, size_t columns);
int grid_set(char** grid, int64_t row, int64_t column, size_t rows, size_t columns, char c);

#endif

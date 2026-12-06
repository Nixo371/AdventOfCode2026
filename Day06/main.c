#include "../common/utils.h"

#include "hashtable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_Light {
	int id;
	int* connections;
	int connections_count;
} Light;

typedef struct s_LightList {
	Light** lights;
	int capacity;
	int count;
} LightList;

Light* init_light(int id) {
	Light* light = (Light *) malloc(sizeof(Light));

	light->id = id;
	light->connections = (int *) calloc(4, sizeof(int)); // since lights are connected orthogonally there can only be a maximum of 4 connections
	light->connections_count = 0;

	return (light);
}

void light_add_connection(Light* light, int id) {
	for (int i = 0; i < light->connections_count; i++) {
		if (light->connections[i] == id) {
			return; // already in there baby
		}
	}

	light->connections[light->connections_count] = id;
	light->connections_count += 1;
}

void insert_light(LightList* light_list, Light* light) {
	if (light_list->count >= light_list->capacity) {
		light_list->capacity *= 2;
		light_list->lights = (Light **) realloc(light_list->lights, light_list->capacity * sizeof(Light *));
	}

	light_list->lights[light_list->count] = light;
	light_list->count += 1;
}

void add_connection(LightList* light_list, HashTable* light_table, int id_a, int id_b) {
	Light* a = NULL;
	Light* b = NULL;

	char id_a_str[10] = { 0 };
	char id_b_str[10] = { 0 };
	sprintf(id_a_str, "%d", id_a);
	sprintf(id_b_str, "%d", id_b);

	if (hashtable_exists(light_table, id_a_str)) {
		a = light_list->lights[hashtable_get_int(light_table, id_a_str)];
	}
	else {
		a = init_light(id_a);
		hashtable_insert_int(light_table, id_a_str, light_list->count);
		insert_light(light_list, a);
	}

	if (hashtable_exists(light_table, id_b_str)) {
		b = light_list->lights[hashtable_get_int(light_table, id_b_str)];
	}
	else {
		b = init_light(id_b);
		hashtable_insert_int(light_table, id_b_str, light_list->count);
		insert_light(light_list, b);
	}

	// in theory this is initialized properly now
	light_add_connection(a, id_b);
	light_add_connection(b, id_a);
}

// returns all the numbers in an ordered list, meaning the first number is the origin, and the rest are connections to the first
// since at most one light can connect to 4 others, lists are of size 5, with -1 value to indicate that there are no more
int* parse_line(char* line) {
	int* connections = (int *) calloc(5, sizeof(int));
	int connection_count = 0;

	int start_i = 0;
	for (int i = 0; line[i] != '\0'; i++) {
		if (line[i] == '-' || line[i] == ',') {
			char* n = strndup(line + start_i, i - start_i);
			connections[connection_count] = atoi(n);
			start_i = i + 1;
			connection_count += 1;
			free(n);
		}
	}
	char* n = strndup(line + start_i, strlen(line) - start_i);
	connections[connection_count] = atoi(n);
	connection_count += 1;
	free(n);

	while (connection_count < 5) {
		connections[connection_count] = -1;
		connection_count += 1;
	}

	return (connections);
}

Light* get_light(LightList* lights, HashTable* light_table, int id) {
	char id_str[10] = { 0 };
	sprintf(id_str, "%d", id);
	Light* light = lights->lights[hashtable_get_int(light_table, id_str)];

	return (light);
}

char* format_number(int n, int length) {
	char* str = (char *) calloc(length + 1, sizeof(char));

	int n_len = 0;
	int i = n;
	if (i == 0) {
		n_len = 1;
	}
	while (i != 0) {
		n_len += 1;
		i = i / 10;
	}

	// printf("%d (%d)\n", n, n_len);

	int padding = length - n_len;
	int left_padding = padding / 2; // in case of odd number, right padding gets the extra
	int right_padding = padding - left_padding;
	// printf("Padding: %d (%d | %d)\n", padding, left_padding, padding - left_padding);

	i = 0;
	for (i = 0; i < left_padding; i++) {
		sprintf(str + i, " ");
	}
	sprintf(str + i, "%d", n);
	i += n_len;
	for (int j = 0; j < right_padding; j++) {
		sprintf(str + i + j, " ");
	}

	str[length] = '\0';

	return (str);
}

// this assumes we've scanned the WHOLE network meaning we can start by figuring out the grid size just by how many there are
void print_network(int** grid, int side_length) {
	for (int row = 0; row < side_length; row++) {
		for (int col = 0; col < side_length; col++) {
			printf("%s", format_number(grid[row][col], 4));
			if (col != side_length - 1) {
				printf("--");
			}
		}
		printf("\n");
		if (row == side_length - 1) {
			continue;
		}
		for (int i = 0; i < side_length; i++) {
			printf(" |    ");
		}
		printf("\n");
	}
}

// we assume we are passed in a value that can be computed
int calculate_id(int** grid, LightList* lights, HashTable* light_table, int row, int col) {
	Light* above = get_light(lights, light_table, grid[row - 1][col]);
	Light* left = get_light(lights, light_table, grid[row][col - 1]);

	int wrong_id = grid[row - 1][col - 1];

	for (int a = 0; a < above->connections_count; a++) {
		for (int l = 0; l < left->connections_count; l++) {
			if ((above->connections[a] == left->connections[l]) && above->connections[a] != wrong_id) {
				return (above->connections[a]);
			}
		}
	}
	
	return (-1); // should not happen
}

void do_the_thing(LightList* lights, HashTable* light_table) {
	// assume it's a square grid
	int side_length = 0;
	while (side_length * side_length != lights->count) {
		side_length += 1;
	}

	int** grid = (int **) calloc(side_length, sizeof(int *));
	for (int i = 0; i < side_length; i++) {
		grid[i] = (int *) calloc(side_length, sizeof(int));
	}

	// starting at the top left with the first light we find with only 2 connections
	for (int i = 0; i < lights->count; i++) {
		if (lights->lights[i]->connections_count == 2) {
			grid[0][0] = lights->lights[i]->id;
			break;
		}
	}

	// now we go around (side_length - 2) nodes with 3 connections :)
	int prev_id = grid[0][0];

	// top row
	for (int i = 0; i < side_length - 1; i++) {
		Light* light = get_light(lights, light_table, grid[0][i]); // this light
		// find the next one
		for (int c = 0; c < light->connections_count; c++) {
			Light* next_light = get_light(lights, light_table, light->connections[c]);
			// not prev
			if (next_light->id == prev_id) {
				continue;
			}
			// only edges (3 connections)
			if (next_light->connections_count == 4) {
				continue;
			}

			grid[0][i + 1] = next_light->id;
			prev_id = grid[0][i];
			break;
		}
	}
	prev_id = grid[0][0];
	// left column
	for (int i = 0; i < side_length - 1; i++) {
		Light* light = get_light(lights, light_table, grid[i][0]); // this light
		// find the next one
		for (int c = 0; c < light->connections_count; c++) {
			Light* next_light = get_light(lights, light_table, light->connections[c]);
			// not the 2nd from the top row (prevents accidentally doing the same thing lol)
			if (next_light->id == grid[0][1]) {
				continue;
			}
			// not prev
			if (next_light->id == prev_id) {
				continue;
			}
			// only edges (3 connections)
			if (next_light->connections_count == 4) {
				continue;
			}

			grid[i + 1][0] = next_light->id;
			prev_id = grid[i][0];
			break;
		}
	}

	// now we can get any cell since we know all the left and all the top
	// 1 2 3
	// 4 5 6
	// 7 8 9
	// To find 5 we know it's both in 2's connections and 4's connections and it's not 1
	// we can do this repeatedly as we fill in all the slots
	
	for (int row = 1; row < side_length; row++) {
		for (int col = 1; col < side_length; col++) {
			grid[row][col] = calculate_id(grid, lights, light_table, row, col);
			if (grid[row][col] == 1 || grid[row][col] == 2 || grid[row][col] == 3 || grid[row][col] == 2026) {
				printf("%d: (%d, %d)\n", grid[row][col], row, col);
			}
		}
	}

	// print_network(grid, side_length);
	printf("Middle Tile ID: %d\n", grid[side_length / 2][side_length / 2]);
}

int main(int argc, char *argv[]) {
	char* file_name = "input";
	if (argc > 1) {
		file_name = argv[1];
	}
	FILE* input = open_file_read(file_name);

	LightList* light_list = (LightList *) malloc(sizeof(LightList));
	light_list->capacity = 100;
	light_list->count = 0;
	light_list->lights = (Light **) calloc(light_list->capacity, sizeof(Light *));

	HashTable* lights_table = hashtable_create();

	char* line = get_next_line(input);
	while (line != NULL) {
		int* connections = parse_line(line);

		for (int i = 1; i < 5 && connections[i] != -1; i++) {
			add_connection(light_list, lights_table, connections[0], connections[i]);
		}

		free(connections);
		free(line);
		line = get_next_line(input);
	}

	printf("Light count: %d\n", light_list->count);
	do_the_thing(light_list, lights_table);

	fclose(input);
}

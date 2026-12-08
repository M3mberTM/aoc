#include <corecrt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct ArrayDimensions{
    int rows;
    int cols;
};

void getSquares(FILE *file);
void get_rotated_squares(FILE *file);

int main()
{
    FILE *file = NULL;

    errno_t err = fopen_s(&file, "./inputs/aoc03test.txt", "r");

    if (err != 0)
    {
        printf("Error opening file!\n");
        return 1;
    }
    
    // getSquares(file);
    get_rotated_squares(file);
    fclose(file);
    return 0;
}

char *allocate_array_memory(int row, int col){
    return malloc(row * col * sizeof(char));
}

void fill_array(FILE *file, char *map, int rows, int cols) {
    rewind(file);

    int row = 0;
    int col = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            row++;
            if (row > rows) {
                return;
            }
            col = 0;
        } else {
            map[row * cols + col] = ch;
            col++;
        }
    }
}

struct ArrayDimensions get_arr_dimensions(FILE *file) {
    int rows = 0;
    int cols = 0;
    int ch;
    bool ends_in_newline = false;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            rows++;
            ends_in_newline = true;
        } else if (rows == 0) {
            // assumption is that the whole file is a big square so the cols are the same in each row
            cols++;
            ends_in_newline = false;
        } else {
            ends_in_newline = false;
        }
    }

    if (!ends_in_newline) {
        rows++;
    }
    
    struct ArrayDimensions dimensions = {.rows = rows, .cols = cols};
    return dimensions;
}

bool is_tree_at_position(char *map, int row, int col, int totalCols) {
    return map[row*totalCols + col] == '#';
}

void getSquares(FILE *file) {
    
    struct ArrayDimensions dimensions = get_arr_dimensions(file);
    char *map = allocate_array_memory(dimensions.rows, dimensions.cols);
    if (map == NULL) {
        printf("Memory allocation error. Exiting app;");
        return;
    }
    fill_array(file, map, dimensions.rows, dimensions.cols);
    
    int row;
    int col1;
    int totalTrees = 0;
    for (row = 0; row < dimensions.rows; row++){
        for (col1 = 0; col1 < dimensions.cols; col1++) {
            if (is_tree_at_position(map, row, col1, dimensions.cols)) {
                int col2;
                for (col2 = col1+1; col2 < dimensions.cols; col2++) {
                    if (is_tree_at_position(map, row, col2, dimensions.cols)) {
                        int distance = col2 - col1;
                        if (row+distance >= dimensions.rows){
                            // cannot go past array rows. Unallocated memory. Unpredictable!
                            break;
                        }
                        if (is_tree_at_position(map, row+distance, col1, dimensions.cols) &&
                            is_tree_at_position(map, row+distance, col2, dimensions.cols) ) {
                            totalTrees++;
                        }
                    } 
                } 
            }
        }
    }
    // free up the memory from the array to avoid a memory leak
    free(map);
    printf("Total trees: %d", totalTrees);
}


struct Point {
    int x;
    int y;
};

struct Point get_point_from_1d_arr(int array_cols, int index) {
    int row = index / array_cols;
    int col = index % array_cols;
    return (struct Point){.x = col, .y = row};
}

bool is_point_in_bounds(struct Point point, int rows, int cols) {
    return point.x >= 0 && point.x < cols && point.y >= 0 && point.y < rows;
}

bool are_corners_trees(char *map, struct ArrayDimensions dimensions, struct Point corner1, struct Point corner2) {
    if (!is_point_in_bounds(corner1, dimensions.rows, dimensions.cols)) {
        return false;
    }
    if (!is_point_in_bounds(corner2, dimensions.rows, dimensions.cols)) {
        return false;
    }

    if(map[corner1.y * dimensions.cols + corner1.x] != '#') {
        return false;
    }
    if(map[corner2.y * dimensions.cols + corner2.x] != '#') {
        return false;
    }

    return true;
}

void get_rotated_squares(FILE *file) {
    
    struct ArrayDimensions dimensions = get_arr_dimensions(file);
    char *map = allocate_array_memory(dimensions.rows, dimensions.cols);
    if (map == NULL) {
        printf("Memory allocation error. Exiting app;");
        return;
    }
    fill_array(file, map, dimensions.rows, dimensions.cols);
    
    int i, j;
    int totalTrees = 0;


    // vectors used. dx = x2 - x1. dy = y2 - y1. (-dy, dx)
    
    for (i = 0; i < dimensions.rows * dimensions.cols; i++) {
        if (map[i] != '#') {
            continue;
        }
        for (j = i + 1; j < dimensions.rows * dimensions.cols; j++) {
            if (map[j] != '#') {
                continue;
            }
            struct Point point1 = get_point_from_1d_arr(dimensions.cols, i);
            struct Point point2 = get_point_from_1d_arr(dimensions.cols, j);
            int dx = point2.x - point1.x;
            int dy = point2.y - point1.y;
            // rotation into one direction
            struct Point point3 = {.x = point1.x - dy, .y = point1.y + dx};
            struct Point point4 = {.x = point2.x - dy, .y = point2.y + dx};
            // rotation into the other direction
            struct Point point5 = {.x = point1.x + dy, .y = point1.y - dx};
            struct Point point6 = {.x = point2.x + dy, .y = point2.y - dx};

            if (are_corners_trees(map, dimensions, point3, point4)) {
                totalTrees++; 
            }
            if (are_corners_trees(map, dimensions, point5, point6)) {
                totalTrees++; 
            }
        }    
    }    
    // free up the memory from the array to avoid a memory leak
    free(map);
    printf("Total trees: %d", totalTrees);
}

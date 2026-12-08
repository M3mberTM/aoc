#include <corecrt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct ArrayDimensions{
    int rows;
    int cols;
};

void getSquares(FILE *file);

int main()
{
    FILE *file = NULL;

    errno_t err = fopen_s(&file, "./inputs/aoc03.txt", "r");

    if (err != 0)
    {
        printf("Error opening file!\n");
        return 1;
    }
    
    getSquares(file);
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

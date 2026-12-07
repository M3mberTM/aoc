#include <stdio.h>
#include <stdlib.h>

void getMostCommonIDs(FILE *file);
void getLeastCommonIDs(FILE *file);

struct Entry{
    long id;
    long count;
};

int main()
{
    FILE *file = fopen("./inputs/aoc01_01.txt", "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    
    getLeastCommonIDs(file);
    fclose(file);
    return 0;
}

void getMostCommonIDs(FILE *file){
    // since all Ids are less than 1000 but more than 100, just declare array of 1000 that is the count
    long counts[1000] = {0};
    char buffer[10];
    char *end;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        long num = strtol(buffer, &end, 10);
        counts[num] = counts[num] + 1;
    }
    // now just get the top 3 counts from this
    
    struct Entry topNums[3] = {0};
    int i = 0;
    for (i = 0; i < (int) (sizeof(counts) / sizeof(counts[0])); i++) {
        long element = counts[i];
        if (element > topNums[0].count) {
            // the element is the biggest so far! 
            topNums[2] = topNums[1];
            topNums[1] = topNums[0];
            topNums[0].count = element;
            topNums[0].id = i;
        } else if (element > topNums[1].count) {
            topNums[2] = topNums[1];
            topNums[1].count = element;
            topNums[1].id = i;
        } else if (element > topNums[2].count) {
            topNums[2].count = element;
            topNums[2].id = i;
        }
    }

    printf("%ld\n", topNums[0].id * topNums[1].id * topNums[2].id);
}

void getLeastCommonIDs(FILE *file){
    // since all Ids are less than 1000 but more than 100, just declare array of 1000 that is the count
    long counts[1000] = {0};
    char buffer[10];
    char *end;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        long num = strtol(buffer, &end, 10);
        counts[num] = counts[num] + 1;
    }
    // now just get the top 3 counts from this
    
    struct Entry topNums[3] = {
        {.id = 0, .count = 999},
        {.id = 0, .count = 999},
        {.id = 0, .count = 999}
    };
    int i = 0;
    for (i = 0; i < (int) (sizeof(counts) / sizeof(counts[0])); i++) {
        long element = counts[i];
        if (element == 0) {
            continue; 
        }
        if (element < topNums[0].count) {
            // the element is the biggest so far! 
            topNums[2] = topNums[1];
            topNums[1] = topNums[0];
            topNums[0].count = element;
            topNums[0].id = i;
        } else if (element < topNums[1].count) {
            topNums[2] = topNums[1];
            topNums[1].count = element;
            topNums[1].id = i;
        } else if (element < topNums[2].count) {
            topNums[2].count = element;
            topNums[2].id = i;
        }
    }

    printf("%ld\n", topNums[0].id * topNums[1].id * topNums[2].id);
}

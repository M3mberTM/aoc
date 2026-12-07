#include <corecrt.h>
#include <stdio.h>

void getStepCount(FILE *file);
void getLongestSteps(FILE *file);

int main()
{
    FILE *file = NULL;

    errno_t err = fopen_s(&file, "./inputs/aoc02.txt", "r");

    if (err != 0)
    {
        printf("Error opening file!\n");
        return 1;
    }
    // getStepCount(file);
    getLongestSteps(file);

    fclose(file);
    return 0;
}

void getStepCount(FILE *file) {
    
    int ch;
    int prev = 0; 
    int curr = 0;// since we are starting at r already

    int totalSteps = 0;
    while ((ch = fgetc(file)) != EOF) {
        prev = curr;

        switch (ch) {
            case 'r':
                curr = 0;
                break;
            case 'o':
                curr = 1;
                break;
            case 'y':
                curr = 2;
                break;
            case 'g':
                curr = 3;
                break;
            case 'b':
                curr = 4;
                break;
            case 'v':
                curr = 5;
                break;
            default: 
                curr = -1;
                break;
        }
        if (prev == -1 || curr == -1) {
            continue;  
        }

        if (prev >= curr) {
            totalSteps = totalSteps + 6 - prev + curr;
        } else {
            totalSteps = totalSteps + curr - prev;
        }
    }
    printf("Total steps overall: %d", totalSteps);
}

// gets the distance to the furthest non empty index from the current index and returns it 
int getFurthestNonEmptyIndex(int indices[], int currentIndex) {
    int maxDistance = 5;
    int currentDistance;

    for (currentDistance = maxDistance; currentDistance > 0; currentDistance--) {
        if (indices[(currentIndex + currentDistance) % 6] > 0) {
            return currentDistance;
        }
    }

    return -1;
}

void getLongestSteps(FILE *file){

    int ch;
    int steps[6] = {0};

    int totalSteps = 0;
    while ((ch = fgetc(file)) != EOF) {
        switch (ch) {
            case 'r':
                steps[0] = steps[0] + 1;
                break;
            case 'o':
                steps[1] = steps[1] + 1;
                break;
            case 'y':
                steps[2] = steps[2] + 1;
                break;
            case 'g':
                steps[3] = steps[3] + 1;
                break;
            case 'b':
                steps[4] = steps[4] + 1;
                break;
            case 'v':
                steps[5] = steps[5] + 1;
                break;
            default: 
                break;
        }
    }

    totalSteps += steps[0] * 6;
    steps[0] = 0;
    int i;
    int currIndex = 0; 
    for (i = 0; i < 6; i++) {
        // printf("Current index: %d - %d\n", currIndex, totalSteps);
        int distance = getFurthestNonEmptyIndex(steps, currIndex); 
        if (distance < 0) {
            break;
        }
        currIndex = (currIndex + distance) % 6;
        totalSteps += distance + (steps[currIndex] - 1) * 6;
        steps[currIndex] = 0;
    }

    printf("%d", totalSteps);

}

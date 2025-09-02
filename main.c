#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long startSeconds = 0;
long long startNanoseconds = 0;
double startTime = 0.0;
long long endSeconds = 0;
long long endNanoseconds = 0;
double endTime = 0.0;

void startTimer(){
    struct timespec now;
    timespec_get(&now, TIME_UTC);
    startSeconds = (long long)now.tv_sec;
    startNanoseconds = (long long)now.tv_nsec;
}

double endTimer(){
    struct timespec now;
    timespec_get(&now, TIME_UTC);
    endSeconds = (long long)now.tv_sec;
    endNanoseconds = (long long)now.tv_nsec;
    long long diff = endSeconds - startSeconds;
    long long diffNano = endNanoseconds - startNanoseconds;
    return (double)diff + ((double)diffNano / 1000000000.0);
}

#define MAX_GRID_SIZE 1000
#define MAX_LINE_SIZE 1000
char grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
int gridWidth = 0, gridHeight = 0, gridMinElement = 1, gridMaxElement = 1, boxHeight = 1, boxWidth = 1;

int scan(int low, int high){

    int x = 0;
    
    char input[1000];
    for(int i=0;i<1000;i++){
        input[i] = 0;
    }

    while(1){
        char* r = fgets(input, sizeof(input), stdin);

        if(r <= 0){
            printf("Invalid input. Enter a valid string of characters.\n");
        }else{
            x = 0;
            for(int i=0;i<8;i++){
                if(r[i] != '\n' && r[i] != 0){
                    x *= 10;
                    x += r[i] - '0';
                }else{
                    break;
                }
            }
            if(x < low || x > high){
                printf("Invalid input. Number must be in the range [%i, %i].\n", low, high);
            }else{
                break;
            }
        }
    }
}

void getGridInput(){
    for(int i=0;i<MAX_GRID_SIZE;i++){
        for(int j=0;j<MAX_GRID_SIZE;j++){
            grid[i][j] = 0;
        }
    }

    char line[MAX_LINE_SIZE][MAX_LINE_SIZE];
    
    printf("Input the grid on N lines, indicating the N rows of the grid.\n");
    printf(" - Numbers 1-N represent grid numbers.\n");
    printf(" - Number 0 represents a space.\n");
    printf(" - Negative numbers represent that many consecutive spaces.\n");
    printf(" - All other characters will be ignored.\n");
    printf(" - After inputting the grid, type an empty line to finish.\n\n");

    int currentRow = 0;
    for(; currentRow < MAX_LINE_SIZE; currentRow++){
        char invalid = 1;
        while(invalid){
            for(int i=0;i<MAX_LINE_SIZE;i++){
                line[currentRow][i] = 0;
            }
                
            char* r = fgets(line[currentRow], sizeof(line[currentRow]), stdin);

            invalid = 0;
            if(r <= 0){
                invalid = 1;
                printf("Invalid input. Enter a valid string of characters with length 0-%i for this row.\n", MAX_GRID_SIZE);
            }
        }

        char spaces = 0;
        char curr = -1;
        char endLine = 0;
        int j = 0;
        for(int i=0;i<MAX_LINE_SIZE;i++){
            switch(line[currentRow][i]){
                case '-':
                    spaces = 1;
                    break;
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    if(curr == -1) curr = 0;
                    curr *= 10; curr += line[currentRow][i] - '0';
                    if(curr >= MAX_GRID_SIZE){
                        printf("Number in line %i beginning with %i was outside the range [%i, %i].\n\n", currentRow, curr, -1 * MAX_GRID_SIZE, MAX_GRID_SIZE);
                        exit(1);
                    }
                    break;
                default:
                    if(curr > 0){
                        if(spaces){
                            for(int k=0;k<curr;k++){
                                if(j >= MAX_GRID_SIZE){
                                    endLine = 1; break;
                                }
                                grid[currentRow][j] = 0;
                                j++;
                            }
                        }else{
                            if(j >= MAX_GRID_SIZE){
                                endLine = 1; break;
                            }
                            grid[currentRow][j] = curr;
                            j++;
                        }
                    }else{
                        if(curr == 0){
                            if(j >= MAX_GRID_SIZE){
                                endLine = 1; break;
                            }
                            grid[currentRow][j] = 0;
                            j++;
                        }
                    }
                    curr = -1;
                    spaces = 0;
                    break;
            }

            if(line[currentRow][i] == '\n' || line[currentRow][i] == 0) break;
            if(endLine) break;
        }

        if(line[currentRow][0] == '\n'){
            gridHeight = currentRow;
            break;
        }
    }

    printf("Enter the number of columns (1-%i): ", MAX_GRID_SIZE);
    gridWidth = scan(1, MAX_GRID_SIZE);
    
    printf("Enter the sub-box height (1-%i): ", MAX_GRID_SIZE);
    boxHeight = scan(1, MAX_GRID_SIZE);

    printf("Enter the sub-box width (1-%i): ", MAX_GRID_SIZE);
    boxWidth = scan(1, MAX_GRID_SIZE);
    
    printf("Enter the minimum possible element (1-%i): ", MAX_GRID_SIZE);
    gridMinElement = scan(1, MAX_GRID_SIZE);

    printf("Enter the maximum possible element (1-%i): ", MAX_GRID_SIZE);
    gridMaxElement = scan(1, MAX_GRID_SIZE);
    
}

void printGrid(char printLineNumbers){

    for(int i=0;i<gridHeight;i++){
        if(printLineNumbers){
            printf("%i: ", i + 1);
        }
        for(int j=0;j<gridWidth;j++){
            printf("%i ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

char isValid(int r, int c, char x) {
    for (int i = 0; i < gridHeight; i++) {
        if (grid[i][c] == x) return 0;
    }
    for (int i = 0; i < gridWidth; i++) {
        if (grid[r][i] == x) return 0;
    }
    int startRow = (r / boxHeight) * boxHeight;
    int startCol = (c / boxWidth) * boxWidth;
    for (int i = 0; i < boxHeight; i++) {
        for (int j = 0; j < boxWidth; j++) {
            if (grid[startRow + i][startCol + j] == x) return 0;
        }
    }
    return 1;
}

int numSolutions = 0;

void solveGrid(char print) {
    for (int r = 0; r < gridHeight; r++) {
        for (int c = 0; c < gridWidth; c++) {
            if (grid[r][c] == 0) {
                for (char x = gridMinElement; x <= gridMaxElement; x++) {
                    if (isValid(r, c, x)) {
                        grid[r][c] = x;
                        solveGrid(print); // continue with this placement
                        grid[r][c] = 0; // undo if failed
                    }
                }
                return; // no valid digit, backtrack
            }
        }
    }
    numSolutions++;
    if(print){
        printf("----- SOLUTION %i -----\n", numSolutions);
        printGrid(1);
    }
    return; // all cells filled
}


int main(){

    while(1){
        getGridInput();

        printGrid(1);

        numSolutions = 0;
        startTimer();
        solveGrid(1);
        printf("%i solutions found in %f seconds.\n\n", numSolutions, endTimer());
    }
}

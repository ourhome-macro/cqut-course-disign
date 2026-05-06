#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

int queen_cols[BOARD_SIZE];
int solution_count = 0;
FILE *result_file = 0;

int is_safe_position(int row, int col)
{
    int i;

    for (i = 0; i < row; i++) {
        int used_col = queen_cols[i];
        if (used_col == col) {
            return 0;
        }
        if (abs(row - i) == abs(col - used_col)) {
            return 0;
        }
    }

    return 1;
}

void print_solution(FILE *output)
{
    int row;
    int col;

    if (output == 0) {
        return;
    }

    fprintf(output, "Solution %d:\n", solution_count);
    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            fprintf(output, "%c ", queen_cols[row] == col ? 'Q' : '.');
        }
        fprintf(output, "\n");
    }
    fprintf(output, "\n");
}

void solve_queens(int row)
{
    int col;

    if (row == BOARD_SIZE) {
        solution_count++;
        print_solution(stdout);
        print_solution(result_file);
        return;
    }

    for (col = 0; col < BOARD_SIZE; col++) {
        if (is_safe_position(row, col)) {
            queen_cols[row] = col;
            solve_queens(row + 1);
        }
    }
}

int main(void)
{
    int i;

    for (i = 0; i < BOARD_SIZE; i++) {
        queen_cols[i] = -1;
    }

    result_file = fopen("queens_result.txt", "w");
    if (result_file == 0) {
        printf("Cannot open queens_result.txt. Results will only be printed on screen.\n");
    }

    solve_queens(0);
    printf("Total solutions: %d\n", solution_count);
    if (result_file != 0) {
        fprintf(result_file, "Total solutions: %d\n", solution_count);
        fclose(result_file);
    }

    return 0;
}

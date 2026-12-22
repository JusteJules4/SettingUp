/*
** EPITECH PROJECT, 2026
** setting_up
** File description:
** Detects the largest empty square on the board
** and replaces it with 'X's
*/

#include "../include/my.h"
#include <stdlib.h>
#include <unistd.h>

char **replace_largest_square(char **board, int *max)
{
    int start_row = max[1] - max[0] + 1;
    int start_col = max[2] - max[0] + 1;

    if (max[0] == 0)
        return (board);
    for (int i = start_row; i <= max[1]; i++)
        for (int j = start_col; j <= max[2]; j++)
            board[i][j] = 'x';
    return (board);
}

static int *init_max(void)
{
    int *max = malloc(sizeof(int) * 3);

    if (!max)
        return (NULL);
    max[0] = 0;
    max[1] = 0;
    max[2] = 0;
    return (max);
}

static void save_max(int *max, int value, int row, int col)
{
    max[0] = value;
    max[1] = row;
    max[2] = col;
}

int assign_values(char *line, int *dp, int col, int diagonal)
{
    int min;

    if (line[col] == 'o')
        return (0);
    if (col == 0)
        return (1);
    min = get_min(dp[col], dp[col - 1], diagonal);
    return (min + 1);
}

void process_row(char *line, int *dp, dp_state_t *state)
{
    int col = 0;
    int diagonal = 0;
    int temp;

    while (col < state->width) {
        temp = dp[col];
        dp[col] = assign_values(line, dp, col, diagonal);
        if (dp[col] > state->max[0])
            save_max(state->max, dp[col], state->row, col);
        diagonal = temp;
        col++;
    }
}

int *get_max(char **board, int *dp, dp_state_t *state, int height)
{
    int row = 0;

    while (row < height) {
        state->row = row;
        process_row(board[row], dp, state);
        row++;
    }
    free(dp);
    return (state->max);
}

int *get_largest_square(char **board, int height, int width)
{
    int *dp = malloc(sizeof(int) * width);
    int *max = init_max();
    dp_state_t state;
    int col = 0;

    if (!dp || !max) {
        write(2, "setting_up: malloc error\n", 25);
        free(dp);
        free(max);
        return (NULL);
    }
    while (col < width) {
        dp[col] = 0;
        col++;
    }
    state.width = width;
    state.row = 0;
    state.max = max;
    return (get_max(board, dp, &state, height));
}

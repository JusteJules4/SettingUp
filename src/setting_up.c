/*
** EPITECH PROJECT, 2026
** setting_up
** File description:
** Finds the largest possible square on a '.' board
** with 'o' obstacles, and represents it with 'X's
*/

#include "../include/my.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>

static void free_board(char **board, int row)
{
    if (!board)
        return;
    while (row >= 0) {
        free(board[row]);
        row--;
    }
    free(board);
}

static int print_board(char **board, int height, int width)
{
    for (int row = 0; row < height; row++) {
        write(1, board[row], width);
        my_putchar('\n');
    }
    return (0);
}

static char **malloc_board(int height, int width)
{
    char **board = malloc(sizeof(char *) * height);
    int row = 0;

    if (!board) {
        write(2, "setting_up: malloc error\n", 25);
        return (NULL);
    }
    while (row < height) {
        board[row] = malloc(width + 1);
        if (!board[row]) {
            write(2, "setting_up: malloc error\n", 25);
            free_board(board, row - 1);
            return (NULL);
        }
        row++;
    }
    return (board);
}

static char **get_board(char *map, int height, int width, int i)
{
    int row = 0;
    int col = 0;
    char **board = malloc_board(height, width);

    if (!board) {
        write(2, "setting_up: get error\n", 22);
        return (NULL);
    }
    while (map[i] != '\0' && row < height) {
        while (col < width) {
            board[row][col] = map[i];
            col++;
            i++;
        }
        row++;
        i++;
        col = 0;
    }
    return (board);
}

int board_handler(char *map, int height, int width)
{
    int i = 0;
    char **board;
    int *max;
    int result;

    if (verify_map(map, &i, &height, &width) == -1)
        return (84);
    board = get_board(map, height, width, i);
    if (!board)
        return (84);
    max = get_largest_square(board, height, width);
    if (!max) {
        free_board(board, height - 1);
        return (84);
    }
    board = replace_largest_square(board, max);
    free(max);
    result = print_board(board, height, width);
    free_board(board, height - 1);
    return (result);
}

static void apply_pattern(char *map, char *pattern, int size, int *i)
{
    int character = 0;
    int col = 0;
    int pattern_len = my_strlen(pattern);

    while (*i < size * (size + 1) - 1) {
        if (character == pattern_len)
            character = 0;
        if (col == size) {
            col = 0;
            map[*i] = '\n';
            (*i)++;
        }
        map[*i] = pattern[character];
        (*i)++;
        col++;
        character++;
    }
}

int pattern_method(int size, char *pattern)
{
    char *map;
    int i = 0;
    int result;

    map = malloc(size * (size + 1) - 1);
    if (!map) {
        write(2, "setting_up: malloc error\n", 25);
        return (84);
    }
    apply_pattern(map, pattern, size, &i);
    map[i] = '\n';
    map[i + 1] = '\0';
    result = board_handler(map, size, size);
    free(map);
    if (result == 84)
        return (84);
    return (0);
}

char *read_file(struct stat *sb, int fd)
{
    int bytes;
    char *map = malloc(sb->st_size + 1);

    if (!map)
        return (NULL);
    bytes = read(fd, map, sb->st_size);
    close(fd);
    if (bytes <= 0) {
        write(2, "setting_up: read error\n", 23);
        free(map);
        return (NULL);
    }
    map[bytes] = '\0';
    return (map);
}

int file_method(char *file)
{
    int fd = open(file, O_RDONLY);
    struct stat sb;
    char *map;
    int result;

    if (fd == -1) {
        write(2, "setting_up: open error\n", 23);
        return (84);
    }
    if (lstat(file, &sb) == -1) {
        write(2, "setting_up: lstat error\n", 24);
        close(fd);
        return (84);
    }
    map = read_file(&sb, fd);
    if (!map)
        return (84);
    result = board_handler(map, 0, 0);
    free(map);
    return (result);
}

int setting_up(int ac, char **av)
{
    int size;

    if (ac == 2)
        return (file_method(av[1]));
    if (ac == 3) {
        size = my_getnbr(av[1]);
        if (size <= 0) {
            write(2, "setting_up: incorrect size\n", 28);
            return (84);
        }
        return (pattern_method(size, av[2]));
    }
    write(2, "setting_up: arguments error\n", 28);
    return (84);
}

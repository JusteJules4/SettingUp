/*
** EPITECH PROJECT, 2026
** verify_map
** File description:
** Verifies that the map is valid
*/

#include "../include/my.h"
#include <unistd.h>

int get_height(char *map, int *i)
{
    int height = 0;

    while (map[*i] >= '0' && map[*i] <= '9') {
        height = height * 10 + map[*i] - '0';
        (*i)++;
    }
    if (height <= 0 || map[*i] != '\n') {
        write(2, "setting_up: incorrect size error\n", 33);
        return (-1);
    }
    (*i)++;
    return (height);
}

int get_width(char *map, int j)
{
    int width = 0;

    while (map[j] != '\n' && map[j] != '\0') {
        j++;
        width++;
    }
    return (width);
}

int verify_line(char *map, int *j, int *width)
{
    int col_count = 0;

    while (map[*j] != '\n' && map[*j] != '\0') {
        if (map[*j] != 'o' && map[*j] != '.') {
            write(2, "setting_up: character error\n", 28);
            return (-1);
        }
        (*j)++;
        col_count++;
    }
    if (map[*j] != '\n') {
        write(2, "setting_up: column not ending with newline\n", 44);
        return (-1);
    }
    if (col_count != *width) {
        write(2, "setting_up: column count error\n", 31);
        return (-1);
    }
    (*j)++;
    return (0);
}

int verify_rows(int row_count, int *height)
{
    if (row_count != *height) {
        write(2, "setting_up: row count error\n", 28);
        return (-1);
    }
    return (0);
}

int verify_map(char *map, int *i, int *height, int *width)
{
    int j = 0;
    int row_count = 0;
    int len = my_strlen(map);

    if (*height == 0 && *width == 0) {
        *height = get_height(map, i);
        j = *i;
        *width = get_width(map, j);
    }
    if (*height == -1)
        return (-1);
    while (j < len) {
        if (verify_line(map, &j, width) == -1)
            return (-1);
        row_count++;
    }
    return (verify_rows(row_count, height));
}

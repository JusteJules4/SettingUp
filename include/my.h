/*
** EPITECH PROJECT, 2026
** my
** File description:
** Contains the prototypes of all the functions for the my_ls project
*/

#ifndef MY_H_
    #define MY_H_

typedef struct {
    int width;
    int row;
    int *max;
} dp_state_t;

void my_putchar(char c);
int my_putstr(char const *str);
int my_strlen(char const *str);
int my_putnbr(int nb);
int my_getnbr(char const *str);
int my_nbrlen(long n);
int get_min(int a, int b, int c);
int verify_map(char *map, int *i, int *height, int *width);
int *get_largest_square(char **board, int height, int width);
char **replace_largest_square(char **board, int *max);
int setting_up(int ac, char **av);

#endif /* MY_H_ */

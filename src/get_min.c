/*
** EPITECH PROJECT, 2026
** get_min
** File description:
** Returns the smallest value of the three given values
*/

int get_min(int a, int b, int c)
{
    int min = a;

    if (b < min)
        min = b;
    if (c < min)
        min = c;
    return (min);
}

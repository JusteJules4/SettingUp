
#include <criterion/criterion.h>
#include <stdlib.h>
#include "../include/my.h"

Test(square, single_cell)
{
    char *board[] = {"."};
    int *max = get_largest_square(board, 1, 1);

    cr_assert_not_null(max);
    cr_assert_eq(max[0], 1);
    free(max);
}

Test(square, blocked_cell)
{
    char *board[] = {"o"};
    int *max = get_largest_square(board, 1, 1);

    cr_assert_not_null(max);
    cr_assert_eq(max[0], 0);
    free(max);
}

Test(square, empty_rectangle)
{
    char *board[] = {"...", "..."};
    int *max = get_largest_square(board, 2, 3);

    cr_assert_not_null(max);
    cr_assert_eq(max[0], 2);
    cr_assert_eq(max[1], 1);
    cr_assert_eq(max[2], 1);
    free(max);
}

Test(square, all_obstacles)
{
    char *board[] = {"oo", "oo"};
    int *max = get_largest_square(board, 2, 2);

    cr_assert_not_null(max);
    cr_assert_eq(max[0], 0);
    free(max);
}

Test(square, tie_break)
{
    char *board[] = {"..o..", "..o..", "....."};
    int *max = get_largest_square(board, 3, 5);

    cr_assert_not_null(max);
    cr_assert_eq(max[0], 2);
    cr_assert_eq(max[1], 1);
    cr_assert_eq(max[2], 1);
    free(max);
}

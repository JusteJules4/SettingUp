
#include <criterion/criterion.h>
#include "../include/my.h"

Test(verify, valid_map)
{
    char map[] = "2\n..\n.o\n";
    int i = 0;
    int h = 0;
    int w = 0;

    cr_assert_eq(verify_map(map, &i, &h, &w), 0);
    cr_assert_eq(h, 2);
    cr_assert_eq(w, 2);
}

Test(verify, invalid_header)
{
    char map[] = "abc\n..\n";
    int i = 0;
    int h = 0;
    int w = 0;

    cr_assert_eq(verify_map(map, &i, &h, &w), -1);
}

Test(verify, invalid_character)
{
    char map[] = "1\n.a\n";
    int i = 0;
    int h = 0;
    int w = 0;

    cr_assert_eq(verify_map(map, &i, &h, &w), -1);
}

Test(verify, invalid_width)
{
    char map[] = "2\n..\n.\n";
    int i = 0;
    int h = 0;
    int w = 0;

    cr_assert_eq(verify_map(map, &i, &h, &w), -1);
}

Test(verify, zero_height)
{
    char map[] = "0\n";
    int i = 0;
    int h = 0;
    int w = 0;

    cr_assert_eq(verify_map(map, &i, &h, &w), -1);
}

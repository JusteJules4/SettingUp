
#include <criterion/criterion.h>
#include "../include/my.h"

Test(utils, min_first)
{
    cr_assert_eq(get_min(1, 2, 3), 1);
}

Test(utils, min_middle)
{
    cr_assert_eq(get_min(3, 1, 2), 1);
}

Test(utils, min_last)
{
    cr_assert_eq(get_min(3, 2, 1), 1);
}

Test(utils, min_equal)
{
    cr_assert_eq(get_min(2, 2, 2), 2);
}

Test(utils, strlen_empty)
{
    cr_assert_eq(my_strlen(""), 0);
}

Test(utils, strlen_string)
{
    cr_assert_eq(my_strlen("hello"), 5);
}

Test(utils, getnbr_positive)
{
    cr_assert_eq(my_getnbr("123"), 123);
}

Test(utils, getnbr_negative)
{
    cr_assert_eq(my_getnbr("-123"), -123);
}

Test(utils, getnbr_zero)
{
    cr_assert_eq(my_getnbr("0"), 0);
}

Test(utils, getnbr_overflow)
{
    cr_assert_eq(my_getnbr("999999999999"), 0);
}

Test(utils, nbrlen_zero)
{
    cr_assert_eq(my_nbrlen(0), 1);
}

Test(utils, nbrlen_negative)
{
    cr_assert_eq(my_nbrlen(-123), 3);
}

Test(utils, nbrlen_large)
{
    cr_assert_eq(my_nbrlen(12345), 5);
}

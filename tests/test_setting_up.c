#include <criterion/criterion.h>
#include "../include/my.h"

Test(setting_up, invalid_arguments)
{
    char *av[] = {"setting_up", NULL};

    cr_assert_eq(setting_up(1, av), 84);
}

Test(setting_up, invalid_size)
{
    char *av[] = {"setting_up", "0", ". ", NULL};

    cr_assert_eq(setting_up(3, av), 84);
}

Test(setting_up, valid_pattern)
{
    char *av[] = {"setting_up", "3", ".o", NULL};

    cr_assert_eq(setting_up(3, av), 0);
}
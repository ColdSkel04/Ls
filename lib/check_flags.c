/*
** EPITECH PROJECT, 2025
** flags.c
** File description:
** Flags for my_ls.
*/

#include "my.h"

int check_ls_flag_a(char **av)
{
    int j = 1;

    for (int i = 1; av[i] != NULL; i++){
        if (av[i][0] != '-')
            continue;
        j = 1;
        while (av[i][j] != 'a' && av[i][j] != '\0')
            j++;
        if (av[i][j] == 'a')
            return 1;
    }
    return 0;
}

int check_ls_flag_d(char **av)
{
    int j = 1;

    for (int i = 1; av[i] != NULL; i++){
        if (av[i][0] != '-')
            continue;
        j = 1;
        while (av[i][j] != 'd' && av[i][j] != '\0')
            j++;
        if (av[i][j] == 'd')
            return 1;
    }
    return 0;
}

int check_ls_flag_l(char **av)
{
    int j = 1;

    for (int i = 1; av[i] != NULL; i++){
        if (av[i][0] != '-')
            continue;
        j = 1;
        while (av[i][j] != 'l' && av[i][j] != '\0')
            j++;
        if (av[i][j] == 'l')
            return 1;
    }
    return 0;
}

int check_ls_flag_r(char **av)
{
    int j = 1;

    for (int i = 1; av[i] != NULL; i++){
        if (av[i][0] != '-')
            continue;
        j = 1;
        while (av[i][j] != 'R' && av[i][j] != '\0')
            j++;
        if (av[i][j] == 'R')
            return 1;
    }
    return 0;
}

int check_ls_flag_t(char **av)
{
    int j = 1;

    for (int i = 1; av[i] != NULL; i++){
        if (av[i][0] != '-')
            continue;
        j = 1;
        while (av[i][j] != 't' && av[i][j] != '\0')
            j++;
        if (av[i][j] == 't')
            return 1;
    }
    return 0;
}

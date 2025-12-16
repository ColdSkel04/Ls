/*
** EPITECH PROJECT, 2025
** file_specifiers.c
** File description:
** Manage files as parameter.
*/

#include "my.h"

int check_ls_file(const char *directory, char **av)
{
    DIR *folder;
    struct dirent *file;

    folder = opendir(directory);
    if (folder == NULL)
        return 0;
    for (file = readdir(folder); file != NULL; file = readdir(folder)){
        if (file_specifier(file, av) == 1){
            closedir(folder);
            return 1;
        }
    }
    closedir(folder);
    return 0;
}

int file_specifier(struct dirent *file, char **av)
{
    char *parameter;

    for (int i = 1; av[i] != NULL; i++) {
        parameter = av[i];
        if (parameter[0] == '.' && parameter[1] == '/')
            parameter += 2;
        if (my_strcmp(file->d_name, parameter) == 0)
            return 1;
    }
    return 0;
}

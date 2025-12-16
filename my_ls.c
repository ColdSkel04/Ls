/*
** EPITECH PROJECT, 2025
** my_ls.c
** File description:
** Copy of the ls command.
*/

#include "lib/my.h"

int apply_flags(struct dirent *file, struct stat *d, char **av, const char *p)
{
    int (*pt_checkflag[])(char **) = {check_ls_flag_d, check_ls_flag_l,
        check_ls_flag_r, check_ls_flag_t};
    int (*pt_flag[])(struct dirent *, struct stat *) = {ls_flag_d, ls_flag_l,
        ls_flag_r, ls_flag_t};

    if (check_ls_flag_l(av) == 1)
        total(p, file, av);
    for (int i = 0; i != 4; i++){
        if (pt_checkflag[i](av) == 1)
            pt_flag[i](file, d);
    }
    return 0;
}

int display_filename(const char *dir_path, struct dirent *file, char **av)
{
    int i = 0;
    char *path = merge_path(dir_path, file->d_name);
    struct stat data;

    if (file->d_name[0] != '.' || check_ls_flag_a(av) == 1){
        if (lstat(path, &data) == -1){
            perror(file->d_name);
            free(path);
            return 0;
        }
        if (check_ls_file(dir_path, av) == 0 || file_specifier(file, av) == 1){
            apply_flags(file, &data, av, dir_path);
            my_putstr(file->d_name);
            my_putchar(32);
        }
    }
    return 0;
}

int my_ls(const char *dir_path, char **av)
{
    int check = 0;
    char *path;
    DIR *folder;
    struct dirent *file;
    struct stat file_data;

    folder = opendir(dir_path);
    for (file = readdir(folder); file != NULL; file = readdir(folder)){
        path = merge_path(dir_path, file->d_name);
        stat(path, &file_data);
        if (S_ISDIR(file_data.st_mode) && file_specifier(file, av) == 1)
            check = my_ls(path, av);
        else
            display_filename(dir_path, file, av);
        free(path);
    }
    my_putchar(!check ? '\n' : 0);
    closedir(folder);
    return 1;
}

int main(int ac, char **av)
{
    DIR *folder;

    folder = opendir(".");
    if (folder == NULL)
        return 0;
    if (ac < 1)
        return 84;
    if (ac >= 1)
        return my_ls(".", av);
}

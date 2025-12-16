/*
** EPITECH PROJECT, 2025
** flags.c
** File description:
** Flags for my_ls.
*/

#include "my.h"

int total(const char *dir_path, struct dirent *file, char **av)
{
    DIR *total;
    int total_blocks = 0;
    struct stat data;

    total = opendir(dir_path);
    for (file = readdir(total); file != NULL; file = readdir(total)){
        if (file_specifier(file, av) == 1 && check_ls_file(dir_path, av) == 1)
            continue;
        if (file->d_name[0] != '.' || check_ls_flag_a(av) == 1){
            stat(file->d_name, &data);
            total_blocks += data.st_blocks;
        }
    }
    if (total_blocks != 0)
        my_printf("total %d", total_blocks / 2);
    return 0;
}

int permissions(mode_t mode)
{
    my_putchar(S_ISREG(mode) ? '-' : 0);
    my_putchar(S_ISDIR(mode) ? 'd' : 0);
    my_putchar(S_ISLNK(mode) ? 'l' : 0);
    my_putchar(S_ISCHR(mode) ? 'c' : 0);
    my_putchar(S_ISBLK(mode) ? 'b' : 0);
    my_putchar(S_ISFIFO(mode) ? 'p' : 0);
    my_putchar((S_IRUSR & mode) ? 'r' : '-');
    my_putchar((S_IWUSR & mode) ? 'w' : '-');
    my_putchar((S_IXUSR & mode) ? 'x' : '-');
    my_putchar((S_IRGRP & mode) ? 'r' : '-');
    my_putchar((S_IWGRP & mode) ? 'w' : '-');
    my_putchar((S_IXGRP & mode) ? 'x' : '-');
    my_putchar((S_IROTH & mode) ? 'r' : '-');
    my_putchar((S_IWOTH & mode) ? 'w' : '-');
    my_putchar((S_IXOTH & mode) ? 'x' : '-');
    my_putchar(' ');
    return 0;
}

int ls_time(struct dirent *file)
{
    struct stat file_data;
    time_t creation_date;
    char *str_time = NULL;
    int i = 4;

    if (stat(file->d_name, &file_data) == -1)
        return 84;
    str_time = ctime(&file_data.st_mtime);
    while (i != 8){
        my_putchar(str_time[i]);
        i++;
    }
    while (i != 16){
        my_putchar(str_time[i]);
        i++;
    }
    my_putchar(' ');
    return 0;
}

int ls_flag_l(struct dirent *file, struct stat *file_data)
{
    struct passwd *pwd;
    struct group *grp;
    mode_t mode = file_data->st_mode;

    if (stat(file->d_name, file_data) == -1)
        return 84;
    my_putchar('\n');
    permissions(file_data->st_mode);
    my_printf("%d ", file_data->st_nlink);
    pwd = getpwuid(file_data->st_uid);
    if (pwd != NULL)
        my_printf("%s ", pwd->pw_name);
    grp = getgrgid(file_data->st_gid);
    if (grp != NULL)
        my_printf("%s ", grp->gr_name);
    my_printf("%d ", file_data->st_size);
    ls_time(file);
    return 0;
}

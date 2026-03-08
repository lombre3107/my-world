/*
** EPITECH PROJECT, 2025
** main
** File description:
** main
*/

#include <string.h>
#include "my.h"

static int try_legend(char *name)
{
    int len = strlen(name);

    if (len < 8)
        return 84;
    if (strcmp(".legend", &name[len - 7]))
        return 84;
    return display_window(creat_data(name));
}

static int try_put_help(int argc, char **argv)
{
    char buffer[256];
    int fd;
    int n = 256;

    if (argc > 2)
        return 84;
    if (strcmp(argv[1], "-h"))
        return try_legend(argv[1]);
    fd = open("README.md", O_RDONLY);
    if (fd == -1)
        return 84;
    n = read(fd, buffer, n);
    while (n > 0) {
        write(1, buffer, n);
        n = read(fd, buffer, n);
    }
    close(fd);
    return 0;
}

int main(int argc, char **argv)
{
    if (getenv("DISPLAY") == NULL)
        return 84;
    if (argc > 1)
        return try_put_help(argc, argv);
    return display_window(creat_data("map.legend"));
}

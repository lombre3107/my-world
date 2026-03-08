/*
** EPITECH PROJECT, 2026
** write file
** File description:
** write file
*/

#include "my.h"

int write_file(map_t *map, char *file)
{
    FILE *fd = fopen(file, "w");
    char *buffer = malloc(sizeof(char) * 256);

    if (fd == NULL)
        return -1;
    fprintf(fd, "%i %i\n", map->highest, map->map_x);
    for (int i = 0; i < map->highest; i++) {
        for (int j = 0; j < map->highest; j++) {
            fprintf(fd, "%i %i,", map->map[i][j].x, map->map[i][j].y);
        }
        fprintf(fd, "\n");
    }
    fclose(fd);
    return 0;
}

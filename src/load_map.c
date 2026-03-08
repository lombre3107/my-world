/*
** EPITECH PROJECT, 2026
** load map
** File description:
** load
*/

#include "my.h"

int read_until(int fd, char *buffer, char c)
{
    int n = 1;

    read(fd, buffer, 1);
    for (int i = 1; buffer[i - 1] != c; i++) {
        if (read(fd, &buffer[i], 1) < 1)
            printf("%s\n", buffer);
    }
    return 1;
}

map_t *make_map(int fd, char *buffer)
{
    map_t *map = malloc(sizeof(map_t));

    if (!map || fd < 0) {
        free(map);
        return NULL;
    }
    read_until(fd, buffer, ' ');
    map->highest = atoi(buffer);
    read_until(fd, buffer, '\n');
    map->map_x = atoi(buffer);
    map->map_y = map->map_x;
    map->lat_max = 200;
    map->smooth = 4;
    map->tscl = 4;
    map->map = malloc(sizeof(sfVector2i *) * map->highest);
    if (!map->map) {
        free(map);
        return NULL;
    }
    return map;
}

map_t *load_map(char *file)
{
    int fd = open(file, O_RDONLY);
    char buffer[256];
    map_t *map = make_map(fd, buffer);
    int n = 1;

    if (fd == -1 || !map)
        return NULL;
    for (int i = 0; i < map->highest; i++) {
        map->map[i] = malloc(sizeof(sfVector2i) * map->highest);
        for (int j = 0; j < map->highest; j++) {
            read_until(fd, buffer, ' ');
            map->map[i][j].x = atoi(buffer);
            read_until(fd, buffer, ',');
            map->map[i][j].y = atoi(buffer);
        }
        read(fd, buffer, 1);
    }
    close(fd);
    return map;
}

/*
** EPITECH PROJECT, 2026
** boot
** File description:
** strap
*/

#include <math.h>
#include "my.h"

sfVector2f iso_pt(int x, int y, int z, iso_t *iso)
{
    sfVector2f point = {0};
    int angle_x = iso->angle_x;
    int angle_y = iso->angle_y;

    z = (1.6 - iso->y) / 1.5 * z;
    point.x = (-(cos(angle_x) * x - cos(angle_x) * y) + 400);
    point.y = -((sin(angle_y) * y + sin(angle_y) * x) * iso->y +
        (z * iso->zoom / 10) + 100);
    return point;
}

void create_2d_map(sfVector2f **res, map_t *map, iso_t *iso)
{
    int zoom = iso->zoom;

    iso->zoom = zoom / ((map->map_x / 10 + map->map_y / 10 + 1) / 4 + 1) + 1;
    for (int i = 0; i < map->map_y; i++) {
        for (int j = 0; j < map->map_x; j++) {
            res[i][j] = iso_pt(i * iso->zoom, j * iso->zoom,
                map->map[i][j].x, iso);
        }
    }
    iso->zoom = zoom;
}

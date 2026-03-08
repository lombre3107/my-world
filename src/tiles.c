/*
** EPITECH PROJECT, 2026
** tiles
** File description:
** tiles
*/

#include "my.h"

size_t point_nbr(void *pt)
{
    tile_t *tile = (tile_t *) pt;

    return tile->p_nbr;
}

sfVector2f get_point(size_t i, void *pt)
{
    tile_t *tile = (tile_t *) pt;

    return tile->list[i];
}

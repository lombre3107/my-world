/*
** EPITECH PROJECT, 2026
** resize
** File description:
** map
*/

#include "my.h"

void resize(data_t *my_data, map_t *my_map, int new)
{
    if (new < 1)
        return;
    my_map->map_x = new;
    my_map->map_y = new;
    if (new <= my_map->highest)
        return;
    my_map->highest = new;
    my_map->map = reallocarray(my_map->map, sizeof(sfVector2i *), new);
    for (int i = 0; i < new - 1; i++) {
        my_map->map[i] = reallocarray(my_map->map[i], sizeof(sfVector2i), new);
        my_map->map[i][new - 1] = (sfVector2i) {1, 0};
    }
    my_map->map[new - 1] = malloc(sizeof(sfVector2i) * new);
    for (int i = 0; i < new; i++)
        my_map->map[new - 1][i] = (sfVector2i) {1, 0};
    my_data->vmap = reallocarray(my_data->vmap, sizeof(sfVector2f *), new);
    for (int i = 0; i < new - 1; i++)
        my_data->vmap[i] = reallocarray(my_data->vmap[i],
            sizeof(sfVector2f), new);
    my_data->vmap[new - 1] = malloc(sizeof(sfVector2f) * new);
}

static void reload(data_t *my_data)
{
    free_texture(my_data->texture, NULL);
    my_data->texture = load_texture(malloc(sizeof(texture_t)));
    my_data->texture->selct = -1;
    my_data->texture->i = 0;
}

int compute_smooth(int **new, map_t *map, sfVector2i *ind, int *to)
{
    if (ind->y < 0 || ind->y >= map->map_x)
        return 0;
    to[0] += new[ind->x][ind->y];
    return 1;
}

int random_soft(int **new, sfVector2i *ind, map_t *map, int d)
{
    int nb = 0;
    int total = 0;

    if (d >= map->map_y)
        d = map->map_y;
    for (int i = ind->x - d; i < ind->x + d + 1; i++) {
        if (i < 0)
            continue;
        if (i >= map->map_y)
            break;
        for (int j = ind->y - d; j < ind->y + d + 1; j++) {
            nb += compute_smooth(new, map, &(sfVector2i) {i, j}, &total);
        }
    }
    return total / nb;
}

static int free_arr(int **new, map_t *map)
{
    for (int i = 0; i < map->map_y; i++)
        free(new[i]);
    free(new);
    return 0;
}

void random_map(map_t *map, data_t *data)
{
    int **new = malloc(sizeof(int *) * map->map_y);
    double t = sfTime_asSeconds(sfClock_getElapsedTime(data->button->clock));

    for (int i = 0; i < map->map_y; i++) {
        new[i] = malloc(sizeof(int) * map->map_x);
        srand(time(NULL) * (i + 1) * t);
        for (int j = 0; j < map->map_x; j++)
            new[i][j] = rand() % map->lat_max -
                map->lat_max / 2;
    }
    for (int i = 0; i < map->map_y; i++) {
        for (int j = 0; j < map->map_x; j++) {
            map->map[i][j].x = random_soft(new,
                &(sfVector2i) {i, j}, map, map->smooth / 2);
            map->map[i][j].y = ((double)(map->map[i][j].x + map->lat_max + 1) /
                (double) (map->lat_max * 2) * (1 * (map->tscl / 2)) - 0.5 *
                (map->tscl / 2 - 1)) * data->texture->nbr;
        }
    }
    free_arr(new, map);
}

static void reset_map(data_t *my_data)
{
    for (int i = 0; i < my_data->my_map->highest; i++)
        free(my_data->my_map->map[i]);
    free(my_data->my_map->map);
    for (int i = 0; i < my_data->my_map->highest; i++)
        free(my_data->vmap[i]);
    free(my_data->vmap);
    free(my_data->my_map);
    my_data->my_map = creat_map(10, 10);
    my_data->vmap = malloc(sizeof(sfVector2f *) * my_data->my_map->map_y);
    for (int i = 0; i < my_data->my_map->map_y; i++)
        my_data->vmap[i] = malloc(sizeof(sfVector2f) * my_data->my_map->map_x);
}

void resize_click(data_t *my_data)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(my_data->window);
    double t = sfTime_asSeconds(sfClock_getElapsedTime(my_data->button->clock));

    if (pos.y > 590 || pos.y < 540)
        return;
    if (pos.x > 10 && pos.x < 60)
        resize(my_data, my_data->my_map, my_data->my_map->map_x + 1);
    if (pos.x > 70 && pos.x < 120)
        resize(my_data, my_data->my_map, my_data->my_map->map_x - 1);
    if (pos.x > 680 && pos.x < 730)
        reset_map(my_data);
    if (pos.x > 740 && pos.x < 790 && t - 3 > my_data->button->last) {
        my_data->button->last = t;
        reload(my_data);
    }
}

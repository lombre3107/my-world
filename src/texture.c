/*
** EPITECH PROJECT, 2026
** texture
** File description:
** apply
*/

#include "my.h"

static void draw_shape(data_t *my_data, int i, int j)
{
    int t = my_data->my_map->map[i][j].y;

    my_data->tiles->list[0] = my_data->vmap[i][j];
    my_data->tiles->list[1] = my_data->vmap[i + 1][j];
    my_data->tiles->list[2] = my_data->vmap[i + 1][j + 1];
    my_data->tiles->list[3] = my_data->vmap[i][j + 1];
    sfShape_setOutlineThickness(my_data->tiles->shape, my_data->tiles->out);
    sfShape_update(my_data->tiles->shape);
    sfRenderWindow_drawShape(my_data->window, my_data->tiles->shape, NULL);
    if (0 == my_data->texture->nbr)
        return;
    if (t < 0)
        t = 0;
    else if (t >= my_data->texture->nbr)
        t = my_data->texture->nbr - 1;
    sfShape_setOutlineThickness(my_data->tiles->shape, 0);
    sfShape_setTexture(my_data->tiles->shape,
        my_data->texture->list[t], sfTrue);
    sfShape_update(my_data->tiles->shape);
    sfRenderWindow_drawShape(my_data->window, my_data->tiles->shape, NULL);
}

void display_map(data_t *my_data)
{
    create_2d_map(my_data->vmap, my_data->my_map, &my_data->iso);
    for (int i = 0; i < my_data->my_map->map_y - 1; i++) {
        for (int j = 0; j < my_data->my_map->map_x - 1; j++) {
            draw_shape(my_data, i, j);
        }
    }
}

void display_texture(data_t *my_data)
{
    sfRectangleShape_setSize(my_data->shape, (sfVector2f) {75, 75});
    for (int i = 0;
        i + my_data->texture->i * 8 < my_data->texture->nbr && i < 8; i++) {
        sfRectangleShape_setPosition(my_data->shape,
            (sfVector2f) {85 * i + 65, 10});
        sfRectangleShape_setTexture(my_data->shape,
            my_data->texture->list[i + my_data->texture->i * 8], sfTrue);
        sfRenderWindow_drawRectangleShape(my_data->window, my_data->shape,
            NULL);
    }
}

void display_button(data_t *my_data)
{
    double t = sfTime_asSeconds(sfClock_getElapsedTime(my_data->button->clock));

    sfRectangleShape_setSize(my_data->shape, (sfVector2f) {50, 50});
    sfRectangleShape_setPosition(my_data->shape, (sfVector2f) {10, 540});
    sfRectangleShape_setTexture(my_data->shape, my_data->button->plus, sfTrue);
    sfRenderWindow_drawRectangleShape(my_data->window, my_data->shape, NULL);
    sfRectangleShape_setPosition(my_data->shape, (sfVector2f) {70, 540});
    sfRectangleShape_setTexture(my_data->shape, my_data->button->minus, sfTrue);
    sfRenderWindow_drawRectangleShape(my_data->window, my_data->shape, NULL);
    sfRectangleShape_setPosition(my_data->shape, (sfVector2f) {680, 540});
    sfRectangleShape_setTexture(my_data->shape, my_data->button->reset, sfTrue);
    sfRenderWindow_drawRectangleShape(my_data->window, my_data->shape, NULL);
    sfRectangleShape_setPosition(my_data->shape, (sfVector2f) {740, 540});
    if (t - 3 < my_data->button->last)
        sfRectangleShape_setTexture(my_data->shape,
            my_data->button->wait, sfTrue);
    else
        sfRectangleShape_setTexture(my_data->shape,
            my_data->button->load, sfTrue);
    sfRenderWindow_drawRectangleShape(my_data->window, my_data->shape, NULL);
}

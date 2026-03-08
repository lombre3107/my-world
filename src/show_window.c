/*
** EPITECH PROJECT, 2026
** show
** File description:
** window
*/

#include "my.h"

int check_malloc(data_t *my_data)
{
    if (!my_data)
        return 1;
    if (!my_data->window)
        return 1;
    if (!my_data->my_map)
        return 1;
    if (!my_data->my_map->map)
        return 1;
    return 0;
}

void display_point(data_t *my_data)
{
    sfCircleShape *circle;
    sfVector2f *position;
    sfVector2f off = sfShape_getPosition(my_data->tiles->shape);

    if (my_data->slct.x == -1
        || my_data->slct.x > my_data->my_map->map_x - 1
        || my_data->slct.y > my_data->my_map->map_y - 1)
        return;
    position = &my_data->vmap[my_data->slct.y][my_data->slct.x];
    position->x -= 5;
    position->y -= 5;
    position->x += off.x;
    position->y += off.y;
    circle = sfCircleShape_create();
    sfCircleShape_setPosition(circle, *position);
    sfCircleShape_setFillColor(circle, sfRed);
    sfCircleShape_setRadius(circle, 5);
    sfRenderWindow_drawCircleShape(my_data->window, circle, NULL);
    sfCircleShape_destroy(circle);
}

void display_single_text(data_t *my_data, char *str, sfVector2f *pos)
{
    sfText_setString(my_data->button->text, str);
    sfText_setPosition(my_data->button->text, *pos);
    sfRenderWindow_drawText(my_data->window, my_data->button->text, NULL);
}

void display_text(data_t *my_data)
{
    char str[256];

    sprintf(str, "texture scale: %i", my_data->my_map->tscl / 2);
    display_single_text(my_data, str, &(sfVector2f) {10, 100});
    sprintf(str, "altitude max: %i", my_data->my_map->lat_max);
    display_single_text(my_data, str, &(sfVector2f) {10, 150});
    sprintf(str, "map smoothing: %i", my_data->my_map->smooth / 2);
    display_single_text(my_data, str, &(sfVector2f) {10, 200});
    sprintf(str, "map size: %ix%i", my_data->my_map->map_y,
        my_data->my_map->map_x);
    display_single_text(my_data, str, &(sfVector2f) {10, 500});
}

int display_window(data_t *my_data)
{
    if (check_malloc(my_data))
        return 84;
    sfRenderWindow_setFramerateLimit(my_data->window, 60);
    while (sfRenderWindow_isOpen(my_data->window)) {
        actions(my_data);
        display_map(my_data);
        display_point(my_data);
        display_texture(my_data);
        display_button(my_data);
        display_text(my_data);
        sfRenderWindow_display(my_data->window);
        sfRenderWindow_clear(my_data->window, sfWhite);
    }
    return destroy_all(my_data);
}

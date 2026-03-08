/*
** EPITECH PROJECT, 2026
** manage
** File description:
** key
*/

#include "my.h"

static int check_colision(sfVector2f *list, sfVector2i *co,
    sfVector2i *slct, data_t *my_data)
{
    sfVector2f off = sfShape_getPosition(my_data->tiles->shape);
    int out = 3 + my_data->tiles->out;

    for (int j = my_data->my_map->map_x - 1; j > -1; j--) {
        if (list[j].x - out + off.x < co->x && list[j].y - out + off.y < co->y
            && list[j].x + out + off.x > co->x
            && list[j].y + out + off.y > co->y) {
            slct->x = j;
            return 1;
        }
    }
    return 0;
}

static void click_pressed(data_t *my_data)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(my_data->window);

    for (int i = my_data->my_map->map_y - 1; i > -1; i--) {
        if (check_colision(my_data->vmap[i], &pos, &my_data->slct, my_data)) {
            my_data->slct.y = i;
            return;
        }
    }
    if (pos.y < 10 || pos.y > 85 || my_data->slct.x == -1)
        return;
    for (int i = 0; i < my_data->texture->nbr
        && i < 8; i++) {
        if (85 * i + 65 < pos.x
            && 85 * i + 125 > pos.x) {
            my_data->texture->selct = i + my_data->texture->i * 8;
            my_data->my_map->map[my_data->slct.y][my_data->slct.x].y = i +
                my_data->texture->i * 8;
            return;
        }
    }
}

static void change_texture(data_t *my_data)
{
    if (sfKeyboard_isKeyPressed(sfKeyG) && my_data->my_map->tscl > 1)
        my_data->my_map->tscl -= 1;
    if (sfKeyboard_isKeyPressed(sfKeyH)
        && my_data->my_map->tscl < my_data->texture->nbr * 2)
        my_data->my_map->tscl += 1;
}

void change_lat(data_t *my_data)
{
    change_texture(my_data);
    if (sfKeyboard_isKeyPressed(sfKeyJ) && my_data->my_map->lat_max > 50)
        my_data->my_map->lat_max -= 10;
    if (sfKeyboard_isKeyPressed(sfKeyK) && my_data->my_map->lat_max < 2000)
        my_data->my_map->lat_max += 10;
    if (my_data->slct.x == -1)
        return;
    if (my_data->event.type == sfEvtMouseWheelScrolled) {
        my_data->my_map->map[my_data->slct.y][my_data->slct.x].x +=
            my_data->event.mouseWheelScroll.delta;
    }
    if (my_data->my_map->map[my_data->slct.y][my_data->slct.x].x >
        my_data->my_map->lat_max)
        my_data->my_map->map[my_data->slct.y][my_data->slct.x].x =
            my_data->my_map->lat_max;
    if (my_data->my_map->map[my_data->slct.y][my_data->slct.x].x <
        -(my_data->my_map->lat_max))
        my_data->my_map->map[my_data->slct.y][my_data->slct.x].x =
            -(my_data->my_map->lat_max);
}

static void change_height(data_t *my_data)
{
    if (sfKeyboard_isKeyPressed(sfKeyUp)) {
        if (my_data->iso.y > 0.2)
            my_data->iso.y -= 0.1;
    }
    if (sfKeyboard_isKeyPressed(sfKeyDown)) {
        if (my_data->iso.y < 1.5)
            my_data->iso.y += 0.1;
    }
    if (sfKeyboard_isKeyPressed(sfKeyL)
        && my_data->my_map->smooth > 0)
        my_data->my_map->smooth -= 1;
    if (sfKeyboard_isKeyPressed(sfKeyM)
        && my_data->my_map->smooth < 10)
        my_data->my_map->smooth += 1;
    if (my_data->event.type == sfEvtMouseWheelScrolled
        && my_data->slct.x != -1)
        my_data->my_map->map[my_data->slct.y][my_data->slct.x].x +=
            my_data->event.mouseWheelScroll.delta;
    change_lat(my_data);
}

static void change_view(data_t *my_data)
{
    if (sfKeyboard_isKeyPressed(sfKeyU)
        && my_data->tiles->out > 0.2)
        my_data->tiles->out -= 0.2;
    if (sfKeyboard_isKeyPressed(sfKeyY)
        && my_data->tiles->out < 3)
        my_data->tiles->out += 0.2;
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        sfShape_move(my_data->tiles->shape, (sfVector2f) {0, -5});
    if (sfKeyboard_isKeyPressed(sfKeyS))
        sfShape_move(my_data->tiles->shape, (sfVector2f) {0, 5});
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        sfShape_move(my_data->tiles->shape, (sfVector2f) {-5, 0});
    if (sfKeyboard_isKeyPressed(sfKeyD))
        sfShape_move(my_data->tiles->shape, (sfVector2f) {5, 0});
    if (sfKeyboard_isKeyPressed(sfKeyRight)
        && my_data->texture->i * 8 + 8 < my_data->texture->nbr)
        my_data->texture->i += 1;
    if (sfKeyboard_isKeyPressed(sfKeyLeft)
        && my_data->texture->i != 0)
        my_data->texture->i -= 1;
}

void actions(data_t *my_data)
{
    while (sfRenderWindow_pollEvent(my_data->window, &my_data->event)) {
        if (sfKeyboard_isKeyPressed(sfKeyEscape)
            || my_data->event.type == sfEvtClosed)
            sfRenderWindow_close(my_data->window);
        if (sfKeyboard_isKeyPressed(sfKeyI))
            my_data->iso.zoom += 1;
        if (sfKeyboard_isKeyPressed(sfKeyO)
            && my_data->iso.zoom > 1)
            my_data->iso.zoom -= 1;
        if (sfKeyboard_isKeyPressed(sfKeyR)
            && my_data->my_map->highest > 1)
            random_map(my_data->my_map, my_data);
        if (my_data->event.type == sfEvtMouseButtonPressed
            && my_data->event.mouseButton.button == sfMouseLeft) {
            click_pressed(my_data);
            resize_click(my_data);
        }
        change_height(my_data);
        change_view(my_data);
    }
}

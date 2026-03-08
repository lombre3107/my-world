/*
** EPITECH PROJECT, 2026
** manage data
** File description:
** manage
*/

#include <dirent.h>
#include <string.h>
#include "my.h"

void free_texture(texture_t *tex, button_t *button)
{
    if (tex == NULL)
        return;
    for (int i = 0; i < tex->nbr; i++)
        sfTexture_destroy(tex->list[i]);
    free(tex->list);
    free(tex);
    if (button == NULL)
        return;
    sfTexture_destroy(button->plus);
    sfTexture_destroy(button->minus);
    sfTexture_destroy(button->load);
    sfTexture_destroy(button->wait);
    sfTexture_destroy(button->reset);
    sfText_destroy(button->text);
    sfFont_destroy(button->font);
    sfClock_destroy(button->clock);
    free(button);
}

int destroy_all(data_t *my_data)
{
    sfRenderWindow_destroy(my_data->window);
    write_file(my_data->my_map, my_data->name);
    free(my_data->name);
    for (int i = 0; i < my_data->my_map->highest; i++)
        free(my_data->my_map->map[i]);
    free(my_data->my_map->map);
    for (int i = 0; i < my_data->my_map->highest; i++)
        free(my_data->vmap[i]);
    free(my_data->vmap);
    free(my_data->my_map);
    free_texture(my_data->texture, my_data->button);
    sfRectangleShape_destroy(my_data->shape);
    free(my_data->tiles->list);
    sfShape_destroy(my_data->tiles->shape);
    free(my_data->tiles);
    free(my_data);
    return 0;
}

map_t *creat_map(int x, int y)
{
    map_t *res = malloc(sizeof(map_t));

    if (!res)
        return NULL;
    res->map = malloc(sizeof(sfVector2i *) * y);
    for (int i = 0; i < y; i++) {
        res->map[i] = malloc(sizeof(sfVector2i) * x);
        for (int j = 0; j < x; j++) {
            res->map[i][j].x = 1;
            res->map[i][j].y = 0;
        }
    }
    res->tscl = 4;
    res->highest = x;
    res->map_x = x;
    res->map_y = y;
    res->lat_max = 200;
    res->smooth = 4;
    return res;
}

static void list_add(texture_t *res, struct dirent *entry, int len)
{
    char *name = malloc(sizeof(char) * (8 + len));

    if (strcmp(&entry->d_name[len - 4], ".png")
        && strcmp(&entry->d_name[len - 4], ".jpg")
        && strcmp(&entry->d_name[len - 5], ".jpeg")) {
        return;
    }
    strcpy(name, "images/");
    strcat(name, entry->d_name);
    res->nbr++;
    res->list = reallocarray(res->list, sizeof(sfTexture *), res->nbr + 1);
    res->list[res->nbr - 1] = sfTexture_createFromFile(name, NULL);
    res->list[res->nbr] = NULL;
    free(name);
}

texture_t *load_texture(texture_t *res)
{
    int len = 0;
    DIR *dirp = opendir("images");
    struct dirent *entry;

    res->list = NULL;
    res->nbr = 0;
    if (dirp == NULL)
        return res;
    entry = readdir(dirp);
    while (entry != NULL) {
        len = strlen(entry->d_name);
        if (len < 5) {
            entry = readdir(dirp);
            continue;
        }
        list_add(res, entry, len);
        entry = readdir(dirp);
    }
    closedir(dirp);
    return res;
}

static sfRectangleShape *create_shape(sfRectangleShape *shape)
{
    sfRectangleShape_setOutlineColor(shape, sfBlack);
    sfRectangleShape_setOutlineThickness(shape, 2);
    return shape;
}

static tile_t *creat_tile(void)
{
    tile_t *tiles = malloc(sizeof(tile_t));

    tiles->p_nbr = 4;
    tiles->out = 1;
    tiles->list = malloc(sizeof(sfVector2f) * 4);
    for (int i = 0; i < 4; i++)
        tiles->list[i] = (sfVector2f) {0, 0};
    tiles->shape = sfShape_create(&point_nbr, &get_point, tiles);
    sfShape_setPosition(tiles->shape, (sfVector2f) {0, 300});
    sfShape_setOutlineColor(tiles->shape, sfBlack);
    return tiles;
}

static button_t *creat_button(void)
{
    button_t *button = malloc(sizeof(button_t));

    button->plus = sfTexture_createFromFile("assets/plus.png", NULL);
    button->minus = sfTexture_createFromFile("assets/minus.png", NULL);
    button->load = sfTexture_createFromFile("assets/load.png", NULL);
    button->wait = sfTexture_createFromFile("assets/wait.png", NULL);
    button->reset = sfTexture_createFromFile("assets/reset.png", NULL);
    button->font = sfFont_createFromFile("assets/font.ttf");
    button->text = sfText_create();
    sfText_setScale(button->text, (sfVector2f) {0.8, 0.8});
    sfText_setFont(button->text, button->font);
    sfText_setColor(button->text, sfBlack);
    sfText_setFillColor(button->text, sfBlack);
    sfText_setOutlineThickness(button->text, 0);
    button->clock = sfClock_create();
    button->last = -5;
    return button;
}

static map_t *do_map(data_t *my_data, char *name)
{
    map_t *map = load_map(name);

    my_data->name = strdup(name);
    if (map != NULL)
        return map;
    return creat_map(10, 10);
}

data_t *creat_data(char *name)
{
    data_t *my_data = malloc(sizeof(data_t));

    if (!my_data)
        return NULL;
    my_data->mode = (sfVideoMode){800, 600, 32};
    my_data->window = sfRenderWindow_create(my_data->mode, "my world",
        sfResize | sfClose, NULL);
    my_data->my_map = do_map(my_data, name);
    my_data->vmap = malloc(sizeof(sfVector2f *) * my_data->my_map->map_y);
    for (int i = 0; i < my_data->my_map->map_y; i++)
        my_data->vmap[i] = malloc(sizeof(sfVector2f) * my_data->my_map->map_x);
    my_data->iso = (iso_t) {40, 35, 50, 1.05, 1.05};
    my_data->slct = (sfVector2i) {-1, -1};
    my_data->texture = load_texture(malloc(sizeof(texture_t)));
    my_data->texture->selct = -1;
    my_data->texture->i = 0;
    my_data->shape = create_shape(sfRectangleShape_create());
    my_data->tiles = creat_tile();
    my_data->button = creat_button();
    return my_data;
}

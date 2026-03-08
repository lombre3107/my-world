/*
** EPITECH PROJECT, 2026
** struct
** File description:
** struct
*/

#ifndef STRUCT_H_
    #define STRUCT_H_

typedef struct map_s{
    int highest;
    int map_x;
    int map_y;
    int lat_max;
    int smooth;
    int tscl;
    sfVector2i **map;
}map_t;

typedef struct iso_s {
    double angle_x;
    double angle_y;
    int zoom;
    double y;
    double x;
} iso_t;

typedef struct texture_s {
    sfTexture **list;
    int selct;
    int nbr;
    int i;
} texture_t;

typedef struct button_s {
    sfTexture *plus;
    sfTexture *minus;
    sfTexture *load;
    sfTexture *wait;
    sfTexture *reset;
    sfFont *font;
    sfText *text;
    sfClock *clock;
    int last;
} button_t;

typedef struct tile_s {
    int p_nbr;
    sfVector2f *list;
    sfShape *shape;
    float out;
} tile_t;

typedef struct datas_s {
    sfVideoMode mode;
    sfRenderWindow *window;
    sfEvent event;
    sfVector2f **vmap;
    map_t *my_map;
    iso_t iso;
    sfVector2i slct;
    texture_t *texture;
    sfRectangleShape *shape;
    tile_t *tiles;
    button_t *button;
    char *name;
} data_t;

#endif

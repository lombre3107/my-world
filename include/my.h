/*
** EPITECH PROJECT, 2026
** my
** File description:
** header
*/

#ifndef MY_HEARDER_H_
    #define MY_HEARDER_H_
    #include <SFML/Audio.h>
    #include <SFML/System.h>
    #include <SFML/System/Clock.h>
    #include <SFML/System/Time.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window/Types.h>
    #include <time.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <SFML/System/Vector2.h>
    #include "struct.h"

map_t *creat_map(int x, int y);
void random_map(map_t *map, data_t *data);
void free_texture(texture_t *tex, button_t *button);
texture_t *load_texture(texture_t *res);
void display_texture(data_t *my_data);
void display_map(data_t *my_data);
int display_window(data_t *my_data);
data_t *creat_data(char *name);
void create_2d_map(sfVector2f **res, map_t *map, iso_t *iso);
int destroy_all(data_t *my_data);
void actions(data_t *my_data);
size_t point_nbr(void *pt);
sfVector2f get_point(size_t i, void *pt);
void resize(data_t *data, map_t *my_map, int new);
void resize_click(data_t *my_data);
void display_button(data_t *my_data);
int write_file(map_t *map, char *file);
map_t *load_map(char *file);

#endif

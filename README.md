my_world

description:
    A Sandbox type game wheere you can create your own maps.
    The default save file is map.legend if no file is specified in argument when launching the program.
    Available textures can be edited by adding or removing texture in the 'images' directory.
    Made in CSFML 2.6.

buttons:
    -plus sign: increase map size
    -minus sign: decrease map size
    -map icon: reset the map
    -relode sign: update the current textures
    -textures: change the selected tile's texture

key:
    -Z, Q, S, D: move the map around
    -R: generate random map
    -G, H: decrease/increase texture scale on random map generation
    -J, K: decrease/increase max altitude on random map generation
    -L, M: decrease/increase smoothing effect on random map generation
    -Y, U: decrease/increase tiles outlines
    -I, O: decrease/increase zoom
    -MouseScroll: decrease/increase the selected point altitude
    -LeftArrowKey, RightArrowKey: browse textures list
    -UpArrowKey, DownArrowKey: decrease/increase perspective

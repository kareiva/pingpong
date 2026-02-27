#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "raylib.h"
#include "game.h"

void draw_intro(Game *game);
void draw_menu(Game *game);
void draw_help(Game *game);
void draw_setup_player1(Game *game);
void draw_setup_player2(Game *game);
void draw_setup_speed(Game *game);
void draw_game(Game *game);
void draw_pause_overlay(Game *game);

void draw_menu_box(int maxX, int maxY);
void draw_double_border(int x1, int y1, int x2, int y2, Color color);

#endif

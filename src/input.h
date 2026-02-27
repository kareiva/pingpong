#ifndef INPUT_H
#define INPUT_H

#include "game.h"
#include "audio.h"

void handle_input(Game *game, AudioSystem *audio);
void handle_intro_input(Game *game);
void handle_menu_input(Game *game);
void handle_help_input(Game *game);
void handle_name_input(Game *game, char *nameBuffer, GameState nextState);
void handle_speed_input(Game *game);
void handle_game_input(Game *game, AudioSystem *audio);
void handle_pause_input(Game *game);
void check_ball_collisions(Game *game, AudioSystem *audio);

#endif

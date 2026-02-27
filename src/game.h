#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "config.h"

typedef enum {
    STATE_INTRO,
    STATE_MENU,
    STATE_HELP,
    STATE_SETUP_P1,
    STATE_SETUP_P2,
    STATE_SETUP_SPEED,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_EXIT
} GameState;

typedef struct {
    int maxX;
    int maxY;

    int ballX;
    int ballY;
    int ballDirX;
    int ballDirY;
    int ballCounterX;
    int ballCounterY;

    int paddle1Y;
    int paddle2Y;

    int score1;
    int score2;

    char player1Name[MAX_NAME_LENGTH + 1];
    char player2Name[MAX_NAME_LENGTH + 1];
    int nameInputPos;

    int gameSpeed;

    GameState state;

    bool colorToggle;
    int introFrame;
    int titleFlashCounter;
} Game;

void game_init(Game *game);
void game_reset_round(Game *game);
void game_update(Game *game);
void game_move_ball(Game *game);
void game_move_paddle1_up(Game *game);
void game_move_paddle1_down(Game *game);
void game_move_paddle2_up(Game *game);
void game_move_paddle2_down(Game *game);

#endif

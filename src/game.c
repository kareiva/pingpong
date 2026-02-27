#include "game.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void game_init(Game *game)
{
    memset(game, 0, sizeof(Game));

    game->maxX = GetScreenWidth() - 1;
    game->maxY = GetScreenHeight() - 1;

    strcpy(game->player1Name, "Player 1");
    strcpy(game->player2Name, "Player 2");

    game->gameSpeed = SPEED_DEFAULT;
    game->state = STATE_INTRO;
    game->colorToggle = true;

    srand((unsigned int)time(NULL));
}

void game_reset_round(Game *game)
{
    game->ballX = game->maxX / 2;
    game->ballY = game->maxY / 2;

    game->ballDirX = (rand() % 2) ? 1 : -1;
    game->ballDirY = (rand() % 2) ? 1 : -1;

    game->paddle1Y = (game->maxY / 2) - (PADDLE_HEIGHT / 2);
    game->paddle2Y = (game->maxY / 2) - (PADDLE_HEIGHT / 2);
}

void game_update(Game *game)
{
    if (game->state != STATE_PLAYING)
        return;

    game_move_ball(game);
}

void game_move_ball(Game *game)
{
    int pixelsPerFrame = game->gameSpeed / BALL_SPEED_DIVISOR;
    if (pixelsPerFrame < 1) pixelsPerFrame = 1;

    game->ballX += game->ballDirX * pixelsPerFrame;
    game->ballY += game->ballDirY * pixelsPerFrame;
}

void game_move_paddle1_up(Game *game)
{
    int moveAmount = game->gameSpeed / PADDLE_SPEED_DIVISOR;
    if (moveAmount < 1) moveAmount = 1;
    game->paddle1Y -= moveAmount;

    if (game->paddle1Y < SCOREBOARD_HEIGHT + 10)
        game->paddle1Y = SCOREBOARD_HEIGHT + 10;
}

void game_move_paddle1_down(Game *game)
{
    int moveAmount = game->gameSpeed / PADDLE_SPEED_DIVISOR;
    if (moveAmount < 1) moveAmount = 1;
    game->paddle1Y += moveAmount;

    if (game->paddle1Y > game->maxY - PADDLE_HEIGHT - 10)
        game->paddle1Y = game->maxY - PADDLE_HEIGHT - 10;
}

void game_move_paddle2_up(Game *game)
{
    int moveAmount = game->gameSpeed / PADDLE_SPEED_DIVISOR;
    if (moveAmount < 1) moveAmount = 1;
    game->paddle2Y -= moveAmount;

    if (game->paddle2Y < SCOREBOARD_HEIGHT + 10)
        game->paddle2Y = SCOREBOARD_HEIGHT + 10;
}

void game_move_paddle2_down(Game *game)
{
    int moveAmount = game->gameSpeed / PADDLE_SPEED_DIVISOR;
    if (moveAmount < 1) moveAmount = 1;
    game->paddle2Y += moveAmount;

    if (game->paddle2Y > game->maxY - PADDLE_HEIGHT - 10)
        game->paddle2Y = game->maxY - PADDLE_HEIGHT - 10;
}

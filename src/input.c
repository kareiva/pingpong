#include "input.h"
#include "config.h"
#include "raylib.h"
#include <string.h>

void handle_input(Game *game, AudioSystem *audio)
{
    switch (game->state)
    {
        case STATE_INTRO:
            handle_intro_input(game);
            break;
        case STATE_MENU:
            handle_menu_input(game);
            break;
        case STATE_HELP:
            handle_help_input(game);
            break;
        case STATE_SETUP_P1:
            handle_name_input(game, game->player1Name, STATE_SETUP_P2);
            break;
        case STATE_SETUP_P2:
            handle_name_input(game, game->player2Name, STATE_SETUP_SPEED);
            break;
        case STATE_SETUP_SPEED:
            handle_speed_input(game);
            break;
        case STATE_PLAYING:
            handle_game_input(game, audio);
            break;
        case STATE_PAUSED:
            handle_pause_input(game);
            break;
        case STATE_EXIT:
            break;
    }
}

void handle_intro_input(Game *game)
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        game->state = STATE_EXIT;
    }
    else if (GetKeyPressed() != 0)
    {
        int maxFrames = (game->maxY / 4) - 30;
        if (maxFrames < 1) maxFrames = 1;

        if (game->introFrame >= maxFrames)
        {
            game->state = STATE_MENU;
        }
    }
}

void handle_menu_input(Game *game)
{
    int key = GetKeyPressed();

    if (key == KEY_ESCAPE)
    {
        game->state = STATE_EXIT;
    }
    else if (key == KEY_H)
    {
        game->state = STATE_HELP;
    }
    else if (key != 0)
    {
        game->score1 = 0;
        game->score2 = 0;
        memset(game->player1Name, 0, sizeof(game->player1Name));
        memset(game->player2Name, 0, sizeof(game->player2Name));
        game->nameInputPos = 0;
        game->state = STATE_SETUP_P1;
    }
}

void handle_help_input(Game *game)
{
    if (GetKeyPressed() != 0)
    {
        game->state = STATE_MENU;
    }
}

void handle_name_input(Game *game, char *nameBuffer, GameState nextState)
{
    int key = GetCharPressed();

    while (key > 0)
    {
        if ((key >= 32) && (key <= 125) && (game->nameInputPos < MAX_NAME_LENGTH))
        {
            nameBuffer[game->nameInputPos] = (char)key;
            nameBuffer[game->nameInputPos + 1] = '\0';
            game->nameInputPos++;
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && game->nameInputPos > 0)
    {
        game->nameInputPos--;
        nameBuffer[game->nameInputPos] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (strlen(nameBuffer) == 0)
        {
            if (nextState == STATE_SETUP_P2)
                strcpy(nameBuffer, "Player 1");
            else
                strcpy(nameBuffer, "Player 2");
        }
        game->nameInputPos = 0;
        game->state = nextState;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        game->state = STATE_MENU;
    }
}

void handle_speed_input(Game *game)
{
    int key = GetKeyPressed();

    if (key >= KEY_ONE && key <= KEY_NINE)
    {
        int speedValue = key - KEY_ONE + 1;
        game->gameSpeed = speedValue * 20;
        game_reset_round(game);
        game->state = STATE_PLAYING;
    }
    else if (key == KEY_ENTER)
    {
        game->gameSpeed = SPEED_DEFAULT;
        game_reset_round(game);
        game->state = STATE_PLAYING;
    }
    else if (key == KEY_ESCAPE)
    {
        game->state = STATE_MENU;
    }
}

void handle_game_input(Game *game, AudioSystem *audio)
{
    if (IsKeyDown(KEY_A))
        game_move_paddle1_up(game);
    if (IsKeyDown(KEY_Z))
        game_move_paddle1_down(game);

    if (IsKeyDown(KEY_K))
        game_move_paddle2_up(game);
    if (IsKeyDown(KEY_M))
        game_move_paddle2_down(game);

    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))
    {
        if (game->gameSpeed + SPEED_INCREMENT < SPEED_MAX)
            game->gameSpeed += SPEED_INCREMENT;
    }
    if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))
    {
        if (game->gameSpeed - SPEED_INCREMENT > SPEED_MIN)
            game->gameSpeed -= SPEED_INCREMENT;
    }

    if (IsKeyPressed(KEY_P))
    {
        game->state = STATE_PAUSED;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        game->state = STATE_MENU;
    }

    check_ball_collisions(game, audio);
}

void handle_pause_input(Game *game)
{
    if (GetKeyPressed() != 0)
    {
        game->state = STATE_PLAYING;
    }
}

void check_ball_collisions(Game *game, AudioSystem *audio)
{
    int ballLeft = game->ballX - BALL_SIZE/2;
    int ballRight = game->ballX + BALL_SIZE/2;
    int ballTop = game->ballY - BALL_SIZE/2;
    int ballBottom = game->ballY + BALL_SIZE/2;

    if (ballTop <= SCOREBOARD_HEIGHT)
    {
        game->ballDirY = 1;
        audio_play(audio, SFX_WALL_HIT);
    }
    if (ballBottom >= game->maxY)
    {
        game->ballDirY = -1;
        audio_play(audio, SFX_WALL_HIT);
    }

    int p1Left = PADDLE_MARGIN;
    int p1Right = PADDLE_MARGIN + PADDLE_WIDTH;
    int p1Top = game->paddle1Y;
    int p1Bottom = game->paddle1Y + PADDLE_HEIGHT;

    if (ballLeft <= p1Right && ballRight >= p1Left)
    {
        if (ballBottom > p1Top && ballTop < p1Bottom)
        {
            game->ballDirX = 1;
            game->ballX = p1Right + BALL_SIZE/2 + 1;
            audio_play(audio, SFX_PADDLE_HIT);
        }
        else if (ballLeft <= p1Left)
        {
            game->score2++;
            audio_play(audio, SFX_SCORE);
            game_reset_round(game);
            return;
        }
    }

    int p2Left = game->maxX - PADDLE_MARGIN - PADDLE_WIDTH;
    int p2Right = game->maxX - PADDLE_MARGIN;
    int p2Top = game->paddle2Y;
    int p2Bottom = game->paddle2Y + PADDLE_HEIGHT;

    if (ballRight >= p2Left && ballLeft <= p2Right)
    {
        if (ballBottom > p2Top && ballTop < p2Bottom)
        {
            game->ballDirX = -1;
            game->ballX = p2Left - BALL_SIZE/2 - 1;
            audio_play(audio, SFX_PADDLE_HIT);
        }
        else if (ballRight >= p2Right)
        {
            game->score1++;
            audio_play(audio, SFX_SCORE);
            game_reset_round(game);
            return;
        }
    }
}

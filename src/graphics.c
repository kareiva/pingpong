#include "graphics.h"
#include "config.h"
#include <stdio.h>

static void draw_rect_corners(int x1, int y1, int x2, int y2, Color color)
{
    DrawRectangleLines(x1, y1, x2 - x1, y2 - y1, color);
}

void draw_double_border(int x1, int y1, int x2, int y2, Color color)
{
    draw_rect_corners(x1, y1, x2, y2, color);
    draw_rect_corners(x1 + 2, y1 + 2, x2 - 2, y2 - 2, color);
}

void draw_menu_box(int maxX, int maxY)
{
    int x1 = maxX / 4;
    int y1 = maxY / 4;
    int x2 = 3 * (maxX / 4);
    int y2 = 3 * (maxY / 4);

    draw_double_border(x1, y1, x2, y2, YELLOW);
}

void draw_intro(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    int maxFrames = (maxY / 4) - 30;
    if (maxFrames < 1) maxFrames = 1;

    if (game->introFrame < maxFrames)
    {
        for (int i = 1; i <= game->introFrame; i++)
        {
            Color c = (i % 2) ? YELLOW : BLACK;
            draw_rect_corners(
                (maxX / 4) - 1 + i,
                (maxY / 4) - 1 + i,
                3 * (maxX / 4) - i,
                3 * (maxY / 4) - i,
                c
            );
        }
        game->introFrame++;
    }
    else
    {
        game->titleFlashCounter++;
        if (game->titleFlashCounter > 30)
        {
            game->colorToggle = !game->colorToggle;
            game->titleFlashCounter = 0;
        }

        Color titleColor = game->colorToggle ? RED : BROWN;

        DrawText("PinGPonG",
                 (maxX / 4) + (maxY / 4) - 80,
                 (maxY / 2) - 20,
                 40, titleColor);

        DrawText("by Simonas",
                 (maxX / 4) + (maxY / 4),
                 (maxY / 2) + 24,
                 20, YELLOW);
    }
}

void draw_menu(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    draw_menu_box(maxX, maxY);

    int textX = (maxX / 2) - 110;
    int textY = maxY / 3;

    DrawText("Play 1 vs 1       [ANY KEY]", textX, textY, 20, YELLOW);
    DrawText("Get some help        [H]", textX, textY + 20, 20, YELLOW);
    DrawText("Exit                [ESC]", textX, textY + 40, 20, YELLOW);
}

void draw_help(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    draw_menu_box(maxX, maxY);

    int textX = (maxX / 2) - 110;
    int textY = maxY / 3;

    DrawText("Player 1 Controls : A/Z", textX, textY, 20, YELLOW);
    DrawText("Player 2 Controls : K/M", textX, textY + 20, 20, YELLOW);
    DrawText("Game speed control: +/-", textX, textY + 40, 20, YELLOW);
    DrawText("Pause the game    : [P]", textX, textY + 60, 20, YELLOW);
    DrawText("  Author:", textX, textY + 100, 20, YELLOW);
    DrawText("Simonas (simonas@wtf.lt)", textX, textY + 120, 20, YELLOW);
    DrawText("    Press any key...", textX, textY + 150, 20, YELLOW);
}

void draw_setup_player1(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    draw_menu_box(maxX, maxY);

    DrawText("Player 1:", (maxX / 2) - 35, maxY / 3, 20, YELLOW);
    DrawText(game->player1Name, (maxX / 4) + 10, (maxY / 2) - 10, 40, RED);

    int cursorX = (maxX / 4) + 10 + MeasureText(game->player1Name, 40);
    DrawText("_", cursorX, (maxY / 2) - 10, 40, RED);
}

void draw_setup_player2(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    draw_menu_box(maxX, maxY);

    DrawText("Player 2:", (maxX / 2) - 35, maxY / 3, 20, YELLOW);
    DrawText(game->player2Name, (maxX / 4) + 10, (maxY / 2) - 10, 40, BLUE);

    int cursorX = (maxX / 4) + 10 + MeasureText(game->player2Name, 40);
    DrawText("_", cursorX, (maxY / 2) - 10, 40, BLUE);
}

void draw_setup_speed(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    draw_menu_box(maxX, maxY);

    DrawText("Game speed:", (maxX / 2) - 50, maxY / 3, 20, YELLOW);

    char speedStr[16];
    int displaySpeed = game->gameSpeed / 20;
    if (displaySpeed < 1) displaySpeed = 1;
    if (displaySpeed > 9) displaySpeed = 9;
    snprintf(speedStr, sizeof(speedStr), "%d", displaySpeed);
    DrawText(speedStr, (maxX / 2) - 10, (maxY / 2) - 10, 40, WHITE);
    DrawText("(1-9, Enter for default)", (maxX / 2) - 100, (maxY / 2) + 40, 20, YELLOW);
}

void draw_game(Game *game)
{
    int maxX = game->maxX;
    int maxY = game->maxY;

    draw_rect_corners(0, 0, maxX, maxY, YELLOW);

    DrawLine(0, SCOREBOARD_HEIGHT, maxX, SCOREBOARD_HEIGHT, YELLOW);
    DrawLine(maxX / 2, 0, maxX / 2, SCOREBOARD_HEIGHT, YELLOW);

    DrawText(game->player1Name, 10, 10, 20, RED);
    char score1Str[16];
    snprintf(score1Str, sizeof(score1Str), "%d", game->score1);
    DrawText(score1Str, (maxX / 2) - 50, 10, 20, RED);

    DrawText(game->player2Name, (maxX / 2) + 10, 10, 20, BLUE);
    char score2Str[16];
    snprintf(score2Str, sizeof(score2Str), "%d", game->score2);
    DrawText(score2Str, maxX - 50, 10, 20, BLUE);

    DrawRectangle(PADDLE_MARGIN, game->paddle1Y,
                  PADDLE_WIDTH, PADDLE_HEIGHT, YELLOW);
    DrawRectangle(maxX - PADDLE_MARGIN - PADDLE_WIDTH, game->paddle2Y,
                  PADDLE_WIDTH, PADDLE_HEIGHT, YELLOW);

    DrawRectangle(game->ballX - BALL_SIZE/2, game->ballY - BALL_SIZE/2,
                  BALL_SIZE, BALL_SIZE, RED);
}

void draw_pause_overlay(Game *game)
{
    DrawRectangle(0, 0, game->maxX + 1, game->maxY + 1,
                  (Color){0, 0, 0, 128});

    DrawText("PAUSED", (game->maxX / 2) - 60, (game->maxY / 2) - 20, 40, WHITE);
    DrawText("Press any key to continue",
             (game->maxX / 2) - 120, (game->maxY / 2) + 30, 20, YELLOW);
}

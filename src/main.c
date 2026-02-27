#include "raylib.h"
#include "config.h"
#include "game.h"
#include "graphics.h"
#include "audio.h"
#include "input.h"
#include <stdio.h>

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(TARGET_FPS);

    InitAudioDevice();
    AudioSystem audio;
    audio_init(&audio);

    Game game;
    game_init(&game);

    while (!WindowShouldClose() && game.state != STATE_EXIT)
    {
        handle_input(&game, &audio);
        game_update(&game);

        BeginDrawing();
        ClearBackground(BLACK);

        switch (game.state)
        {
            case STATE_INTRO:
                draw_intro(&game);
                break;
            case STATE_MENU:
                draw_menu(&game);
                break;
            case STATE_HELP:
                draw_help(&game);
                break;
            case STATE_SETUP_P1:
                draw_setup_player1(&game);
                break;
            case STATE_SETUP_P2:
                draw_setup_player2(&game);
                break;
            case STATE_SETUP_SPEED:
                draw_setup_speed(&game);
                break;
            case STATE_PLAYING:
                draw_game(&game);
                break;
            case STATE_PAUSED:
                draw_game(&game);
                draw_pause_overlay(&game);
                break;
            case STATE_EXIT:
                break;
        }

        EndDrawing();
    }

    audio_cleanup(&audio);
    CloseAudioDevice();
    CloseWindow();

    printf("\n");
    printf("    +------------------+\n");
    printf("    | PinGPonG v0.01   |\n");
    printf("    |  by  Simonas     |\n");
    printf("    | simonas@wtf.lt   |\n");
    printf("    +------------------+\n");
    printf("\n");

    return 0;
}

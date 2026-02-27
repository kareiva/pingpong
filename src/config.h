#ifndef CONFIG_H
#define CONFIG_H

#define WINDOW_TITLE    "PinGPong v0.01 - C Port"
#define SCREEN_WIDTH    800
#define SCREEN_HEIGHT   600
#define TARGET_FPS      60

#define SCOREBOARD_HEIGHT 50

#define PADDLE_WIDTH    25
#define PADDLE_HEIGHT   100
#define PADDLE_MARGIN   10

#define BALL_SIZE       20

#define SPEED_MIN       10
#define SPEED_MAX       200
#define SPEED_DEFAULT   180
#define SPEED_INCREMENT 10

#define BALL_SPEED_DIVISOR   25
#define PADDLE_SPEED_DIVISOR 25

#define FREQ_WALL_HIT   1000
#define FREQ_PADDLE_HIT 440
#define FREQ_SCORE      50

#define MAX_NAME_LENGTH 32

#endif

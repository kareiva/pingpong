#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"
#include <stdbool.h>

typedef enum {
    SFX_WALL_HIT,
    SFX_PADDLE_HIT,
    SFX_SCORE
} SoundEffect;

typedef struct {
    Sound wallHit;
    Sound paddleHit;
    Sound score;
    bool initialized;
} AudioSystem;

void audio_init(AudioSystem *audio);
void audio_cleanup(AudioSystem *audio);
void audio_play(AudioSystem *audio, SoundEffect sfx);

#endif

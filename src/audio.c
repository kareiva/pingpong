#include "audio.h"
#include "config.h"
#include <stdlib.h>
#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846
#endif

static Wave generate_tone(int frequency, float duration, float volume)
{
    int sampleRate = 44100;
    int sampleCount = (int)(sampleRate * duration);

    Wave wave;
    wave.frameCount = sampleCount;
    wave.sampleRate = sampleRate;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = malloc(sampleCount * sizeof(short));

    short *samples = (short *)wave.data;
    for (int i = 0; i < sampleCount; i++)
    {
        float t = (float)i / sampleRate;
        float val = (sinf(2.0f * PI * frequency * t) > 0) ? 1.0f : -1.0f;
        samples[i] = (short)(val * 32767.0f * volume);
    }

    return wave;
}

void audio_init(AudioSystem *audio)
{
    Wave wallWave = generate_tone(FREQ_WALL_HIT, 0.01f, 0.3f);
    Wave paddleWave = generate_tone(FREQ_PADDLE_HIT, 0.01f, 0.3f);
    Wave scoreWave = generate_tone(FREQ_SCORE, 0.5f, 0.3f);

    audio->wallHit = LoadSoundFromWave(wallWave);
    audio->paddleHit = LoadSoundFromWave(paddleWave);
    audio->score = LoadSoundFromWave(scoreWave);

    UnloadWave(wallWave);
    UnloadWave(paddleWave);
    UnloadWave(scoreWave);

    audio->initialized = true;
}

void audio_cleanup(AudioSystem *audio)
{
    if (audio->initialized)
    {
        UnloadSound(audio->wallHit);
        UnloadSound(audio->paddleHit);
        UnloadSound(audio->score);
        audio->initialized = false;
    }
}

void audio_play(AudioSystem *audio, SoundEffect sfx)
{
    if (!audio->initialized)
        return;

    switch (sfx)
    {
        case SFX_WALL_HIT:
            PlaySound(audio->wallHit);
            break;
        case SFX_PADDLE_HIT:
            PlaySound(audio->paddleHit);
            break;
        case SFX_SCORE:
            PlaySound(audio->score);
            break;
    }
}

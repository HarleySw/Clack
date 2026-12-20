#pragma once

#include "miniaudio/miniaudio.h"
#include <stddef.h>

#define SOUND_POOL_SIZE 4
#define MAX_SOUNDS 16

typedef struct {
    ma_sound sounds[SOUND_POOL_SIZE];
    int      next;
} sound_pool_t;

typedef struct {
    ma_engine engine;
    sound_pool_t pools[MAX_SOUNDS];
    int count;
    int last_idx;
} audio_t;

int  sound_pool_init(sound_pool_t *pool, ma_engine *engine, const char *path);
void sound_pool_play(sound_pool_t *pool);
void sound_pool_uninit(sound_pool_t *pool);

int audio_init(audio_t *audio, const char *sound_name);
void audio_uninit(audio_t *audio);
void audio_random_play(audio_t *audio);

#pragma once

#include <stddef.h>
#include "miniaudio/miniaudio.h"

#define SOUND_POOL_SIZE 8

typedef struct {
    ma_sound sounds[SOUND_POOL_SIZE];
    int next;
} sound_pool_t;

int sound_pool_init(sound_pool_t *pool, const char *path);
void sound_pool_play(sound_pool_t *pool);
void sound_pool_uninit(sound_pool_t *pool);

#include <dirent.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio/miniaudio.h"

#include "audio.h"

static const char *get_assets_dir(void)
{
    const char *env_dir = getenv("CLACK_DATA_DIR");
    if (env_dir && access(env_dir, F_OK) == 0) {
        return env_dir;
    }

    if (access("assets", F_OK) == 0) {
        return "assets";
    }

    return CLACK_DATA_DIR;
}

static int has_wav_ext(const char *file_name)
{
    const char *dot = strrchr(file_name, '.');
    return strcmp(dot, ".wav") == 0;
}

int sound_pool_init(sound_pool_t *pool, ma_engine *engine, const char *path)
{
    if (pool == NULL || path == NULL) {
        return 0;
    }

    if (ma_sound_init_from_file(engine, path, MA_SOUND_FLAG_DECODE, NULL, NULL, &pool->sounds[0]) !=
        MA_SUCCESS) {
        return 0;
    }

    for (int i = 1; i < SOUND_POOL_SIZE; i++) {
        if (ma_sound_init_copy(engine, &pool->sounds[0], 0, NULL, &pool->sounds[i]) != MA_SUCCESS) {
            for (int j = 0; j < i; j++) {
                ma_sound_uninit(&pool->sounds[j]);
            }

            return 0;
        }
    }

    return 1;
}

void sound_pool_play(sound_pool_t *pool)
{
    ma_sound *s = &pool->sounds[pool->next];
    pool->next = (pool->next + 1) % SOUND_POOL_SIZE;

    ma_sound_seek_to_pcm_frame(s, 0);
    ma_sound_start(s);
}

void sound_pool_uninit(sound_pool_t *pool)
{
    for (int i = 0; i < SOUND_POOL_SIZE; i++) {
        ma_sound_uninit(&pool->sounds[i]);
    }
}

void audio_uninit(audio_t *audio)
{
    for (int i = 0; i < audio->count; i++) {
        sound_pool_uninit(&audio->pools[i]);
    }
    ma_engine_uninit(&audio->engine);
}

int audio_init(audio_t *audio, const char *sound_name)
{
    if (!audio || !sound_name) {
        return 0;
    }

    ma_engine engine;
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        return 0;
    }
    ma_engine_set_volume(&engine, 1.5f);

    audio->engine = engine;
    audio->count = 0;
    audio->last_idx = -1;

    const char *assets_dir = get_assets_dir();
    int sounds_dir_len = strlen(assets_dir) + 1 + strlen(sound_name);
    char sounds_dir[sounds_dir_len + 1];
    snprintf(sounds_dir, sounds_dir_len + 1, "%s/%s", assets_dir, sound_name);

    DIR *dir = opendir(sounds_dir);
    if (!dir) {
        audio_uninit(audio);
        return 0;
    }

    int path_len = sounds_dir_len + 7;
    char sound_path[path_len + 1];
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (!has_wav_ext(entry->d_name)) {
            continue;
        }

        if (audio->count >= MAX_SOUNDS) {
            break;
        }

        snprintf(sound_path, path_len + 1, "%s/%s", sounds_dir, entry->d_name);
        if (sound_pool_init(&audio->pools[audio->count], &audio->engine, sound_path)) {
            audio->count++;
        }
    }

    closedir(dir);

    if (audio->count == 0) {
        audio_uninit(audio);
        return 0;
    }

    return 1;
}

void audio_random_play(audio_t *audio)
{
    if (!audio) {
        return;
    }

    int index = rand() % audio->count;
    while ((index = rand() % audio->count) == audio->last_idx)
        ;

    printf("%d\n", index);

    sound_pool_t pool = audio->pools[index];
    audio->last_idx = index;
    sound_pool_play(&pool);
}

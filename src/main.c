#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/ioctl.h>
#include <stdbool.h>
#include <stdio.h>

#include "audio.h"
#include "miniaudio/miniaudio.h"

int main(void) {
    srand(time(NULL));

    audio_t audio = {0};
    if (!audio_init(&audio, "cherry_mx_blue_pbt")) {
        printf("error init audio\n");
        return 1;
    }

    int o = open("/dev/input/event4", O_RDONLY);

    if (o == -1) {
        printf("error when reading keyboard");
        return 1;
    }

    struct input_event ev;
    while (read(o, &ev, sizeof ev) == sizeof ev) {
        if (ev.type == EV_KEY && (ev.value == 1)) {
            // printf("key pressed or repeat: %d\n", ev.code);
            audio_random_play(&audio);
        }
    }

    close(o);

    audio_uninit(&audio);

    // keyboard_list_t l = {0};
    // find_keyboards(&l);

    // printf("%d %s\n", l.count, l.list[0].name);

    return 0;
}

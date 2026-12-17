#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/ioctl.h>
#include <stdbool.h>
#include <stdio.h>

#include "clack/keyboard.h"
#include "miniaudio/miniaudio.h"

int main(void) {
    // ma_engine engine;

    // if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
    //     perror("init engine");
    //     return 1;
    // }

    // ma_engine_set_volume(&engine, 1.2f);

    // int o = open("/dev/input/event4", O_RDONLY);

    // if (o == -1) {
    //     printf("error when reading keyboard");
    //     return 1;
    // }

    // struct input_event ev;
    // while (read(o, &ev, sizeof ev) == sizeof ev) {
    //     if (ev.type == EV_KEY && (ev.value == 1)) {
    //         // printf("key pressed or repeat: %d\n", ev.code);
    //         ma_engine_play_sound(&engine, "assets/sounds/nk_creams/3.wav", NULL);
    //     }
    // }

    // close(o);

    // ma_engine_uninit(&engine);
    //

    keyboard_list_t l = {0};
    find_keyboards(&l);

    printf("%d %s\n", l.count, l.list[0].name);

    return 0;
}

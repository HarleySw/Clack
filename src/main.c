#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <poll.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/poll.h>
#include <sys/types.h>
#include <unistd.h>

#include "audio.h"
#include "input_device.h"
#include "miniaudio/miniaudio.h"

int
main(void)
{
    int i;
    srand(time(NULL));

    audio_t keyboard_audio = {0};
    if (!audio_init(&keyboard_audio, "keyboards/cherry_mx_blue_pbt")) {
        printf("error init keyboard audio\n");
        return 1;
    }

    audio_t mouse_audio = {0};
    if (!audio_init(&mouse_audio, "mouses/gpro_red_switches")) {
        printf("error init mouse audio\n");
        return 1;
    }

    input_device_list_t dl = {0};
    if (find_input_devices(&dl) == 0) {
        printf("error get input deviced\n");
        return 1;
    }

    struct pollfd pfds[32];
    for (i = 0; i < dl.count; i++) {
        pfds[i].fd = dl.list[i].fd;
        pfds[i].events = POLLIN;
    }

    while (1) {
        int n = poll(pfds, dl.count, -1);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            break;
        }
        for (i = 0; i < dl.count; i++) {
            if (!(pfds[i].revents & POLLIN))
                continue;

            struct input_event ev;
            while (1) {
                ssize_t n = read(pfds[i].fd, &ev, sizeof ev);
                if (n < 0) {
                    if (errno == EINTR)
                        continue; // bị signal ngắt, đọc lại
                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                        break; // hết event
                    break;     // bug khác
                }
                if (n != sizeof ev)
                    break;

                if (ev.type == EV_KEY && ev.value == 1) {
                    if (dl.list[i].type == INPUT_DEVICE_KEYBOARD) {
                        audio_random_play(&keyboard_audio);
                    } else if (dl.list[i].type == INPUT_DEVICE_MOUSE) {
                        audio_random_play(&mouse_audio);
                    }
                }
            }
        }
    }

    free_input_device_list(&dl);
    audio_uninit(&keyboard_audio);
    audio_uninit(&mouse_audio);

    return 0;
}

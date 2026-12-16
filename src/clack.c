#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
#include <sys/ioctl.h>
#include <stdbool.h>
#include <stdio.h>

#include "miniaudio.h"

#define BITS_PER_LONG (sizeof(unsigned long) * 8)
#define NBITS(x) ((((x) - 1) / BITS_PER_LONG) + 1)
#define TEST_BIT(bit, array) ((array[bit / BITS_PER_LONG] >> (bit % BITS_PER_LONG)) & 1)

bool is_keyboard(int fd) {
    unsigned long evbits[NBITS(EV_CNT)];
    unsigned long keybits[NBITS(KEY_CNT)];

    if (ioctl(fd, EVIOCGBIT(0, sizeof evbits), evbits) < 0) {
        return false;
    }
    if (!TEST_BIT(EV_KEY, evbits)) {
        return false;
    }

    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0) {
        return false;
    }

    return TEST_BIT(KEY_A, keybits)
        && TEST_BIT(KEY_B, keybits)
        && TEST_BIT(KEY_Y, keybits)
        && TEST_BIT(KEY_Z, keybits)
        && TEST_BIT(KEY_SPACE, keybits)
        && TEST_BIT(KEY_ENTER, keybits);
}

void find_keyboard() {
    DIR *dir = opendir("/dev/input");
    if (dir == NULL) {
        perror("opendir /dev/input");
        return;
    }

    char path[256];

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) != 0) {
            continue;
        }

        snprintf(path, sizeof path, "/dev/input/%s", entry->d_name);
        int fd = open(path, O_RDONLY);
        if (fd < 0) {
            continue;
        }

        if (is_keyboard(fd))
            printf("%s is keyboard\n", path);

        close(fd);
    }

    closedir(dir);
}

int main(void) {
    ma_engine engine;

    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        perror("init engine");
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
            printf("key pressed or repeat: %d\n", ev.code);
            ma_engine_play_sound(&engine, "assets/sounds/nk_creams.wav", NULL);
        }
    }

    close(o);

    ma_engine_uninit(&engine);

    return 0;
}

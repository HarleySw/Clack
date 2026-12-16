#include <linux/input.h>
#include <sys/ioctl.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <linux/input-event-codes.h>
#include <unistd.h>

#include "clack/keyboard.h"

int is_keyboard(int fd) {
    unsigned long evbits[NBITS(EV_CNT)];
    unsigned long keybits[NBITS(KEY_CNT)];

    if (ioctl(fd, EVIOCGBIT(0, sizeof evbits), evbits) < 0) {
        return 0;
    }
    if (!TEST_BIT(EV_KEY, evbits)) {
        return 0;
    }

    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof(keybits)), keybits) < 0) {
        return 0;
    }

    return TEST_BIT(KEY_A, keybits)
        && TEST_BIT(KEY_B, keybits)
        && TEST_BIT(KEY_Y, keybits)
        && TEST_BIT(KEY_Z, keybits)
        && TEST_BIT(KEY_SPACE, keybits)
        && TEST_BIT(KEY_ENTER, keybits);
}


void find_keyboards() {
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

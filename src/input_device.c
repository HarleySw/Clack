#include "input_device.h"

#include <dirent.h>
#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

static int
is_keyboard(int fd)
{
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

    return TEST_BIT(KEY_A, keybits) && TEST_BIT(KEY_B, keybits) && TEST_BIT(KEY_Y, keybits) &&
           TEST_BIT(KEY_Z, keybits) && TEST_BIT(KEY_SPACE, keybits) && TEST_BIT(KEY_ENTER, keybits);
}

static int
is_mouse(int fd)
{
    unsigned long evbits[NBITS(EV_CNT)];
    unsigned long keybits[NBITS(KEY_CNT)];

    if (ioctl(fd, EVIOCGBIT(0, sizeof evbits), evbits) < 0) {
        return 0;
    }

    if (!TEST_BIT(EV_KEY, evbits)) {
        return 0;
    }

    if (ioctl(fd, EVIOCGBIT(EV_KEY, sizeof keybits), keybits) < 0) {
        return 0;
    }

    return TEST_BIT(BTN_LEFT, keybits) && TEST_BIT(BTN_RIGHT, keybits);
}

int
find_input_devices(input_device_list_t *out)
{
    DIR *dir = opendir("/dev/input");
    if (dir == NULL) {
        perror("opendir /dev/input");
        return 0;
    }

    int count = 0;
    char path[270];

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strncmp(entry->d_name, "event", 5) != 0) {
            continue;
        }

        snprintf(path, sizeof path, "/dev/input/%s", entry->d_name);
        int fd = open(path, O_RDONLY | O_NONBLOCK);
        if (fd < 0) {
            continue;
        }

        input_device_type_t type;

        if (is_keyboard(fd)) {
            type = INPUT_DEVICE_KEYBOARD;
        } else if (is_mouse(fd)) {
            type = INPUT_DEVICE_MOUSE;
        } else {
            close(fd);
            continue;
        }

        char name[64] = "Unknown";
        ioctl(fd, EVIOCGNAME(sizeof name), name);
        snprintf(out->list[count].path, sizeof out->list[count].path, "%s", path);
        snprintf(out->list[count].name, sizeof out->list[count].name, "%s", name);
        out->list[count].type = type;
        out->list[count++].fd = fd;
    }

    closedir(dir);

    out->count = count;
    return count;
}

void
free_input_device_list(input_device_list_t *out)
{
    if (out == NULL)
        return;
    for (int i = 0; i < out->count; i++) {
        close(out->list[i].fd);
    }
}

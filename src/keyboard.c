#include <dirent.h>
#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "keyboard.h"

static int is_keyboard(int fd)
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

int find_keyboards(keyboard_list_t *out)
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
        int fd = open(path, O_RDONLY);
        if (fd < 0) {
            continue;
        }

        if (is_keyboard(fd)) {
            char name[64] = "Unknown";
            ioctl(fd, EVIOCGNAME(sizeof name), name);
            snprintf(out->list[count].path, sizeof out->list[count].path, "%s", path);
            snprintf(out->list[count].name, sizeof out->list[count].name, "%s", name);
            out->list[count++].fd = fd;
        } else {
            close(fd);
        }
    }

    closedir(dir);

    out->count = count;
    return count;
}

void free_keyboard_list(keyboard_list_t *kb_list)
{
    if (kb_list == NULL)
        return;
    for (int i = 0; i < kb_list->count; i++) {
        close(kb_list->list[i].fd);
    }
}

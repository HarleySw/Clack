#pragma once

#define BITS_PER_LONG (sizeof(unsigned long) * 8)
#define NBITS(x) ((((x) - 1) / BITS_PER_LONG) + 1)
#define TEST_BIT(bit, array) ((array[bit / BITS_PER_LONG] >> (bit % BITS_PER_LONG)) & 1)

typedef struct {
    int  fd;
    char name[64];
    char path[312];
} keyboard_t;

typedef struct {
    keyboard_t list[32];
    int        count;
} keyboard_list_t;

int  find_keyboards(keyboard_list_t *out);

void free_keyboard_list(keyboard_list_t *kb_list);

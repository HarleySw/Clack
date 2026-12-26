#pragma once

#define BITS_PER_LONG (sizeof(unsigned long) * 8)
#define NBITS(x) ((((x) - 1) / BITS_PER_LONG) + 1)
#define TEST_BIT(bit, array) ((array[bit / BITS_PER_LONG] >> (bit % BITS_PER_LONG)) & 1)

typedef enum { INPUT_DEVICE_MOUSE, INPUT_DEVICE_KEYBOARD } input_device_type_t;

typedef struct {
    char name[64];
    char path[312];
    input_device_type_t type;
    int fd;
} input_device_t;

typedef struct {
    input_device_t list[32];
    int count;
} input_device_list_t;

int find_input_devices(input_device_list_t *out);

void free_input_device_list(input_device_list_t *out);

#pragma once

#define BITS_PER_LONG (sizeof(unsigned long) * 8)
#define NBITS(x) ((((x) - 1) / BITS_PER_LONG) + 1)
#define TEST_BIT(bit, array) ((array[bit / BITS_PER_LONG] >> (bit % BITS_PER_LONG)) & 1)

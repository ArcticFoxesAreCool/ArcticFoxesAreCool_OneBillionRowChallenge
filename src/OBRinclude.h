#pragma once
#include <stdint.h>


#define TRHEAD_AMOUNT 8

#define BUFFER_SIZE (1 << 20)
// #define BUFFER_SIZE 128

#define INSERTION_SORT_THRESHOLD 64






#define KEY_MAX_AMOUNT 10000
#define KEY_MAX_SIZE 100
#define KEY_MIN_SIZE 1
#define KEY_END ';'

#define NUM_MAX_LENGTH 5

#define LINE_MAX_LENGTH (KEY_MAX_SIZE + NUM_MAX_LENGTH + 1)
#define LINE_MIN_LENGTH 5


typedef uint8_t byte;
typedef byte* Key;

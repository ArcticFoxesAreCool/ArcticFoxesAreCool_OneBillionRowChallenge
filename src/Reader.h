#pragma once

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#include "OBRinclude.h"


typedef struct Reader {
    FILE* phil;
    byte* buffer;
    int64_t remaining_bytes;
    int pos;
} Reader;


Reader constructReader(const char* file_path);

void refillReader(Reader* p_read);

int getIntFromLine(Reader* p_read);

int measurementToInt(const char* num_start);
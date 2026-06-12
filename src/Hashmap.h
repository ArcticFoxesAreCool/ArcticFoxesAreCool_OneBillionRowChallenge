#pragma once
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#include "OBRinclude.h"
#include "Reader.h"

typedef struct Value {
    const Key* key_ref;

    int min, max, total;

    int sum_count;
} Value;



typedef struct Hashmap {
    byte (* key_arr)[KEY_MAX_SIZE + 1];
    Value* val_arr;

    int key_len;
    int val_arr_len;
} Hashmap;


bool keyEql(const Key k1, const Key k2);
uint32_t hashKey(const Key key);


/*
*key_pos should end with a ';' character
*/
void updateHashmap(Hashmap* p_map, const Key key_pos, int val);
Hashmap constructHashmap();

bool containsKey(Hashmap map, const Key key);
void putHashmap(Hashmap* map, const Key key, Value val);

Value getValue(Hashmap map, const Key key);
void printHashmap(Hashmap map);


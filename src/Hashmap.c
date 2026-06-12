#include "Hashmap.h"


#define HASH_INIT_OFFSET 0x811c9dc5U
#define HASH_MULT 0x01000193U

uint32_t hashKey(const Key key){
    uint32_t ret = HASH_INIT_OFFSET;

    for (int i = 0; i < KEY_MAX_SIZE; i++){
        if (key[i] == KEY_END){break;}
        ret = (ret ^ ((uint32_t)key[i])) * HASH_MULT;
    }
    return ret;
}


bool keyEql(const Key k1, const Key k2){

    for (int i = 0; i < KEY_MAX_SIZE; i++){
        if (k1[i] == KEY_END && k2[i] == KEY_END){
            return true;
        } else if (k1[i] != k2[i]){
            return false;
        }
    }
    return true;
}


void updateHashmap(Hashmap* p_map, const Key key_pos, int val){
    uint32_t hash = hashKey(key_pos) % p_map->val_arr_len;
    uint32_t q_probe = 1;

check_hash:
    if (p_map->val_arr[hash].key_ref == NULL) /* EMPTY CELL */{
        const byte* const end_p = memchr(key_pos, KEY_END, KEY_MAX_SIZE + 1);
        size_t key_len = end_p - key_pos;

        memcpy(p_map->key_arr + p_map->key_len, key_pos, key_len + 1);
        // strncpy((char*)(p_map->key_arr + p_map->key_len), (char*)key_pos, key_len);

        p_map->val_arr[hash].key_ref = (Key*) &(p_map->key_arr[p_map->key_len]);
        p_map->val_arr[hash].min = val;
        p_map->val_arr[hash].max = val;
        p_map->val_arr[hash].total = val;
        p_map->val_arr[hash].sum_count = 1;

        p_map->key_len++;
    } else if (keyEql((const Key)(p_map->val_arr[hash].key_ref), (const Key)key_pos)) /* KEY ALREADY PRESENT */{
        p_map->val_arr[hash].total += val;
        p_map->val_arr[hash].sum_count++;

        if (p_map->val_arr[hash].max < val){
            p_map->val_arr[hash].max = val;
        } else if (p_map->val_arr[hash].min > val){
            p_map->val_arr[hash].min = val;
        }

    } else /* OPEN ADDRESSING COLLISION */{
        hash = (hash + q_probe) % p_map->val_arr_len;
        q_probe++;
        goto check_hash;
    }
}

Hashmap constructHashmap(){
    const int max_size_keys = (KEY_MAX_SIZE + 1) * KEY_MAX_AMOUNT;
    const int max_size_values = KEY_MAX_AMOUNT * 3 * sizeof(Value);
    // Theoretically worst load factor is 0.333

    byte* memory = calloc(1, max_size_keys + max_size_values);
    if (!memory){perror("OOM\n"); exit(1);}
    
    Hashmap ret = {
        .key_arr = (byte(*)[KEY_MAX_SIZE + 1])memory,
        .key_len = 0,
        .val_arr = (Value*)(memory + max_size_keys),
        .val_arr_len = max_size_values / sizeof(Value)
    };
    // printf("KeyArr: %p\nKey Len: %d\nValArr: %p\nValArrSize:%d\n", ret.key_arr,ret.key_len,ret.val_arr,ret.val_arr_size);
    return ret;
}

Value getValue(Hashmap map, const Key key){
    uint32_t hash = hashKey(key) % map.val_arr_len;
    uint32_t q_probe = 1;

    while (!keyEql((const Key)(map.val_arr[hash].key_ref), key)){
        hash = (hash + q_probe) % map.val_arr_len;
        q_probe++;
    }

    return map.val_arr[hash];
}



void printHashmap(Hashmap map){
    for (int i = 0; i < map.key_len; i++){
        Value v = getValue(map, map.key_arr[i]);
        printf("%.*s: min: %f, max: %f, total: %f, count: %d\n", KEY_MAX_SIZE, map.key_arr[i], v.min / 10.0, v.max / 10.0, v.total / 10.0, v.sum_count);
        // printf("\tHash: %u\n", hashKey(map.key_arr[i]));
        if (!keyEql((const Key)(map.key_arr[i]), (const Key)(v.key_ref))) puts("KEY REF/ARR Corrupt!");
    }
}


bool containsKey(Hashmap map, const Key key){
    uint32_t hash = hashKey(key) % map.val_arr_len;
    uint32_t q_probe = 1;

    while (map.val_arr[hash].key_ref != NULL && !keyEql((const Key)(map.val_arr[hash].key_ref), key)){
        hash = (hash + q_probe) % map.val_arr_len;
        q_probe++;
    }

    return map.val_arr[hash].key_ref != NULL;
}


void putHashmap(Hashmap* map, const Key key, Value val){
    uint32_t hash = hashKey(key) % map->val_arr_len;
    uint32_t q_probe = 1;

    while (map->val_arr[hash].key_ref != NULL && !keyEql((const Key)(map->val_arr[hash].key_ref), key)){
        hash = (hash + q_probe) % map->val_arr_len;
        q_probe++;
    }

    if (map->val_arr[hash].key_ref == NULL){
        const byte* const end_p = memchr(key, KEY_END, KEY_MAX_SIZE + 1);
        size_t key_len = end_p - key;
        memcpy(map->key_arr + map->key_len, key, key_len + 1);

    }

    map->val_arr[hash] = val;
}
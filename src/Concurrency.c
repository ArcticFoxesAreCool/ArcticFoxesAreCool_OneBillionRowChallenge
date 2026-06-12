#include "Concurrency.h"

void initializeMemory(Reader readers[TRHEAD_AMOUNT], const char* file_path, Hashmap maps[TRHEAD_AMOUNT]){
    for (int i = 0; i < TRHEAD_AMOUNT; i++){
        readers[i] = constructReader(file_path);
        maps[i] = constructHashmap();
    }

    fseek(readers[0].phil, 0, SEEK_END);
    uint64_t final_pos = ftell(readers[0].phil);
    fseek(readers[0].phil, BUFFER_SIZE, SEEK_SET);

    extern uint64_t thread_seperation;
    thread_seperation = final_pos / TRHEAD_AMOUNT;



    byte* nl = NULL;

    for (uint64_t i = 1; i < TRHEAD_AMOUNT; i++){
        fseek(readers[i].phil, (long)(thread_seperation * i), SEEK_SET);


        fread(readers[i].buffer, sizeof(byte), BUFFER_SIZE, readers[i].phil);
       
        nl = memchr(readers[i].buffer, '\n', LINE_MAX_LENGTH + 1);


        readers[i].pos = nl - readers[i].buffer + 1;
        readers[i - 1].remaining_bytes = thread_seperation - readers[i - 1].pos + readers[i].pos;
    }

    readers[TRHEAD_AMOUNT - 1].remaining_bytes = final_pos - ((TRHEAD_AMOUNT - 1) * thread_seperation + readers[TRHEAD_AMOUNT - 1].pos);
}



void* readIntoMap(void* reader_and_map){
    Reader* p_read = ((MyPthreadBundle*)reader_and_map)->p_read;
    Hashmap* p_map = ((MyPthreadBundle*)reader_and_map)->p_map;


    while (p_read->remaining_bytes > 0){
        refillReader(p_read);
        updateHashmap(p_map, p_read->buffer + p_read->pos, getIntFromLine(p_read));
        // updateHashmap(p_map, p_read->buffer + p_read->pos, &(p_read->pos));
    }

    return NULL;
}




void mergeMaps(Hashmap map_arr[TRHEAD_AMOUNT]){

    for (int i = 1; i < TRHEAD_AMOUNT; i++){
        for (int j = 0; j < map_arr[i].key_len; j++){

            if (containsKey(map_arr[0], map_arr[i].key_arr[j])){
                Value v1 = getValue(map_arr[0], map_arr[i].key_arr[j]);
                Value v2 = getValue(map_arr[i], map_arr[i].key_arr[j]);

                if (v1.max < v2.max){
                    v1.max = v2.max;
                } else if (v1.min > v2.min){
                    v1.min = v2.min;
                }
                v1.total += v2.total;
                v1.sum_count += v2.sum_count;

                putHashmap(&map_arr[0], map_arr[i].key_arr[j], v1);

            } else {
                Value v = getValue(map_arr[i], map_arr[i].key_arr[j]);
                putHashmap(&map_arr[0], map_arr[i].key_arr[j], v);   
            }

        }
    }
}
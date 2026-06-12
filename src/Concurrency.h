#pragma once

#include "OBRinclude.h"
#include "Hashmap.h"
#include "Reader.h"

#include <pthread.h>


typedef struct MyPthreadBundle {
    Hashmap* p_map;
    Reader* p_read;
} MyPthreadBundle;


/*
* Merges all of the maps (THREAD_AMOUNT number of hashmaps) into the first hashmap in the array
*/
void mergeMaps(Hashmap map_arr[TRHEAD_AMOUNT]);

/*
* Initializes the memory of the given THREAD_AMOUNT number of uninitialized Readers and Hashmaps
*/
void initializeMemory(Reader readers[TRHEAD_AMOUNT], const char* file_path, Hashmap maps[TRHEAD_AMOUNT]);


void* readIntoMap(void* reader_and_map);

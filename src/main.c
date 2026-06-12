#include "Hashmap.h"
#include "Reader.h"
#include "Sorting.h"
#include "Concurrency.h"



uint64_t thread_seperation;

int main(){

    Reader nians[TRHEAD_AMOUNT];
    Hashmap datas[TRHEAD_AMOUNT];

    MyPthreadBundle bundles[TRHEAD_AMOUNT];

    pthread_t threads[TRHEAD_AMOUNT];

    initializeMemory(nians, "OBRC/measurements.txt", datas);
    

    for (int i = 0; i < TRHEAD_AMOUNT; i++){
        bundles[i] = (MyPthreadBundle){.p_read = &nians[i], .p_map = &datas[i]};
        pthread_create(&threads[i], NULL, readIntoMap, &bundles[i]);
    }

    for (int i = 0; i < TRHEAD_AMOUNT; i++){
        pthread_join(threads[i], NULL);
    }


    mergeMaps(datas);
    writeResults(datas[0]);
}
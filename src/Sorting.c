#include "Sorting.h"


static void insertionSort(byte (*dest)[KEY_MAX_SIZE + 1], int l, int r);
static void sort(byte (*dest)[KEY_MAX_SIZE + 1], int l, int r);

static int keyCmp(const void* k1, const void* k2){
    return strncmp((const char*)k1, (const char*)k2, KEY_MAX_SIZE);
}


/*
*Returns a dynamically allocated byte(*)[KEY_MAX_SIZE + 1] list of sorted hash keys of length map.key_len
*/
void* sortedHashkeys(Hashmap map){
    byte (*ret)[KEY_MAX_SIZE + 1] = malloc(map.key_len * (KEY_MAX_SIZE + 1));
    memcpy(ret, map.key_arr, (KEY_MAX_SIZE + 1) * map.key_len);

    sort(ret, 0, map.key_len);
    // qsort(ret, map.key_len, KEY_MAX_SIZE, keyCmp);

    return ret;
}


// /*
// *l is inclusive, r is exclusive
// */
static void sort(byte (*dest)[KEY_MAX_SIZE + 1], int l, int r){
    if (r - l <= INSERTION_SORT_THRESHOLD){
        insertionSort(dest, l, r);
    } else {
        qsort(dest + l, r - l, KEY_MAX_SIZE + 1, keyCmp);

        // quickSort(dest, l, r);
    }
}



static void swap(byte (*dest)[KEY_MAX_SIZE + 1], int a, int b, byte temp[KEY_MAX_SIZE + 1]){
    memcpy(temp, dest + a, KEY_MAX_SIZE + 1);
    memmove(dest + a, dest + b, KEY_MAX_SIZE + 1);
    memcpy(dest + b, temp, KEY_MAX_SIZE + 1);
}




static void insertionSort(byte (*dest)[KEY_MAX_SIZE + 1], int l, int r){
    byte temp[KEY_MAX_SIZE + 1];

    for (int i = l + 1; i < r; i++){
        for (int j = i; j > l && strncmp((char*)(dest + (j-1)), (char*)(dest + j), KEY_MAX_SIZE) > 0; j--){
            swap(dest, j, j-1, temp);
        }
    }
}


// static void quickSort(byte (*dest)[KEY_MAX_SIZE], int l, int r){
//
// }

static int myRound(float f){
    return ceilf(f * 10);
}

static void fillNum(float f, int* p_pos, char* string){
    int n = myRound(f);
    int ps = *p_pos;

    if (0 > n){
        string[ps++] = '-';
        n *= -1;
    }

    if (n / 100 > 0){
        string[ps++] = (n / 100) + '0';
    }
    string[ps++] = ((n / 10) % 10) + '0';
    string[ps++] = '.';
    string[ps++] = (n % 10) + '0';

    *p_pos = ps;
}

static void fillValue(Value v, int* p_pos, char* string){
    fillNum(v.min / 10.0, p_pos, string);
    string[(*p_pos)++] = '/';
    fillNum(v.total / (10.0 * v.sum_count), p_pos, string);
    string[(*p_pos)++] = '/';
    fillNum(v.max / 10.0, p_pos, string);
}









void writeResults(Hashmap map){
    byte (*key_arr)[KEY_MAX_SIZE + 1] = sortedHashkeys(map);

    char* string = malloc((KEY_MAX_SIZE + 3 * NUM_MAX_LENGTH + 5) * KEY_MAX_AMOUNT);

    int position = 0;
    string[position++] = '{';

    for (int i = 0; i < map.key_len; i++){
        for (int j = 0; j < KEY_MAX_SIZE; j++){
            if (key_arr[i][j] == ';'){
                break;
            }
            string[position++] = key_arr[i][j];
        }
        string[position++] = '=';

        fillValue(getValue(map, (const Key)(key_arr + i)), &position, string);
        if (i + 1 < map.key_len){
            string[position++] = ',';
            string[position++] = ' ';
        }

    }
    string[position++] = '}';


    FILE* file_out = fopen("Output.txt", "w");
    fwrite(string, sizeof(char), position, file_out);
}
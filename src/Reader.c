#include "Reader.h"

#if BUFFER_SIZE < 2 * MAX_LINE_LENGTH
    #error NEED LARGER BUFFER_SIZE
#endif



Reader constructReader(const char* file_path){
    
    Reader ret = {
        .phil = fopen(file_path, "r"),
        .buffer = calloc(sizeof(byte), BUFFER_SIZE),
        .pos = 0
    };
    if (!ret.phil || !ret.buffer){
        perror("NOOO");
        // fprintf(stderr, "Reader Initializtion failed\n");
        exit(1);
    }
    
    fread(ret.buffer, sizeof(byte), BUFFER_SIZE, ret.phil);

    return ret;
}


void refillReader(Reader* p_read){
    if (BUFFER_SIZE - p_read->pos > LINE_MAX_LENGTH || p_read->remaining_bytes < BUFFER_SIZE - p_read->pos){
        return;
    }
    
    memmove(p_read->buffer, p_read->buffer + p_read->pos, BUFFER_SIZE - p_read->pos);
    fread(p_read->buffer + (BUFFER_SIZE - p_read->pos), sizeof(byte), p_read->pos, p_read->phil);

    p_read->pos = 0;

}


int measurementToInt(const char* num_start);




int getIntFromLine(Reader* p_read){

    byte* num_start = (byte*)memchr(p_read->buffer + p_read->pos, KEY_END, KEY_MAX_SIZE + 1) + 1;

    int old_pos = p_read->pos;
    p_read->pos = (byte*)memchr(num_start, '\n', NUM_MAX_LENGTH + 1) - p_read->buffer + 1;

    p_read->remaining_bytes -= (p_read->pos - old_pos);

    return measurementToInt((char*)num_start);
   
} 








int measurementToInt(const char* num_start){
    int r = 0;

    int pos = 0;
    int mult = 1;
    if (num_start[pos] == '-'){ pos = 1; mult = -1; }

    r = num_start[pos] - '0';
    pos++;

    // 0.0
    // 99.9

    if (num_start[pos] != '.'){
        r *= 10;
        r += (num_start[pos] - '0');
        pos++;
    } 

    return (r * 10 + (num_start[pos + 1] - '0')) * mult;
}
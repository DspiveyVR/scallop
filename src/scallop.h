#ifndef SCALLOP_H
#define SCALLOP_H
#include <stdlib.h>
// The header datatype is the only thing copied directly from the article
typedef char ALIGN[16];

union header {
    struct {
        size_t size;        // Size of the block
        unsigned int is_free;   // Block status flag
        union header* next; // Next block in list
    } s;
    ALIGN stub; // Force 16-byte alignment
};
typedef union header header_t;

header_t* get_header_at(size_t i);
void print_header_list();
void* scallop(size_t size);
void three(void* ptr);

#endif

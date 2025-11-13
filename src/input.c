#include "scallop.h"
#include <stdio.h>
#include <string.h>

void run(void) {
    char* strs[] = {"if Java has garbage collection, then why doesn't it just "
                    "collect itself?  (jk Java hate is just a bandwagon)",
                    "the quick brown fox jumps over the uhhh... idk i forgot",
                    "Has you ever been so far?  What gone but when with out of "
                    "the then ? I uhhhhhhhhhhhh.....",
                    "i hate dynamic typing",
                    "if i forget to type \\n in printf ONE MORE TIME...",
                    "is mayonnaise an instrument?"};

    int i = 2;
    char* heap = (char*)scallop(strlen(strs[i]) + 1);
    strcpy(heap, strs[i]);
    printf("(test output) %s\n", heap);
    // printf("(test output) %s\n", (char*)(get_header_at(3) + 1));
    print_header_list(); 

    three(get_header_at(1));


    return;
}

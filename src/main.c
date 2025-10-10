#include "scallop.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    char str1[] = "the quick brown fox jumps over the uhhh... idk i forgot";
    printf("(control test) %s\n", str1);

    char* heap1 = (char*)scallop(sizeof(str1));
    strcpy(heap1, str1);
    printf("(test output) %s\n", heap1);

    char str2[] = "if Java has garbage collection, then why doesn't it just "
                  "collect itself?  (jk Java hate is just a bandwagon)";
    char* heap2 = (char*)scallop(sizeof(str2));
    strcpy(heap2, str2);
    printf("(test output) %s\n", heap2);

    three(heap2);

    char str4[] = "is mayonnaise an instrument?";
    char* heap4 = (char*)scallop(sizeof(str4));
    strcpy(heap4, str4);
    printf("(test output) %s\n", heap4);

    three(heap1);
    print_header_list();

    char str5[] = "if i forget to type \\n in printf ONE MORE TIME...";
    char* heap5 = (char*)scallop(sizeof(str5));
    strcpy(heap5, str5);
    printf("(test output) %s\n", heap5);

    char str6[] = "if i forget to type \\n in printf ONE MORE TIME...";
    char* heap6 = (char*)scallop(sizeof(str6));
    strcpy(heap6, str6);
    printf("(test output) %s\n", heap6);

    char str3[] = "i hate dynamic typing";
    char* heap3 = (char*)scallop(sizeof(str3));
    strcpy(heap3, str3);
    printf("(test output) %s\n", heap3);

    three(heap5);
    three(heap6);
    print_header_list();

    char str7[] = "Has you ever been so far?  What gone but when with out of the then? I uhhhhhhhhhhhh.....";
    char* heap7 = (char*)scallop(sizeof(str7));
    strcpy(heap7, str7);
    printf("(test output) %s\n", heap7);

    three(heap3);
    three(heap4);
    three(heap7);

    print_header_list();
    return 0;
}

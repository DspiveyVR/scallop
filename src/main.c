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

    char str3[] = "i hate dynamic typing";
    char* heap3 = (char*)scallop(sizeof(str3));
    strcpy(heap3, str3);
    printf("(test output) %s\n", heap3);

    three(heap2);

    print_header_list();

    char str4[] = "is mayonnaise an instrument?";
    char* heap4 = (char*)scallop(sizeof(str4));
    strcpy(heap4, str4);
    printf("(test output) %s\n", heap4);

    three(heap1);
    print_header_list();
    three(heap3);
    print_header_list();
    three(heap4);
    print_header_list();

    char str5[] = "if i forget to type \\n in printf ONE MORE TIME...";
    char* heap5 = (char*)scallop(sizeof(str5));
    strcpy(heap5, str5);
    printf("(test output) %s\n", heap5);
    three(heap5);

    print_header_list();
    return 0;
}
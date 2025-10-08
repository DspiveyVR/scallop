clang -Wall -c -g -O0 ../src/main.c
clang -Wall -c -g -O0 ../src/scallop.c

clang main.o scallop.o -Wall -g -O0 -o bin/scallop_test

rm main.o
rm scallop.o

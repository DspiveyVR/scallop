clang -Wall -c -gdwarf-4 -g -O0 ../src/main.c
clang -Wall -c -gdwarf-4 -g -O0 ../src/scallop.c

clang main.o scallop.o -Wall -gdwarf-4 -g -O0 -o bin/scallop_test

rm main.o
rm scallop.o

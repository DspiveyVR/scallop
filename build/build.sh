clang -Wall -shared -fPIC $HOME/Programming/scallop/src/scallop.c -o $HOME/Programming/scallop/build/bin/libscallop.so
clang -Wall -c -gdwarf-4 -g -O0 ../src/main.c
clang main.o -Wall -gdwarf-4 -g -O0 -o bin/cscript -L$HOME/Programming/scallop/build/bin -lscallop -ldl -Wl,-rpath,$HOME/Programming/scallop/build/bin

rm main.o

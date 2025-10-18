#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

typedef void (*run_fn_t)(void);
extern char** environ;

void compile(void);

int main(void) {
    char command = 0;

    printf("C IS A SCRIPTING LANGUAGE :)\n");
    while (1) {
        switch (command) {
        case 0:
            printf("> ");
            command = getchar();
            getchar();
            break;
        case 'r': {
            pid_t pid = fork();
            int status;

            if (pid < 0) { // error
                perror("fork failed");
                return 1;
            } else if (pid == 0) { // child
                printf("calling clang in child process\n");
                compile();
            } else { // parent
                if (waitpid(pid, &status, 0) == -1) {
                    perror("waitpid failed");
                    return 1;
                }

                if (WIFEXITED(status)) {
                    printf("Child exited with status %d\n",
                           WEXITSTATUS(status));

                    void* handle;
                    run_fn_t run;
                    char* error = "";

                    const char* home = getenv("HOME");
                    char lib[100] = "";
                    sprintf(lib, "%s/Programming/scallop/build/bin/libinput.so",
                            home);

                    handle = dlopen(lib, RTLD_LAZY);
                    if (!handle) {
                        fprintf(stderr, "dlopen failed: %s\n", dlerror());
                        exit(1);
                    }

                    // Clear any existing error conditions
                    dlerror();

                    run = (run_fn_t)dlsym(handle, "run");

                    if ((error = dlerror()) != NULL) {
                        fprintf(stderr, "dlsym failed: %s\n", error);
                        dlclose(handle);
                        exit(1);
                    }

                    (*run)();
                    dlclose(handle);
                    printf("Library unloaded successfully.\n");

                    command = 0;
                } else {
                    printf("Child terminated abnormally.\n");
                }
            }
        } break;
        case 'q':
            return 0;
            break;
        default:
            printf("Invalid command %d\n", command);
            command = 0;
            break;
        }
    }

    return 0;
}

void compile(void) {
    char* home = getenv("HOME");
    char* compiler = "/usr/bin/clang";
    char src[100] = "";
    sprintf(src, "%s/Programming/scallop/src/input.c", home);
    char out[100] = "";
    sprintf(out, "%s/Programming/scallop/build/bin/libinput.so", home);
    // char libL[100] = "";
    // sprintf(libL, "-L%s/Programming/scallop/build/bin", home);
    // char lib[100] = "";
    // sprintf(lib, "%s/Programming/scallop/build/bin", home);

    // execve(compiler,
    //        (const char[]){compiler, "-shared", "-fPIC", src, "-o", out, libL,
    //                       "-libscallop", "-Wl,-rpath", lib, NULL},
    //        environ);

    char* const argv[] = {(char* const)compiler,
                          (char* const)"-shared",
                          (char* const)"-fPIC",
                          (char* const)src,
                          (char* const)"-o",
                          (char* const)out,
                          NULL};
    execve(compiler, argv, environ);

    perror("execve failed");
    exit(1);
    return;
}
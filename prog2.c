#include <unistd.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include "library.h"

const int BUFSIZE = 256;

int read_line(char *buf, int max_len) {
    int i = 0;
    char c;
    while (i < max_len - 1) {
        int n = read(STDIN_FILENO, &c, 1);
        if (n <= 0 || c == '\n') 
            break;
        buf[i++] = c;
    }
    buf[i] = '\0';
    return i;
}


int main() {
    void *lib = dlopen("./lib1.so", RTLD_LOCAL | RTLD_NOW);
    if (!lib) {
        const char *msg = "Error loading lib1.so\n";
        write(STDERR_FILENO, msg, strlen(msg));
        return -1;
    }

    prime_count_func *prime_count_ptr = dlsym(lib, "prime_count");
    e_func *e_ptr = dlsym(lib, "e");
    int cur_lib = 1;

    if (!prime_count_ptr || !e_ptr) {
        const char *msg = "Error finding symbols in lib1.so\n";
        write(STDERR_FILENO, msg, strlen(msg));
        dlclose(lib);
        return -1;
    }

    const char *msg = "Program 2 (Runtime linking). Enter commands (0 - switch, 1 a b, 2 x):\n";
    write(STDOUT_FILENO, msg, strlen(msg));
    
    char buf[BUFSIZE];
    while (read_line(buf, sizeof(buf)) > 0) {
        int command = buf[0] - '0';

        switch (command) {
            case 0: {
                dlclose(lib);
                if (cur_lib == 1) {
                    lib = dlopen("./lib2.so", RTLD_LOCAL | RTLD_NOW);
                    cur_lib = 2;
                    const char *msg = "Changed to implementation 2 (lib2.so)\n";
                    write(STDOUT_FILENO, msg, strlen(msg));
                }
                else {
                    lib = dlopen("./lib1.so", RTLD_LOCAL | RTLD_NOW);
                    cur_lib = 1;
                    const char *msg = "Changed to implementation 1 (lib1.so)\n";
                    write(STDOUT_FILENO, msg, strlen(msg));
                }

                if (!lib) {
                    const char *msg = "Error changing library\n";
                    write(STDERR_FILENO, msg, strlen(msg));
                    return -1;
                }
                prime_count_ptr = dlsym(lib, "prime_count");
                e_ptr = dlsym(lib, "e");
                break;
            }
            case 1: {
                int a = 0, b = 0;
                char *p = buf + 1;
                while (*p == ' ')
                    p++;
                while (*p >= '0' && *p <= '9') {
                    a = a * 10 + (*p - '0');
                    p++;
                }
                while (*p == ' ')
                    p++;
                while (*p >= '0' && *p <= '9') {
                    b = b * 10 + (*p - '0');
                    p++;
                }

                char out[BUFSIZE];
                int len = snprintf(out, sizeof(out), "Result: %d\n", prime_count_ptr(a, b));
                write(STDOUT_FILENO, out, len);
                break;
            }
            case 2: {
                int x = 0;
                char *p = buf + 1;
                while (*p == ' ')
                    p++;
                while (*p >= '0' && *p <= '9') {
                    x = x * 10 + (*p - '0');
                    p++;
                }
                
                char out[BUFSIZE];
                int len = snprintf(out, sizeof(out), "Result: %f\n", e_ptr(x));
                write(STDOUT_FILENO, out, len);
                break;
            }
            default: {
                const char *msg = "Incorrect command!\n";
                write(STDERR_FILENO, msg, strlen(msg));
                break;
            }
        }
    }

    dlclose(lib);
    return 0;
}

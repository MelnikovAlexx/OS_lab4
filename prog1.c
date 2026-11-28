#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "library.h"

const size_t BUFSIZE = 256;

int read_line(char *buf, int max_len) {
    int i = 0;
    char c;
    while (i < max_len - 1) {
        int n = read(STDIN_FILENO, &c, 1);
        if (n < 1 || c == '\n') 
            break;
        buf[i++] = c;
    }
    buf[i] = '\0';
    return i;
}


int main() {
    char buf[BUFSIZE];
    const char *msg = "Program 1 (Compile-time linking). Enter commands (1 a b, 2 x):\n";
    write(STDOUT_FILENO, msg, strlen(msg));
    while (read_line(buf, sizeof(buf)) > 0) {
        int command = buf[0] - '0';
        switch (command) {
            case 0: {
                const char *msg = "Changing is not available in Program 1.\n";
                write(STDOUT_FILENO, msg, strlen(msg));
                break;
            }
            case 1: {
                int a = 0, b = 0;
                char *p = buf + 1;
                while (*p == ' ') p++;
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
                int len = snprintf(out, sizeof(out), "Result: %d\n", prime_count(a, b));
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
            
                char out[128];
                int len = snprintf(out, sizeof(out), "Result: %f\n", e(x));
                write(STDOUT_FILENO, out, len);
                break;
            }
            default: {
                const char *msg = "Incorrect command.\n";
                write(STDOUT_FILENO, msg, strlen(msg));
                break;
            }
        }
    }
    return 0;
}

#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "mathlib.h"

int main() {
    char buf[128];
    char num_buf[32];
    size_t pos;
    
    write(1, "Program 1 (static linking)\n", 27);
    
    while (1) {
        write(1, "0 - Switch library\n", 19);
        write(1, "1 - sin_integral\n", 17);
        write(1, "2 - sort\n", 9);
        write(1, "3 - exit\n", 9);
        write(1, "Enter command: ", 15);

        pos = 0;
        while (pos < sizeof(buf) - 1) {
            if (read(0, &buf[pos], 1) != 1) break;
            if (buf[pos] == '\n') break;
            pos++;
        }
        buf[pos] = '\0';

        int cmd = atoi(buf);

        if (cmd == 0) {
            write(1, "Static library - cannot switch\n", 31);
            
        } else if (cmd == 1) {
            write(1, "a b e: ", 7);
            
            pos = 0;
            while (pos < sizeof(buf) - 1) {
                if (read(0, &buf[pos], 1) != 1) break;
                if (buf[pos] == '\n') break;
                pos++;
            }
            buf[pos] = '\0';
        
            char* end;
            float a = strtof(buf, &end);
            float b = strtof(end, &end);
            float e = strtof(end, NULL);

            float result = sin_integral(a, b, e);
            
            write(1, "Result: ", 8);
            snprintf(num_buf, sizeof(num_buf), "%.6f", result);
            write(1, num_buf, strlen(num_buf));
            write(1, "\n", 1);
            
        } else if (cmd == 2) {
            write(1, "array: ", 7);
            
            pos = 0;
            while (pos < sizeof(buf) - 1) {
                if (read(0, &buf[pos], 1) != 1) break;
                if (buf[pos] == '\n') break;
                pos++;
            }
            buf[pos] = '\0';
            
            int array[100];
            size_t count = 0;
            char* token = strtok(buf, " ");
            while (token != NULL && count < 100) {
                array[count++] = atoi(token);
                token = strtok(NULL, " ");
            }
            
            if (count > 0) {
                write(1, "Original: [", 11);
                for (size_t i = 0; i < count; i++) {
                    snprintf(num_buf, sizeof(num_buf), "%d", array[i]);
                    write(1, num_buf, strlen(num_buf));
                    if (i < count - 1) write(1, " ", 1);
                }
                write(1, "]\n", 2);
                
                sort(array, count);
                
                write(1, "Sorted: [", 9);
                for (size_t i = 0; i < count; i++) {
                    snprintf(num_buf, sizeof(num_buf), "%d", array[i]);
                    write(1, num_buf, strlen(num_buf));
                    if (i < count - 1) write(1, " ", 1);
                }
                write(1, "]\n", 2);
            }
            
        } else if (cmd == 3) {
            write(1, "Exiting...\n", 11);
            return 0;
        } else {
            write(1, "Unknown command\n", 16);
        }
    }
    
    return 0;
}
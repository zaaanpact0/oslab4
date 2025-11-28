#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <dlfcn.h>

typedef float (*sin_integral_func)(float, float, float);
typedef int* (*sort_func)(int*, size_t);

sin_integral_func sin_integral_ptr = NULL;
sort_func sort_ptr = NULL;
void* current_handle = NULL;

void load_lib(const char* libname) {
    if (current_handle) {
        dlclose(current_handle);
    }
    
    current_handle = dlopen(libname, RTLD_LAZY);
    if (!current_handle) {
        write(1, "Error loading library\n", 22);
        return;
    }
    
    sin_integral_ptr = (sin_integral_func)dlsym(current_handle, "sin_integral");
    sort_ptr = (sort_func)dlsym(current_handle, "sort");
    
    if (!sin_integral_ptr || !sort_ptr) {
        write(1, "Error loading functions\n", 24);
        dlclose(current_handle);
        current_handle = NULL;
        return;
    }
    
    write(1, "Library loaded: ", 16);
    write(1, libname, strlen(libname));
    write(1, "\n", 1);
}

int main() {
    char buf[128];
    char num_buf[32];
    size_t pos;
    
    load_lib("./libmath1.so");
    write(1, "Program 2 (dynamic loading)\n", 28);
    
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
            write(1, "1 or 2? ", 8);
            
            pos = 0;
            while (pos < sizeof(buf) - 1) {
                if (read(0, &buf[pos], 1) != 1) break;
                if (buf[pos] == '\n') break;
                pos++;
            }
            buf[pos] = '\0';
            
            int v = atoi(buf);
            if (v == 1) {
                load_lib("./libmath1.so");
            } else if (v == 2) {
                load_lib("./libmath2.so");
            } else {
                write(1, "Invalid choice\n", 15);
            }
            
        } else if (cmd == 1) {
            if (!sin_integral_ptr) {
                write(1, "Library not loaded\n", 19);
                continue;
            }
            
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

            float result = sin_integral_ptr(a, b, e);
            
            write(1, "Result: ", 8);
            snprintf(num_buf, sizeof(num_buf), "%.6f", result);
            write(1, num_buf, strlen(num_buf));
            write(1, "\n", 1);
            
        } else if (cmd == 2) {
            if (!sort_ptr) {
                write(1, "Library not loaded\n", 19);
                continue;
            }
            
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
                
                sort_ptr(array, count);
                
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
            if (current_handle) {
                dlclose(current_handle);
            }
            return 0;
        } else {
            write(1, "Unknown command\n", 16);
        }
    }
    
    if (current_handle) {
        dlclose(current_handle);
    }
    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"

typedef float (*sin_integral_func)(float, float, float);
typedef int* (*sort_func)(int*, size_t);

struct Library {
    void* handle;
    sin_integral_func sin_integral;
    sort_func sort;
    const char* name;
};

int load_library(struct Library* lib, const char* libname, const char* name) {
    lib->handle = dlopen(libname, RTLD_LAZY);
    if (!lib->handle) {
        write_str("Ошибка загрузки библиотеки: ");
        write_str(dlerror());
        write_str("\n");
        return 0;
    }
    
    lib->sin_integral = (sin_integral_func)dlsym(lib->handle, "sin_integral");
    lib->sort = (sort_func)dlsym(lib->handle, "sort");
    lib->name = name;
    
    if (!lib->sin_integral || !lib->sort) {
        write_str("Ошибка загрузки функций: ");
        write_str(dlerror());
        write_str("\n");
        dlclose(lib->handle);
        return 0;
    }
    
    write_str("Библиотека ");
    write_str(name);
    write_str(" загружена успешно\n");
    return 1;
}

void unload_library(struct Library* lib) {
    if (lib->handle) {
        dlclose(lib->handle);
        lib->handle = NULL;
    }
}

int main() {
    struct Library current_lib = {0};
    char command[100];
    float a, b, e;
    int *array = NULL;
    size_t n;
    int current_lib_num = 1;
    
    if (!load_library(&current_lib, "./libmath1.so", "Реализация 1")) {
        return 1;
    }
    
    write_str("Программа 2 (динамическая загрузка)\n");
    write_str("Текущая библиотека: ");
    write_str(current_lib.name);
    write_str("\n");
    write_str("Доступные команды:\n");
    write_str("0 - переключить реализацию\n");
    write_str("1 a b e - вычислить интеграл sin(x) от a до b с шагом e\n");
    write_str("2 n a1 a2 ... an - отсортировать массив из n элементов\n");
    write_str("q - выход\n");
    
    while (1) {
        write_str("\nВведите команду: ");
        if (scanf("%s", command) != 1) break;
        
        if (command[0] == 'q') break;
        
        if (command[0] == '0') {
            unload_library(&current_lib);
            
            if (current_lib_num == 1) {
                if (load_library(&current_lib, "./libmath2.so", "Реализация 2")) {
                    current_lib_num = 2;
                    write_str("Переключено на Реализацию 2\n");
                } else {
                    if (load_library(&current_lib, "./libmath1.so", "Реализация 1")) {
                        write_str("Остаемся на Реализации 1\n");
                    }
                }
            } else {
                if (load_library(&current_lib, "./libmath1.so", "Реализация 1")) {
                    current_lib_num = 1;
                    write_str("Переключено на Реализацию 1\n");
                } else {
                    if (load_library(&current_lib, "./libmath2.so", "Реализация 2")) {
                        write_str("Остаемся на Реализации 2\n");
                    }
                }
            }
        }
        else if (command[0] == '1') {
            if (scanf("%f %f %f", &a, &b, &e) == 3) {
                float result = current_lib.sin_integral(a, b, e);
                write_str("Интеграл sin(x) от ");
                write_float(a);
                write_str(" до ");
                write_float(b);
                write_str(" с шагом ");
                write_float(e);
                write_str(" = ");
                write_float(result);
                write_str("\n");
                write_str("(Вычислено с помощью ");
                write_str(current_lib.name);
                write_str(")\n");
            } else {
                write_str("Ошибка: неверные аргументы для команды 1\n");
                while (getchar() != '\n');
            }
        }
        else if (command[0] == '2') {
            if (scanf("%zu", &n) == 1 && n > 0) {
                free(array);
                array = (int*)malloc(n * sizeof(int));
                if (array == NULL) {
                    write_str("Ошибка выделения памяти\n");
                    continue;
                }
                
                for (size_t i = 0; i < n; i++) {
                    if (scanf("%d", &array[i]) != 1) {
                        write_str("Ошибка чтения элемента массива\n");
                        free(array);
                        array = NULL;
                        break;
                    }
                }
                
                if (array != NULL) {
                    write_str("Исходный массив: ");
                    write_array(array, n);
                    write_str("\n");
                    
                    current_lib.sort(array, n);
                    
                    write_str("Отсортированный массив: ");
                    write_array(array, n);
                    write_str("\n");
                    write_str("(Отсортировано с помощью ");
                    write_str(current_lib.name);
                    write_str(")\n");
                }
            } else {
                write_str("Ошибка: неверный размер массива\n");
                while (getchar() != '\n');
            }
        }
        else {
            write_str("Неизвестная команда\n");
        }
    }
    
    free(array);
    unload_library(&current_lib);
    return 0;
}
#include <math.h>
#include <stdlib.h>

float sin_integral(float a, float b, float e) {
    float integral = 0.0;
    float x = a;
    
    while (x < b) {
        float step = (x + e <= b) ? e : (b - x);
        integral += sin(x) * step;
        x += step;
    }
    
    return integral;
}

int* sort(int* array, size_t n) {
    if (n <= 1) return array;
    
    for (size_t i = 0; i < n - 1; i++) {
        for (size_t j = 0; j < n - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    
    return array;
}
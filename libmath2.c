#include <math.h>
#include <stdlib.h>

float sin_integral(float a, float b, float e) {
    float integral = 0.0;
    float x = a;
    
    while (x < b) {
        float step = (x + e <= b) ? e : (b - x);
        integral += (sin(x) + sin(x + step)) * step / 2.0;
        x += step;
    }
    
    return integral;
}

static void quick_sort_recursive(int* array, int low, int high) {
    if (low < high) {
        int pivot = array[(low + high) / 2];
        int i = low;
        int j = high;
        
        while (i <= j) {
            while (array[i] < pivot) i++;
            while (array[j] > pivot) j--;
            if (i <= j) {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
                i++;
                j--;
            }
        }
        
        if (low < j) quick_sort_recursive(array, low, j);
        if (i < high) quick_sort_recursive(array, i, high);
    }
}

int* sort(int* array, size_t n) {
    if (n <= 1) return array;
    
    quick_sort_recursive(array, 0, n - 1);
    return array;
}
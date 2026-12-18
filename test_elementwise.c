#include<stdio.h>
#include"matrix.h"
int main() {
    float A[9] = {2, 0, -3, 4, 5, 6, 7, 8, 9};
    float B[9] = {3, 8, 2, -2, 4, 5, 1, 2, 3};
    int rows = 3;
    int cols = 3;

    float* result = elementwisemultiply(A, B, rows, cols);

    if (result != NULL) {
        printf("Element-wise multiplication result:\n");
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("%.2f ", result[i * cols + j]);
            }
            printf("\n");
        }
    } else {
        printf("Invalid matrix dimensions.\n");
    }

    return 0;
}  
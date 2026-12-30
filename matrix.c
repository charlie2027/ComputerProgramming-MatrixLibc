#include "matrix.h"
#include <stdlib.h>
float* matrix_Addition(float* A, float* B, int rows, int cols)
{
    float* result = (float*)malloc(rows * cols * sizeof(float));
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[i * cols + j] = A[i * cols + j] + B[i * cols + j];
        }
    }
    return result;
}

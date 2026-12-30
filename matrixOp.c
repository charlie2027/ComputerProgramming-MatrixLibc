#include "matrix.h"
#include <stdlib.h>
float* transpose(float* A, int rows, int cols)
{
    float* result = (float*)malloc(rows * cols * sizeof(float));
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[j * rows + i] = A[i * cols + j];
        }
    }
    return result;
}
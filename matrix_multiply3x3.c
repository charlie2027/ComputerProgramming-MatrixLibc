#include <stdlib.h>
#include "matrix.h"

float* matrixmultiply3x3(float* A, float* B)
{
    if (A == NULL || B == NULL)
        return NULL;

    float* C = (float*)malloc(9 * sizeof(float));
    if (C == NULL)
        return NULL;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            C[row * 3 + col] =
                A[row * 3 + 0] * B[0 * 3 + col] +
                A[row * 3 + 1] * B[1 * 3 + col] +
                A[row * 3 + 2] * B[2 * 3 + col];
        }
    }

    return C;
}

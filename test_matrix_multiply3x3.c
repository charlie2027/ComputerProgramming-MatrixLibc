#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matrix.h"

int main(void)
{
    float A[9] = {
        1.0f, 2.0f, 3.0f,
        4.0f, 5.0f, 6.0f,
        7.0f, 8.0f, 10.0f
    };

    float B[9] = {
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    };

    float expected[9] = {
        1.0f, 2.0f, 3.0f,
        4.0f, 5.0f, 6.0f,
        7.0f, 8.0f, 10.0f
    };

    float* result = matrixmultiply3x3(A, B);

    if (result == NULL)
    {
        printf("Test failed: result is NULL.\n");
        return 1;
    }

    for (int i = 0; i < 9; i++)
    {
        if (fabsf(result[i] - expected[i]) > 0.0001f)
        {
            printf("Test failed at index %d: got %.2f, expected %.2f.\n",
                   i, result[i], expected[i]);
            free(result);
            return 1;
        }
    }

    if (matrixmultiply3x3(NULL, B) != NULL)
    {
        printf("Test failed: NULL input should return NULL.\n");
        free(result);
        return 1;
    }

    printf("Test passed. 3x3 matrix multiplication result:\n");
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
            printf("%.2f ", result[row * 3 + col]);
        printf("\n");
    }

    free(result);
    return 0;
}

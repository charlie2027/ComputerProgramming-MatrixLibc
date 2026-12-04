#include <stdio.h>
#include"matrix.h"
float* elementwisemultiply(float* A, float* B, int rows, int cols)
{
   static float C[100];

    if (rows <= 0 || cols <= 0 || rows > 100 / cols)
        return NULL;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            C[i * cols + j] = A[i * cols + j] * B[i * cols + j];
        }
    }

    return C;   

}


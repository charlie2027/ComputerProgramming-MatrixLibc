#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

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

float* determinant2x2(float* A)
{
    if (A == NULL)
        return NULL;

    float* det = (float*)malloc(sizeof(float));
    if (det == NULL)
        return NULL;

    *det = A[0] * A[3] - A[1] * A[2];
    return det;
}

float* determinant3x3(float* A)
{
    if (A == NULL)
        return NULL;

    float* det = (float*)malloc(sizeof(float));
    if (det == NULL)
        return NULL;

    *det = A[0] * (A[4] * A[8] - A[5] * A[7])
         - A[1] * (A[3] * A[8] - A[5] * A[6])
         + A[2] * (A[3] * A[7] - A[4] * A[6]);
    return det;
}

float* adjoint(float* A, int rows, int cols)
{
    if (A == NULL || rows != cols || (rows != 2 && rows != 3))
        return NULL;

    float* adj = (float*)malloc(rows * cols * sizeof(float));
    if (adj == NULL)
        return NULL;

    if (rows == 2)
    {
        adj[0] = A[3];
        adj[1] = -A[1];
        adj[2] = -A[2];
        adj[3] = A[0];
    }
    else
    {
        /* adjoint = transpose of cofactor matrix */
        adj[0] = A[4] * A[8] - A[5] * A[7];
        adj[1] = -(A[1] * A[8] - A[2] * A[7]);
        adj[2] = A[1] * A[5] - A[2] * A[4];
        adj[3] = -(A[3] * A[8] - A[5] * A[6]);
        adj[4] = A[0] * A[8] - A[2] * A[6];
        adj[5] = -(A[0] * A[5] - A[2] * A[3]);
        adj[6] = A[3] * A[7] - A[4] * A[6];
        adj[7] = -(A[0] * A[7] - A[1] * A[6]);
        adj[8] = A[0] * A[4] - A[1] * A[3];
    }

    return adj;
}

float* invMatrix3x3(float* A, int rows, int cols)
{
    if (A == NULL || rows != cols || (rows != 2 && rows != 3))
        return NULL;

    float* det = (rows == 2) ? determinant2x2(A) : determinant3x3(A);
    if (det == NULL || *det == 0.0f)
    {
        free(det);
        return NULL;
    }

    float* adj = adjoint(A, rows, cols);
    if (adj == NULL)
    {
        free(det);
        return NULL;
    }

    float* inv = (float*)malloc(rows * cols * sizeof(float));
    if (inv == NULL)
    {
        free(adj);
        free(det);
        return NULL;
    }

    for (int i = 0; i < rows * cols; i++)
    {
        inv[i] = adj[i] / (*det);
    }

    free(adj);
    free(det);
    return inv;
}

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

float* pseudoInverse(float* A, int rows, int cols)
{
    if (A == NULL || rows <= 0 || cols <= 0)
        return NULL;

    float* A_transpose = transpose(A, rows, cols);
    if (A_transpose == NULL)
        return NULL;

    float* A_transpose_A = matrixmultiply3x3(A_transpose, A);
    if (A_transpose_A == NULL)
    {
        free(A_transpose);
        return NULL;
    }

    float* inv_A_transpose_A = invMatrix3x3(A_transpose_A, cols, cols);
    if (inv_A_transpose_A == NULL)
    {
        free(A_transpose);
        free(A_transpose_A);
        return NULL;
    }

    float* pseudo_inv = matrixmultiply3x3(inv_A_transpose_A, A_transpose);

    free(A_transpose);
    free(A_transpose_A);
    free(inv_A_transpose_A);

    return pseudo_inv;
}

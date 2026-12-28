#pragma once
#include <cstdlib>
#include "MultplicationOfMatrrix.h"   // friend multiplication
#include "InverseOfMatrix.h"          // friend inverse

// A/B =A *inverse(B)
void divideMatrices(
    float REmatrixA[100][100], float IMmatrixA[100][100], int aRows, int aCols,
    float REmatrixB[100][100], float IMmatrixB[100][100], int bRows, int bCols,
    float REresult[100][100], float IMresult[100][100])
{
    float REinv[100][100];
    float IMinv[100][100];

    //get the inverse of B
    // prints ERROR if B is not square or has no inverse
    InverseOfMatrix(REmatrixB, IMmatrixB, REinv, IMinv, bRows, bCols);

    //multiply A by the inverse of B
    //prints ERROR if the sizes do not match
    multiplyMatrices(REmatrixA, IMmatrixA, aRows, aCols,
                     REinv, IMinv, bRows, bCols,
                     REresult, IMresult);
}

namespace {

const int MAX_SIZE = 100;

bool sameValidSize(int rA, int cA, int rB, int cB) {
    return rA > 0 && cA > 0 && rA <= MAX_SIZE && cA <= MAX_SIZE &&
           rA == rB && cA == cB;
}

float cleanZero(float x) {
    return (x == 0.0f) ? 0.0f : x;
}

} // namespace

bool addMatrices(
    const float realA[100][100], const float imagA[100][100], int rowsA, int colsA,
    const float realB[100][100], const float imagB[100][100], int rowsB, int colsB,
    float realOut[100][100], float imagOut[100][100]
) {
    if (!sameValidSize(rowsA, colsA, rowsB, colsB)) return false;

    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsA; ++j) {
            realOut[i][j] = cleanZero(realA[i][j] + realB[i][j]);
            imagOut[i][j] = cleanZero(imagA[i][j] + imagB[i][j]);
        }
    }
    return true;
}

bool subtractMatrices(
    const float realA[100][100], const float imagA[100][100], int rowsA, int colsA,
    const float realB[100][100], const float imagB[100][100], int rowsB, int colsB,
    float realOut[100][100], float imagOut[100][100]
) {
    if (!sameValidSize(rowsA, colsA, rowsB, colsB)) return false;

    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsA; ++j) {
            realOut[i][j] = cleanZero(realA[i][j] - realB[i][j]);
            imagOut[i][j] = cleanZero(imagA[i][j] - imagB[i][j]);
        }
    }
    return true;
}

#include <cmath>
#include <iostream>

using namespace std;

bool addMatrices(
    const float realA[100][100], const float imagA[100][100], int rowsA, int colsA,
    const float realB[100][100], const float imagB[100][100], int rowsB, int colsB,
    float realOut[100][100], float imagOut[100][100]
);

bool subtractMatrices(
    const float realA[100][100], const float imagA[100][100], int rowsA, int colsA,
    const float realB[100][100], const float imagB[100][100], int rowsB, int colsB,
    float realOut[100][100], float imagOut[100][100]
);

namespace {

const int MAX_SIZE = 100;

bool near(float a, float b) {
    return fabs(a - b) < 1e-4f;
}

void clearMat(float m[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; ++i)
        for (int j = 0; j < MAX_SIZE; ++j)
            m[i][j] = 0.0f;
}

} // namespace

int main() {
    float rA[MAX_SIZE][MAX_SIZE], iA[MAX_SIZE][MAX_SIZE];
    float rB[MAX_SIZE][MAX_SIZE], iB[MAX_SIZE][MAX_SIZE];
    float rOut[MAX_SIZE][MAX_SIZE], iOut[MAX_SIZE][MAX_SIZE];
    clearMat(rA); clearMat(iA); clearMat(rB); clearMat(iB); clearMat(rOut); clearMat(iOut);

    rA[0][1] = 1.7f;  rA[2][2] = 9.12f;
    rB[0][1] = 0.0f;  rB[2][2] = 13.0f;

    // Test 1: Add
    bool ok1 = addMatrices(rA, iA, 3, 3, rB, iB, 3, 3, rOut, iOut);
    cout << "Test 1: " << ((ok1 && near(rOut[0][1], 1.7f) && near(rOut[2][2], 22.12f)) ? "PASS" : "FAIL") << "\n";

    // Test 2: Mismatch
    bool ok2 = addMatrices(rA, iA, 2, 3, rB, iB, 3, 3, rOut, iOut);
    cout << "Test 2: " << (!ok2 ? "PASS" : "FAIL") << "\n";

    // Test 3: Subtract order (A - B != B - A)
    float rAB[MAX_SIZE][MAX_SIZE], iAB[MAX_SIZE][MAX_SIZE];
    float rBA[MAX_SIZE][MAX_SIZE], iBA[MAX_SIZE][MAX_SIZE];
    clearMat(rAB); clearMat(iAB); clearMat(rBA); clearMat(iBA);

    subtractMatrices(rA, iA, 3, 3, rB, iB, 3, 3, rAB, iAB);
    subtractMatrices(rB, iB, 3, 3, rA, iA, 3, 3, rBA, iBA);
    cout << "Test 3: " << (near(rAB[2][2], -rBA[2][2]) && !near(rAB[2][2], rBA[2][2]) ? "PASS" : "FAIL") << "\n";

    // Test 4: Complex & -0.0f
    clearMat(rA); clearMat(iA); clearMat(rB); clearMat(iB); clearMat(rOut); clearMat(iOut);
    rA[0][0] = -4.0f; iA[0][0] = -2.0f;
    rB[0][0] =  4.0f; iB[0][0] =  2.0f;
    addMatrices(rA, iA, 1, 1, rB, iB, 1, 1, rOut, iOut);
    bool ok4 = !signbit(rOut[0][0]) && !signbit(iOut[0][0]) && near(rOut[0][0], 0.0f);
    cout << "Test 4: " << (ok4 ? "PASS" : "FAIL") << "\n";

    return 0;
}

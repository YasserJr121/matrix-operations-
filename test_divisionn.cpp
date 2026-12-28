#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <utility>
using namespace std;

// ================= Parsing & Printing (teammates) =================
bool readMatrix(float RE[100][100], float IM[100][100], int &rows, int &columns)
{
    string inputA;
    getline(cin, inputA);
    if (!inputA.empty() && inputA.back() == '\r') inputA.pop_back();

    rows = 0;
    columns = 0;
    int row = 0, col = 0;
    string number = "";

    if (inputA.length() < 2 || inputA[0] != '[' || inputA[inputA.length() - 1] != ']') {
        cout << "ERROR" << endl;
        return false;
    }

    for (size_t i = 1; i < inputA.length(); i++) {
        char c = inputA[i];
        if (c == ']' && i != inputA.length() - 1) {
            cout << "ERROR" << endl;
            return false;
        }
        if ((c >= '0' && c <= '9') || c == '-' || c == '.' || c == '+' || c == 'i') {
            number += c;
        }
        else if (c == ' ' || c == ';' || c == ']') {
            if (!number.empty()) {
                bool hasI = number.back() == 'i';
                if (hasI) number.pop_back();

                stringstream ss(number);
                float re = 0, im = 0;
                ss >> re;
                if (hasI && !(ss >> im)) {
                    im = re;
                    re = 0;
                }
                RE[row][col] = re;
                IM[row][col] = im;
                col++;
                number = "";
            }
            else {
                cout << "ERROR" << endl;
                return false;
            }

            if (c == ';' || c == ']') {
                if (row == 0) columns = col;
                else if (col != columns) {
                    cout << "ERROR" << endl;
                    return false;
                }
                row++;
                rows = row;
                col = 0;
            }
        }
        else {
            cout << "ERROR" << endl;
            return false;
        }
    }
    return true;
}

void printMatrix(float RE[100][100], float IM[100][100], int rows, int columns)
{
    cout << "[";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            cout << RE[i][j] + 0.0f;
            if (IM[i][j] > 0) cout << "+";
            if (IM[i][j] != 0) cout << IM[i][j] << "i";
            if (j < columns - 1) cout << " ";
        }
        if (i < rows - 1) cout << ";";
    }
    cout << "]" << endl;
}

// ================= Inverse (teammate) =================
void InverseOfMatrix(float REmatrixA[100][100], float IMmatrixA[100][100], float REinverse[100][100],
                     float IMinverse[100][100], int Rows, int Cols) {
    if (Rows != Cols) {
        cout << "ERROR" << endl;
        exit(0);
    }

    float REcopy[100][100], IMcopy[100][100];
    for (int i = 0; i < Rows; i++) {
        for (int j = 0; j < Cols; j++) {
            REcopy[i][j] = REmatrixA[i][j];
            IMcopy[i][j] = IMmatrixA[i][j];
            REinverse[i][j] = (i == j) ? 1.0f : 0.0f;
            IMinverse[i][j] = 0.0f;
        }
    }

    float big = 0;
    for (int i = 0; i < Rows; i++) {
        for (int j = 0; j < Cols; j++) {
            float size = REcopy[i][j] * REcopy[i][j] + IMcopy[i][j] * IMcopy[i][j];
            if (size > big) big = size;
        }
    }

    for (int i = 0; i < Rows; i++) {
        int swapRow = i;
        float bigPivot = REcopy[i][i] * REcopy[i][i] + IMcopy[i][i] * IMcopy[i][i];

        for (int r = i + 1; r < Rows; r++) {
            float size = REcopy[r][i] * REcopy[r][i] + IMcopy[r][i] * IMcopy[r][i];
            if (size > bigPivot) {
                bigPivot = size;
                swapRow = r;
            }
        }

        if (bigPivot <= big * 1e-12f) {
            cout << "ERROR" << endl;
            exit(0);
        }

        for (int j = 0; j < Cols; j++) {
            swap(REcopy[i][j], REcopy[swapRow][j]);
            swap(IMcopy[i][j], IMcopy[swapRow][j]);
            swap(REinverse[i][j], REinverse[swapRow][j]);
            swap(IMinverse[i][j], IMinverse[swapRow][j]);
        }

        float REdiag = REcopy[i][i], IMdiag = IMcopy[i][i];
        float denom = REdiag * REdiag + IMdiag * IMdiag;

        for (int j = 0; j < Cols; j++) {
            float REcell = REcopy[i][j], IMcell = IMcopy[i][j];
            REcopy[i][j] = (REcell * REdiag + IMcell * IMdiag) / denom;
            IMcopy[i][j] = (IMcell * REdiag - REcell * IMdiag) / denom;

            float REinv = REinverse[i][j], IMinv = IMinverse[i][j];
            REinverse[i][j] = (REinv * REdiag + IMinv * IMdiag) / denom;
            IMinverse[i][j] = (IMinv * REdiag - REinv * IMdiag) / denom;
        }

        for (int r = 0; r < Rows; r++) {
            if (r == i) continue;
            float REfac = REcopy[r][i], IMfac = IMcopy[r][i];
            for (int j = 0; j < Cols; j++) {
                REcopy[r][j] -= (REfac * REcopy[i][j] - IMfac * IMcopy[i][j]);
                IMcopy[r][j] -= (REfac * IMcopy[i][j] + IMfac * REcopy[i][j]);

                REinverse[r][j] -= (REfac * REinverse[i][j] - IMfac * IMinverse[i][j]);
                IMinverse[r][j] -= (REfac * IMinverse[i][j] + IMfac * REinverse[i][j]);
            }
        }
    }
}

// ================= Multiplication (teammate) =================
void multiplyMatrices(
    float REmatrixA[100][100], float IMmatrixA[100][100], int aRows, int aCols,
    float REmatrixB[100][100], float IMmatrixB[100][100], int bRows, int bCols,
    float REproduct[100][100], float IMproduct[100][100]
) {
    if (bRows != aCols) {
        cout << "ERROR" << endl;
        exit(0);
    }

    for (int i = 0; i < aRows; i++) {
        for (int j = 0; j < bCols; j++) {
            float REsum = 0, IMsum = 0;
            for (int k = 0; k < aCols; k++) {
                REsum += REmatrixA[i][k] * REmatrixB[k][j] - IMmatrixA[i][k] * IMmatrixB[k][j];
                IMsum += REmatrixA[i][k] * IMmatrixB[k][j] + IMmatrixA[i][k] * REmatrixB[k][j];
            }
            REproduct[i][j] = REsum;
            IMproduct[i][j] = IMsum;
        }
    }
}

// DIVISION (my part)
void divideMatrices(
    float REmatrixA[100][100], float IMmatrixA[100][100], int aRows, int aCols,
    float REmatrixB[100][100], float IMmatrixB[100][100], int bRows, int bCols,
    float REresult[100][100], float IMresult[100][100])
{
    float REinv[100][100], IMinv[100][100];
    InverseOfMatrix(REmatrixB, IMmatrixB, REinv, IMinv, bRows, bCols);
    multiplyMatrices(REmatrixA, IMmatrixA, aRows, aCols, REinv, IMinv, bRows, bCols, REresult, IMresult);
}

// test for division
/*
   Case 1 (Real):
   Input:
[1 2;3 4]
/
[2 0;0 4]
   Expected output:
   [0.5 0.5;1.5 1]

   Case 2 (Complex):
   Input:
[2 4i;2+2i 0]
/
[1+1i 0;0 1+1i]
   Expected output:
   [1-1i 2+2i;2 0]

   Case 3 (ERROR - singular matrix B, det = 0):
   Input:
[1 2;3 4]
/
[1 2;2 4]
   Expected output:
   ERROR
*/
float ARe[100][100] = {0}, AIm[100][100] = {0};
float BRe[100][100] = {0}, BIm[100][100] = {0};
float RRe[100][100] = {0}, RIm[100][100] = {0};

int main() {
    int rA = 0, cA = 0, rB = 0, cB = 0;

    if (!readMatrix(ARe, AIm, rA, cA)) return 0;

    string op;
    getline(cin, op);
    if (!op.empty() && op.back() == '\r') op.pop_back();
    if (op != "/") {
        cout << "ERROR" << endl;
        return 0;
    }

    if (!readMatrix(BRe, BIm, rB, cB)) return 0;

    divideMatrices(ARe, AIm, rA, cA, BRe, BIm, rB, cB, RRe, RIm);
    printMatrix(RRe, RIm, rA, cB);

    return 0;
}

// Test program for parsing and printing only
#include <iostream>
#include <string>
#include <sstream>
using namespace std;

float REmatrixA[100][100], IMmatrixA[100][100];

bool readMatrix(float RE[100][100], float IM[100][100], int &rows, int &columns)
{                   


string inputA ;

getline(cin, inputA);


        rows = 0;
        columns = 0;
  
        int row, col;

              row = 0;
              col = 0;

        string number;

             number = "";


if (inputA.length() < 2 || inputA[0] != '[' || inputA[inputA.length()-1] != ']') {
    cout << "ERROR";
    return 0;
}


for(int i = 1; i < inputA.length(); i++) {
         
        char c = inputA[i];


if (c == ']' && i != inputA.length() - 1) {
    cout << "ERROR";
    return 0;
}

      
       if ((c >= '0' && c <= '9') || c == '-' || c == '.' || c == '+' || c == 'i')
{
    number += c;
}


else if (c == ' ' || c == ';' || c == ']')
{
    if (!number.empty())
    {
    
                if (row >= 100 || col >= 100) {        // size limit
            cout << "ERROR";
            return 0;
        }

        bool hasI = number[number.length()-1] == 'i';
        if (hasI) {
            number.erase(number.length()-1);   // remove the i
            if (number == "" || number[number.length()-1] == '+' || number[number.length()-1] == '-')
                number += "1";                 // i means 1i
        }

        stringstream ss(number);
        float re = 0, im = 0;
        bool ok = bool(ss >> re);              // first number

        if (hasI) {
            if (ss.peek() == '+' || ss.peek() == '-')
                ok = ok && bool(ss >> im);     // like 1+2i
            else {
                im = re;                       // like 2i
                re = 0;
            }
        }

        if (!ok || ss.peek() != EOF) {         // bad or leftover text
            cout << "ERROR";
            return 0;
        }

        RE[row][col] = re;
        IM[row][col] = im;

        col++;
        number = "";
    }
    else
{
    cout << "ERROR";
    return 0;
}


if (c == ';' || c == ']')          // a row just ended
{
    if (row == 0)
        columns = col;             // first row sets the width
    else if (col != columns)
    {
        cout << "ERROR";
        return 0;
    }
    row++;
    rows = row;
    col = 0;
}                      // closes "row just ended"
}                      // <-- the brace you moved
else                   // <-- new: anything else is invalid
{
    cout << "ERROR";
    return 0;
}
    }

return true;
} 


void printMatrix(float RE[100][100], float IM[100][100], int rows, int columns)
{
    cout << "[";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            cout << RE[i][j] + 0.0f;      // + 0.0f so -0 prints as 0
            if (IM[i][j] > 0) cout << "+";
            if (IM[i][j] != 0) cout << IM[i][j] << "i";
            if (j < columns-1) cout << " ";
        }
        if (i < rows-1) cout << ";";
    }
    cout << "]" << endl;
}

// reads one matrix and prints it back
int main()
{
    int rows, columns;

    if (!readMatrix(REmatrixA, IMmatrixA, rows, columns)) return 0;

    printMatrix(REmatrixA, IMmatrixA, rows, columns);
    return 0;
}

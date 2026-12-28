#include<iostream> 
#include<string> 
#include<cstdlib>
#include<sstream>
using namespace std; 


int main()
{                   
float matrixA[100][100], matrixB[100][100];

string inputA ;

getline(cin, inputA);


if (inputA.empty()) {
    cout << "ERROR" << endl;
    return 1; 
    
    // Exit with an error code
}

        int rows = 0;
        int columns = 0;
  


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

      
        if ((c >= '0' && c <= '9') || c == '-' || c == '.')
{
    number += c;
}




else if (c == ' ' || c == ';' || c == ']')
{
    if (!number.empty())
    {
        matrixA[row][col] = atof(number.c_str());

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










    for (int i = 0; i < rows; i++)
{
    for (int j = 0; j < columns; j++)
    {
        cout << matrixA[i][j] << " ";
    }

    cout << endl;
}






return 0;
}







